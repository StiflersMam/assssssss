/* ============================================================
 *  Gruppenarbeit Datenstrukturen - Thema: Baumstrukturen
 *  Teil 2: B+ Baum (Ordnung M = 4)
 *
 *  Zeigt: Einfuegen mit Split, Suchen, Bereichssuche ueber die
 *         Blattkette, Loeschen mit Ausleihen und Verschmelzen
 *
 *  Kompilieren:  gcc -Wall -Wextra -o bplusbaum bplusbaum.c
 *  Starten:      ./bplusbaum
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>

/* ------------------------------------------------------------
 *  Ordnung des Baums
 *
 *  M = 4  ->  ein Knoten hat hoechstens 4 Kinder
 *             und hoechstens 3 Schluessel.
 *
 *  Mindestfuellung (die Wurzel ist davon ausgenommen):
 *    Blatt        : ceil((M-1)/2) = 2 Schluessel
 *    innerer Knoten: ceil(M/2)-1  = 1 Schluessel (also 2 Kinder)
 *
 *  In echten Datenbanken ist M je nach Blockgroesse mehrere
 *  hundert - hier waere das nur unuebersichtlich.
 * ------------------------------------------------------------ */
#define M          4
#define MAX_K      (M - 1)          /* 3 Schluessel pro Knoten     */
#define MIN_BLATT  ((M) / 2)        /* 2                            */
#define MIN_INTERN (((M) + 1) / 2 - 1)  /* 1                        */

typedef struct BKnoten {
    int              istBlatt;
    int              anzahl;                 /* belegte Schluessel  */
    int              schluessel[MAX_K + 1];  /* +1 Platz fuer Split */
    struct BKnoten  *kind[M + 1];            /* +1 Platz fuer Split */
    struct BKnoten  *naechstes;              /* nur Blaetter: Kette */
    struct BKnoten  *eltern;
} BKnoten;

/* Statistik fuer die Praesentation */
int g_splits = 0;
int g_merges = 0;

/* ============================================================
 *  Hilfsfunktionen
 * ============================================================ */

BKnoten *neuerKnoten(int istBlatt)
{
    int i;
    BKnoten *k = (BKnoten *) malloc(sizeof(BKnoten));
    if (k == NULL) { printf("Kein Speicher!\n"); exit(1); }

    k->istBlatt  = istBlatt;
    k->anzahl    = 0;
    k->naechstes = NULL;
    k->eltern    = NULL;
    for (i = 0; i <= M; i++) k->kind[i] = NULL;
    return k;
}

/* Mindestanzahl Schluessel fuer diesen Knotentyp */
int minSchluessel(BKnoten *k)
{
    return k->istBlatt ? MIN_BLATT : MIN_INTERN;
}

/* Index eines Kindes in der Kindliste seines Elternknotens */
int kindIndex(BKnoten *eltern, BKnoten *kind)
{
    int i;
    for (i = 0; i <= eltern->anzahl; i++)
        if (eltern->kind[i] == kind) return i;
    return -1;
}

/* ============================================================
 *  findeBlatt - steigt von der Wurzel bis zum passenden Blatt ab
 *
 *  In einem inneren Knoten gilt: alle Schluessel links von
 *  einem Trennschluessel sind KLEINER, alle rechts davon
 *  sind GROESSER ODER GLEICH.
 * ============================================================ */
BKnoten *findeBlatt(BKnoten *wurzel, int s)
{
    BKnoten *k = wurzel;
    while (k != NULL && !k->istBlatt) {
        int i = 0;
        while (i < k->anzahl && s >= k->schluessel[i]) i++;
        k = k->kind[i];
    }
    return k;
}

/* ============================================================
 *  suchen - liefert 1 wenn der Schluessel vorhanden ist
 *
 *  Wichtig: In einem B+ Baum stehen die DATEN nur in den
 *  Blaettern. Innere Knoten sind reine Wegweiser. Deshalb
 *  fuehrt jede Suche immer bis ganz nach unten.
 * ============================================================ */
