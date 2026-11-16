// Hebel-Seite fuer Zugsimulatoren (siehe lever_pad.h). Aufbau wie strip_pad.cpp: eigene Seite, eigener Touch-Takt,
// die Mehrfinger-Punkte kommen direkt vom GT911, damit zwei Hebel gleichzeitig bewegt werden koennen.
#include "lever_pad.h"
#include <Arduino.h>
#include <math.h>
#include <string.h>
#include <strings.h>
#include "profiles.h"
#include "navigation.h"
#include "deck_actions.h"
#include "diag_log.h"
#include "../ui/screens.h"
#include "../ui/colors.h"
#include "../ui/fonts/fonts.h"
#include "../display/lvgl_port.h"
#include "../usb/usb_device.h"

// ── Vorlagen ──────────────────────────────────────────────────────────────────
struct Preset { const char* id; const char* title; const char* spec; };
static const Preset PRESETS[] = {
  { "derail", "Derail Valley", "Gas=t/g/10;Zugbremse=u/j/10;Lokbremse=i/k/10;Dyn. Bremse=o/l/10" },
};

static const int MAX_LEVERS = 4, LEVER_NAME_MAX = 16, RESYNC = 3, MAX_STEPS = 50;
static const uint32_t COLORS[MAX_LEVERS] = { 0x27ae60, 0xc0392b, 0xd35400, 0x8e44ad };
struct Tempo { const char* name; uint8_t hold, gap; };
static const Tempo TEMPOS[3] = { { "schnell", 20, 20 }, { "normal", 35, 35 }, { "langsam", 60, 60 } };

struct Lever {
  char     name[LEVER_NAME_MAX];
  uint8_t  modUp, modDown;
  uint16_t keyUp, keyDown;
  int      steps;
  // Zustand
  float    frac = 0;                 // Stellung des Reglers 0..1 (beim Ziehen stufenlos)
  int      target = 0;               // Stufe, die der Regler zeigt
  int      sent = 0;                 // Stufe, die das Spiel nach unserer Rechnung hat
  int      extra = 0;                // Abgleich am Anschlag: noch so viele Druecke (positiv hoch, negativ runter)
  bool     touched = false;
  int      settle = 0;
  float    prevY = 0;
  // Anzeige
  lv_obj_t *track, *fill, *handle, *ghost, *lblName, *lblVal;
  int      shownTarget = -1, shownSent = -1;
};

static Lever L[MAX_LEVERS];
static int   nLevers = 0;
static char  curSpec[DECK_SPEC_MAX] = "";
static char  title[40] = "";

static const int AREA_X = 20, AREA_W = 840, TRACK_Y = 116, TRACK_H = 468, GAP = 20;
static int   lx[MAX_LEVERS], lw = 0;

static lv_obj_t *scr, *lblTitle, *lblStatus, *btnTempo;
static lv_timer_t* tickTimer = nullptr;
static lv_style_t stBtn, stBtnPressed;
static bool stylesReady = false;
static uint32_t nextSendMs = 0;
static bool shownBusy = false;

enum { A_CLOSE, A_ZERO, A_TEMPO };

static lv_color_t themeColor(int idx) { return lv_color_hex(theme_colors[active_theme_index][idx] & 0xFFFFFF); }

// ── spec lesen ────────────────────────────────────────────────────────────────
static const Preset* findPreset(const char* id)
{
  if (id) for (auto& p : PRESETS) if (strcasecmp(id, p.id) == 0) return &p;
  return nullptr;
}

// Ein Eintrag "Name=hoch/runter/stufen" -> Lever; false bei Syntaxfehler
static bool parseOne(const char* s, size_t len, Lever& out)
{
  const char* end = s + len;
  const char* eq = (const char*)memchr(s, '=', len);
  if (!eq || eq == s || eq - s >= LEVER_NAME_MAX) return false;
  memcpy(out.name, s, eq - s); out.name[eq - s] = 0;
  const char* a = eq + 1;
  const char* sl1 = (const char*)memchr(a, '/', end - a);
  if (!sl1) return false;
  const char* b = sl1 + 1;
  const char* sl2 = (const char*)memchr(b, '/', end - b);
  const char* bEnd = sl2 ? sl2 : end;
  if (!deckParseKey(a, sl1 - a, out.modUp, out.keyUp)) return false;
  if (!deckParseKey(b, bEnd - b, out.modDown, out.keyDown)) return false;
  out.steps = 10;
  if (sl2) {
    char num[6]; size_t nl = end - sl2 - 1;
    if (!nl || nl >= sizeof(num)) return false;
    memcpy(num, sl2 + 1, nl); num[nl] = 0;
    for (size_t i = 0; i < nl; i++) if (num[i] < '0' || num[i] > '9') return false;
    out.steps = atoi(num);
    if (out.steps < 1 || out.steps > MAX_STEPS) return false;
  }
  return true;
}

