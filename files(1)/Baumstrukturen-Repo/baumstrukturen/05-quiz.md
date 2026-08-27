# 5 · Quiz

> Moderation: **alle vier** · ca. 3 Minuten

Acht Verständnisfragen. Die Lösungen sind eingeklappt — auf GitHub lassen sie sich
anklicken, während der Präsentation zeigen wir sie erst nach der Antwortrunde.

**Durchführung:** Frage vorlesen, Hände hochhalten lassen (A / B / C / D), dann auflösen.
Für eine interaktive Variante lassen sich die Fragen direkt in Kahoot oder Mentimeter
übernehmen — das Format passt eins zu eins.

---

### Frage 1

In einen leeren binären Suchbaum werden nacheinander die Werte
**10, 20, 30, 40, 50** eingefügt. Wie hoch ist der Baum danach?

- **A)** 3
- **B)** 5
- **C)** 2
- **D)** kommt auf die Implementierung an

<details><summary>Lösung anzeigen</summary>

**B) 5.** Jeder neue Wert ist grösser als alle vorherigen und geht darum immer nach
rechts. Es entsteht kein Baum, sondern eine verkettete Liste. Genau das ist der
**entartete Fall** — die Suche kostet jetzt O(n) statt O(log n).

*Worauf die Frage zielt:* Die Reihenfolge der Eingabe bestimmt die Form des Baums.
Sortierte Daten sind für einen unbalancierten BST der schlechteste Fall — und in der
Praxis kommen Daten oft sortiert an.

</details>

---

### Frage 2

Welche Traversierung gibt die Werte eines binären Suchbaums **sortiert** aus?

- **A)** Preorder
- **B)** Inorder
- **C)** Postorder
- **D)** Levelorder

<details><summary>Lösung anzeigen</summary>

**B) Inorder** (links → Wurzel → rechts).

*Warum:* Die BST-Regel sagt, dass links alles Kleinere und rechts alles Grössere steht.
Inorder besucht genau in dieser Reihenfolge: erst alles Kleinere, dann den Knoten selbst,
dann alles Grössere. Das gilt rekursiv für jeden Teilbaum — also für den ganzen Baum.

*Nachfrage an die Klasse:* Und wofür braucht man Postorder? → Zum Freigeben des Baums.
Kinder müssen vor dem Elternteil freigegeben werden, sonst verliert man die Zeiger auf sie.

</details>

---

### Frage 3

Ein Knoten mit **zwei Kindern** soll aus einem BST gelöscht werden. Womit wird sein Wert
ersetzt?

- **A)** mit dem grössten Wert des ganzen Baums
- **B)** mit dem linken Kind
- **C)** mit dem kleinsten Wert im rechten Teilbaum
- **D)** mit einem beliebigen Blatt

<details><summary>Lösung anzeigen</summary>

**C) mit dem kleinsten Wert im rechten Teilbaum** — dem Inorder-Nachfolger.

*Warum genau dieser:* Er ist der einzige Wert, der an dieser Stelle beide Bedingungen
gleichzeitig erfüllt. Er ist grösser als alles im linken Teilbaum (denn er stand rechts)
und kleiner als alles andere im rechten Teilbaum (denn er war dort das Minimum).

*Zusatz:* Der grösste Wert im **linken** Teilbaum (Inorder-Vorgänger) würde genauso
funktionieren. Man muss sich nur für eine Variante entscheiden.

</details>

---

### Frage 4

Beim Split eines **Blattes** in einem B+ Baum: Was passiert mit dem Schlüssel, der nach
oben geht?

- **A)** er wird nach oben verschoben und verschwindet aus dem Blatt
- **B)** er wird nach oben kopiert und bleibt zusätzlich im Blatt
- **C)** er wird gelöscht
- **D)** er wird verdoppelt und steht danach in beiden neuen Blättern

<details><summary>Lösung anzeigen</summary>

**B) kopiert** — er steht danach oben als Wegweiser und unten weiterhin als Wert.

*Warum:* Im B+ Baum müssen **alle Daten in den Blättern** liegen. Würde man den Schlüssel
nach oben verschieben, wäre der Wert aus der Blattebene verschwunden und über die
Blattkette nicht mehr auffindbar.

*Der Kontrast:* Beim Split eines **inneren** Knotens wird der mittlere Schlüssel wirklich
nach oben **verschoben** — dort ist er ohnehin nur ein Wegweiser und keine Nutzdaten.

</details>

---

### Frage 5

Warum kann ein B+ Baum **nicht entarten** wie ein binärer Suchbaum?

- **A)** weil er nach jedem Einfügen rotiert
- **B)** weil er nur nach oben wächst und alle Blätter dadurch auf derselben Ebene bleiben
- **C)** weil die Daten vorher sortiert werden müssen
- **D)** weil er eine feste Höhe hat

