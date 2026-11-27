#include <stdio.h>
#include <stdbool.h>
#define MAXV 1000

static bool is_prime(int n) {                 /* primality test knows nothing about exclusions */
    if (n < 2) return false;                  /* 0 and 1 are not prime -> lower endpoint 0 or 1 is fine */
    for (int d = 2; d * d <= n; d++) if (n % d == 0) return false;
    return true;
}
static bool excluded(const int *f, int nf, int v) {
    for (int i = 0; i < nf; i++) if (f[i] == v) return true;
    return false;
}
/* Returns chosen prime or -1. upward=true -> smallest, false -> largest.
   audit=true prints provenance: skipped non-primes (count) and rejected excluded primes. */
int pick(int lo, int hi, const int *forb, int nf, bool upward, bool audit) {
    if (lo < 0 || hi > MAXV || lo > hi) { if (audit) puts("  invalid interval"); return -1; }
    int s = upward ? lo : hi, e = upward ? hi + 1 : lo - 1, st = upward ? 1 : -1;
    int nonprime = 0;
    for (int n = s; n != e; n += st) {
        if (!is_prime(n)) { nonprime++; continue; }
        if (excluded(forb, nf, n)) {
            if (audit) printf("  %d: prime but excluded (reserved/forbidden)\n", n);
            continue;
        }
        if (audit) printf("  %d: chosen (%d non-primes skipped, search %s)\n",
                          n, nonprime, upward ? "upward" : "downward");
        return n;
    }
    if (audit) printf("  no admissible prime (%d non-primes skipped)\n", nonprime);
    return -1;
}
static int fails = 0;
static void check(const char *name, int got, int want) {
    printf("%s: got %d want %d -> %s\n", name, got, want, got == want ? "PASS" : "FAIL");
    if (got != want) fails++;
}
int main(void) {
    int f2[] = {2}, f1113[] = {11, 13}, fall[] = {11, 13, 17, 19};
    puts("[Audit trail demo] interval [0,20], forbidden {2}");
    pick(0, 20, f2, 1, true, true);

    puts("\n[Regression suite]");
    check("lo=0 no exclusions      ", pick(0, 10, NULL, 0, true, false), 2);
    check("lo=1 no exclusions      ", pick(1, 10, NULL, 0, true, false), 2);
    check("lo=0 with 2 forbidden   ", pick(0, 10, f2, 1, true, false), 3);
    check("lo=1 with 2 forbidden   ", pick(1, 10, f2, 1, true, false), 3);
    check("forbidden answer never  ", pick(10, 20, f1113, 2, true, false), 17);
    check("all primes excluded     ", pick(10, 20, fall, 4, true, false), -1);
    check("upward vs downward (up) ", pick(10, 30, NULL, 0, true, false), 11);
    check("upward vs downward (dn) ", pick(10, 30, NULL, 0, false, false), 29);
    check("excluded 2 still prime  ", is_prime(2), 1);
    check("hi out of range         ", pick(0, 1001, NULL, 0, true, false), -1);
    printf("\n%s\n", fails ? "SOME TESTS FAILED" : "ALL TESTS PASSED");
    return fails != 0;
}
