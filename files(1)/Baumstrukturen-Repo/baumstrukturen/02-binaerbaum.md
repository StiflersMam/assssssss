# 2 · Der binäre Suchbaum

> Sprecher: **Salli** (2.1 – 2.5) und **Dominick** (2.6 – 2.9) · ca. 11 Minuten

---

## 2.1 Vom Binärbaum zum Suchbaum

Ein **Binärbaum** ist ein Baum, bei dem jeder Knoten höchstens **zwei** Kinder hat —
ein linkes und ein rechtes. Mehr steckt zunächst nicht dahinter, und allein damit wäre
Suchen immer noch O(n): Man müsste jeden Knoten anschauen.

Der **binäre Suchbaum** (BST) fügt eine einzige Regel hinzu, und die macht den ganzen
Unterschied:

> Für **jeden** Knoten gilt: alle Werte im linken Teilbaum sind **kleiner**,
> alle Werte im rechten Teilbaum sind **grösser**.

![BST-Eigenschaft](bilder/05_bst_eigenschaft.png)

Wichtig ist das Wort **jeden**. Die Regel gilt nicht nur für die direkten Kinder, sondern
für den kompletten Teilbaum darunter. Der Wert 45 dürfte im Bild oben nicht links von der
50 stehen — auch nicht drei Ebenen tiefer.

Genau daraus folgt der Trick: Bei jedem Vergleich fällt eine ganze Hälfte weg. Wir müssen
sie gar nicht erst anschauen.

---

## 2.2 Die Struktur in C

Ein Knoten braucht nur drei Dinge: seinen Wert und zwei Adressen.

```c
typedef struct Knoten {
    int             wert;
    struct Knoten  *links;    /* alle Werte hier sind KLEINER  */
    struct Knoten  *rechts;   /* alle Werte hier sind GROESSER */
} Knoten;
```

![Knoten im Speicher](bilder/06_bst_knoten_struktur.png)

Zwei Details, die in C oft Fragen aufwerfen:

- `struct Knoten *links` innerhalb der eigenen Definition ist erlaubt, weil ein **Zeiger**
  immer gleich gross ist — der Compiler muss die Struktur dafür noch nicht kennen.
- `NULL` bedeutet „hier hängt kein Kind". Ein Blatt hat zweimal `NULL`.

Die Knoten liegen **nicht** zusammenhängend im Speicher. Jeder wird einzeln mit `malloc`
angelegt und kann irgendwo liegen — zusammengehalten wird alles nur durch die Zeiger.

---

## 2.3 Suchen

```c
Knoten *suchen(Knoten *wurzel, int wert)
{
    if (wurzel == NULL || wurzel->wert == wert)
        return wurzel;                            /* gefunden oder Sackgasse */

    if (wert < wurzel->wert)
        return suchen(wurzel->links, wert);       /* nach links */
    else
        return suchen(wurzel->rechts, wert);      /* nach rechts */
}
```

![Suchen](bilder/07_bst_suchen.png)

Der Ablauf ist immer derselbe: Wert mit dem aktuellen Knoten vergleichen, entsprechend
nach links oder rechts abbiegen, wiederholen. Entweder man findet den Wert oder man landet
bei `NULL` — dann ist er nicht vorhanden.

**Aufwand:** so viele Vergleiche wie der Baum hoch ist, also `O(log n)` bei einem
ausgeglichenen Baum. Im Beispiel oben: 4 Vergleiche statt 8.

---

## 2.4 Einfügen

Einfügen ist die Suche — bis sie fehlschlägt. Genau an der Stelle, an der die Suche auf
`NULL` läuft, gehört der neue Knoten hin.

```c
Knoten *einfuegen(Knoten *wurzel, int wert)
{
    if (wurzel == NULL)
        return neuerKnoten(wert);                 /* Platz gefunden */

    if (wert < wurzel->wert)
        wurzel->links = einfuegen(wurzel->links, wert);
    else if (wert > wurzel->wert)
        wurzel->rechts = einfuegen(wurzel->rechts, wert);
    /* wert == wurzel->wert -> Duplikat, wird ignoriert */

    return wurzel;
}
```

![Einfügen](bilder/08_bst_einfuegen.png)

Der Rückgabewert ist entscheidend: Jeder rekursive Aufruf gibt die Wurzel seines Teilbaums
zurück, und die Zeile `wurzel->links = einfuegen(...)` hängt sie wieder korrekt ein. Beim
allerersten Aufruf entsteht so auch die Wurzel des ganzen Baums.

Ein neuer Knoten wird **immer als Blatt** eingefügt. Bestehende Knoten werden nie
verschoben.

---

## 2.5 Traversierungen — den Baum ablaufen

Ein Baum hat keine natürliche Reihenfolge wie ein Array. Es gibt vier gängige Arten,
alle Knoten zu besuchen — und jede hat ihren eigenen Zweck.

