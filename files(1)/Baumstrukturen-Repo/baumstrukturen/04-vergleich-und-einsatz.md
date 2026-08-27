# 4 · Vergleich und Einsatzbereiche

> Sprecher: **Salli** · ca. 2 Minuten

---

## 4.1 Alles nebeneinander

| | Array (sortiert) | verkettete Liste | binärer Suchbaum | B+ Baum |
|---|---|---|---|---|
| **Suchen** | O(log n) | O(n) | O(log n) ¹ | O(log_M n) |
| **Einfügen** | O(n) | O(1) ² | O(log n) ¹ | O(log_M n) |
| **Löschen** | O(n) | O(1) ² | O(log n) ¹ | O(log_M n) |
| **Bereichssuche** | O(log n + k) | O(n) | O(log n + k) | **O(log_M n + k)** |
| **sortiert ausgeben** | direkt | erst sortieren | Inorder O(n) | Blattkette O(n) |
| **Zugriff nach Index** | **O(1)** | O(n) | O(n) | O(n) |
| **Speicher-Overhead** | keiner | 1 Zeiger je Element | 2 Zeiger je Element | Knoten ~70 % gefüllt |
| **Cache-Verhalten** | **sehr gut** | schlecht | schlecht | gut (blockweise) |
| **entartet möglich?** | nein | — | **ja** | nein |

¹ nur bei ausgeglichenem Baum, sonst O(n) · ² an bereits bekannter Stelle

Kurz gesagt: Wer **nur sucht** und die Daten ändern sich nie, nimmt ein sortiertes Array.
Wer **viel ändert und sucht** im Hauptspeicher, nimmt einen balancierten Suchbaum. Wer
**Daten auf der Platte** hat und Bereiche abfragt, nimmt einen B+ Baum.

---

## 4.2 Wo binäre Suchbäume stecken

Fast überall, wo eine Standardbibliothek eine **sortierte Menge oder Abbildung** anbietet,
steckt ein balancierter Binärbaum dahinter — meist ein Rot-Schwarz-Baum.

| Bereich | Konkret |
|---|---|
| **Programmiersprachen** | `std::map`, `std::set`, `std::multimap` in C++ · `TreeMap`, `TreeSet` in Java · `SortedDict` in Python-Bibliotheken |
| **Betriebssysteme** | Linux-Kernel: Verwaltung virtueller Speicherbereiche und der Completely-Fair-Scheduler nutzen Rot-Schwarz-Bäume |
| **Compilerbau** | Symboltabellen — Variablennamen einer Datei schnell nachschlagen |
| **Ausdrucksbäume** | `(3 + 4) * 5` als Baum: Operatoren sind innere Knoten, Zahlen sind Blätter. Postorder liefert die umgekehrte polnische Notation |
| **Kompression** | Huffman-Codierung baut einen Binärbaum aus Zeichenhäufigkeiten |
| **Suche in Intervallen** | Intervall- und Segmentbäume in Grafik und Geodaten |

**Warum Rot-Schwarz und nicht AVL?** Ein AVL-Baum ist strenger balanciert und dadurch beim
**Suchen** minimal schneller. Ein Rot-Schwarz-Baum braucht beim **Ändern** weniger
Rotationen. Weil Standardbibliotheken eine gemischte Last bedienen müssen, ist Rot-Schwarz
dort der übliche Kompromiss.

---

## 4.3 Wo B+ Bäume stecken

| Bereich | Konkret |
|---|---|
| **Relationale Datenbanken** | MySQL/InnoDB speichert jede Tabelle als *clustered index* — die Tabelle **ist** ein B+ Baum. Ebenso PostgreSQL (Standard-Indextyp `btree`), Oracle, SQL Server, SQLite |
| **Dateisysteme** | NTFS (Verzeichnisse), ext4 (HTree-Verzeichnisindex), Btrfs, XFS, APFS |
| **Key-Value-Stores** | Berkeley DB, LMDB, und als Alternative zum LSM-Baum in vielen embedded Datenbanken |

Ein Beispiel, das den Punkt greifbar macht:

```sql
CREATE INDEX idx_datum ON bestellungen(bestelldatum);

SELECT * FROM bestellungen
WHERE bestelldatum BETWEEN '2026-01-01' AND '2026-03-31';
```

Ohne Index muss die Datenbank die gesamte Tabelle lesen (*full table scan*). Mit dem
B+ Baum-Index steigt sie einmal bis zum 1. Januar ab und folgt danach nur noch der
Blattkette bis zum 31. März. Bei Millionen von Zeilen ist das der Unterschied zwischen
Sekunden und Millisekunden.

Genau das ist übrigens auch der Grund, warum ein Index bei `WHERE name LIKE '%meier'`
**nichts** bringt: Ein B+ Baum ist nach dem Anfang der Werte sortiert. Ohne bekannten
Anfang gibt es keinen Einstiegspunkt.

---

## 4.4 Andere Bäume, die man täglich benutzt

Damit das Bild vollständig ist — Bäume tauchen weit über Datenstrukturen hinaus auf:

- **Dateisystem** — Ordner und Dateien sind ein Baum, `/` ist die Wurzel
- **DOM im Browser** — jede HTML-Seite ist ein Baum aus Elementen
- **Heap** — ein vollständiger Binärbaum in einem Array, Basis für Prioritätswarteschlangen
  und Heapsort
- **Trie (Präfixbaum)** — Autovervollständigung, Wörterbücher, IP-Routing-Tabellen
- **Entscheidungsbäume** — Grundbaustein von Random Forests im maschinellen Lernen
- **Merkle-Baum** — Integritätsprüfung bei Git, Blockchain und BitTorrent
- **Syntaxbaum** — jeder Compiler baut aus dem Quelltext zuerst einen Baum

---

## 4.5 Fazit

- Ein Baum bringt **Suchen und Einfügen gleichzeitig** auf O(log n) — das schaffen
  Array und Liste nicht.
- Der **binäre Suchbaum** ist einfach zu verstehen und zu implementieren, muss aber
  **balanciert** werden, sonst entartet er zur Liste.
- Der **B+ Baum** ist deutlich aufwendiger, dafür immer ausgeglichen, extrem flach und
  durch die **Blattkette** unschlagbar bei Bereichsabfragen.
- Die Wahl hängt davon ab, **wo die Daten liegen**: im Hauptspeicher ein balancierter
  Binärbaum, auf der Platte ein B+ Baum.

---

**Zurück:** [← 3 · B+ Baum](03-bplus-baum.md) · **Weiter:** [5 · Quiz →](05-quiz.md)
