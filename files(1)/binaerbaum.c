/* ============================================================
 *  Gruppenarbeit Datenstrukturen - Thema: Baumstrukturen
 *  Teil 1: Binaerer Suchbaum (Binary Search Tree, BST)
 *
 *  Zeigt: Einfuegen, Suchen, Loeschen (3 Faelle), Traversierungen
 *
 *  Kompilieren:  gcc -Wall -Wextra -o binaerbaum binaerbaum.c
 *  Starten:      ./binaerbaum
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>

/* ------------------------------------------------------------
 *  Der Knoten - das Herzstueck jeder Baumstruktur
 *
 *  Jeder Knoten kennt seinen Wert und zeigt auf hoechstens
 *  zwei Nachfolger. NULL bedeutet: hier haengt kein Kind.
 * ------------------------------------------------------------ */
typedef struct Knoten {
    int             wert;
    struct Knoten  *links;    /* alle Werte hier sind KLEINER  */
    struct Knoten  *rechts;   /* alle Werte hier sind GROESSER */
} Knoten;

/* Zaehler nur fuer die Demo-Ausgaben */
int g_schritte = 0;

/* ============================================================
 *  neuerKnoten - legt einen einzelnen Knoten auf dem Heap an
 * ============================================================ */
Knoten *neuerKnoten(int wert)
{
    Knoten *k = (Knoten *) malloc(sizeof(Knoten));
    if (k == NULL) {
        printf("Kein Speicher mehr frei!\n");
        exit(1);
    }
    k->wert   = wert;
    k->links  = NULL;
    k->rechts = NULL;
    return k;
}

/* ============================================================
 *  einfuegen - haengt einen Wert an der richtigen Stelle ein
 *
 *  Ablauf: Wert mit dem aktuellen Knoten vergleichen,
 *          nach links oder rechts weitergehen, bis NULL
 *          erreicht ist. Dort entsteht der neue Knoten.
 *
 *  Rueckgabe: die (evtl. neue) Wurzel des Teilbaums
 * ============================================================ */
Knoten *einfuegen(Knoten *wurzel, int wert)
{
    /* Leerer Platz gefunden -> hier gehoert der neue Knoten hin */
    if (wurzel == NULL)
        return neuerKnoten(wert);

    if (wert < wurzel->wert)
        wurzel->links = einfuegen(wurzel->links, wert);
    else if (wert > wurzel->wert)
        wurzel->rechts = einfuegen(wurzel->rechts, wert);
    /* wert == wurzel->wert  ->  Duplikat, wir ignorieren es */

    return wurzel;
}

/* ============================================================
 *  suchen - findet einen Wert oder gibt NULL zurueck
 * ============================================================ */
Knoten *suchen(Knoten *wurzel, int wert)
{
    if (wurzel == NULL || wurzel->wert == wert)
        return wurzel;

    if (wert < wurzel->wert)
        return suchen(wurzel->links, wert);
    else
        return suchen(wurzel->rechts, wert);
}

/* Gleiche Suche, aber mit sichtbarem Pfad - nur fuer die Demo */
Knoten *suchenMitPfad(Knoten *wurzel, int wert)
{
    Knoten *aktuell = wurzel;
    int     schritte = 0;

    printf("   Pfad: ");
    while (aktuell != NULL) {
        printf("%d", aktuell->wert);
        schritte++;

        if (wert == aktuell->wert) {
            printf("  -> gefunden nach %d Vergleich(en)\n", schritte);
            return aktuell;
        }
        printf(" -> ");
        aktuell = (wert < aktuell->wert) ? aktuell->links : aktuell->rechts;
    }
    printf("NULL  -> nicht vorhanden (%d Vergleiche)\n", schritte);
    return NULL;
}

/* ============================================================
 *  minimum - der kleinste Wert eines Teilbaums
 *
 *  Er steht immer ganz links aussen.
 *  Wird beim Loeschen mit zwei Kindern gebraucht.
 * ============================================================ */
Knoten *minimum(Knoten *wurzel)
{
    while (wurzel != NULL && wurzel->links != NULL)
        wurzel = wurzel->links;
    return wurzel;
}

/* ============================================================
 *  loeschen - entfernt einen Wert. Drei Faelle:
 *
 *  1) Blatt          -> einfach freigeben
 *  2) genau ein Kind -> Kind ruecken nach oben
 *  3) zwei Kinder    -> Inorder-Nachfolger (kleinster Wert im
 *                       rechten Teilbaum) kopieren, dann diesen
 *                       Nachfolger rekursiv loeschen
 * ============================================================ */
