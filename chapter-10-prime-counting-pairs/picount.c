/*
 * Chapter 10: n = pi(f(k)) + pi(g(m)), k, m >= 1  (pi = prime-counting function; fractions are floored).
 *   tp    A263020        f = k(k+1)/2,  g = m(3m-1)/2   conj: a(n) > 0 for n > 1; a(n) = 1 only for 28 listed n
 *   hh    A263107        f = k^2/2,     g = 3m^2/2      conj: a(n) > 0 for n > 0; a(n) = 1 only for 21 listed n
 *   sq    A263100 (ii)   f = k^2,       g = (m^2+1)/2   conj: a(n) > 0 for n > 0
 *   hq    A263100 (iii)  f = k^2/2,     g = (m^2+1)/2   conj: a(n) > 0 for n > 0
 * pi is evaluated at every needed point by one segmented sieve; then a(n) is counted (capped at 2) over all
 * ordered pairs (k, m).  Prints every n <= N with a(n) = 0 or a(n) = 1.
 * Usage: ./picount tp|hh|sq|hq N
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>
typedef uint64_t u64;
static int cmpu(const void *a, const void *b) { u64 x = *(u64 *)a, y = *(u64 *)b; return x < y ? -1 : x > y; }
static u64 F(int fam, u64 k) {
    switch (fam) {
    case 0: return k * (k + 1) / 2;       /* triangular */
    case 1: return k * (3 * k - 1) / 2;   /* pentagonal */
    case 2: return k * k / 2;
    case 3: return 3 * k * k / 2;
    case 4: return k * k;
    default: return (k * k + 1) / 2;
    }
}
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s tp|hh|sq|hq N\n", argv[0]); return 1; }
    int fa, fb;
    if (!strcmp(argv[1], "tp")) { fa = 0; fb = 1; } else if (!strcmp(argv[1], "hh")) { fa = 2; fb = 3; }
    else if (!strcmp(argv[1], "sq")) { fa = 4; fb = 5; } else if (!strcmp(argv[1], "hq")) { fa = 2; fb = 5; }
    else { fprintf(stderr, "unknown mode\n"); return 1; }
    u64 N = strtoull(argv[2], 0, 10);
    time_t t0 = time(0);
    /* largest x with pi(x) <= N is below Xmax */
    long double ln = logl((long double)N);
    u64 Xmax = (u64)((long double)N * (ln + logl(ln) + 0.5L)) + 1000;
    /* query points of both families up to Xmax */
    u64 nq = 0, cap = 0; u64 *Qx = NULL;
    for (int f = 0; f < 2; f++) for (u64 k = 1; ; k++) {
        u64 x = F(f ? fb : fa, k); if (x > Xmax) break;
        if (nq == cap) { cap = cap ? 2 * cap : 1 << 20; Qx = realloc(Qx, cap * 8); } Qx[nq++] = x;
    }
    qsort(Qx, nq, 8, cmpu);
    u64 nu = 0; for (u64 i = 0; i < nq; i++) if (!nu || Qx[i] != Qx[nu - 1]) Qx[nu++] = Qx[i];
    u64 *Qpi = malloc(nu * 8);
    /* segmented sieve of odd numbers, evaluating pi at the sorted query points */
    u64 r = (u64)sqrtl((long double)Xmax) + 2;
    char *c = calloc(r + 1, 1); u64 *P = malloc(8 * (r + 1)); long np = 0;
    for (u64 p = 3; p <= r; p += 2) if (!c[p]) { P[np++] = p; for (u64 q = p * p; q <= r; q += 2 * p) c[q] = 1; }
    const u64 SEG = 1ULL << 24;                        /* odd numbers per segment */
    uint8_t *s = malloc(SEG);
    u64 count = 0, qi = 0;                             /* count = pi(lo - 1) */
    while (qi < nu && Qx[qi] < 2) Qpi[qi++] = 0;
    count = 1;                                         /* the prime 2 */
    for (u64 lo = 1; qi < nu; lo += 2 * SEG) {         /* s[i] <-> lo + 2i */
        memset(s, 1, SEG);
        if (lo == 1) s[0] = 0;                         /* 1 is not prime */
        u64 hi = lo + 2 * SEG - 2;
        for (long k = 0; k < np && P[k] * P[k] <= hi; k++) {
            u64 p = P[k], st = (lo + p - 1) / p * p; if (st < p * p) st = p * p; if (!(st & 1)) st += p;
            for (u64 q = st; q <= hi; q += 2 * p) s[(q - lo) >> 1] = 0;
        }
        u64 i = 0;
        while (qi < nu && Qx[qi] <= hi) {
            u64 lim = (Qx[qi] - lo) / 2;               /* odd numbers lo .. Qx[qi] */
            if (Qx[qi] < lo) lim = (u64)-1;
            for (; i <= lim && lim != (u64)-1; i++) count += s[i];
            Qpi[qi++] = count;
        }
        for (; i < SEG; i++) count += s[i];
    }
    free(s);
    /* pi values of each family, in k order */
    u64 *A = malloc(8 * nq), *B = malloc(8 * nq); u64 na = 0, nb = 0;
    for (int f = 0; f < 2; f++) for (u64 k = 1; ; k++) {
        u64 x = F(f ? fb : fa, k); if (x > Xmax) break;
        u64 lo = 0, hi = nu - 1; while (lo < hi) { u64 mid = (lo + hi) / 2; if (Qx[mid] < x) lo = mid + 1; else hi = mid; }
        u64 v = Qpi[lo]; if (v > N) break;
        if (f) B[nb++] = v; else A[na++] = v;
    }
    fprintf(stderr, "[%s] pi at %llu points up to %llu in %lds; |A| = %llu, |B| = %llu\n", argv[1], (unsigned long long)nu,
            (unsigned long long)Xmax, (long)(time(0) - t0), (unsigned long long)na, (unsigned long long)nb);
    if (argc > 3) { for (u64 i = 0; i < 12 && i < na; i++) fprintf(stderr, "%llu ", (unsigned long long)A[i]); fprintf(stderr, "| "); for (u64 i = 0; i < 12 && i < nb; i++) fprintf(stderr, "%llu ", (unsigned long long)B[i]); fprintf(stderr, "\n"); }
    uint8_t *cnt = calloc(N + 1, 1);
    #pragma omp parallel for schedule(dynamic, 64)
    for (u64 i = 0; i < na; i++)
        for (u64 j = 0; j < nb; j++) {                 /* B is increasing in m (pi of an increasing sequence) */
            u64 v = A[i] + B[j]; if (v > N) break;
            uint8_t old = __atomic_load_n(&cnt[v], __ATOMIC_RELAXED);
            while (old < 2 && !__atomic_compare_exchange_n(&cnt[v], &old, old + 1, 1, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) ;
        }
    u64 z = 0, o = 0;
    for (u64 n = 1; n <= N; n++) if (cnt[n] < 2) { if (cnt[n]) o++; else z++; printf("a(n) = %d: n = %llu\n", cnt[n], (unsigned long long)n); }
    printf("[%s] n in [1, %llu]: %llu with a(n) = 0, %llu with a(n) = 1; %lds\n", argv[1], (unsigned long long)N,
           (unsigned long long)z, (unsigned long long)o, (long)(time(0) - t0));
    return 0;
}