<details><summary>Lösung anzeigen</summary>

**B).** Ein B+ Baum wächst ausschliesslich an der **Wurzel**: Läuft ein Knoten über,
wandert ein Schlüssel nach oben, und im Extremfall entsteht eine neue Wurzel. Damit werden
**alle** Blätter gleichzeitig eine Ebene tiefer und liegen weiterhin auf derselben Ebene.

*Der Unterschied zum AVL-Baum:* Der AVL-Baum wächst nach unten und muss sich nachträglich
durch **Rotationen** wieder ins Gleichgewicht bringen. Der B+ Baum ist konstruktionsbedingt
nie unausgeglichen — er braucht gar keine Rotationen.

</details>

---

### Frage 6

Eine Datenbank soll `SELECT * WHERE datum BETWEEN '01.01' AND '31.03'` beantworten.
Warum ist ein B+ Baum hier deutlich besser als ein balancierter Binärbaum?

- **A)** weil er weniger Speicher braucht
- **B)** weil er Duplikate erlaubt
- **C)** weil er nach dem ersten Treffer nur noch der Blattkette folgen muss
- **D)** weil binäre Suchbäume keine Bereiche unterstützen

<details><summary>Lösung anzeigen</summary>

**C).** Nach dem Absteigen zum ersten Treffer liegt der gesamte Rest des Bereichs
**hintereinander** in der Blattkette. Man läuft geradeaus weiter, bis der obere Grenzwert
überschritten ist — Aufwand `O(log n + k)`.

Ein Binärbaum könnte den Bereich zwar auch liefern (Antwort D ist falsch), müsste dafür
aber ständig zwischen Ebenen hin und her springen. Auf einer Festplatte ist jeder Sprung
ein neuer Blockzugriff, und genau das ist teuer.

</details>

---

### Frage 7

Ein B+ Baum hat **M = 200**. Wie viele Ebenen braucht er ungefähr für 8 Millionen
Einträge — und was heisst das für die Anzahl Plattenzugriffe?

- **A)** rund 23 Ebenen
- **B)** rund 12 Ebenen
- **C)** rund 3 Ebenen
- **D)** hängt von der Reihenfolge der Eingabe ab

<details><summary>Lösung anzeigen</summary>

**C) rund 3 Ebenen** — und damit nur **3 Blockzugriffe** pro Suche.

*Die Rechnung:* 200 · 200 · 200 = 8'000'000. Anders gesagt: `log₂₀₀(8'000'000) ≈ 3`.

*Zum Vergleich:* Ein Binärbaum bräuchte `log₂(8'000'000) ≈ 23` Ebenen — also 23 Zugriffe
für dieselbe Suche. Das ist der ganze Grund, warum Datenbanken B+ Bäume verwenden.

*Und Antwort D?* Falsch — beim B+ Baum spielt die Eingabereihenfolge für die Höhe keine
Rolle. Genau das unterscheidet ihn vom unbalancierten BST aus Frage 1.

</details>

---

### Frage 8

Warum ist ein Array bei **kleinen** Datenmengen in der Praxis oft schneller als ein
binärer Suchbaum, obwohl O(n) schlechter aussieht als O(log n)?

- **A)** weil die O-Notation falsch ist
- **B)** weil Array-Elemente zusammenhängend im Speicher liegen und dadurch im Cache landen
- **C)** weil Arrays keine Zeiger brauchen
- **D)** weil Bäume immer entarten

<details><summary>Lösung anzeigen</summary>

**B).** Die O-Notation beschreibt das Verhalten für **grosse** n und ignoriert konstante
Faktoren. Ein Array liegt am Stück im Speicher — die CPU lädt eine ganze Cache-Zeile und
hat damit gleich die nächsten Elemente parat.

Die Knoten eines Baums liegen dagegen verstreut, jeder mit `malloc` einzeln angefordert.
Jeder Sprung über einen Zeiger ist potenziell ein Cache-Miss und kostet ein Vielfaches
eines normalen Zugriffs.

*Die Lehre:* O-Notation ist eine Aussage über Skalierung, keine Vorhersage der absoluten
Laufzeit. Bei 20 Elementen gewinnt fast immer das Array.

</details>

---

## Und wenn noch Zeit ist

Zwei Bonusfragen zum Zurufen:

- **Wie viele Kanten hat ein Baum mit 100 Knoten?**
  99 — jeder Knoten ausser der Wurzel bringt genau eine Kante mit.
- **Warum steht in einem B+ Baum derselbe Schlüssel manchmal zweimal?**
  Oben ist er ein Wegweiser, unten ein echter Wert. Innere Knoten enthalten keine Daten.

---

**Zurück:** [← 4 · Vergleich & Einsatz](04-vergleich-und-einsatz.md) · [Zur Startseite](README.md)
