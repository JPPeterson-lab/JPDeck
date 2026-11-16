# Changelog

*[English version](CHANGELOG.en.md)*

## v0.10.0 (2026-11-16)

### Neu
- **Hebel-Seite für Zugsimulatoren** (neuer Kacheltyp `lever`): bis zu vier große senkrechte Schieberegler (Fahrhebel, Bremsen), die sich wie Achsen anfühlen und mit mehreren Fingern gleichzeitig bewegt werden können. Das Spiel kennt die Hebel nur als Tasten (je Druck eine Stufe); das JPDeck merkt sich die Stellung im Spiel und schickt beim Schieben so viele Tastendrücke, bis sie zum Regler passt. Greifen springt nicht, nur Ziehen zählt; beim Loslassen rastet der Regler auf die nächste Stufe ein
- Vorlage **Derail Valley**: Gas T/G, Zugbremse U/J, Lokbremse I/K, Dynamische Bremse O/L, je 10 Stufen. Eigene Hebel im Editor: Name, Taste hoch, Taste runter, Stufen (1–50)
- **Abgleich am Anschlag:** Ganz auf 0 oder 100 % geschoben, schickt das JPDeck drei Drücke mehr, damit der Hebel im Spiel sicher am Ende steht. **„Alle auf 0“** fährt jeden Hebel vom oberen Ende ganz nach unten (vor der Fahrt). Eine gelbe Marke zeigt, wo der Hebel im Spiel gerade steht, solange er hinterherläuft
- **Tempo** der Tastendrücke umschaltbar (schnell 20/20 ms, normal 35/35 ms, langsam 60/60 ms Halten/Pause), falls das Spiel Drücke verschluckt; wird gespeichert
- USB: `usbKeyTapHeld` (Taste mit eigener Haltezeit, nicht blockierend)

## v0.9.2 (2026-11-03)

### Geändert
- **3 Finger kurz antippen = „Alles einpassen“** in der 3D-Navigation (Fusion 360: F6, Bambu Studio: Z, Blender: Pos1; Shapr3D: noch keine Taste hinterlegt). Das Rollen durch Drehen der drei Finger gibt es nur noch in Blender. Die Kreisbahn der Maus für Programme ohne Rollen ist entfernt: Fusion 360, Shapr3D und Bambu Studio kennen kein Rollen per Maus, dort ruckelte sie nur

## v0.9.1 (2026-11-03)

### Behoben
- **3-Finger-Rollen ruckelte und ließ sich nicht zuverlässig auslösen.** Ursachen und Abhilfe: (1) Die Fingerzahl flackerte zwischen zwei und drei, und jedes Flackern setzte die Geste zurück. Eine neue Zahl gilt jetzt erst nach mehreren gleichen Messungen, ein kurzer Aussetzer auf zwei Finger (bis ca. 80 ms) wird beim Rollen überbrückt. (2) Finger, die über den Rand der Fläche hinausragten, galten als abgesetzt; wer auf der Fläche aufsetzt, dessen weitere Finger zählen jetzt überall unterhalb der Kopfzeile. (3) Wechselte der Sensor die Reihenfolge der Finger, sprang der Winkel; jeder Finger wird jetzt dem nächstliegenden der letzten Messung zugeordnet, Ausreißer werden verworfen und der Winkel geglättet. (4) Statusanzeige und Fingerkreise werden nur noch bei Änderung gezeichnet
- Neu im Geräte-Log beim Start: `[Touch] GT911: … max. N Finger, Meldeintervall … ms` (zeigt, wie viele Finger der Touch-Controller überhaupt meldet)

## v0.9.0 (2026-11-03)

