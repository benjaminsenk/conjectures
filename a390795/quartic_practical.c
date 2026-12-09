/*
 * OEIS A390795 (Zhi-Wei Sun, Nov 2025):
 *   Conjecture: every natural number n can be written as
 *       ((p-1)/2)^4 + x^2 + 2*y^2 + 3*z^2,
 *   where p is 1 or an odd prime, and x, y, z lie in M = {m >= 0 : 2m is practical}
 *   (m = 0 included, as the OEIS data a(0) = 1 shows).
 *   Verified by the author for n <= 2*10^5.
 *
 * Usage:
 *   ./quartic_practical count LIMIT    exact a(n) for n <= LIMIT
 *   ./quartic_practical search LIMIT   report every n <= LIMIT with no representation
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

/* practical-number test via Stewart/Sierpinski criterion */
static int is_practical(uint64_t n) {
    if (n == 1) return 1;
    if (n & 1) return 0;
    uint64_t sigma = 1;                  /* sigma of the part factored so far */
    for (uint64_t p = 2; p * p <= n; p++) {
        if (n % p) continue;
        if (p > sigma + 1) return 0;
        uint64_t pk = 1, s = 1;
        while (n % p == 0) { n /= p; pk *= p; s += pk; }
        sigma *= s;
    }
    if (n > 1 && n > sigma + 1) return 0;
    return 1;
}

static uint64_t *M, *T; static long nM, nT;

static void build_sets(uint64_t limit) {
    uint64_t r = (uint64_t)sqrtl((long double)limit) + 2;
    M = malloc((r + 1) * sizeof *M); nM = 0;
    for (uint64_t m = 0; m <= r; m++)
        if (m == 0 || is_practical(2 * m)) M[nM++] = m;
    uint64_t q = (uint64_t)powl((long double)limit, 0.25L) + 2;   /* t <= limit^(1/4) */
    uint64_t plim = 2 * q + 1;
    char *comp = calloc(plim + 1, 1);
    T = malloc((q + 2) * sizeof *T); nT = 0;
    T[nT++] = 0;                                                  /* p = 1 */
    for (uint64_t p = 2; p <= plim; p++) {
        if (comp[p]) continue;
        for (uint64_t s = p * p; s <= plim; s += p) comp[s] = 1;
        if (p > 2 && (p - 1) / 2 <= q) T[nT++] = (p - 1) / 2;
    }
    free(comp);
}

static inline uint64_t p4(uint64_t t) { return t * t * t * t; }

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s count|search LIMIT\n", argv[0]); return 1; }
    uint64_t limit = strtoull(argv[2], 0, 10);
    build_sets(limit);
    fprintf(stderr, "|M ∩ [0,sqrt N]| = %ld, |T| = %ld\n", nM, nT);

    if (!strcmp(argv[1], "count")) {
        long *a = calloc(limit + 1, sizeof *a);
        for (long it = 0; it < nT && p4(T[it]) <= limit; it++)
          for (long iz = 0; iz < nM && p4(T[it]) + 3*M[iz]*M[iz] <= limit; iz++)
            for (long iy = 0; iy < nM; iy++) {
              uint64_t s = p4(T[it]) + 3*M[iz]*M[iz] + 2*M[iy]*M[iy];
              if (s > limit) break;
              for (long ix = 0; ix < nM && s + M[ix]*M[ix] <= limit; ix++) a[s + M[ix]*M[ix]]++;
            }
        for (uint64_t n = 0; n <= limit; n++) printf("%llu %ld\n", (unsigned long long)n, a[n]);
        return 0;
    }

    uint64_t *Q = calloc(limit / 64 + 1, 8);           /* Q = {x^2 + 2y^2 : x,y in M} */
    if (!Q) { fprintf(stderr, "out of memory\n"); return 1; }
    for (long iy = 0; iy < nM && 2*M[iy]*M[iy] <= limit; iy++)
        for (long ix = 0; ix < nM; ix++) {
            uint64_t v = 2*M[iy]*M[iy] + M[ix]*M[ix];
            if (v > limit) break;
            Q[v >> 6] |= 1ULL << (v & 63);
        }
    fprintf(stderr, "bitset built\n");

    time_t t0 = time(0);
    uint64_t nfail = 0, maxtries = 0, argmax = 0;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nfail)
    for (uint64_t n = 0; n <= limit; n++) {
        uint64_t tries = 0; int ok = 0;
        for (long iz = 0; iz < nM && !ok; iz++) {
            uint64_t z3 = 3*M[iz]*M[iz];
            if (z3 > n) break;
            for (long it = 0; it < nT; it++) {
                uint64_t s = z3 + p4(T[it]);
                if (s > n) break;
                uint64_t r = n - s; tries++;
                if (Q[r >> 6] >> (r & 63) & 1) { ok = 1; break; }
            }
        }
        if (!ok) {
            nfail++;
            #pragma omp critical
            { printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)n); fflush(stdout); }
        }
        if (tries > maxtries) {
            #pragma omp critical
            if (tries > maxtries) { maxtries = tries; argmax = n; }
        }
    }
    printf("checked n in [0, %llu]: %llu counterexamples; hardest n = %llu (%llu tries); %lds\n",
           (unsigned long long)limit, (unsigned long long)nfail,
           (unsigned long long)argmax, (unsigned long long)maxtries, (long)(time(0) - t0));
    return 0;
}