int suchen(BKnoten *wurzel, int s)
{
    BKnoten *blatt = findeBlatt(wurzel, s);
    int i;
    if (blatt == NULL) return 0;
    for (i = 0; i < blatt->anzahl; i++)
        if (blatt->schluessel[i] == s) return 1;
    return 0;
}

/* Gleiche Suche mit sichtbarem Pfad - fuer die Demo */
int suchenMitPfad(BKnoten *wurzel, int s)
{
    BKnoten *k = wurzel;
    int      ebene = 0, i;

    printf("   Suche %d:\n", s);
    while (k != NULL && !k->istBlatt) {
        printf("      Ebene %d: [", ebene);
        for (i = 0; i < k->anzahl; i++)
            printf("%d%s", k->schluessel[i], i < k->anzahl - 1 ? "|" : "");
        i = 0;
        while (i < k->anzahl && s >= k->schluessel[i]) i++;
        printf("]  ->  Kind %d\n", i);
        k = k->kind[i];
        ebene++;
    }
    if (k == NULL) { printf("      Baum ist leer\n"); return 0; }

    printf("      Ebene %d (Blatt): [", ebene);
    for (i = 0; i < k->anzahl; i++)
        printf("%d%s", k->schluessel[i], i < k->anzahl - 1 ? "|" : "");
    printf("]\n");

    for (i = 0; i < k->anzahl; i++)
        if (k->schluessel[i] == s) {
            printf("      -> gefunden nach %d Ebenen\n", ebene + 1);
            return 1;
        }
    printf("      -> nicht vorhanden\n");
    return 0;
}

/* ============================================================
 *  EINFUEGEN
 * ============================================================ */

void einfuegenInEltern(BKnoten *links, int s, BKnoten *rechts, BKnoten **wurzel);

/* Innerer Knoten laeuft ueber -> in zwei Knoten aufteilen.
   Der mittlere Schluessel wandert nach oben (er wird VERSCHOBEN). */
void teileIntern(BKnoten *k, BKnoten **wurzel)
{
    BKnoten *neu   = neuerKnoten(0);
    int      mitte = k->anzahl / 2;          /* bei 4 Schluesseln: 2 */
    int      hoch  = k->schluessel[mitte];
    int      i, j;

    g_splits++;

    /* rechte Haelfte in den neuen Knoten kopieren */
    neu->anzahl = k->anzahl - mitte - 1;
    for (i = 0; i < neu->anzahl; i++)
        neu->schluessel[i] = k->schluessel[mitte + 1 + i];
    for (i = 0, j = mitte + 1; i <= neu->anzahl; i++, j++) {
        neu->kind[i] = k->kind[j];
        if (neu->kind[i] != NULL) neu->kind[i]->eltern = neu;
        k->kind[j] = NULL;
    }
    k->anzahl = mitte;

    einfuegenInEltern(k, hoch, neu, wurzel);
}

/* Trennschluessel s zwischen die Knoten links und rechts einhaengen */
void einfuegenInEltern(BKnoten *links, int s, BKnoten *rechts, BKnoten **wurzel)
{
    BKnoten *eltern = links->eltern;
    int      idx, i;

    /* Es gibt keinen Elternknoten -> neue Wurzel, der Baum waechst
       um eine Ebene nach OBEN. Das ist die einzige Stelle, an der
       ein B+ Baum hoeher wird. */
    if (eltern == NULL) {
        BKnoten *neueWurzel = neuerKnoten(0);
        neueWurzel->anzahl        = 1;
        neueWurzel->schluessel[0] = s;
        neueWurzel->kind[0]       = links;
        neueWurzel->kind[1]       = rechts;
        links->eltern  = neueWurzel;
        rechts->eltern = neueWurzel;
        *wurzel = neueWurzel;
        return;
    }

    idx = kindIndex(eltern, links);

    /* Platz schaffen und einsetzen */
    for (i = eltern->anzahl; i > idx; i--)
        eltern->schluessel[i] = eltern->schluessel[i - 1];
    for (i = eltern->anzahl + 1; i > idx + 1; i--)
        eltern->kind[i] = eltern->kind[i - 1];

    eltern->schluessel[idx] = s;
    eltern->kind[idx + 1]   = rechts;
    rechts->eltern          = eltern;
    eltern->anzahl++;

    if (eltern->anzahl > MAX_K)
        teileIntern(eltern, wurzel);
}

