#include <stdio.h>
#include <string.h>
enum { OK = 0, ERR_UNKNOWN_CODE = 1, ERR_CONTRADICTION = 2 };

/* ---- policy layer (replaceable) ---- */
typedef int (*Policy)(const char *codes, int *pts);   /* returns error status, writes points */
static int code_points(char c, int *ok) {
    *ok = 1;
    switch (c) { case 'W': return 3; case 'D': return 1; case 'F': return -2; case 'P': return -1; }
    *ok = 0; return 0;
}
int policy_old(const char *codes, int *pts) {
    int t = 0, ok;
    for (const char *p = codes; *p; p++) { t += code_points(*p, &ok); if (!ok) return ERR_UNKNOWN_CODE; }
    *pts = t; return OK;
}
int policy_new(const char *codes, int *pts) {           /* adds contradiction rule */
    if (strchr(codes, 'W') && strchr(codes, 'F')) return ERR_CONTRADICTION;
    return policy_old(codes, pts);
}
/* ---- core layer (no policy knowledge) ---- */
int validate_match(const char *ca, const char *cb, Policy pol, int *pa, int *pb, int *err) {
    int ea = pol(ca, pa), eb = pol(cb, pb);
    *err = ea ? ea : eb;
    return *err == OK;
}
int update_scores(int *totA, int *totB, const char *ca, const char *cb, Policy pol, int *err) {
    int pa = 0, pb = 0;                                  /* local scratch: no interference between calls */
    if (!validate_match(ca, cb, pol, &pa, &pb, err)) return 0;   /* totals untouched */
    *totA += pa; *totB += pb;                            /* commit */
    return 1;
}
/* ---- regression: same caller, old and new policy ---- */
static int run_case(const char *label, Policy pol, const char *a, const char *b, int wantOk) {
    int ta = 10, tb = 20, err = 0;
    int ok = update_scores(&ta, &tb, a, b, pol, &err);
    int unchanged = (ta == 10 && tb == 20);
    int pass = (ok == wantOk) && (ok || unchanged);
    printf("%-28s ok=%d err=%d totals=(%d,%d) %s\n", label, ok, err, ta, tb, pass ? "PASS" : "FAIL");
    return pass;
}
int main(void) {
    int all = 1;
    all &= run_case("old: valid  W vs D", policy_old, "W", "D", 1);
    all &= run_case("old: WF accepted",   policy_old, "WF", "D", 1);
    all &= run_case("new: WF rejected",   policy_new, "WF", "D", 0);
    all &= run_case("new: team B invalid", policy_new, "W", "WF", 0);
    all &= run_case("new: unknown code X", policy_new, "W", "X", 0);
    /* repeated calls do not interfere */
    int ta = 0, tb = 0, e;
    update_scores(&ta, &tb, "W", "P", policy_new, &e);
    update_scores(&ta, &tb, "WF", "D", policy_new, &e);   /* rejected */
    update_scores(&ta, &tb, "D", "D", policy_new, &e);
    printf("Repeated calls totals=(%d,%d) expected (4,0) %s\n", ta, tb, (ta == 4 && tb == 0) ? "PASS" : "FAIL");
    printf("%s\n", all ? "ALL PASS" : "SOME FAIL");
    return 0;
}
