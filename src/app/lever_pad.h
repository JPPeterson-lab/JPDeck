#pragma once
// Hebel-Seite fuer Zugsimulatoren: zwei bis vier grosse senkrechte Schieberegler (Fahrhebel, Bremsen), die sich wie
// Achsen anfuehlen. Das Spiel kennt die Hebel nur als Tasten (je Druck eine Stufe hoeher oder tiefer); das JPDeck merkt
// sich die Stellung im Spiel und schickt beim Schieben so viele Tastendruecke, bis sie zur Stellung des Reglers passt.
//
// spec: eine Vorlage ("derail" = Derail Valley) oder eigene Hebel, durch ';' getrennt, je Hebel
//   Name=TasteHoch/TasteRunter/Stufen        z. B. "Gas=t/g/10;Zugbremse=u/j/10"
// Tasten wie bei "keys" (Buchstabe, f1..f24, Namen, auch mit Modifier wie "shift+a"); Stufen 1..50 (fehlt: 10).
// Abgleich: Wer einen Regler ganz auf 0 oder 100 % schiebt, bekommt ein paar Druecke mehr als noetig, damit der Hebel im
// Spiel sicher am Anschlag steht. "Alle auf 0" fuehrt jeden Hebel vom oberen Ende ganz nach unten.
void leverPadOpen(const char* spec);
bool leverPadSpecValid(const char* spec);