// Liest spec (Vorlage oder Liste) nach out; Rueckgabe Anzahl Hebel, 0 bei Fehler
static int parseSpec(const char* spec, Lever* out, char* titleOut, size_t titleLen)
{
  if (!spec || !*spec) spec = PRESETS[0].id;
  const Preset* p = findPreset(spec);
  if (titleOut) strlcpy(titleOut, p ? p->title : "Hebel", titleLen);
  const char* s = p ? p->spec : spec;
  int n = 0;
  while (*s) {
    const char* e = strchr(s, ';');
    const size_t len = e ? (size_t)(e - s) : strlen(s);
    if (len) {
      if (n >= MAX_LEVERS) return 0;
      Lever tmp;
      if (!parseOne(s, len, tmp)) return 0;
      if (out) out[n] = tmp;
      n++;
    }
    s = e ? e + 1 : s + len;
  }
  return n;
}

bool leverPadSpecValid(const char* spec) { return parseSpec(spec, nullptr, nullptr, 0) > 0; }

// ── Senden ────────────────────────────────────────────────────────────────────
// Pro Takt hoechstens ein Tastendruck fuer alle Hebel zusammen (der HID-Task haelt die Taste ohnehin), reihum,
// damit ein Hebel mit vielen offenen Stufen die anderen nicht aufhaelt.
static void sendTick(uint32_t now)
{
  if ((int32_t)(now - nextSendMs) < 0) return;
  static int rr = 0;
  const Tempo& tp = TEMPOS[profilesNav().leverTempo % 3];
  for (int k = 0; k < nLevers; k++) {
    Lever& v = L[(rr + k) % nLevers];
    int dir = 0;
    if (v.sent < v.target) { dir = 1; v.sent++; }
    else if (v.sent > v.target) { dir = -1; v.sent--; }
    else if (v.extra > 0) { dir = 1; v.extra--; }
    else if (v.extra < 0) { dir = -1; v.extra++; }
    if (!dir) continue;
    if (dir > 0) usbKeyTapHeld(v.keyUp, v.modUp, tp.hold);
    else         usbKeyTapHeld(v.keyDown, v.modDown, tp.hold);
    rr = (rr + k + 1) % nLevers;
    nextSendMs = now + tp.hold + tp.gap;
    return;
  }
}

static bool busy()
{
  for (int i = 0; i < nLevers; i++) if (L[i].sent != L[i].target || L[i].extra) return true;
  return false;
}

// Neue Zielstufe; am Anschlag den Abgleich anstossen, beim Verlassen abbrechen
static void setTarget(Lever& v, int t)
{
  t = constrain(t, 0, v.steps);
  if (t == v.target) return;
  v.target = t;
  if (t == 0) v.extra = -RESYNC;
  else if (t == v.steps) v.extra = RESYNC;
  else v.extra = 0;
}

// ── Anzeige ───────────────────────────────────────────────────────────────────
static int yForStep(const Lever& v, int s) { return TRACK_H - 6 - (int)lroundf((TRACK_H - 12) * (float)s / v.steps); }

static void drawLever(Lever& v)
{
  if (!v.track) return;
  if (v.target != v.shownTarget) {
    const int y = yForStep(v, v.target);
    lv_obj_set_pos(v.fill, 0, y);
    lv_obj_set_size(v.fill, lw - 4, TRACK_H - 4 - y);
    lv_obj_set_pos(v.handle, 6, y - 9);
    char b[16];
    snprintf(b, sizeof(b), "%d %%", (int)lroundf(100.0f * v.target / v.steps));
    lv_label_set_text(v.lblVal, b);
    v.shownTarget = v.target;
    v.shownSent = -1;
  }
  if (v.sent != v.shownSent) {                          // Stellung im Spiel, solange sie noch hinterherlaeuft
    if (v.sent == v.target) lv_obj_add_flag(v.ghost, LV_OBJ_FLAG_HIDDEN);
    else { lv_obj_clear_flag(v.ghost, LV_OBJ_FLAG_HIDDEN); lv_obj_set_pos(v.ghost, lw - 36, yForStep(v, v.sent) - 4); }
    v.shownSent = v.sent;
  }
}