### Neu
- **3-Finger-Rollen** in der 3D-Navigation: Drehung der drei Finger um ihren Mittelpunkt rollt die Ansicht. Blender: Tastenfolge (Strg+Shift+Ziffernblock 4/6, alle ca. 12 Grad). Fusion 360, Shapr3D und Bambu Studio haben kein Rollen per Maus; dort fährt die Maus eine Kreisbahn (wirkt nur im Modus „Freier Orbit“/Trackball)
- **Streifen-Seiten** (neuer Kacheltyp `strip`): `scroll` (Mausrad), `hscroll` (waagerechtes Rad), `timeline` (Pfeiltasten Bild für Bild, 2 Finger = Shift), `zoom` (Strg + Rad). Empfindlichkeit und Richtung einstellbar, Bewegungsstriche als Rückmeldung. Dafür sendet die USB-Maus jetzt auch das waagerechte Rad, und es gibt `usbKeyTapAsync` (Taste antippen ohne zu blockieren)
- **Display im Ruhezustand:** nach einstellbarer Zeit (15 s bis 1 Stunde, oder nie) auf 3 bis 50 % dimmen oder ganz ausschalten. Das erste Antippen weckt, wird aber verschluckt und löst keine Taste aus; ein ablaufender Timer weckt das Display. Einstellbar im Editor, neuer CDC-Befehl `IDLE`, `LIST` liefert `idle`; Speicherung in `config.json`
- **Live-Werte auf Kacheln:** Tile-Feld `live` (`vol`, `mute`, `mic`, `cpu`, `ram`) zeigt den Wert des PCs unter der Beschriftung, die Kachel wird bei „stumm“ oder Last ab 90 % rot. Der Windows-Helfer misst (Core Audio für Lautstärke und Stumm, CPU, RAM) und meldet es einmal pro Sekunde mit `LIVE …`. Im Editor als Feld „Live-Wert vom PC“ und als Vorlagen
- **Programmstart sofort:** ist der Helfer da, startet er `run`-Aktionen direkt, statt Win+R zu tippen (spart etwa eine Sekunde). Der Helfer versteht auch Programme mit Argumenten und Pfade mit Leerzeichen

### Geändert
- Neuer Helfer `JPDeck-Helper.exe` (Live-Werte, Programmstart). Alte Helfer funktionieren weiter, melden aber keine Live-Werte

### Hinweis
Alles Neue ist noch nicht am Gerät ausprobiert; das Auslesen von Lautstärke und Mikrofon im Helfer konnte nur kompiliert, nicht unter Windows ausgeführt werden.

## v0.8.0 (2026-11-02)

### Neu
- **3D-Navigation (erste Version):** neuer Kacheltyp `nav`. Die Kachel öffnet eine leere Touch-Fläche, mit der man in CAD-Programmen die Ansicht bewegt, ähnlich einer Space Mouse: 1 Finger dreht, 2 Finger schwenken, Auseinanderziehen zoomt. Der erste Kontakt legt den Nullpunkt fest (blind bedienbar). Voreinstellungen für Fusion 360, Shapr3D, Bambu Studio und Blender (Maustasten, Shift, feste Ansichten). Zwei Modi: *Touchpad* (Bewegung wird übertragen) und *Joystick* (Auslenkung = Geschwindigkeit). Empfindlichkeit und Zoomrichtung einstellbar, geräteweit gespeichert (`nav` in `config.json`)
- **USB-Maus:** das Gerät meldet zusätzlich eine HID-Maus (Report-ID 3). Berichte laufen über eine Warteschlange in einen eigenen Task, der LVGL-Task wartet nie auf USB
- **Mehrfinger-Touch:** der Touch-Treiber liefert alle bis zu fünf Finger des GT911 (`lvglPortTouch`); auf der 3D-Seite wird er alle 10 ms statt alle 30 ms abgefragt
- **Editor:** neue Aktion „3D-Navigation“ mit Programmauswahl und eine Vorlage

### Hinweis
Die Gesten sind noch nicht in echten CAD-Programmen abgestimmt, die Belegungen stammen aus der Dokumentation der Hersteller. Windows legt wegen der neuen Maus nach dem ersten Flashen einmal ein weiteres HID-Gerät an.

## v0.7.0 (2026-10-24)