![Traversierungen](bilder/12_traversierungen.png)

```c
void preorder(Knoten *w)   /* Wurzel - links - rechts */
{ if (!w) return; printf("%d ", w->wert); preorder(w->links);  preorder(w->rechts); }

void inorder(Knoten *w)    /* links - Wurzel - rechts */
{ if (!w) return; inorder(w->links);  printf("%d ", w->wert); inorder(w->rechts); }

void postorder(Knoten *w)  /* links - rechts - Wurzel */
{ if (!w) return; postorder(w->links); postorder(w->rechts); printf("%d ", w->wert); }
```

| Reihenfolge | Ergebnis im Beispiel | Wofür man sie braucht |
|---|---|---|
| **Preorder** | 50 30 20 40 70 60 80 | Baum kopieren oder speichern — die Wurzel kommt zuerst |
| **Inorder** | 20 30 40 50 60 70 80 | liefert die **sortierte** Reihenfolge |
| **Postorder** | 20 40 30 60 80 70 50 | Baum freigeben — Kinder zuerst, dann der Elternteil |
| **Levelorder** | 50 30 70 20 40 60 80 | Ebene für Ebene, braucht eine Warteschlange |

Zwei davon sind praktisch relevant:

**Inorder gibt die Werte sortiert aus.** Das ist kein Zufall, sondern folgt direkt aus der
BST-Regel: Erst alles Kleinere, dann der Knoten selbst, dann alles Grössere. Damit hat man
gratis einen Sortieralgorithmus (`O(n log n)` für den Aufbau, `O(n)` fürs Auslesen).

**Postorder braucht man zum Freigeben.** Würde man einen Knoten vor seinen Kindern
freigeben, hätte man danach keine Zeiger mehr auf sie — die Kinder wären im Speicher
verloren.

```c
void baumFreigeben(Knoten *w)
{
    if (w == NULL) return;
    baumFreigeben(w->links);      /* zuerst die Kinder */
    baumFreigeben(w->rechts);
    free(w);                      /* erst danach man selbst */
}
```

Levelorder kommt ohne Rekursion aus, braucht dafür aber eine **Queue**: Knoten hinten
anhängen, vorne herausnehmen, dessen Kinder wieder hinten anhängen.

---

## 2.6 Löschen — die einzig knifflige Operation

Beim Löschen darf kein Loch im Baum entstehen und die BST-Regel muss weiter gelten.
Es gibt drei Fälle, und man muss alle drei unterscheiden.

```mermaid
graph TD
    A["Knoten gefunden"] --> B{"Wie viele Kinder?"}
    B -->|keine| C["Fall 1<br/>Knoten einfach freigeben"]
    B -->|eines| D["Fall 2<br/>Kind rückt nach oben"]
    B -->|zwei| E["Fall 3<br/>Inorder-Nachfolger kopieren,<br/>dann diesen löschen"]
```

### Fall 1 — der Knoten ist ein Blatt

![Löschen Blatt](bilder/09_bst_loeschen_blatt.png)

Keine Kinder, keine Abhängigkeiten. Speicher freigeben, beim Elternteil `NULL`
eintragen, fertig.

### Fall 2 — genau ein Kind

![Löschen ein Kind](bilder/10_bst_loeschen_einkind.png)

Das einzige Kind rückt an die Stelle des gelöschten Knotens. Der komplette Teilbaum
darunter kommt mit — und weil dort ohnehin schon alle Werte auf der richtigen Seite
standen, bleibt die BST-Regel erhalten.

### Fall 3 — zwei Kinder

![Löschen zwei Kinder](bilder/11_bst_loeschen_zweikinder.png)

Hier kann kein Kind einfach nachrücken, denn es gibt zwei davon und nur einen freien Platz.

Der Ausweg: Wir löschen den Knoten gar nicht, sondern **überschreiben nur seinen Wert**.
Und zwar mit dem **Inorder-Nachfolger** — dem nächstgrösseren Wert im ganzen Baum. Der
steht immer ganz links unten im rechten Teilbaum.

Warum ausgerechnet dieser Wert? Weil er der einzige ist, der an dieser Stelle beide Regeln
gleichzeitig erfüllt: Er ist grösser als alles im linken Teilbaum (denn er stand rechts)
und kleiner als alles andere im rechten Teilbaum (denn er war dort das Minimum).

Danach muss der Nachfolger an seiner alten Stelle noch gelöscht werden. Das ist aber
harmlos: Ein Knoten ganz links aussen hat **nie ein linkes Kind** — sonst wäre er nicht
das Minimum. Damit fällt er automatisch in Fall 1 oder 2, und die Rekursion endet nach
einem Schritt.

