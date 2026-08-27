# 3 · Der B+ Baum

> Sprecher: **Salli** · ca. 6 Minuten

---

## 3.1 Das Problem, das der B+ Baum löst

Der binäre Suchbaum ist im Hauptspeicher schnell. Sobald die Daten aber auf einer
**Festplatte** oder SSD liegen, bricht er ein — und zwar aus einem sehr physikalischen Grund.

Eine Platte liest nie einzelne Bytes. Sie liest immer einen ganzen **Block**, typisch
4 bis 16 Kilobyte. Ob man daraus 4 Byte oder 4000 Byte braucht, kostet gleich viel Zeit.

Bei einem binären Suchbaum mit 8 Millionen Einträgen ist der Baum rund **23 Ebenen** tief.
Jede Ebene ist ein Knoten an einer anderen Stelle der Platte — also **23 Blockzugriffe**
für eine einzige Suche. Von jedem geladenen Block nutzt man ganze 12 Byte.

Die Idee des B+ Baums: **Wenn wir sowieso einen ganzen Block laden, füllen wir ihn auch.**
Statt zwei Kindern bekommt ein Knoten mehrere hundert. Der Baum wird dadurch extrem flach.

![Höhenvergleich](bilder/20_bplus_hoehe.png)

Mit 200 Kindern pro Knoten reichen **drei Ebenen** für 8 Millionen Einträge. Statt 23
Plattenzugriffen also 3 — und die obersten ein bis zwei Ebenen liegen ohnehin dauerhaft
im Cache.

---

## 3.2 B-Baum und B+ Baum — der Unterschied

![B-Baum vs B+ Baum](bilder/15_bplus_vs_bbaum.png)

Der **B-Baum** speichert Daten in **allen** Knoten. Findet man einen Schlüssel schon in
der Wurzel, ist man sofort fertig.

Der **B+ Baum** macht es anders — und genau das ist sein Vorteil:

1. **Daten stehen ausschliesslich in den Blättern.** Innere Knoten enthalten nur
   Trennschlüssel, also reine Wegweiser. Ein Schlüssel, der oben steht, steht zusätzlich
   noch einmal unten.
2. **Die Blätter sind untereinander verkettet.** Jedes Blatt zeigt auf das nächste.

Punkt 1 klingt nach Verschwendung, ist aber der Grund für die Flachheit: Weil innere Knoten
keine Daten mitschleppen, passen viel mehr Wegweiser in einen Block. Punkt 2 macht
Bereichsabfragen praktisch gratis — dazu gleich mehr.

Der Preis: Jede Suche geht **immer** bis ganz nach unten, auch wenn der Schlüssel oben
schon sichtbar wäre. Bei einer Höhe von 3 ist das kein echter Nachteil.

---

## 3.3 Die Regeln

Ein B+ Baum hat eine **Ordnung M** — die maximale Anzahl Kinder pro Knoten. In unserem
Beispielcode ist `M = 4`, in einer echten Datenbank wird M so gewählt, dass ein Knoten
genau in einen Plattenblock passt.

| Regel | bei M = 4 |
|---|---|
| max. Kinder pro innerem Knoten | 4 |
| max. Schlüssel pro Knoten | M − 1 = 3 |
| min. Schlüssel im Blatt | ⌈(M−1)/2⌉ = 2 |
| min. Schlüssel im inneren Knoten | ⌈M/2⌉ − 1 = 1 |
| **alle Blätter** | liegen auf **derselben Ebene** |
| Ausnahme | die Wurzel darf immer unterfüllt sein |

Die letzte Zeile in Fettschrift ist die wichtigste Eigenschaft: Ein B+ Baum ist **immer
perfekt ausgeglichen**. Er kann gar nicht entarten wie ein BST — weil er nicht nach unten
wächst, sondern nach **oben**, indem eine neue Wurzel entsteht.

---

## 3.4 Aufbau

![B+ Baum Aufbau](bilder/14_bplus_aufbau.png)

