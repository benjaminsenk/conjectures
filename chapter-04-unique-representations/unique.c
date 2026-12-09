/*
 * Chapter 4: search for new n with a(n) = 1 (or 0) in seven Sun conjectures of the form
 *     "a(n) > 0 for all n, and a(n) = 1 only for n in {finite list}".
 *
 * a(n) counts representations n = t + d with t from a THIN list T (kept with multiplicity) and d from a DENSE
 * part whose representation counts are precomputed and capped at 2 (uint8). Then
 *     a(n) = sum over t in T, t <= n, of Cnt[n - t],
 * stopping as soon as the sum reaches 2. Only 0, 1 and ">= 2" matter.
 *
 * Mode     OEIS     thin part T                            dense part D (counted per tuple)
 * five     A377224  x(5x+1), x in Z                         g(y)+g(z), g(t)=t(5t+1)/2, t in Z, g(y) <= g(z)
 * hexprime A264025  T(z) = z(z+1)/2, z or z+1 prime         x^2 + y(2y+1)
 * twoprime A264010  T(z), z or z+1 prime                    x^2 + y(y+1), y or y+1 prime
 * sqpent   A270966  z(3z+1)/2, z in Z                       x^2 + y^2, 0 <= x <= y, x+1 or y+1 prime
 * seven    A271026  x^7 + y^4                               z^3 + w(3w+1)/2, w in Z
 * fifth    A274007  x^5 + 2y^5                              z(3z-1)/2 + w(3w+1)/2
 * cubes    A271099  2x^3 + 2y^3, x <= y                     u^3 + v^3 + 3z^3, u <= v
 * Unless stated, variables are nonnegative integers.
 *
 * Usage: ./unique MODE LIMIT     prints every n <= LIMIT with a(n) = 0 or 1, then a summary
 *        ./unique MODE LIMIT min [SAMPLE]  instead reports the smallest exact a(n) over the last SAMPLE (default 10^6) values of n <= LIMIT
 *                                 (dense counts capped at 255 instead of 2)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

typedef int64_t i64; typedef uint64_t u64;
static u64 N; static uint8_t *Cnt; static int CAP = 2; static char *isp; static u64 plim;

static inline void bump(u64 v) {                       /* saturating atomic increment, cap 2 */
    uint8_t old = __atomic_load_n(&Cnt[v], __ATOMIC_RELAXED);
    while (old < CAP && !__atomic_compare_exchange_n(&Cnt[v], &old, old + 1, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) ;
}
typedef struct { u64 *v; long n, cap; } vec;
static void push(vec *a, u64 x) { if (a->n == a->cap) { a->cap = a->cap ? 2 * a->cap : 1024; a->v = realloc(a->v, a->cap * 8); } a->v[a->n++] = x; }
static int cmpu(const void *a, const void *b) { u64 x = *(u64 *)a, y = *(u64 *)b; return x < y ? -1 : x > y; }
static void sortv(vec *a) { qsort(a->v, a->n, 8, cmpu); }
static int P(i64 k) { return k >= 0 && (u64)k <= plim && isp[k]; }
static int PP(i64 k) { return P(k) || P(k + 1); }

