#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define CAP 32

/* fgets into buf[CAP]; strips newline; discards overflow of the line. returns 0 on EOF, sets *trunc */
int read_name(FILE *f, char *buf, int *trunc) {
    *trunc = 0;
    if (!fgets(buf, CAP, f)) return 0;
    size_t len = strlen(buf);
    if (len && buf[len - 1] == '\n') buf[len - 1] = '\0';
    else if (len == CAP - 1) {                       /* full buffer, no newline -> flush the rest */
        int ch; while ((ch = fgetc(f)) != '\n' && ch != EOF) *trunc = 1;
    }
    return 1;
}
/* normalize into out (never touches in). Returns length. */
size_t normalize(const char *in, char *out, size_t cap) {
    size_t o = 0; int pending = 0;
    while (isspace((unsigned char)*in)) in++;                      /* leading spaces */
    for (; *in; in++) {
        if (isspace((unsigned char)*in)) { pending = 1; continue; }
        if (pending && o) { if (o + 1 < cap) out[o++] = ' '; pending = 0; }
        pending = 0;
        if (o + 1 < cap) out[o++] = *in;
    }
    out[o] = '\0';                                                 /* no trailing space ever added */
    return o;
}
/* returns 1 if fixture fit without truncation */
int make_fixture(const char *a, const char *b, char *fx, size_t cap) {
    return snprintf(fx, cap, "%s v %s", a, b) < (int)cap;
}
static void pair(const char *l1, const char *l2) {
    char A[CAP], B[CAP], nA[CAP], nB[CAP], fx[CAP]; int t1 = 0, t2 = 0;
    strncpy(A, l1, CAP - 1); A[CAP - 1] = 0; strncpy(B, l2, CAP - 1); B[CAP - 1] = 0;
    normalize(A, nA, CAP); normalize(B, nB, CAP);
    if (!*nA || !*nB) { printf("  [%s] vs [%s] -> blank name rejected\n", A, B); return; }
    int fit = make_fixture(nA, nB, fx, CAP);
    printf("  orig [%s]/[%s]\n  norm [%s]/[%s]\n  exact-equal(original)=%s  fixture=\"%s\"%s\n",
           A, B, nA, nB, strcmp(A, B) == 0 ? "yes" : "no", fx, fit ? "" : " (truncated)");
    (void)t1; (void)t2;
}
int main(int argc, char **argv) {
    if (argc > 1) {
        puts("Tests:");
        puts("blank input:");                pair("   ", "Reds");
        puts("leading spaces:");             pair("   Red  Lions", "Red Lions");
        puts("differ only in final word:");  pair("City Blue Stars", "City Blue Skies");
        puts("full capacity (31 chars):");   pair("ABCDEFGHIJKLMNOPQRSTUVWXYZ12345", "Short");
        puts("original differs, normalized same (shows why original must be kept):");
        pair("Red  Lions", "Red Lions");
        puts("trailing newline handled by read_name via stdin pipe.");
        return 0;
    }
    char a[CAP], b[CAP], na[CAP], nb[CAP], fx[CAP]; int ta, tb;
    printf("Team 1: "); if (!read_name(stdin, a, &ta)) return 1;
    printf("Team 2: "); if (!read_name(stdin, b, &tb)) return 1;
    normalize(a, na, CAP); normalize(b, nb, CAP);
    if (!*na || !*nb) { puts("Blank team name."); return 1; }
    make_fixture(na, nb, fx, CAP);
    printf("Original: [%s] [%s]%s\nExact match: %s\nFixture: %s\n", a, b,
           (ta || tb) ? " (input truncated to 31 chars)" : "", strcmp(a, b) ? "no" : "yes", fx);
    return 0;
}