### Geändert
- **Umbenennung: aus „DeckPad“ wird „JPDeck“** (der Name „DeckPad“ war schon vergeben). Neues Repo `JPPeterson-lab/JPDeck`, Seite `jppeterson-lab.github.io/JPDeck/`, Firmware-Image `jpdeck-merged.bin`, Editor `JPDeck Editor`, Windows-Helfer `JPDeck-Helper.exe`. Die alten GitHub-Adressen leiten auf das Repo weiter, die alte Pages-Adresse nicht
- **Firmware:** USB-Namen „JPDeck COM“ und „JPDeck Tasten“, `VER` meldet `JPDECK <Version>`. USB-ID (303A:4DC0) und Seriennummer bleiben, damit Windows das Gerät weiter wiedererkennt; nach dem Flashen kann der Gerätename in Windows noch den alten Namen zeigen, bis das Gerät einmal neu eingesteckt wurde
- **Boot-Bildschirm:** das Logo heißt jetzt „JPDeck“ (JP schwarz, Deck in Standardblau, als ein Wort gesetzt)
- **Windows-Helfer:** übernimmt Einstellungen und Autostart-Eintrag der alten Version („DeckPad-Helper“), räumt die alten Einträge auf und erkennt Editor-Fenster mit beiden Namen. Die alte `DeckPad-Helper.exe` kann gelöscht werden
- Die Einträge unterhalb dieses Abschnitts behalten den damaligen Namen „DeckPad“

## v0.6.1 (2026-10-16)

### Neu
- **Fünf Schnelltasten statt drei:** **P1–P5** lassen sich im Editor frei auf Profile legen (Bereich „Schnellwahl am Gerät“ mit fünf Auswahlfeldern). Der CDC-Befehl `QUICK` nimmt jetzt fünf Profil-IDs (`QUICK <id1> … <id5>`, `-` = frei). Eine bestehende Belegung von P1–P3 bleibt erhalten, P4 und P5 sind zunächst frei
- Neue UI aus PicoPixel

