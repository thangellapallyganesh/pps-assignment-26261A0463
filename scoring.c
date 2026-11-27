#include <stdio.h>
#include <string.h>
#define MAXREC 100
enum { OLD = 1, NEW = 2 };

static int has(const char *c, char x) { return strchr(c, x) != NULL; }
static int code_points(char c) {
    switch (c) { case 'W': return 3; case 'D': return 1; case 'F': return -2; case 'P': return -1; }
    return 0;
}
/* version-aware decision for one record */
int score(const char *codes, int version) {
    if (version == NEW && has(codes, 'W') && has(codes, 'F')) return 0;   /* contradictory -> no points */
    int t = 0;
    for (const char *p = codes; *p; p++) t += code_points(*p);
    return t;
}
typedef struct { int count, total, rejected; int res[MAXREC]; int ver[MAXREC]; } Ledger;

void process(Ledger *L, const char *codes, int k) {
    int i = L->count, v = (i < k) ? OLD : NEW;            /* version chosen by record index */
    int p = score(codes, v);
    if (v == NEW && has(codes, 'W') && has(codes, 'F')) L->rejected++;
    L->res[i] = p; L->ver[i] = v;                         /* cached, never recomputed */
    L->total += p; L->count++;
}
int invariants_ok(const Ledger *L) {                      /* count and total invariants */
    int s = 0; for (int i = 0; i < L->count; i++) s += L->res[i];
    return s == L->total;
}
static void run(const char *label, const char **recs, int n, int k) {
    Ledger L = {0};
    printf("%s (policy change at k=%d)\n", label, k);
    for (int i = 0; i < n; i++) {
        process(&L, recs[i], k);
        printf("  #%d %-3s v%d -> %2d\n", i, recs[i], L.ver[i], L.res[i]);
    }
    printf("  count=%d total=%d rejected=%d invariants=%s\n\n",
           L.count, L.total, L.rejected, invariants_ok(&L) ? "OK" : "BROKEN");
}
int main(void) {
    const char *r[] = {"W", "WF", "D", "WF", "P", "F"};
    run("Mixed stream", r, 6, 2);
    /* (d) paired streams: identical except one contradictory record */
    const char *A[] = {"W", "D", "W"}, *B[] = {"W", "D", "WF"};
    run("Pair A (no contradiction)", A, 3, 0);
    run("Pair B (contradiction)   ", B, 3, 0);
    /* shortcut check: ONE unchanged (new) policy applied to all records changes old results */
    int naive = 0; for (int i = 0; i < 6; i++) naive += score(r[i], NEW);
    Ledger L = {0}; for (int i = 0; i < 6; i++) process(&L, r[i], 2);
    printf("Single-policy shortcut total=%d vs version-aware total=%d -> %s\n",
           naive, L.total, naive == L.total ? "same" : "DIFFERENT (shortcut wrong)");
    /* (e) rejected record keeps invariants under both policies */
    Ledger X = {0}; process(&X, "WF", 0); process(&X, "W", 0);
    Ledger Y = {0}; process(&Y, "WF", 99); process(&Y, "W", 99);
    printf("Rejected-record invariants: NEW=%s OLD=%s\n",
           invariants_ok(&X) && X.count == 2 ? "OK" : "BROKEN",
           invariants_ok(&Y) && Y.count == 2 ? "OK" : "BROKEN");
    return 0;
}