/* Blatt laeuft ueber -> aufteilen. Der erste Schluessel der
   rechten Haelfte wird nach oben KOPIERT (er bleibt unten stehen,
   denn im B+ Baum stehen alle Daten in den Blaettern). */
void teileBlatt(BKnoten *blatt, BKnoten **wurzel)
{
    BKnoten *neu   = neuerKnoten(1);
    int      mitte = (blatt->anzahl + 1) / 2;   /* bei 4: 2 */
    int      i;

    g_splits++;

    neu->anzahl = blatt->anzahl - mitte;
    for (i = 0; i < neu->anzahl; i++)
        neu->schluessel[i] = blatt->schluessel[mitte + i];
    blatt->anzahl = mitte;

    /* Blattkette weiterfuehren */
    neu->naechstes   = blatt->naechstes;
    blatt->naechstes = neu;

    einfuegenInEltern(blatt, neu->schluessel[0], neu, wurzel);
}

int einfuegen(BKnoten **wurzel, int s)
{
    BKnoten *blatt;
    int      i;

    if (*wurzel == NULL) {
        *wurzel = neuerKnoten(1);
        (*wurzel)->schluessel[0] = s;
        (*wurzel)->anzahl        = 1;
        return 1;
    }

    blatt = findeBlatt(*wurzel, s);

    for (i = 0; i < blatt->anzahl; i++)
        if (blatt->schluessel[i] == s) return 0;      /* Duplikat */

    /* sortiert einsetzen */
    i = blatt->anzahl - 1;
    while (i >= 0 && blatt->schluessel[i] > s) {
        blatt->schluessel[i + 1] = blatt->schluessel[i];
        i--;
    }
    blatt->schluessel[i + 1] = s;
    blatt->anzahl++;

    if (blatt->anzahl > MAX_K)
        teileBlatt(blatt, wurzel);

    return 1;
}

/* ============================================================
 *  LOESCHEN
 * ============================================================ */

void ausgleichen(BKnoten *k, BKnoten **wurzel);

/* Einen veralteten Trennschluessel weiter oben korrigieren */
void ersetzeSchluessel(BKnoten *k, int alt, int neu)
{
    BKnoten *e = k->eltern;
    while (e != NULL) {
        int i;
        for (i = 0; i < e->anzahl; i++)
            if (e->schluessel[i] == alt) { e->schluessel[i] = neu; return; }
        e = e->eltern;
    }
}

/* Zwei Nachbarn zu einem Knoten zusammenlegen.
   trennIdx ist der Index des Trennschluessels im Elternknoten. */
void verschmelze(BKnoten *links, BKnoten *rechts, int trennIdx, BKnoten **wurzel)
{
    BKnoten *eltern = links->eltern;
    int      i;

    g_merges++;

    if (links->istBlatt) {
        for (i = 0; i < rechts->anzahl; i++)
            links->schluessel[links->anzahl + i] = rechts->schluessel[i];
        links->anzahl += rechts->anzahl;
        links->naechstes = rechts->naechstes;      /* Kette schliessen */
    } else {
        /* Der Trennschluessel wandert vom Elternknoten nach UNTEN */
        links->schluessel[links->anzahl] = eltern->schluessel[trennIdx];
        links->anzahl++;
        for (i = 0; i < rechts->anzahl; i++)
            links->schluessel[links->anzahl + i] = rechts->schluessel[i];
        for (i = 0; i <= rechts->anzahl; i++) {
            links->kind[links->anzahl + i] = rechts->kind[i];
            if (rechts->kind[i] != NULL) rechts->kind[i]->eltern = links;
        }
        links->anzahl += rechts->anzahl;
    }

    /* Trennschluessel und Zeiger auf den rechten Knoten entfernen */
    for (i = trennIdx; i < eltern->anzahl - 1; i++)
        eltern->schluessel[i] = eltern->schluessel[i + 1];
    for (i = trennIdx + 1; i < eltern->anzahl; i++)
        eltern->kind[i] = eltern->kind[i + 1];
    eltern->kind[eltern->anzahl] = NULL;
    eltern->anzahl--;

    free(rechts);

    if (eltern->anzahl < minSchluessel(eltern))
        ausgleichen(eltern, wurzel);
}

