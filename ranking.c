#include <stdio.h>
#include <stdlib.h>
#define MAXT 40
static const char *name[MAXT]; static int pts[MAXT], gd[MAXT], elig[MAXT], n;

static int cmp(const void *a, const void *b) {
    int i = *(const int *)a, j = *(const int *)b;
    if (pts[i] != pts[j]) return pts[j] - pts[i];
    if (gd[i]  != gd[j])  return gd[j]  - gd[i];
    return i - j;                                  /* original position: makes ordering total & stable */
}
/* top 'want' eligible ranks, using sort on indices */
int top_sorted(int want, int *out) {
    int idx[MAXT], c = 0;
    for (int i = 0; i < n; i++) idx[i] = i;
    qsort(idx, n, sizeof(int), cmp);
    for (int r = 0; r < n && c < want; r++) if (elig[idx[r]]) out[c++] = idx[r];
    return c;
}
/* alternative: 'want' selection passes (no sort), same tie rule (strict > keeps earliest) */
int top_selection(int want, int *out) {
    int used[MAXT] = {0}, c = 0;
    for (int p = 0; p < want; p++) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (!elig[i] || used[i]) continue;
            if (best < 0 || pts[i] > pts[best] || (pts[i] == pts[best] && gd[i] > gd[best])) best = i;
        }
        if (best < 0) break;
        used[best] = 1; out[c++] = best;
    }
    return c;
}
static void add(const char *nm, int p, int g, int e) { name[n] = nm; pts[n] = p; gd[n] = g; elig[n] = e; n++; }
int main(void) {
    add("Lions", 10, 5, 1); add("Tigers", 12, 2, 0);   /* Tigers excluded */
    add("Bears", 10, 5, 1); add("Wolves", 10, 3, 1);   /* Lions & Bears tie on BOTH keys */
    add("Hawks", 7, 9, 1);  add("Eagles", 10, 5, 1);   /* three-way tie */
    int a[3], b[3];
    int ca = top_sorted(3, a), cb = top_selection(3, b);
    puts("Top 3 eligible (sort on index array):");
    for (int i = 0; i < ca; i++) printf("  %d. %-7s pts=%d gd=%d (orig pos %d)\n", i + 1, name[a[i]], pts[a[i]], gd[a[i]], a[i]);
    int same = (ca == cb); for (int i = 0; same && i < ca; i++) same = (a[i] == b[i]);
    printf("Sort vs 3 selection passes agree: %s\n", same ? "YES" : "NO");
    puts("Original records untouched:");
    for (int i = 0; i < n; i++) printf("  [%d] %-7s %2d %2d %s\n", i, name[i], pts[i], gd[i], elig[i] ? "" : "(excluded)");
    return 0;
}