```c
Knoten *loeschen(Knoten *wurzel, int wert)
{
    if (wurzel == NULL) return NULL;

    if (wert < wurzel->wert)
        wurzel->links = loeschen(wurzel->links, wert);
    else if (wert > wurzel->wert)
        wurzel->rechts = loeschen(wurzel->rechts, wert);
    else {
        /* Fall 1 + 2: hoechstens ein Kind */
        if (wurzel->links == NULL) {
            Knoten *kind = wurzel->rechts;
            free(wurzel);
            return kind;                       /* darf auch NULL sein */
        }
        if (wurzel->rechts == NULL) {
            Knoten *kind = wurzel->links;
            free(wurzel);
            return kind;
        }
        /* Fall 3: zwei Kinder */
        Knoten *nachfolger = minimum(wurzel->rechts);
        wurzel->wert   = nachfolger->wert;     /* nur den Wert kopieren */
        wurzel->rechts = loeschen(wurzel->rechts, nachfolger->wert);
    }
    return wurzel;
}
```

```c
Knoten *minimum(Knoten *w)      /* der kleinste Wert steht ganz links aussen */
{
    while (w != NULL && w->links != NULL) w = w->links;
    return w;
}
```

---

## 2.7 Komplexität

| Operation | ausgeglichen | entartet |
|---|---|---|
| Suchen | O(log n) | O(n) |
| Einfügen | O(log n) | O(n) |
| Löschen | O(log n) | O(n) |
| Inorder-Durchlauf | O(n) | O(n) |
| Speicher | O(n) | O(n) |

Alle drei Hauptoperationen kosten so viel, wie der Baum hoch ist. Damit hängt **alles** an
der Höhe — und die hängt daran, in welcher Reihenfolge eingefügt wurde.

---

## 2.8 Der schlechteste Fall: Entartung

![Entarteter Baum](bilder/13_bst_entartet.png)

Fügt man Werte in **bereits sortierter** Reihenfolge ein, geht jeder neue Wert nach rechts.
Es entsteht kein Baum, sondern eine verkettete Liste mit Höhe `n`. Die Suche kostet
plötzlich `O(n)` — der ganze Vorteil ist weg.

Das ist kein exotischer Sonderfall. Daten kommen in der Praxis oft sortiert an: IDs aus
einer Datenbank, Zeitstempel, importierte Listen. Genau dort trifft man den worst case
zuverlässig.

So sieht das in unserem Programm aus:

![Terminal entartet](bilder/23_terminal_entartet.png)

**Die Lösung: selbstbalancierende Bäume.** Sie prüfen nach jedem Einfügen und Löschen die
Höhen und stellen das Gleichgewicht durch **Rotationen** wieder her.

| Variante | Idee | Wo eingesetzt |
|---|---|---|
| **AVL-Baum** | Höhenunterschied max. 1 — sehr streng balanciert, dadurch schnellstes Suchen | Datenbank-Indizes im Hauptspeicher |
| **Rot-Schwarz-Baum** | lockerer balanciert, dafür weniger Rotationen beim Ändern | `std::map` / `std::set` in C++, `TreeMap` in Java, Linux-Kernel |

Beide garantieren `O(log n)` für alle Operationen — auch bei sortierter Eingabe.

---

## 2.9 Vor- und Nachteile

### Stärken

- **O(log n)** für Suchen, Einfügen und Löschen im ausgeglichenen Fall
- Die **sortierte Reihenfolge** ist mit einem Inorder-Durchlauf gratis dabei
- **Dynamische Grösse** — kein Umkopieren wie bei einem Array, wenn es voll wird
- Min und Max sind trivial zu finden: ganz links bzw. ganz rechts aussen
- Bereichsabfragen sind möglich, wenn auch umständlicher als beim B+ Baum

### Schwächen

- **Entartet ohne Balancierung** — bei sortierter Eingabe wird daraus eine Liste
- **Mehr Speicher** — pro Wert zwei zusätzliche Zeiger (auf 64-Bit-Systemen 16 Byte)
- **Schlechte Cache-Nutzung** — die Knoten liegen verstreut im Speicher, jeder Sprung
  ist potenziell ein Cache-Miss. Ein Array ist deshalb bei kleinen Datenmengen in der
  Praxis oft schneller, obwohl die O-Notation etwas anderes sagt.
- **Kein direkter Indexzugriff** — „gib mir das 500. Element" geht nicht in O(1)
- Balancierung ist **aufwendig zu implementieren** (Rotationen, Farbregeln)
- Für **Festplattenzugriffe ungeeignet** — jeder Knoten wäre ein eigener Blockzugriff.
  Genau dieses Problem löst der [B+ Baum](03-bplus-baum.md).

---

**Zurück:** [← 1 · Grundlagen](01-grundlagen.md) · **Weiter:** [3 · Der B+ Baum →](03-bplus-baum.md)