static void refreshTempo()
{
  if (!btnTempo) return;
  char b[32];
  snprintf(b, sizeof(b), "Tempo\n%s", TEMPOS[profilesNav().leverTempo % 3].name);
  lv_label_set_text(lv_obj_get_child(btnTempo, 0), b);
}

// ── Touch ─────────────────────────────────────────────────────────────────────
static void tickCb(lv_timer_t*)
{
  if (!scr) return;
  LvglTouchSnapshot t;
  lvglPortTouch(t);
  for (int i = 0; i < nLevers; i++) {
    Lever& v = L[i];
    int found = -1;
    for (int k = 0; k < t.n && found < 0; k++)
      if (t.x[k] >= lx[i] - GAP / 2 && t.x[k] < lx[i] + lw + GAP / 2 && t.y[k] >= TRACK_Y - 36) found = k;
    if (found < 0) {
      if (v.touched) { v.touched = false; v.frac = (float)v.target / v.steps; }   // beim Loslassen auf die Stufe einrasten
      continue;
    }
    const float y = t.y[found];
    if (!v.touched) { v.touched = true; v.settle = 1; v.prevY = y; continue; }   // Greifen: kein Sprung, nur Ziehen zaehlt
    if (v.settle > 0) { v.settle--; v.prevY = y; continue; }
    const float d = v.prevY - y;                         // nach oben = mehr
    v.prevY = y;
    if (d == 0) continue;
    v.frac = constrain(v.frac + d / (TRACK_H - 12), 0.0f, 1.0f);
    setTarget(v, (int)lroundf(v.frac * v.steps));
  }
  sendTick(millis());
  for (int i = 0; i < nLevers; i++) drawLever(L[i]);
  const bool b = busy();
  if (b != shownBusy) { lv_label_set_text(lblStatus, b ? "Spiel folgt ..." : "bereit"); shownBusy = b; }
}

// ── Seite ─────────────────────────────────────────────────────────────────────
static void closeScreen()
{
  if (tickTimer) { lv_timer_del(tickTimer); tickTimer = nullptr; }
  lvglPortSetTouchPeriod(0);
  nav_goto(SCREEN_ID_SCREEN_1);
  if (scr) lv_obj_del_async(scr);
  scr = lblTitle = lblStatus = btnTempo = nullptr;
  for (auto& v : L) { v.track = v.fill = v.handle = v.ghost = v.lblName = v.lblVal = nullptr; v.touched = false; }
}

static void cbBtn(lv_event_t* e)
{
  const int id = (int)(intptr_t)lv_event_get_user_data(e);
  switch (id) {
    case A_CLOSE: closeScreen(); return;
    case A_ZERO:                                         // Stellung im Spiel unbekannt: vom oberen Ende ganz nach unten fahren
      for (int i = 0; i < nLevers; i++) { L[i].sent = L[i].steps; L[i].target = 0; L[i].frac = 0; L[i].extra = -RESYNC; }
      logDiag("[Hebel] Abgleich: alle auf 0");
      break;
    case A_TEMPO: {
      DeckNavSettings ns = profilesNav();
      ns.leverTempo = (ns.leverTempo + 1) % 3;
      profilesSetNav(ns);
      refreshTempo();
      break;
    }
  }
}

static lv_obj_t* makeBtn(lv_obj_t* parent, int x, int y, int w, int h, const char* text, uint32_t color, int id, const lv_font_t* font)
{
  lv_obj_t* b = lv_btn_create(parent);
  lv_obj_set_pos(b, x, y);
  lv_obj_set_size(b, w, h);
  lv_obj_add_style(b, &stBtn, 0);
  lv_obj_add_style(b, &stBtnPressed, LV_STATE_PRESSED);
  lv_obj_set_style_bg_color(b, lv_color_hex(color), 0);
  lv_obj_t* l = lv_label_create(b);
  lv_label_set_text(l, text);
  lv_obj_set_style_text_font(l, font, 0);
  lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_center(l);
  lv_obj_add_event_cb(b, cbBtn, LV_EVENT_CLICKED, (void*)(intptr_t)id);
  return b;
}