### Geändert
- **Symbole der Oberfläche jetzt aus den [Bootstrap Icons](https://icons.getbootstrap.com/)** (MIT) statt aus den Flat Color Icons von Icons8; Credits, README und Installer-Seite angepasst

## v0.6.0 (2026-10-16) – Beta

Das Projekt wechselt von **Alpha** zu **Beta**: der Funktionsumfang steht, Kernfunktionen sind am Gerät und am Windows-PC geprüft.

### Neu
- **Schnelltasten auf dem Deck-Bildschirm** (neue UI aus PicoPixel): **Standard** springt von jedem Profil zurück auf das Profil `standard`. **P1–P3** springen auf ein frei wählbares Profil. Sie liegen neben dem Kachelraster und sind damit auf jeder Profilseite sichtbar und bedienbar. Nicht belegte Tasten sind blass und ohne Funktion, das aktive Profil ist blau umrandet
- **Belegung im Editor:** Bereich „Schnellwahl am Gerät“ mit je einer Auswahl für P1–P3 (wirkt sofort). Gespeichert wird geräteweit in `config.json` (`quick`), `LIST` liefert sie mit; neuer CDC-Befehl `QUICK <id1> <id2> <id3>` (`-` = frei). Wird ein Profil gelöscht, wird die Taste frei
- **Windows-Helfer als richtiges Programm:** `DeckPad-Helper.exe` (C#, WinForms, .NET Framework 4.8, ca. 80 KB) ersetzt das PowerShell-Skript. Statusfenster, Symbol im Infobereich, nur eine Instanz. Optionen (beide standardmäßig **aus**): *Mit Windows starten (im Hintergrund)* (Autostart pro Benutzer, kein Dauerbetrieb ohne Zustimmung) und *Beenden, wenn das DeckPad getrennt wird*. Quellcode in `tools/helper-app/`, Bauen mit `tools/build_helper.sh`. Die Datei ist nicht signiert (SmartScreen-Hinweis)

### Geändert
- Neue UI-Exports (Schriftgröße 62 entfällt, 92 neu, Icons für die Schnelltasten)

## v0.5.0 (2026-10-15)

### Neu
- **Kacheln frei im Raster anordnen:** jede Kachel hat einen festen Platz (`slot`), Lücken sind erlaubt. Im Editor Kacheln **ziehen**: auf einen leeren Platz verschiebt, auf eine belegte Kachel tauscht beide. Beim Ändern der Rastergröße behalten die Kacheln ihre Zeile und Spalte, was nicht mehr hineinpasst, fällt (nach Rückfrage) weg. Ältere Profile ohne `slot` laden unverändert (Reihenfolge)
- **Neue UI aus PicoPixel** (andere Farben, Container verschoben, größerer Profil-Roller); das Zusatzfeld im Einstellungs-Screen fluchtet jetzt mit den Containern

### Geändert
- **Design (hell/dunkel) und Helligkeit gelten für das ganze Gerät**, nicht mehr pro Profil. Vorher änderte der Schalter nur das Design des gerade aktiven Profils, und neue Profile starteten immer hell. Beide Werte stehen jetzt in `config.json` und werden verzögert gespeichert (kein Flash-Schreibzugriff mehr bei jedem Verstellen). Beim Update übernimmt das Gerät Design und Helligkeit des aktiven Profils. Aus dem Editor sind die beiden Regler entfallen, aus den Profildateien die Einträge `settings`
- **Komplett auf ESP-IDF umgestellt, Arduino IDE entfällt:** das IDF-Projekt liegt jetzt im Wurzelordner (`bash build.sh`, `main/main.cpp`), `platforms/`, `Deckpad.ino`, `build_opt.h` und die Arduino-USB-Schicht sind entfernt. Arduino-ESP32 bleibt als Komponente für `Serial`, LittleFS und ArduinoJson
- Das P4-Board wird nicht für das DeckPad eingesetzt (kommt in ein Wetterstation-Projekt), das DeckPad bleibt beim ESP32-S3

## v0.4.0 (2026-10-13)

### Neu
- **ESP-IDF-Build (`platforms/idf/`) als Hauptweg:** gleicher Quellcode, aber mit eigener Konfiguration statt des vorkompilierten Arduino-Cores. Display-Ansteuerung flash-sicher (`LCD_RGB_ISR_IRAM_SAFE`, `GDMA_ISR_IRAM_SAFE`), PSRAM 120 MHz, Code im PSRAM, 64-KB-Daten-Cache. **Die Bildstreifen beim Speichern treten nicht mehr auf**, die Schreibzeiten sinken (29–93 ms statt 68–199 ms). Bauen und Flashen: `platforms/idf/build.sh`
- **Web-Installer** (`docs/index.html`, GitHub Pages): ein Klick statt Entwicklungsumgebung, mit [esp-web-tools](https://esp.huhn.me/). Das Firmware-Image (Bootloader, Partitionstabelle und Programm in einer Datei) liegt unter `docs/firmware/`; `tools/prepare_release.sh` baut es und schreibt `manifest.json`. Der Editor liegt jetzt unter `…/editor.html`
- **Pixeltakt 30 MHz** (vorher 15 MHz): ca. 33 statt 16 Bilder/s, das Flimmern ist weg. Einstellbar (`PCLK=40 bash build.sh`, `DECK_PIXEL_CLOCK_HZ`)
- **Eigene USB-Schicht für IDF** (`src/usb/usb_device_idf.cpp`, `esp_tinyusb`): HID-Tastatur + Medientasten + COM-Port, gleiche Schnittstelle wie im Arduino-Build
- **Messwerte im Log:** pro Aktion Wartezeit und Sendedauer (`[Aktion] …: Warten x ms, Senden y ms`), längste Runde der Oberfläche in der `[Diag]`-Zeile

### Geändert
- **Eigene USB-Produkt-ID `303A:4DC0`** (beide Builds). 303A:1001 gehört der USB-JTAG-Schnittstelle der Chips; deren Windows-Treiber verdrängte unter IDF die Tastatur (Schnittstelle MI_02 wurde als WinUSB statt HID eingerichtet). Windows legt das Gerät beim ersten Anschließen neu an (neue COM-Nummer). Der Helfer sucht zuerst die neue ID
- **Programmstart (`run`) und Text tippen deutlich schneller:** HID-Abfrageintervall 1 ms (vorher 10 ms), keine zusätzlichen Pausen zwischen den Zeichen: ca. 3 ms statt 13–15 ms pro Zeichen. Ein langer Chrome-Befehl dauert 1,2 s statt 2,2 s (davon 0,7 s Wartezeit für den Run-Dialog)

### Hinweis
- **Flashen:** Beim Flashen über den UART-Port darf das Kabel des nativen USB-Ports nicht gleichzeitig an einem anderen Rechner hängen (sonst bricht der Schreibvorgang ab)

## v0.3.3 (2026-10-13)

### Neu
- **Panel-Neustart:** Nach jedem Flash-Schreibzugriff startet das Gerät zusätzlich die Display-Ansteuerung neu (`esp_lcd_rgb_panel_restart`, laut Espressif-Doku gegen eine dauerhafte Verschiebung, wenn LCD-Controller und DMA aus dem Takt geraten sind) und zeichnet den Bildschirm neu. Dazu COM-Befehl `PANEL` und Editor-Knopf **„Panel neu starten“** zum Testen. Ob das die Streifen beseitigt, ist noch nicht bestätigt

## v0.3.2 (2026-10-13)

### Neu
- **Display neu zeichnen:** Knopf im Editor und COM-Befehl `REDRAW`. Zeichnet das ganze Display neu. Ist ein Bildstreifen danach weg, war nur der Bildinhalt gestört; bleibt er, liegt es an der Display-Ansteuerung selbst. Dient der Eingrenzung der Streifen am linken Rand
- **Automatisches Neuzeichnen nach Flash-Schreibzugriffen** (Profil speichern, Icon hochladen, Auswahl sichern): Der RGB-Treiber ist im vorkompilierten Core nicht IRAM-sicher (`CONFIG_LCD_RGB_ISR_IRAM_SAFE` nicht gesetzt), die Ansteuerung setzt beim Schreiben kurz aus. Danach wird einmal der ganze Bildschirm neu gezeichnet; im Log als `[UI] Vollbild neu gezeichnet`

## v0.3.1 (2026-10-13)

### Neu
- **„Tasten am PC ausführen“:** zweiter Schalter im Einstellungs-Screen (Standard: aus). Dann tritt das Board nicht als USB-Tastatur auf, sondern schickt jede Aktion als `DO <typ> <angabe>` über den COM-Port, und der **Windows-Helfer** führt Tasten, Medientasten, Text und Programmstarts aus (`SendInput`, `Start-Process`). Gedacht für Boards ohne USB-Tastatur (z. B. das geplante ESP32-P4-Board) und als Ausweichweg. Ohne Helfer passiert nichts (Hinweis im Log und am Display)
- Der Helfer hört jetzt alle 40 ms auf das Gerät (vorher nur 0,6 s), das Vordergrundfenster wird weiter alle 0,6 s geprüft

### Behoben
- **Tastenkürzel mit Z oder Y waren auf deutschen Tastaturen vertauscht:** Buchstaben und Ziffern wurden als *physische* Taste der US-Belegung gesendet, auf deutscher Belegung ist das Z dort das Y (`ctrl+z` kam als Strg+Y an). Jetzt folgen Buchstaben und Ziffern dem Layout des PCs (`DECK_KEY_LAYOUT`, Standard Deutsch). Betrifft z. B. das Beispielprofil „Bambu Studio“ (Rückgängig). Strg+Shift+M, Strg+C/V, Strg+S waren nicht betroffen. Wer einen PC mit US-Belegung nutzt, stellt `DECK_KEY_LAYOUT` auf `KeyboardLayout_en_US`

## v0.3.0 (2026-10-13)

### Neu
- **Icons auf den Kacheln:** Symbole (Emoji-Auswahl) oder eigene Bilder (PNG, JPG, SVG …), im Editor in 32–80 px umgewandelt und per COM-Port ins Gerät geladen (RGB565 + Alpha, `/icons/<id>.bin`, bis 96 × 96 px). Mehrere Profile können dasselbe Icon nutzen. Die Schnellauswahl im Editor bringt passende Symbole mit. COM-Befehle `ICONBEGIN`, `ICONDATA`, `ICONEND`, `ICONLIST`, `ICONGET`, `ICONDEL`
- **Automatischer Profilwechsel (einstellbar):** Schalter „Automatischer Profilwechsel“ im Einstellungs-Screen (Standard: aus). Ein kleiner **Windows-Helfer** (`tools/helper/deckpad-helper.ps1`, ohne Installation) meldet das Programm im Vordergrund; das DeckPad wählt das Profil mit passendem Feld „Programm“ (z. B. `bambu-studio.exe`), sonst „Standard“. Der Einstellungs-Screen zeigt, ob der Helfer erkannt wird. COM-Befehl `ACTIVE <programm.exe>`
- **Editor:** Knopf **„Trennen“** gibt den COM-Port frei (der Helfer gibt ihn außerdem von selbst frei, solange der Editor im Vordergrund ist)
- **Statusanzeige:** „PC verbunden“ ist grün hinterlegt, „Kein PC“ rot

## v0.2.1 (2026-10-13)

### Geändert
- **Profilauswahl wird verzögert gespeichert:** bisher schrieb jeder Profilwechsel sofort in den Flash. Flash-Schreibzugriffe stoppen kurz den Cache (und damit den PSRAM-Zugriff des Displays) und verschleißen den Flash. Jetzt wird die Auswahl erst geschrieben, wenn 8 s lang nicht gewechselt wurde (`[Flash]`-Zeile im Log). Mögliche Ursache der Streifen nach mehreren Profilwechseln, noch nicht bestätigt

### Neu
- **Mehr Messwerte im Log:** Dauer des Kachel-Aufbaus bei jedem Profilwechsel, und einzelne langsame Flushes (länger als 20 ms) mit Größe und Position des Bereichs

## v0.2.0 (2026-10-13)

### Neu
- **DeckPad Editor** (`tools/editor/deckpad-editor.html`): Profile am **Windows-PC** im Browser (Chrome/Edge, Web Serial) anlegen, bearbeiten, kopieren, löschen und aktivieren. Kacheln anklicken, Beschriftung, **Farbe** (Farbwähler und Palette), **Aktion** (Medien, Tastenkombination mit Modifier-Kästchen und Tastenaufnahme, Programm starten, Text, Host-Nachricht) und Schnellauswahl-Vorlagen. Profil-Sicherung als Datei, Demo-Modus ohne Gerät. Setzt beim Verbinden die **Uhrzeit** des PCs. Zeigt Status und Geräte-Log
- **Editor online:** über GitHub Pages erreichbar (<https://jppeterson-lab.github.io/JPDeck/editor.html>), nichts zu installieren. `tools/deploy_editor.sh` kopiert die Datei nach `docs/index.html`
- **Editor erkennt den falschen Port:** der Auswahldialog zeigt nur Espressif-Geräte (VID 0x303A), also den nativen USB-Port; der UART-Port (CH343) wird erkannt und erklärt. „Alle Ports anzeigen“ hebt den Filter auf
- **Aktion `run`:** startet ein Programm, eine Datei oder einen Link über Win+R (Programmname, Pfad, Internetadresse). Das Gerät drückt Win+R, tippt den Text und bestätigt mit Enter
- **COM-Befehle:** `VER`, `LIST`, `GET <id>`, `PUT <id> <json>`, `DEL <id>`, `USE <id>`, `TIME <Unix-Sekunden>` (zusätzlich zu `PING`, `STATUS`, `LOG`). Das Gerät übernimmt Änderungen sofort (Roller, Raster, Farben)
- **Schichten:** die USB-Schicht kennt nur den Kanal; Befehle werden von `app/host_commands.cpp` angemeldet

### Geändert
- Zeilenlänge der COM-Befehle von 256 auf 6144 Byte, Stack des CDC-Tasks auf 8 KB (ein Profil als JSON braucht bis ca. 4 KB)

## v0.1.1 (2026-10-13)

### Neu
- **Diagnose-Log:** Ringpuffer mit den letzten 64 Ereignissen (Start inkl. Reset-Grund und Display-Einstellungen, USB-Ereignisse, Tastendrücke, Profilwechsel, **Flash-Schreibzugriffe mit Dauer**). Jede Zeile geht zusätzlich auf den UART-Port
- **COM-Befehle `STATUS` und `LOG`:** `STATUS` liefert eine Zeile mit Version, Laufzeit, freiem und minimalem Speicher (SRAM, PSRAM) und den Flush-Zeiten; `LOG` gibt den Ringpuffer aus
- **Flush-Messung:** Anzahl, mittlere und maximale Dauer des Kopierens in den PSRAM-Framebuffer; alle 10 s eine `[Diag]`-Zeile auf dem UART-Port. Zweck: Streifen und zerrissene Zeilen (PSRAM-Bandbreite) mit Messwerten statt Vermutungen eingrenzen

## v0.1.0 (2026-10-13)

Erstes Grundgerüst. Der Code kompiliert, ein Test am Gerät steht noch aus.

### Neu
- **Projekt:** eigenständiges Projekt (Treiber für RGB-Panel, GT911, I²C, IO-Expander, LVGL-Teilrendering, `build_opt.h`)
- **Kachelraster:** die Kacheln entstehen im Code im Platzhalter `ContainerGrid` aus dem PicoPixel-Entwurf. Standard 5 × 3, pro Profil bis 6 × 4. Beim Antippen wechselt die Kachel sofort die Farbe und blendet in 350 ms zurück
- **USB zum PC:** nativer USB-Port als Composite-Gerät mit HID-Tastatur, Consumer/Media-Tasten und virtueller COM-Schnittstelle. `Serial` bleibt auf dem USB-C-UART-Port (Flashen und Debug)
- **USB/CAN-Umschaltung:** IO5 des IO-Expanders wird nach der Display-Init explizit auf USB gesetzt (der Treiber hätte ihn auf CAN stehen lassen)
- **CDC:** zeilenbasierter Befehlsleser mit Befehlstabelle; derzeit antwortet nur `PING` mit `PONG`
- **Aktionen:** `media`, `keys` (z. B. `ctrl+shift+m`), `text`, `host`; die Ausführung läuft in einem eigenen Task, damit LVGL nie auf USB wartet
- **Profile:** je Programm eine JSON-Datei auf der LittleFS-Partition mit eigenen Kacheln und eigenen Einstellungen (Theme, Helligkeit, Raster). Beispielprofile „Standard“ und „Bambu Studio“ beim ersten Start. Auswahl über den Roller in den Einstellungen und die Pfeil-Tasten auf dem Deck
- **Einstellungen pro Profil:** Theme und Helligkeit werden beim Verstellen im aktiven Profil gespeichert (Helligkeit beim Loslassen, um den Flash zu schonen)
- **Taschenrechner**, geöffnet über das Rechner-Symbol in den Einstellungen
- **Küchentimer und Stoppuhr:** Timer mit Zeittasten läuft im Hintergrund weiter; bei Ablauf blinkt das Display (Bildschirm und Hintergrundbeleuchtung) auf jedem Screen, bis man es antippt (spätestens nach einer Minute). Stoppuhr mit Rundenzeiten
- **Partitionstabelle ohne OTA:** 4 MB Factory-App, 24 KB NVS, 64 KB Coredump, 11,9 MB LittleFS
- **Werkzeuge:** `tools/deploy_ui.sh` (PicoPixel-Export aufbereiten und prüfen), `tools/bump_version.sh`
- **Doku:** README, Changelog und DEVLOG zweisprachig, Wiki

### Geändert gegenüber dem PicoPixel-Entwurf
- Die 15 statischen Kachel-Container auf dem Deck-Screen wurden durch **einen** Platzhalter-Container `ContainerGrid` (27, 87, 950 × 384) ersetzt. In PicoPixel müssen die alten Container 1–6 und 9–17 noch gelöscht werden; `deploy_ui.sh` meldet sie, solange sie existieren

### Bekannt
- Das Verbindungs-Ereignis am Gerät ist noch nicht bestätigt (die Polarität von IO5, `0` = USB, bestätigt die Waveshare-Dokumentation)
- Uhrzeit zeigt `--:--`, bis ein späterer Schritt sie vom PC setzt
