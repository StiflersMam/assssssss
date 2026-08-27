# Code

Zwei eigenständige C-Programme. Beide brauchen nur die Standardbibliothek und
kompilieren ohne Warnungen.

```bash
gcc -Wall -Wextra -o binaerbaum binaerbaum.c && ./binaerbaum
gcc -Wall -Wextra -o bplusbaum  bplusbaum.c  && ./bplusbaum
```

Die vollständige Ausgabe liegt als `ausgabe_binaerbaum.txt` und `ausgabe_bplusbaum.txt`
daneben — falls die Live-Demo während der Präsentation klemmt.

---

## `binaerbaum.c` — binärer Suchbaum

| Funktion | Zweck |
|---|---|
| `neuerKnoten(wert)` | legt einen Knoten auf dem Heap an |
| `einfuegen(wurzel, wert)` | fügt sortiert ein, gibt die neue Wurzel zurück |
| `suchen(wurzel, wert)` | liefert den Knoten oder `NULL` |
| `suchenMitPfad(wurzel, wert)` | dasselbe, gibt aber den Suchpfad aus |
| `minimum(wurzel)` | kleinster Wert eines Teilbaums (ganz links aussen) |
| `loeschen(wurzel, wert)` | alle drei Löschfälle |
| `preorder` / `inorder` / `postorder` / `levelorder` | die vier Traversierungen |
| `hoehe` / `anzahlKnoten` | Kennzahlen |
| `zeigeBaum(wurzel, 0)` | gibt den Baum um 90° gedreht aus |
| `baumFreigeben(wurzel)` | gibt allen Speicher frei (postorder) |

Das Programm führt sieben Abschnitte vor: Aufbau, Suchen, alle vier Traversierungen,
die drei Löschfälle einzeln und zum Schluss den entarteten Baum bei sortierter Eingabe.

**Ausgabe des Baums:** um 90 Grad gedreht, der rechte Teilbaum steht oben.
Wer den Kopf nach links neigt, sieht die gewohnte Form.

```
                80
        70
                60
50
                40
                        35
        30
                20
```

---

## `bplusbaum.c` — B+ Baum der Ordnung M = 4

| Funktion | Zweck |
|---|---|
| `findeBlatt(wurzel, s)` | steigt bis zum passenden Blatt ab |
| `suchen(wurzel, s)` | 1 wenn vorhanden, sonst 0 |
| `suchenMitPfad(wurzel, s)` | zeigt jede Ebene und den gewählten Zeiger |
| `einfuegen(&wurzel, s)` | einfügen, bei Überlauf Split |
| `teileBlatt` / `teileIntern` | die beiden Split-Varianten |
| `einfuegenInEltern` | hängt den Trennschlüssel eine Ebene höher ein |
| `loeschen(&wurzel, s)` | löschen, bei Unterfüllung ausgleichen |
| `ausgleichen` / `verschmelze` | Ausleihen beim Nachbarn oder Zusammenlegen |
| `bereichsSuche(wurzel, von, bis)` | Bereichsabfrage über die Blattkette |
| `zeigeBaum(wurzel)` | ebenenweise Ausgabe, Blätter mit `*` markiert |
| `zeigeBlattkette(wurzel)` | alle Werte sortiert über die Verkettung |

`M = 4` ist absichtlich klein gewählt, damit Splits und Merges schon bei wenigen Werten
sichtbar werden. Eine echte Datenbank wählt `M` so, dass ein Knoten genau in einen
Plattenblock passt — typisch mehrere hundert.

Warum `wurzel` als `BKnoten **` übergeben wird: Bei einem Split kann eine **neue Wurzel**
entstehen. Die Funktion muss den Zeiger des Aufrufers ändern können, nicht nur ihre eigene
Kopie davon.

**Ausgabeformat:**

```
   Ebene 0: [25]
   Ebene 1: [5|15] [35|45]
   Ebene 2: [1|3]* [5|10]* [15|20]* [25|30]* [35|40]* [45|50]*
   (* = Blatt, dort stehen die Daten)
```

---

## Getestet

Der B+ Baum wurde zusätzlich mit einem Stresstest geprüft: **40'000 zufällige Einfüge- und
Löschoperationen**, dabei regelmässig ein Abgleich der Blattkette gegen eine sortierte
Referenzliste. Zusätzlich wurde nach jedem Prüfpunkt kontrolliert, ob alle Elternzeiger
stimmen, alle Schlüssel innerhalb eines Knotens sortiert sind und alle Blätter auf
derselben Ebene liegen.

Ergebnis: durchgehend korrekt.

---

**Zurück:** [Zur Startseite](../README.md)