/* Knoten k hat zu wenige Schluessel: erst beim Nachbarn ausleihen,
   sonst mit ihm verschmelzen. */
void ausgleichen(BKnoten *k, BKnoten **wurzel)
{
    BKnoten *eltern = k->eltern;
    BKnoten *li, *re;
    int      idx, i;

    /* Sonderfall Wurzel */
    if (eltern == NULL) {
        if (!k->istBlatt && k->anzahl == 0) {
            *wurzel = k->kind[0];          /* Baum schrumpft um eine Ebene */
            (*wurzel)->eltern = NULL;
            free(k);
        } else if (k->istBlatt && k->anzahl == 0) {
            *wurzel = NULL;
            free(k);
        }
        return;
    }

    idx = kindIndex(eltern, k);
    li  = (idx > 0)             ? eltern->kind[idx - 1] : NULL;
    re  = (idx < eltern->anzahl) ? eltern->kind[idx + 1] : NULL;

    /* ---- 1) beim linken Nachbarn ausleihen ---- */
    if (li != NULL && li->anzahl > minSchluessel(li)) {
        for (i = k->anzahl; i > 0; i--) k->schluessel[i] = k->schluessel[i - 1];

        if (k->istBlatt) {
            k->schluessel[0] = li->schluessel[li->anzahl - 1];
            k->anzahl++;
            li->anzahl--;
            eltern->schluessel[idx - 1] = k->schluessel[0];
        } else {
            for (i = k->anzahl + 1; i > 0; i--) k->kind[i] = k->kind[i - 1];
            k->schluessel[0] = eltern->schluessel[idx - 1];
            k->kind[0]       = li->kind[li->anzahl];
            if (k->kind[0] != NULL) k->kind[0]->eltern = k;
            k->anzahl++;
            eltern->schluessel[idx - 1] = li->schluessel[li->anzahl - 1];
            li->kind[li->anzahl] = NULL;
            li->anzahl--;
        }
        return;
    }

    /* ---- 2) beim rechten Nachbarn ausleihen ---- */
    if (re != NULL && re->anzahl > minSchluessel(re)) {
        if (k->istBlatt) {
            k->schluessel[k->anzahl] = re->schluessel[0];
            k->anzahl++;
            for (i = 0; i < re->anzahl - 1; i++)
                re->schluessel[i] = re->schluessel[i + 1];
            re->anzahl--;
            eltern->schluessel[idx] = re->schluessel[0];
        } else {
            k->schluessel[k->anzahl]  = eltern->schluessel[idx];
            k->kind[k->anzahl + 1]    = re->kind[0];
            if (k->kind[k->anzahl + 1] != NULL)
                k->kind[k->anzahl + 1]->eltern = k;
            k->anzahl++;
            eltern->schluessel[idx] = re->schluessel[0];
            for (i = 0; i < re->anzahl - 1; i++)
                re->schluessel[i] = re->schluessel[i + 1];
            for (i = 0; i < re->anzahl; i++)
                re->kind[i] = re->kind[i + 1];
            re->kind[re->anzahl] = NULL;
            re->anzahl--;
        }
        return;
    }

    /* ---- 3) verschmelzen ---- */
    if (li != NULL)
        verschmelze(li, k, idx - 1, wurzel);
    else if (re != NULL)
        verschmelze(k, re, idx, wurzel);
}

int loeschen(BKnoten **wurzel, int s)
{
    BKnoten *blatt;
    int      i, pos = -1, warErster;

    if (*wurzel == NULL) return 0;

    blatt = findeBlatt(*wurzel, s);
    for (i = 0; i < blatt->anzahl; i++)
        if (blatt->schluessel[i] == s) { pos = i; break; }
    if (pos < 0) return 0;                         /* nicht vorhanden */

    warErster = (pos == 0);

    for (i = pos; i < blatt->anzahl - 1; i++)
        blatt->schluessel[i] = blatt->schluessel[i + 1];
    blatt->anzahl--;

    /* War es der erste Schluessel, zeigt ein Wegweiser oben ins Leere */
    if (warErster && blatt->anzahl > 0)
        ersetzeSchluessel(blatt, s, blatt->schluessel[0]);

    if (blatt->anzahl < minSchluessel(blatt))
        ausgleichen(blatt, wurzel);

    return 1;
}