/* values f(t) <= N for t in [lo, ...) increasing in |t|; integers when signed */
#define FILL(vecp, expr, var, lo, signed_) do { \
    for (i64 var = 0; ; var++) { int any = 0; \
        for (int s_ = 0; s_ < ((signed_) && var ? 2 : 1); s_++) { i64 var##_ = s_ ? -var : var; (void)var##_; \
            { i64 var = var##_; long double vv = (expr); if (vv <= (long double)N && vv >= 0) { any = 1; if (COND) push(vecp, (u64)vv); } } } \
        if (!any && var > 3) break; } } while (0)

/* dense part from two sorted lists: all pairs (i <= j if sym) */
static void dense2(vec *A, vec *B, int sym) {
    #pragma omp parallel for schedule(dynamic, 16)
    for (long i = 0; i < A->n; i++)
        for (long j = sym ? i : 0; j < B->n; j++) {
            u64 v = A->v[i] + B->v[j]; if (v > N) break; bump(v);
        }
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s five|hexprime|twoprime|sqpent|seven|fifth|cubes LIMIT\n", argv[0]); return 1; }
    const char *m = argv[1]; N = strtoull(argv[2], 0, 10);
    int minmode = argc > 3 && !strcmp(argv[3], "min"); if (minmode) CAP = 255;
    u64 SAMPLE = argc > 4 ? strtoull(argv[4], 0, 10) : 1000000;
    plim = (u64)sqrtl(2.0L * N) + 10;
    isp = malloc(plim + 1); memset(isp, 1, plim + 1); isp[0] = isp[1] = 0;
    for (u64 p = 2; p * p <= plim; p++) if (isp[p]) for (u64 q = p * p; q <= plim; q += p) isp[q] = 0;
    Cnt = calloc(N + 1, 1); if (!Cnt) { fprintf(stderr, "out of memory\n"); return 1; }
    vec T = {0}, A = {0}, B = {0}, Z = {0};
    u64 off = 0; time_t t0 = time(0);
#define COND 1
    if (!strcmp(m, "five")) {
        FILL(&T, (long double)x * (5 * x + 1), x, 0, 1);
        FILL(&A, (long double)y * (5 * y + 1) / 2, y, 0, 1);
        sortv(&A); dense2(&A, &A, 1);
    } else if (!strcmp(m, "hexprime")) {
#undef COND
#define COND PP(z)
        FILL(&T, (long double)z * (z + 1) / 2, z, 0, 0);
#undef COND
#define COND 1
        FILL(&A, (long double)x * x, x, 0, 0); FILL(&B, (long double)y * (2 * y + 1), y, 0, 0);
        dense2(&A, &B, 0); off = 1;
    } else if (!strcmp(m, "twoprime")) {
#undef COND
#define COND PP(z)
        FILL(&T, (long double)z * (z + 1) / 2, z, 0, 0);
#undef COND
#define COND PP(y)
        FILL(&B, (long double)y * (y + 1), y, 0, 0);
#undef COND
#define COND 1
        FILL(&A, (long double)x * x, x, 0, 0);
        dense2(&A, &B, 0); off = 1;
    } else if (!strcmp(m, "sqpent")) {
        FILL(&T, (long double)z * (3 * z + 1) / 2, z, 0, 1);
        u64 r = (u64)sqrtl((long double)N) + 1;
        #pragma omp parallel for schedule(dynamic, 16)
        for (u64 x = 0; x <= r; x++)
            for (u64 y = x; x * x + y * y <= N; y++)
                if (P(x + 1) || P(y + 1)) bump(x * x + y * y);
        off = 1;
    } else if (!strcmp(m, "seven")) {
        for (u64 x = 0; powl(x, 7) <= N; x++) for (u64 y = 0; powl(x, 7) + powl(y, 4) <= N; y++)
            push(&T, (u64)(powl(x, 7) + powl(y, 4)));
        FILL(&A, (long double)z * z * z, z, 0, 0);
        FILL(&B, (long double)w * (3 * w + 1) / 2, w, 0, 1);
        sortv(&B); dense2(&A, &B, 0);
    } else if (!strcmp(m, "fifth")) {
        for (u64 x = 0; powl(x, 5) <= N; x++) for (u64 y = 0; powl(x, 5) + 2 * powl(y, 5) <= N; y++)
            push(&T, (u64)(powl(x, 5) + 2 * powl(y, 5)));
        FILL(&A, (long double)z * (3 * z - 1) / 2, z, 0, 0);
        FILL(&B, (long double)w * (3 * w + 1) / 2, w, 0, 0);
        dense2(&A, &B, 0);
    } else if (!strcmp(m, "cubes")) {
        FILL(&A, (long double)z * z * z, z, 0, 0);            /* cubes */
        for (long i = 0; i < A.n; i++) for (long j = i; j < A.n && 2 * (A.v[i] + A.v[j]) <= N; j++) push(&T, 2 * (A.v[i] + A.v[j]));
        for (long i = 0; i < A.n; i++) for (long j = i; j < A.n && A.v[i] + A.v[j] <= N; j++) push(&B, A.v[i] + A.v[j]);
        for (long i = 0; i < A.n && 3 * A.v[i] <= N; i++) push(&Z, 3 * A.v[i]);
        sortv(&B); dense2(&B, &Z, 0);
    } else { fprintf(stderr, "unknown mode\n"); return 1; }
    sortv(&T);
    fprintf(stderr, "[%s] dense part built in %lds; |T| = %ld\n", m, (long)(time(0) - t0), T.n);

    if (minmode) {
        u64 best = ~0ULL, bestn = 0; int capped = 0;
        for (u64 n = N - SAMPLE + 1; n <= N; n++) {
            u64 s = 0;
            for (long i = 0; i < T.n && T.v[i] <= n; i++) { s += Cnt[n - T.v[i]]; if (Cnt[n - T.v[i]] == 255) capped = 1; }
            if (s < best) { best = s; bestn = n; }
        }
        printf("[%s] smallest a(n) for n in (%llu, %llu]: %llu at n = %llu%s\n", m, (unsigned long long)(N - SAMPLE),
               (unsigned long long)N, (unsigned long long)best, (unsigned long long)bestn, capped ? " (some dense counts hit the cap: true value may be larger)" : "");
        return 0;
    }
    t0 = time(0);
    u64 n0 = 0, n1 = 0;
    const u64 BLK = 1 << 20;
    u64 nblk = (N - off) / BLK + 1;
    #pragma omp parallel for schedule(dynamic, 1) reduction(+:n0, n1)
    for (u64 b = 0; b < nblk; b++) {
        u64 lo = off + b * BLK, hi = lo + BLK - 1; if (hi > N) hi = N;
        for (u64 n = lo; n <= hi; n++) {
            int s = 0;
            for (long i = 0; i < T.n && T.v[i] <= n; i++) { s += Cnt[n - T.v[i]]; if (s >= 2) break; }
            if (s < 2) {
                if (s == 0) n0++; else n1++;
                #pragma omp critical
                { printf("a(n) = %d: n = %llu\n", s, (unsigned long long)n); fflush(stdout); }
            }
        }
    }
    printf("[%s] checked n in [%llu, %llu]: %llu with a(n) = 0, %llu with a(n) = 1; %lds\n", m,
           (unsigned long long)off, (unsigned long long)N, (unsigned long long)n0, (unsigned long long)n1, (long)(time(0) - t0));
    return 0;
}
