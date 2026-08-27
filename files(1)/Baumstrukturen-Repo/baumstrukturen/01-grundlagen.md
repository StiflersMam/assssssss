# 1 · Grundlagen: Was ist ein Baum?

> Sprecher: **Nils** · ca. 5 Minuten

---

## 1.1 Definition

Ein **Baum** ist eine hierarchische Datenstruktur aus **Knoten**, die durch **Kanten**
verbunden sind. Formal gilt:

- Es gibt genau einen ausgezeichneten Knoten, die **Wurzel**.
- Jeder andere Knoten hat **genau einen** Elternknoten.
- Es gibt **keine Zyklen** — man kann nie im Kreis laufen.
- Alle Knoten sind von der Wurzel aus **erreichbar**.

Daraus folgt direkt: Ein Baum mit `n` Knoten hat immer genau `n − 1` Kanten. Jeder Knoten
ausser der Wurzel bringt genau eine Kante mit.

Im Gegensatz zu Array und Liste ist ein Baum **nicht linear**. Es gibt kein „davor" und
„dahinter", sondern ein „darüber" und „darunter".

---

## 1.2 Die Begriffe

![Begriffe am Baum](bilder/01_baum_begriffe.png)

| Begriff | Bedeutung |
|---|---|
| **Wurzel** (root) | der einzige Knoten ohne Elternteil — der Einstiegspunkt |
| **Kante** (edge) | Verbindung von einem Elternknoten zu einem Kind |
| **Kind / Elternknoten** | direkter Nachfolger bzw. Vorgänger |
| **Geschwister** | Knoten mit demselben Elternteil |
| **Blatt** (leaf) | Knoten ohne Kinder |
| **innerer Knoten** | Knoten mit mindestens einem Kind |
| **Teilbaum** | ein Knoten mit allem, was darunter hängt |
| **Ebene / Tiefe** | Abstand eines Knotens zur Wurzel (Wurzel = Ebene 0) |
| **Höhe** | längster Weg von der Wurzel bis zu einem Blatt |
| **Grad** | Anzahl Kinder eines Knotens |

Ein Punkt, der leicht untergeht: **jeder Knoten ist selbst die Wurzel eines Teilbaums**.
Genau darum lassen sich fast alle Baumoperationen rekursiv schreiben — man behandelt den
Teilbaum wie einen ganzen Baum.

---

## 1.3 Formen von Binärbäumen

![Baumarten](bilder/02_baumarten.png)

- **voller Binärbaum** — jeder Knoten hat entweder null oder zwei Kinder, nie nur eines.
- **vollständiger Binärbaum** — alle Ebenen sind gefüllt, nur die unterste darf Lücken
  haben, und die werden von links aufgefüllt. Diese Form lässt sich lückenlos in einem
  Array speichern (so funktioniert der Heap).
- **entarteter Baum** — jeder Knoten hat nur ein Kind. Der Baum ist damit faktisch eine
  verkettete Liste und verliert seinen gesamten Geschwindigkeitsvorteil. Warum das passiert
  und was man dagegen tut, steht in [Kapitel 2](02-binaerbaum.md#28-der-schlechteste-fall-entartung).

**Ausgeglichen (balanced)** heisst ein Baum, wenn sich die Höhe des linken und rechten
Teilbaums bei jedem Knoten um höchstens eins unterscheidet. Nur ein ausgeglichener Baum
garantiert die Höhe `log₂(n)` — und damit die schnelle Suche.

---

## 1.4 Die Baum-Familie

![Baumfamilie](bilder/03_baumfamilie.png)

Von den vielen Baumarten schauen wir uns zwei genauer an:

- den **binären Suchbaum**, weil er die Idee am klarsten zeigt und in jeder
  Standardbibliothek in irgendeiner Form steckt,
- den **B+ Baum**, weil praktisch jede Datenbank und jedes moderne Dateisystem auf ihm
  aufbaut.

```mermaid
graph TD
    A["Baum<br/><i>hierarchisch, azyklisch</i>"] --> B["Binärbaum<br/><i>max. 2 Kinder</i>"]
    A --> C["B-Baum<br/><i>viele Kinder, flach</i>"]
    B --> D["Binärer Suchbaum<br/><i>links &lt; Knoten &lt; rechts</i>"]
    C --> E["B+ Baum<br/><i>Daten nur in Blättern</i>"]
    D --> F["AVL · Rot-Schwarz<br/><i>balanciert sich selbst</i>"]
```

---

## 1.5 Warum überhaupt Bäume?

Die Frage, die man sich zuerst stellen sollte: Wir haben doch schon Arrays und Listen.
Wozu noch etwas Drittes?

| | Suchen | Einfügen | Sortiert durchlaufen |
|---|---|---|---|
| **unsortiertes Array** | O(n) | O(1) am Ende | erst sortieren nötig |
| **sortiertes Array** | O(log n) | **O(n)** — alles nachrücken | O(n) |
| **verkettete Liste** | O(n) | O(1) an bekannter Stelle | erst sortieren nötig |
| **ausgeglichener Baum** | **O(log n)** | **O(log n)** | O(n) |

Das sortierte Array kann schnell suchen, aber jedes Einfügen kostet, weil alle
nachfolgenden Elemente verschoben werden müssen. Die Liste kann schnell einfügen, muss
zum Suchen aber jedes Element anschauen. Der Baum ist der Kompromiss: **beides in
logarithmischer Zeit**.

![Vergleich](bilder/04_vergleich_komplexitaet.png)

Bei einer Million Einträgen ist das der Unterschied zwischen 20 Schritten und
1'000'000 Schritten. Das ist keine Feinheit, das ist der Unterschied zwischen „sofort"
und „geht nicht".

### Woher kommt das log?

Jede Ebene eines Binärbaums kann doppelt so viele Knoten aufnehmen wie die Ebene darüber:
1, 2, 4, 8, 16 … Bei Höhe `h` passen also bis zu `2^h − 1` Knoten hinein. Dreht man das
um, folgt daraus die Höhe `h ≈ log₂(n)`.

Bei jedem Schritt nach unten halbiert sich die Menge der Kandidaten. Es ist derselbe
Effekt wie beim Zahlenraten mit „höher / tiefer": Eine Million Möglichkeiten sind nach
20 Fragen erledigt.

---

**Weiter:** [2 · Der binäre Suchbaum →](02-binaerbaum.md)
