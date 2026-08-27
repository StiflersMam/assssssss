# Baumstrukturen — Binärbaum und B+ Baum

**Gruppenarbeit Datenstrukturen**
Nils · Remi · Dominick · Salli

---

Bäume sind der Kompromiss zwischen zwei Extremen. Ein Array findet Werte schnell, ist beim
Einfügen aber langsam. Eine verkettete Liste fügt schnell ein, muss zum Suchen aber alles
durchlaufen. Ein Baum kann beides in **O(log n)** — und genau das schauen wir uns hier an.

![Vergleich](bilder/04_vergleich_komplexitaet.png)

---

## Inhalt

| Kapitel | Inhalt | Sprecher |
|---|---|---|
| [1 · Grundlagen](01-grundlagen.md) | Begriffe, Aufbau, Baumarten, warum Bäume? | Nils |
| [2 · Binärer Suchbaum](02-binaerbaum.md) | Struktur, Suchen, Einfügen, Löschen, Traversierung | Remi & Dominick |
| [3 · B+ Baum](03-bplus-baum.md) | Aufbau, Split, Merge, Bereichssuche | Salli |
| [4 · Vergleich & Einsatz](04-vergleich-und-einsatz.md) | Vor-/Nachteile, wo das in der Praxis steckt | Salli |
| [5 · Quiz](05-quiz.md) | 8 Verständnisfragen für die Klasse | alle |
| [Code](code/) | Lauffähige C-Implementierungen | — |

---

## Schnellstart

```bash
cd code
gcc -Wall -Wextra -o binaerbaum binaerbaum.c && ./binaerbaum
gcc -Wall -Wextra -o bplusbaum  bplusbaum.c  && ./bplusbaum
```

Beide Programme kompilieren ohne eine einzige Warnung und geben jeden Schritt im
Terminal aus. Details und die vollständige Ausgabe: [code/README.md](code/README.md)

![Terminal](bilder/21_terminal_bst.png)

---

## Ablauf der Präsentation

| Zeit | Teil | Sprecher |
|---|---|---|
| 0:00 – 5:00 | Grundlagen: was ist ein Baum, welche Begriffe brauchen wir | Nils |
| 5:00 – 11:00 | Binärer Suchbaum: Struktur, Suchen, Einfügen | Remi |
| 11:00 – 16:00 | Binärer Suchbaum: Löschen, Traversierung, Entartung | Dominick |
| 16:00 – 22:00 | B+ Baum: Aufbau, Split, Bereichssuche, Einsatz | Salli |
| 22:00 – 25:00 | Quiz mit der Klasse | alle |

---

## Was wir gebaut haben

- Zwei vollständige C-Implementierungen mit Kommentaren auf Deutsch
- 23 selbst erzeugte Grafiken — für jede Operation eine eigene
- Ein Stresstest, der den B+ Baum über 40'000 zufällige Einfüge- und
  Löschoperationen gegen eine Referenzliste prüft. Blattkette, Sortierung
  und Struktur waren durchgehend korrekt.
