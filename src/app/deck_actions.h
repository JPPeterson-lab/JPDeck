#pragma once
// Aktionen, die eine Kachel am PC ausloest. Die UI ruft nur deckActionRun() auf - sie weiss nicht,
// wie USB funktioniert. Die Ausfuehrung laeuft in einem eigenen Task, damit LVGL nie auf USB wartet.
#include <stdint.h>
#include <stddef.h>

enum DeckActionType : uint8_t {
  ACT_NONE = 0,   // Kachel ohne Funktion (nur Farbwechsel)
  ACT_MEDIA,      // Media-/Lautstaerketaste, spec z. B. "vol_up", "mute", "play_pause"
  ACT_KEYS,       // Tastenkombination, spec z. B. "ctrl+shift+m"
  ACT_TEXT,       // Text tippen, spec = der Text
  ACT_HOST,       // Nachricht an ein PC-Programm ueber CDC ("ACTION <spec>"), fuer spaeter
  ACT_RUN,        // Programm/Datei/Link starten: Win+R, Text tippen, Enter. spec z. B. "notepad" oder "C:\\Programme\\x.exe"
  ACT_NAV,        // 3D-Navigation oeffnen (Touch-Flaeche wie eine Space Mouse); spec = Programm (fusion, shapr3d, bambu, blender) oder leer. Die UI behandelt sie selbst
  ACT_STRIP,      // Streifen-Seite oeffnen (Scrollrad / Zeitleiste auf der Touch-Flaeche); spec = scroll, hscroll, timeline, zoom. Die UI behandelt sie selbst
  ACT_LEVER,      // Hebel-Seite (Zugsimulator): grosse Schieberegler, die als Achse wirken und Tastendruecke senden; spec = Vorlage (derail) oder eigene Hebel. Die UI behandelt sie selbst
  ACT_LAST = ACT_LEVER
};

#define DECK_SPEC_MAX 96

void deckActionsInit();                                           // Task + Warteschlange anlegen
bool deckActionRun(DeckActionType type, const char* spec);        // nicht blockierend; false = Queue voll
bool deckActionValid(DeckActionType type, const char* spec);      // Syntaxpruefung (z. B. fuer Profil-Import)

const char*    deckActionTypeName(DeckActionType t);              // "none" | "media" | "keys" | "text" | "host" | "run" | "nav" | "strip" | "lever"
DeckActionType deckActionTypeFromName(const char* name);          // unbekannt -> ACT_NONE

// Eine einzelne Taste oder Kombination ("t", "shift+f2") in Modifier und Taste zerlegen (Taste wie bei usbKeyChord).
bool deckParseKey(const char* spec, size_t len, uint8_t& mods, uint16_t& key);