/* ============================================================
 *  BEREICHSSUCHE - die Paradedisziplin des B+ Baums
 *
 *  Einmal absteigen bis zum ersten Treffer, danach nur noch
 *  der Blattkette folgen. Kein Zurueckspringen nach oben.
 * ============================================================ */
void bereichsSuche(BKnoten *wurzel, int von, int bis)
{
    BKnoten *blatt;
    int      i, treffer = 0, blaetter = 0;

    if (wurzel == NULL) { printf("   (Baum leer)\n"); return; }

    blatt = findeBlatt(wurzel, von);
    printf("   Bereich [%d .. %d]: ", von, bis);

    while (blatt != NULL) {
        blaetter++;
        for (i = 0; i < blatt->anzahl; i++) {
            if (blatt->schluessel[i] > bis) {
                printf("\n   -> %d Treffer, dafuer %d Blaetter besucht\n",
                       treffer, blaetter);
                return;
            }
            if (blatt->schluessel[i] >= von) {
                printf("%d ", blatt->schluessel[i]);
                treffer++;
            }
        }
        blatt = blatt->naechstes;
    }
    printf("\n   -> %d Treffer, dafuer %d Blaetter besucht\n", treffer, blaetter);
}

/* ============================================================
 *  Ausgabe
 * ============================================================ */

void zeigeKnoten(BKnoten *k)
{
    int i;
    printf("[");
    for (i = 0; i < k->anzahl; i++)
        printf("%d%s", k->schluessel[i], i < k->anzahl - 1 ? "|" : "");
    printf("]");
}

/* Baum ebenenweise ausgeben */
void zeigeBaum(BKnoten *wurzel)
{
    BKnoten *schlange[256];
    int      ebeneVon[256];
    int      vorne = 0, hinten = 0, aktuelleEbene = 0, i;

    if (wurzel == NULL) { printf("   (Baum leer)\n"); return; }

    schlange[hinten] = wurzel; ebeneVon[hinten] = 0; hinten++;
    printf("   Ebene 0: ");

    while (vorne < hinten) {
        BKnoten *k = schlange[vorne];
        int      e = ebeneVon[vorne];
        vorne++;

        if (e != aktuelleEbene) {
            aktuelleEbene = e;
            printf("\n   Ebene %d: ", e);
        }
        zeigeKnoten(k);
        printf(k->istBlatt ? "* " : " ");

        if (!k->istBlatt)
            for (i = 0; i <= k->anzahl; i++)
                if (k->kind[i] != NULL) {
                    schlange[hinten] = k->kind[i];
                    ebeneVon[hinten] = e + 1;
                    hinten++;
                }
    }
    printf("\n   (* = Blatt, dort stehen die Daten)\n");
}

/* Alle Werte sortiert ueber die Blattkette ausgeben */
void zeigeBlattkette(BKnoten *wurzel)
{
    BKnoten *k = wurzel;
    int      i;

    if (wurzel == NULL) { printf("   (leer)\n"); return; }
    while (!k->istBlatt) k = k->kind[0];       /* ganz nach links unten */

    printf("   ");
    while (k != NULL) {
        printf("[");
        for (i = 0; i < k->anzahl; i++)
            printf("%d%s", k->schluessel[i], i < k->anzahl - 1 ? "|" : "");
        printf("]");
        k = k->naechstes;
        if (k != NULL) printf(" -> ");
    }
    printf(" -> NULL\n");
}

int hoehe(BKnoten *wurzel)
{
    int h = 0;
    while (wurzel != NULL) { h++; if (wurzel->istBlatt) break; wurzel = wurzel->kind[0]; }
    return h;
}

