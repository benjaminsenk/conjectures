/*
 * Chapter 7: (binary form) + (tiny exponential set) conjectures of Zhi-Wei Sun.  Existence only:
 * n is representable iff n - x lies in the base set B for some x in X.
 *
 *   q5_23   A302982  B = {u^2 + 5v^2}             X = {2^z + 3*2^w}                 n > 3, verified 2e8
 *   q2_23   A302983  B = {u^2 + 2v^2}             X = {2^z + 3*2^w}                 n > 3, verified 6e9
 *   q2_25   A302984  B = {u^2 + 2v^2}             X = {2^z + 5*2^w}                 n > 5, verified 1e9
 *   tt2e    A303363  B = {T(a) + T(b)}            X = {2^c + 2^d : c even, c <= d}  n > 1, verified 1e9
 *   tt22    A303233  B = {T(a) + T(b)}            X = {2^c + 2^d}                   n > 1, verified 1e9
 *   oct33   A303428  B = {x(3x-2) + y(3y-2)}, x,y in Z   X = {3^u + 3^v}            n > 1, verified 3e8
 *   bell    A303601  B = {T(a) + T(b)}            X = {Bell(k) + Bell(m) : 0 < k <= m}   n > 1, verified 7e8
 * Controls (already disproved; the search must find these):
 *   c338    A303338  B = {u^2 + 2v^2}             X = {3*2^z + 4^w}      counterexample 12558941213 (J.-M. Lin 2022)
 *   c637    A303637  B = {u^2 + v^2}              X = {2^z + 5*2^w}      counterexample 18836421387 (J.-M. Lin 2022)
 * All variables are nonnegative integers unless stated.  T(a) = a(a+1)/2.
 *
 * Usage: ./quadpow MODE LIMIT     prints every n in [start, LIMIT] with no representation, then a summary
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

static uint64_t *B, LIM;
static int cmpu_early(const void *a, const void *b) { uint64_t x = *(uint64_t *)a, y = *(uint64_t *)b; return x < y ? -1 : x > y; }
static inline void setb(uint64_t v) { __atomic_fetch_or(&B[v >> 6], 1ULL << (v & 63), __ATOMIC_RELAXED); }
static inline int getb(uint64_t v) { return B[v >> 6] >> (v & 63) & 1; }

typedef uint64_t (*poly)(uint64_t);
static uint64_t sq(uint64_t a)   { return a * a; }
static uint64_t sq2(uint64_t a)  { return 2 * a * a; }
static uint64_t sq5(uint64_t a)  { return 5 * a * a; }
static uint64_t tri(uint64_t a)  { return a * (a + 1) / 2; }
static int64_t oct(int64_t x)    { return x * (3 * x - 2); }      /* generalized octagonal, x in Z */
/* pair sums of a signed-argument polynomial f(x), x in Z, values >= 0 */
static void build_gen_pair(int64_t (*f)(int64_t)) {
    uint64_t *V = malloc(sizeof(uint64_t) * 4000000); long nv = 0;
    for (int64_t x = 0; ; x++) { int any = 0;
        for (int sgn = 0; sgn < (x ? 2 : 1); sgn++) { int64_t v = f(sgn ? -x : x); if (v >= 0 && (uint64_t)v <= LIM) { V[nv++] = v; any = 1; } }
        if (!any) break; }
    qsort(V, nv, sizeof *V, cmpu_early);
    #pragma omp parallel for schedule(dynamic, 64)
    for (long i = 0; i < nv; i++) for (long j = i; j < nv; j++) { uint64_t v = V[i] + V[j]; if (v > LIM) break; setb(v); }
    free(V);
}

static void build_pair_set(poly f, poly g, int symmetric) {
    uint64_t amax = 0; while (f(amax + 1) <= LIM) amax++;
    #pragma omp parallel for schedule(dynamic, 64)
    for (uint64_t a = 0; a <= amax; a++) {
        uint64_t fa = f(a);
        for (uint64_t b = symmetric ? a : 0; ; b++) {
            uint64_t v = fa + g(b);
            if (v > LIM) break;
            setb(v);
        }
    }
}