Der Baum oben entsteht, wenn man `10, 20, 5, 15, 30, 25, 35, 40, 1, 3, 50, 45` in dieser
Reihenfolge einfügt — das macht unser Programm Schritt für Schritt vor.

Beachtenswert: Die Schlüssel `5`, `15`, `25`, `35` und `45` stehen **doppelt** — einmal
oben als Wegweiser, einmal unten als echter Wert. Oben sind sie nur Grenzsteine.

Ein innerer Knoten mit `k` Schlüsseln hat immer `k + 1` Kinder. Der Trennschlüssel steht
zwischen zwei Zeigern:

```
        [ • | 5 | • | 15 | • ]
          │       │        │
       < 5     5..14     ≥ 15
```

---

## 3.5 Suchen

```c
BKnoten *findeBlatt(BKnoten *wurzel, int s)
{
    BKnoten *k = wurzel;
    while (k != NULL && !k->istBlatt) {
        int i = 0;
        while (i < k->anzahl && s >= k->schluessel[i]) i++;
        k = k->kind[i];                 /* passenden Zeiger nehmen */
    }
    return k;                           /* das eine Blatt, das infrage kommt */
}
```

![Suchen im B+ Baum](bilder/16_bplus_suchen.png)

Man vergleicht im Knoten mit den Trennschlüsseln, wählt den passenden Zeiger und steigt
ab. Das wiederholt sich, bis man in einem Blatt landet — dort liegt der Wert, wenn er
existiert.

Der entscheidende Unterschied zum BST: **Jede Suche kostet exakt gleich viel**, nämlich
genau die Höhe des Baums. Es gibt keine Werte, die „weiter oben" und darum schneller
gefunden werden. Das macht die Antwortzeit einer Datenbank vorhersagbar.

---

## 3.6 Einfügen — der Split

Eingefügt wird immer im passenden Blatt. Ist dort noch Platz, war es das schon.
Läuft das Blatt über, wird es geteilt.

![Split](bilder/17_bplus_einfuegen_split.png)

**Ablauf beim Split eines Blattes:**

1. Blatt in zwei Hälften teilen.
2. Der erste Schlüssel der rechten Hälfte wird nach oben **kopiert** — er bleibt unten
   stehen, weil im B+ Baum alle Daten in den Blättern liegen müssen.
3. Der Elternknoten bekommt diesen Trennschlüssel und einen Zeiger auf das neue Blatt.
4. Läuft dadurch der Elternknoten über, wird auch er geteilt — nur wandert dort der
   mittlere Schlüssel nach oben und wird **verschoben**, nicht kopiert. Innere Knoten
   sind ja nur Wegweiser.
5. Läuft das bis zur Wurzel hoch, entsteht eine **neue Wurzel** und der Baum wird eine
   Ebene höher.

> **Kopieren vs. verschieben** ist die häufigste Verständnisfrage. Merkhilfe:
> Was aus einem **Blatt** nach oben geht, wird **kopiert** (Daten müssen unten bleiben).
> Was aus einem **inneren Knoten** nach oben geht, wird **verschoben** (dort sind es nur
> Wegweiser).

Weil der Baum ausschliesslich an der Wurzel wächst, bleiben **alle Blätter automatisch auf
derselben Ebene**. Der B+ Baum balanciert sich also nicht nachträglich wie ein AVL-Baum —
er ist konstruktionsbedingt nie unausgeglichen.

---

## 3.7 Löschen — Ausleihen oder Verschmelzen

Beim Löschen darf ein Knoten nicht unter seine Mindestfüllung fallen, sonst würde der
Baum mit der Zeit ausdünnen und seine Flachheit verlieren.

![Merge](bilder/18_bplus_loeschen_merge.png)

**Ablauf:**

1. Schlüssel im Blatt entfernen.
2. Hat das Blatt noch genug Schlüssel → fertig.
3. Sonst: **beim Nachbarn ausleihen**, falls dieser mehr als das Minimum hat. Ein
   Schlüssel wandert hinüber, der Trennschlüssel im Elternknoten wird angepasst.