void baumFreigeben(BKnoten *k)
{
    int i;
    if (k == NULL) return;
    if (!k->istBlatt)
        for (i = 0; i <= k->anzahl; i++) baumFreigeben(k->kind[i]);
    free(k);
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
    BKnoten *wurzel = NULL;
    int      werte[] = {10, 20, 5, 15, 30, 25, 35, 40, 1, 3, 50, 45};
    int      anzahl  = sizeof(werte) / sizeof(werte[0]);
    int      i;

    printf("B+ BAUM DER ORDNUNG M = %d\n", M);
    printf("  max. %d Schluessel pro Knoten\n", MAX_K);
    printf("  min. %d Schluessel im Blatt, %d im inneren Knoten\n",
           MIN_BLATT, MIN_INTERN);

    /* ---------- Aufbau ---------- */
    trennlinie("1) EINFUEGEN - der Baum waechst nach OBEN");
    for (i = 0; i < anzahl; i++) {
        int vorher = hoehe(wurzel);
        einfuegen(&wurzel, werte[i]);
        printf("\n   nach Einfuegen von %2d%s\n", werte[i],
               hoehe(wurzel) > vorher ? "   <-- der Baum ist gewachsen!" : "");
        zeigeBaum(wurzel);
    }
    printf("\n   Gesamt: %d Splits, Hoehe %d bei %d Werten\n",
           g_splits, hoehe(wurzel), anzahl);

    /* ---------- Suchen ---------- */
    trennlinie("2) SUCHEN - immer bis ganz nach unten");
    suchenMitPfad(wurzel, 25);
    printf("\n");
    suchenMitPfad(wurzel, 33);
    printf("\n   Jede Suche kostet genau %d Zugriffe - unabhaengig davon,\n", hoehe(wurzel));
    printf("   wo der Wert steht. Das ist der Punkt bei Datenbank-Indizes.\n");

    /* ---------- Blattkette ---------- */
    trennlinie("3) DIE BLATTKETTE - alle Daten sortiert");
    zeigeBlattkette(wurzel);

    /* ---------- Bereichssuche ---------- */
    trennlinie("4) BEREICHSSUCHE - der grosse Vorteil gegenueber dem BST");
    bereichsSuche(wurzel, 15, 35);
    printf("\n   Ein binaerer Suchbaum muesste dafuer staendig zwischen\n");
    printf("   Ebenen hin und her springen. Hier laufen wir nur geradeaus.\n");

    /* ---------- Loeschen ---------- */
    trennlinie("5) LOESCHEN - Ausleihen und Verschmelzen");
    {
        int weg[] = {1, 3, 45};
        int n = sizeof(weg) / sizeof(weg[0]);
        for (i = 0; i < n; i++) {
            int vorher = hoehe(wurzel);
            int m      = g_merges;
            loeschen(&wurzel, weg[i]);
            printf("\n   nach Loeschen von %d%s%s\n", weg[i],
                   g_merges > m ? "   (Knoten wurden verschmolzen)" : "",
                   hoehe(wurzel) < vorher ? "   <-- der Baum ist geschrumpft!" : "");
            zeigeBaum(wurzel);
        }
    }
    printf("\n   Blattkette danach:\n");
    zeigeBlattkette(wurzel);
    printf("\n   Gesamt: %d Splits, %d Verschmelzungen\n", g_splits, g_merges);

    /* ---------- Warum so flach? ---------- */
    trennlinie("6) WARUM B+ BAEUME IN DATENBANKEN STECKEN");
    printf("   Unser Spielzeugbaum hat M = 4. Eine echte Datenbank\n");
    printf("   waehlt M so, dass ein Knoten genau in einen Plattenblock\n");
    printf("   passt - typisch rund 200 Kinder pro Knoten.\n\n");
    printf("   Hoehe 1:        200 Eintraege\n");
    printf("   Hoehe 2:     40'000 Eintraege\n");
    printf("   Hoehe 3:  8'000'000 Eintraege\n\n");
    printf("   Acht Millionen Datensaetze - und trotzdem nur DREI\n");
    printf("   Plattenzugriffe pro Suche. Ein binaerer Suchbaum\n");
    printf("   braeuchte dafuer rund 23 Ebenen.\n");

    baumFreigeben(wurzel);
    printf("\nSpeicher freigegeben. Fertig.\n");
    return 0;
}