static lv_obj_t* plainObj(lv_obj_t* parent)
{
  lv_obj_t* o = lv_obj_create(parent);
  lv_obj_clear_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_border_width(o, 0, 0);
  lv_obj_set_style_shadow_width(o, 0, 0);
  lv_obj_set_style_pad_all(o, 0, 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
  return o;
}

static void buildLever(int i)
{
  Lever& v = L[i];
  const uint32_t col = COLORS[i % MAX_LEVERS];
  v.lblName = lv_label_create(scr);
  lv_obj_set_width(v.lblName, lw);
  lv_obj_set_pos(v.lblName, lx[i], TRACK_Y - 36);
  lv_obj_set_style_text_align(v.lblName, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_style_text_font(v.lblName, &font_montserrat_22, 0);
  lv_obj_set_style_text_color(v.lblName, themeColor(THEME_COLOR_TEXT), 0);
  lv_label_set_text(v.lblName, v.name);

  v.track = plainObj(scr);
  lv_obj_set_pos(v.track, lx[i], TRACK_Y);
  lv_obj_set_size(v.track, lw, TRACK_H);
  lv_obj_set_style_radius(v.track, 18, 0);
  lv_obj_set_style_border_width(v.track, 2, 0);
  lv_obj_set_style_border_color(v.track, lv_color_hex(col), 0);
  lv_obj_set_style_bg_color(v.track, themeColor(THEME_COLOR_BACKGR_CONT), 0);
  lv_obj_set_style_clip_corner(v.track, true, 0);

  v.fill = plainObj(v.track);
  lv_obj_set_style_bg_color(v.fill, lv_color_hex(col), 0);
  lv_obj_set_style_bg_opa(v.fill, LV_OPA_70, 0);
  lv_obj_set_style_radius(v.fill, 0, 0);

  if (v.steps <= 20)                                   // Rastmarken
    for (int s = 1; s < v.steps; s++) {
      lv_obj_t* m = plainObj(v.track);
      lv_obj_set_size(m, 26, 3);
      lv_obj_set_pos(m, 0, yForStep(v, s) - 1);
      lv_obj_set_style_bg_color(m, themeColor(THEME_COLOR_TEXT), 0);
      lv_obj_set_style_bg_opa(m, LV_OPA_40, 0);
      lv_obj_t* m2 = plainObj(v.track);
      lv_obj_set_size(m2, 26, 3);
      lv_obj_set_pos(m2, lw - 30, yForStep(v, s) - 1);
      lv_obj_set_style_bg_color(m2, themeColor(THEME_COLOR_TEXT), 0);
      lv_obj_set_style_bg_opa(m2, LV_OPA_40, 0);
    }

  v.handle = plainObj(v.track);
  lv_obj_set_size(v.handle, lw - 16, 18);
  lv_obj_set_style_radius(v.handle, 9, 0);
  lv_obj_set_style_bg_color(v.handle, lv_color_white(), 0);

  v.ghost = plainObj(v.track);                         // wo der Hebel im Spiel gerade steht (nur solange er hinterherlaeuft)
  lv_obj_set_size(v.ghost, 28, 8);
  lv_obj_set_style_radius(v.ghost, 4, 0);
  lv_obj_set_style_bg_color(v.ghost, lv_color_hex(0xf1c40f), 0);
  lv_obj_add_flag(v.ghost, LV_OBJ_FLAG_HIDDEN);

  v.lblVal = lv_label_create(v.track);
  lv_obj_set_width(v.lblVal, lw - 8);
  lv_obj_align(v.lblVal, LV_ALIGN_TOP_MID, 0, 14);
  lv_obj_set_style_text_align(v.lblVal, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_set_style_text_font(v.lblVal, &font_montserrat_32, 0);
  lv_obj_set_style_text_color(v.lblVal, themeColor(THEME_COLOR_TEXT), 0);

  v.shownTarget = v.shownSent = -1;
  drawLever(v);
}

static void buildScreen()
{
  if (!stylesReady) {
    lv_style_init(&stBtn);
    lv_style_set_radius(&stBtn, 14);
    lv_style_set_border_width(&stBtn, 0);
    lv_style_set_shadow_width(&stBtn, 0);
    lv_style_set_bg_opa(&stBtn, LV_OPA_COVER);
    lv_style_set_text_color(&stBtn, lv_color_white());
    lv_style_init(&stBtnPressed);
    lv_style_set_bg_opa(&stBtnPressed, LV_OPA_60);
    stylesReady = true;
  }
  scr = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(scr, themeColor(THEME_COLOR_SCREEN), 0);
  lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
  lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

  makeBtn(scr, 20, 14, 150, 56, "Zur\xc3\xbc" "ck", 0x7f8c8d, A_CLOSE, &font_montserrat_32);
  lblTitle = lv_label_create(scr);
  lv_obj_set_pos(lblTitle, 190, 22);
  lv_obj_set_style_text_font(lblTitle, &font_montserrat_32, 0);
  lv_obj_set_style_text_color(lblTitle, themeColor(THEME_COLOR_TEXT), 0);
  char b[64];
  snprintf(b, sizeof(b), "Hebel  -  %s", title);
  lv_label_set_text(lblTitle, b);
  lblStatus = lv_label_create(scr);
  lv_obj_set_width(lblStatus, 240);
  lv_obj_set_pos(lblStatus, 764, 28);
  lv_obj_set_style_text_align(lblStatus, LV_TEXT_ALIGN_RIGHT, 0);
  lv_obj_set_style_text_font(lblStatus, &font_montserrat_22, 0);
  lv_obj_set_style_text_color(lblStatus, themeColor(THEME_COLOR_TEXT), 0);
  shownBusy = busy();
  lv_label_set_text(lblStatus, shownBusy ? "Spiel folgt ..." : "bereit");

  lw = min(220, (AREA_W - (nLevers - 1) * GAP) / max(nLevers, 1));
  const int total = nLevers * lw + (nLevers - 1) * GAP;
  for (int i = 0; i < nLevers; i++) { lx[i] = AREA_X + (AREA_W - total) / 2 + i * (lw + GAP); buildLever(i); }

  const int X = 880, W = 124;
  makeBtn(scr, X, TRACK_Y, W, 120, "Alle\nauf 0", 0xc0392b, A_ZERO, &font_montserrat_22);
  btnTempo = makeBtn(scr, X, TRACK_Y + 136, W, 96, "", 0x34495e, A_TEMPO, &font_montserrat_22);
  refreshTempo();
  lv_obj_t* h = lv_label_create(scr);
  lv_obj_set_width(h, W);
  lv_obj_set_pos(h, X, TRACK_Y + 250);
  lv_obj_set_style_text_font(h, &font_montserrat_18, 0);
  lv_obj_set_style_text_color(h, themeColor(THEME_COLOR_TEXT), 0);
  lv_obj_set_style_text_opa(h, LV_OPA_60, 0);
  lv_label_set_long_mode(h, LV_LABEL_LONG_WRAP);
  lv_label_set_text(h, "Ziehen bewegt den Hebel, Antippen nicht. Vor der Fahrt einmal \"Alle auf 0\".");
}

void leverPadOpen(const char* spec)
{
  if (scr) { if (tickTimer) { lv_timer_del(tickTimer); tickTimer = nullptr; } lv_obj_del(scr); scr = nullptr; }
  const char* s = spec ? spec : "";
  if (strcmp(s, curSpec) != 0 || nLevers == 0) {      // andere Hebel: Zustand neu; gleiche: Stellung bleibt erhalten
    Lever tmp[MAX_LEVERS];
    int n = parseSpec(s, tmp, title, sizeof(title));
    if (!n) { n = parseSpec(PRESETS[0].id, tmp, title, sizeof(title)); logDiag("[Hebel] spec ungueltig, nehme %s", PRESETS[0].id); }
    for (int i = 0; i < n; i++) L[i] = tmp[i];
    nLevers = n;
    strlcpy(curSpec, s, sizeof(curSpec));
  }
  buildScreen();
  lv_scr_load(scr);
  lvglPortSetTouchPeriod(10);
  tickTimer = lv_timer_create(tickCb, 10, nullptr);
  logDiag("[Hebel] geoeffnet: %s, %d Hebel", title, nLevers);
}