4. Hat auch der Nachbar nichts übrig: **verschmelzen**. Beide Knoten werden zu einem,
   der Trennschlüssel im Elternknoten fällt weg.
5. Dadurch kann der Elternknoten unterfüllt sein — dann wiederholt sich alles eine Ebene
   höher.
6. Bleibt die Wurzel am Ende ohne Schlüssel übrig, wird ihr einziges Kind zur neuen
   Wurzel: der Baum **schrumpft** um eine Ebene.

Einfügen lässt den Baum an der Wurzel wachsen, Löschen lässt ihn an der Wurzel schrumpfen.
In beide Richtungen bleibt er dadurch perfekt ausgeglichen.

---

## 3.8 Bereichssuche — die Paradedisziplin

![Bereichssuche](bilder/19_bplus_bereichssuche.png)

```sql
SELECT * FROM messwerte WHERE wert BETWEEN 15 AND 35;
```

Diese Abfrage ist der Grund, warum Datenbanken B+ Bäume verwenden und keine binären
Suchbäume.

**Im B+ Baum:** einmal absteigen bis zum ersten Treffer, danach nur noch der Blattkette
folgen und Werte einsammeln, bis der obere Grenzwert überschritten ist. Geradeaus, ohne
Umweg. Aufwand: `O(log n + k)` bei `k` Treffern.

**Im binären Suchbaum:** Man müsste einen Inorder-Durchlauf über den Bereich machen und
dabei ständig zwischen Ebenen hin und her springen — bei Plattenzugriffen ist das teuer,
weil jeder Sprung ein neuer Block ist.

Genau deshalb sind sortierte Ausgaben (`ORDER BY`), Bereichsabfragen (`BETWEEN`, `>`, `<`)
und Bereichsscans über einen Index in relationalen Datenbanken so schnell.

Unser Programm zeigt beides im Terminal — den Moment, in dem der Baum wächst, und die
Bereichssuche über die Blattkette:

![Terminal B+](bilder/22_terminal_bplus.png)

---

## 3.9 Komplexität

| Operation | Aufwand |
|---|---|
| Suchen | O(log_M n) |
| Einfügen | O(log_M n) |
| Löschen | O(log_M n) |
| Bereichssuche mit k Treffern | O(log_M n + k) |
| Sortierter Durchlauf | O(n) über die Blattkette |
| Speicher | O(n) |

Der Logarithmus zur Basis `M` ist der Punkt. `log₂(8'000'000) ≈ 23`, aber
`log₂₀₀(8'000'000) ≈ 3`.

---

## 3.10 Vor- und Nachteile

### Stärken

- **Immer perfekt ausgeglichen** — kann konstruktionsbedingt nicht entarten
- **Sehr geringe Höhe** — dadurch minimal viele Blockzugriffe
- **Konstante Suchzeit** für jeden Schlüssel, unabhängig von seiner Position
- **Bereichsabfragen und sortierte Ausgabe** über die Blattkette, ohne Zurückspringen
- **Blockorientiert** — ein Knoten passt genau in eine Speicherseite
- Innere Knoten sind klein und bleiben deshalb dauerhaft im Cache

### Schwächen

- **Deutlich komplexer zu implementieren** als ein BST — Split, Merge und Ausleihen
  müssen alle korrekt zusammenspielen
- **Schlüssel stehen doppelt** — Trennschlüssel oben, Daten unten
- **Jede Suche geht bis zum Blatt**, auch wenn der Schlüssel oben schon sichtbar wäre
- **Knoten sind selten ganz voll** — im Schnitt etwa 70 % Füllgrad, das kostet Speicher
- Für kleine Datenmengen im Hauptspeicher ist der Aufwand **nicht gerechtfertigt**;
  dort ist ein Rot-Schwarz-Baum oder gleich eine Hashtabelle besser

---

**Zurück:** [← 2 · Binärer Suchbaum](02-binaerbaum.md) · **Weiter:** [4 · Vergleich & Einsatz →](04-vergleich-und-einsatz.md)