static uint64_t X[4096]; static int nX;
static int cmpu(const void *a, const void *b) { uint64_t x = *(uint64_t *)a, y = *(uint64_t *)b; return x < y ? -1 : x > y; }
static void addX(uint64_t v) { if (v <= LIM) X[nX++] = v; }
static void finishX(void) {
    qsort(X, nX, sizeof *X, cmpu);
    int k = 0; for (int i = 0; i < nX; i++) if (!k || X[i] != X[k - 1]) X[k++] = X[i];
    nX = k;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s q5_23|q2_23|q2_25|tt2e|tt22|oct33|bell|c338|c637 LIMIT\n", argv[0]); return 1; }
    const char *mode = argv[1]; LIM = strtoull(argv[2], 0, 10);
    B = calloc(LIM / 64 + 1, 8);
    if (!B) { fprintf(stderr, "out of memory\n"); return 1; }
    time_t t0 = time(0);
    uint64_t start = 2;
    if (!strcmp(mode, "q5_23") || !strcmp(mode, "q2_23") || !strcmp(mode, "q2_25") || !strcmp(mode, "c338")) {
        build_pair_set(sq, !strcmp(mode, "q5_23") ? sq5 : sq2, 0);
        uint64_t m = !strcmp(mode, "q2_25") ? 5 : 3;
        if (!strcmp(mode, "c338")) { for (uint64_t x = 3; x <= LIM; x *= 2) for (uint64_t y = 1; x + y <= LIM; y *= 4) addX(x + y); }
        else for (uint64_t x = 1; x <= LIM; x *= 2) for (uint64_t y = m; x + y <= LIM; y *= 2) addX(x + y);
        start = !strcmp(mode, "q2_25") ? 6 : 4;
    } else if (!strcmp(mode, "c637")) {
        build_pair_set(sq, sq, 1);
        for (uint64_t x = 1; x <= LIM; x *= 2) for (uint64_t y = 5; x + y <= LIM; y *= 2) addX(x + y);
        start = 6;
    } else if (!strcmp(mode, "tt2e") || !strcmp(mode, "tt22") || !strcmp(mode, "bell")) {
        build_pair_set(tri, tri, 1);
        if (!strcmp(mode, "bell")) {
            uint64_t Bl[32]; int nb = 0;                    /* Bell numbers via the Bell triangle */
            uint64_t row[40] = {1}, nrow[40]; int len = 1;
            for (int k = 1; k < 30; k++) {                  /* Bell(k) = first entry of row k */
                nrow[0] = row[len - 1];
                for (int i = 1; i <= len; i++) nrow[i] = nrow[i - 1] + row[i - 1];
                len++; memcpy(row, nrow, len * sizeof *row);
                if (row[0] > LIM) break;
                Bl[nb++] = row[0];                          /* Bell(1)=1, Bell(2)=2, Bell(3)=5, ... */
            }
            for (int i = 0; i < nb; i++) for (int j = i; j < nb; j++) addX(Bl[i] + Bl[j]);
        } else {
            int even = !strcmp(mode, "tt2e");
            for (uint64_t x = 1, c = 0; x <= LIM; x *= 2, c++) if (!even || c % 2 == 0) for (uint64_t y = x; x + y <= LIM; y *= 2) addX(x + y);
        }
    } else if (!strcmp(mode, "oct33")) {
        build_gen_pair(oct);
        for (uint64_t x = 1; x <= LIM; x *= 3) for (uint64_t y = x; x + y <= LIM; y *= 3) addX(x + y);
    } else { fprintf(stderr, "unknown mode\n"); return 1; }
    finishX();
    fprintf(stderr, "[%s] base set built in %lds, |X| = %d\n", mode, (long)(time(0) - t0), nX);

    t0 = time(0);
    uint64_t step = 1, nfail = 0, hard = 0, hardn = 0;
    uint64_t count = (LIM - start) / step + 1;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nfail)
    for (uint64_t i = 0; i < count; i++) {
        uint64_t n = start + i * step;
        int ok = 0, t = 0;
        for (int j = 0; j < nX && X[j] <= n; j++) {
            t++;
            if (getb(n - X[j])) { ok = 1; break; }
        }
        if (!ok) {
            nfail++;
            #pragma omp critical
            { printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)n); fflush(stdout); }
        } else if ((uint64_t)t > hard) {
            #pragma omp critical
            if ((uint64_t)t > hard) { hard = t; hardn = n; }
        }
    }
    printf("[%s] checked n in [%llu, %llu]: %llu without representation; hardest represented n = %llu (needed %llu of %d X-values); %lds\n", mode, (unsigned long long)start,
           (unsigned long long)LIM, (unsigned long long)nfail, (unsigned long long)hardn,
           (unsigned long long)hard, nX, (long)(time(0) - t0));
    return 0;
}