Knoten *loeschen(Knoten *wurzel, int wert)
{
    if (wurzel == NULL)
        return NULL;                      /* Wert gar nicht vorhanden */

    if (wert < wurzel->wert) {
        wurzel->links = loeschen(wurzel->links, wert);
    }
    else if (wert > wurzel->wert) {
        wurzel->rechts = loeschen(wurzel->rechts, wert);
    }
    else {
        /* --- Knoten gefunden --- */

        /* Fall 1 + 2: hoechstens ein Kind */
        if (wurzel->links == NULL) {
            Knoten *kind = wurzel->rechts;
            free(wurzel);
            return kind;                  /* kann auch NULL sein */
        }
        if (wurzel->rechts == NULL) {
            Knoten *kind = wurzel->links;
            free(wurzel);
            return kind;
        }

        /* Fall 3: zwei Kinder */
        {
            Knoten *nachfolger = minimum(wurzel->rechts);
            wurzel->wert   = nachfolger->wert;   /* Wert kopieren */
            wurzel->rechts = loeschen(wurzel->rechts, nachfolger->wert);
        }
    }
    return wurzel;
}

/* ============================================================
 *  Traversierungen - vier Arten, den Baum abzulaufen
 * ============================================================ */

/* Wurzel - links - rechts  (Struktur kopieren, Praefixnotation) */
void preorder(Knoten *wurzel)
{
    if (wurzel == NULL) return;
    printf("%d ", wurzel->wert);
    preorder(wurzel->links);
    preorder(wurzel->rechts);
}

/* links - Wurzel - rechts  (liefert die SORTIERTE Reihenfolge!) */
void inorder(Knoten *wurzel)
{
    if (wurzel == NULL) return;
    inorder(wurzel->links);
    printf("%d ", wurzel->wert);
    inorder(wurzel->rechts);
}

/* links - rechts - Wurzel  (Baum sicher freigeben, Postfixnotation) */
void postorder(Knoten *wurzel)
{
    if (wurzel == NULL) return;
    postorder(wurzel->links);
    postorder(wurzel->rechts);
    printf("%d ", wurzel->wert);
}

/* Ebene fuer Ebene von oben nach unten - braucht eine Warteschlange */
void levelorder(Knoten *wurzel)
{
    Knoten *schlange[128];
    int     vorne = 0, hinten = 0;

    if (wurzel == NULL) return;

    schlange[hinten++] = wurzel;
    while (vorne < hinten) {
        Knoten *k = schlange[vorne++];
        printf("%d ", k->wert);
        if (k->links  != NULL) schlange[hinten++] = k->links;
        if (k->rechts != NULL) schlange[hinten++] = k->rechts;
    }
}

/* ============================================================
 *  Hilfsfunktionen
 * ============================================================ */
int hoehe(Knoten *wurzel)
{
    int hl, hr;
    if (wurzel == NULL) return 0;
    hl = hoehe(wurzel->links);
    hr = hoehe(wurzel->rechts);
    return (hl > hr ? hl : hr) + 1;
}

int anzahlKnoten(Knoten *wurzel)
{
    if (wurzel == NULL) return 0;
    return 1 + anzahlKnoten(wurzel->links) + anzahlKnoten(wurzel->rechts);
}

/* ============================================================
 *  zeigeBaum - gibt den Baum um 90 Grad gedreht aus
 *
 *  Der rechte Teilbaum steht oben, der linke unten.
 *  Wenn man den Kopf nach links neigt, sieht man den Baum
 *  in der gewohnten Form.
 * ============================================================ */
void zeigeBaum(Knoten *wurzel, int ebene)
{
    int i;
    if (wurzel == NULL) return;

    zeigeBaum(wurzel->rechts, ebene + 1);

    for (i = 0; i < ebene; i++) printf("        ");
    printf("%d\n", wurzel->wert);

    zeigeBaum(wurzel->links, ebene + 1);
}

/* Baum vollstaendig freigeben - postorder, sonst verlieren wir Zeiger */
void baumFreigeben(Knoten *wurzel)
{
    if (wurzel == NULL) return;
    baumFreigeben(wurzel->links);
    baumFreigeben(wurzel->rechts);
    free(wurzel);
}

void trennlinie(const char *titel)
{
    printf("\n============================================================\n");
    printf(" %s\n", titel);
    printf("============================================================\n");
}

/* ============================================================
 *  main - Demoprogramm fuer die Praesentation
 * ============================================================ */
int main(void)
{
    Knoten *wurzel = NULL;
    int     werte[] = {50, 30, 70, 20, 40, 60, 80, 35};
    int     anzahl  = sizeof(werte) / sizeof(werte[0]);
    int     i;

    /* ---------- Aufbau ---------- */
    trennlinie("1) AUFBAU - Werte nacheinander einfuegen");
    printf("Eingefuegt: ");
    for (i = 0; i < anzahl; i++) {
        wurzel = einfuegen(wurzel, werte[i]);
        printf("%d ", werte[i]);
    }
    printf("\n\nBaum (um 90 Grad gedreht, rechts oben):\n\n");
    zeigeBaum(wurzel, 0);
    printf("\nKnoten: %d   Hoehe: %d\n", anzahlKnoten(wurzel), hoehe(wurzel));

    /* ---------- Suchen ---------- */
    trennlinie("2) SUCHEN");
    printf("Suche 35:\n");
    suchenMitPfad(wurzel, 35);
    printf("\nSuche 65 (nicht vorhanden):\n");
    suchenMitPfad(wurzel, 65);
    printf("\nZum Vergleich: eine unsortierte Liste mit 8 Elementen\n");
    printf("braeuchte im schlechtesten Fall 8 Vergleiche.\n");

    /* ---------- Traversierungen ---------- */
    trennlinie("3) TRAVERSIERUNGEN");
    printf("Preorder   (Wurzel-links-rechts): ");  preorder(wurzel);   printf("\n");
    printf("Inorder    (links-Wurzel-rechts): ");  inorder(wurzel);    printf("  <- sortiert!\n");
    printf("Postorder  (links-rechts-Wurzel): ");  postorder(wurzel);  printf("\n");
    printf("Levelorder (Ebene fuer Ebene):    ");  levelorder(wurzel); printf("\n");

    /* ---------- Loeschen: Fall 1 ---------- */
    trennlinie("4) LOESCHEN - Fall 1: Blatt (Wert 20)");
    printf("Der Knoten 20 hat keine Kinder -> einfach entfernen.\n\n");
    wurzel = loeschen(wurzel, 20);
    zeigeBaum(wurzel, 0);
    printf("\nInorder: "); inorder(wurzel); printf("\n");

    /* ---------- Loeschen: Fall 2 ---------- */
    trennlinie("5) LOESCHEN - Fall 2: genau ein Kind (Wert 40)");
    printf("Der Knoten 40 hat nur das linke Kind 35.\n");
    printf("Das Kind rueckt an seine Stelle nach oben.\n\n");
    wurzel = loeschen(wurzel, 40);
    zeigeBaum(wurzel, 0);
    printf("\nInorder: "); inorder(wurzel); printf("\n");

    /* ---------- Loeschen: Fall 3 ---------- */
    trennlinie("6) LOESCHEN - Fall 3: zwei Kinder (Wurzel 50)");
    printf("Die Wurzel 50 hat zwei Kinder.\n");
    printf("Inorder-Nachfolger = kleinster Wert im rechten Teilbaum = %d\n",
           minimum(wurzel->rechts)->wert);
    printf("Dieser Wert wird kopiert, der alte Knoten danach geloescht.\n\n");
    wurzel = loeschen(wurzel, 50);
    zeigeBaum(wurzel, 0);
    printf("\nInorder: "); inorder(wurzel);
    printf("  <- immer noch sortiert, die Ordnung bleibt erhalten\n");

    /* ---------- Der entartete Fall ---------- */
    trennlinie("7) DER SCHLECHTESTE FALL - sortiert einfuegen");
    {
        Knoten *schief = NULL;
        for (i = 1; i <= 6; i++)
            schief = einfuegen(schief, i * 10);

        printf("Eingefuegt: 10 20 30 40 50 60 (bereits sortiert)\n\n");
        zeigeBaum(schief, 0);
        printf("\nHoehe: %d bei %d Knoten -> der Baum ist zu einer Liste entartet.\n",
               hoehe(schief), anzahlKnoten(schief));
        printf("Suchen kostet jetzt O(n) statt O(log n).\n");
        printf("Abhilfe: selbstbalancierende Baeume (AVL, Rot-Schwarz).\n");
        baumFreigeben(schief);
    }

    baumFreigeben(wurzel);
    printf("\nSpeicher freigegeben. Fertig.\n");
    (void) g_schritte;
    return 0;
}
