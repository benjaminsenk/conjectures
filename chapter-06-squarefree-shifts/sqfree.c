/*
 * Chapter 6: "n minus a term of a fast-growing sequence is squarefree" conjectures of Zhi-Wei Sun.
 *   fibprod  A304689  #{k >= 0 : n - F(k)F(k+1) > 0 squarefree};  conj: a(n) > 0, a(n) = 1 only for
 *                     n = 1, 10, 90, 66690, 67452, 22756020
 *   klucas   A304945  #{k >= 0 : n - k*L(k) > 0 squarefree};      conj: a(n) > 0, a(n) = 1 only for 22 listed n <= 1860
 *   trib     A304943  #{positive tribonacci T : n - T odd squarefree > 0}; conj: a(n) > 0 (n > 1),
 *                     a(n) = 1 only for n = 2, 3, 4, 6, 10, 11, 13, 29, 76, 1332, 25249
 *   fourk    A304720  #{k >= 0 : n - (4^k - k) > 0 squarefree};   conj: a(n) > 0 (n > 1); verified to 2*10^10
 *
 * One bitset of squarefree numbers up to LIMIT is sieved, then all four are checked in one pass over n.
 * Prints every n with a(n) = 0, and with a(n) = 1 (except fourk, whose a(n) = 1 values are only counted).
 * Usage: ./sqfree LIMIT
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

typedef uint64_t u64;
static u64 *SF, N;
static inline int sqf(u64 m) { return SF[m >> 6] >> (m & 63) & 1; }

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s LIMIT\n", argv[0]); return 1; }
    N = strtoull(argv[1], 0, 10);
    time_t t0 = time(0);
    SF = malloc((N / 64 + 1) * 8); if (!SF) { fprintf(stderr, "out of memory\n"); return 1; }
    memset(SF, 0xff, (N / 64 + 1) * 8);
    SF[0] &= ~1ULL;                                              /* 0 is not squarefree */
    u64 r = (u64)sqrtl((long double)N) + 1;
    char *c = calloc(r + 1, 1);
    for (u64 p = 2; p <= r; p++) if (!c[p]) for (u64 q = p * p; q <= r; q += p) c[q] = 1;
    #pragma omp parallel for schedule(dynamic, 1)
    for (u64 p = 2; p <= r; p++) {
        if (c[p]) continue;
        for (u64 q = p * p; q <= N; q += p * p) __atomic_fetch_and(&SF[q >> 6], ~(1ULL << (q & 63)), __ATOMIC_RELAXED);
    }
    fprintf(stderr, "squarefree bitset to %llu built in %lds\n", (unsigned long long)N, (long)(time(0) - t0));

    /* term lists */
    u64 T[4][200]; int nt[4] = {0}; const char *nm[4] = {"A304689", "A304945", "A304943", "A304720"};
    { u64 a = 0, b = 1; for (;;) { u64 t = a * b; if (t > N) break; T[0][nt[0]++] = t; u64 s = a + b; a = b; b = s; } }       /* F(k)F(k+1) */
    { u64 a = 2, b = 1; for (u64 k = 0;; k++) { long double t = (long double)k * a; if (t > N) break; T[1][nt[1]++] = k * a; u64 s = a + b; a = b; b = s; } }
    { u64 x = 0, y = 0, z = 1; for (;;) { if (z > N) break; if (z > 0 && (!nt[2] || T[2][nt[2] - 1] != z)) T[2][nt[2]++] = z; u64 w = x + y + z; x = y; y = z; z = w; } }
    { for (u64 k = 0; k < 32; k++) { u64 t = (1ULL << (2 * k)) - k; if (t > N) break; T[3][nt[3]++] = t; } }
    for (int i = 0; i < 4; i++) fprintf(stderr, "%s: %d terms\n", nm[i], nt[i]);

    u64 zero[4] = {0}, one[4] = {0};
    const u64 BLK = 1 << 20; u64 nblk = N / BLK + 1;
    #pragma omp parallel for schedule(dynamic, 1)
    for (u64 b = 0; b < nblk; b++) {
        u64 lo = b * BLK + 1, hi = lo + BLK - 1; if (hi > N) hi = N;
        u64 z[4] = {0}, o[4] = {0};
        for (u64 n = lo; n <= hi; n++)
            for (int i = 0; i < 4; i++) {
                int s = 0;
                for (int j = 0; j < nt[i] && T[i][j] < n; j++) {
                    u64 m = n - T[i][j];
                    if (i == 2 && !(m & 1)) continue;             /* tribonacci: must be odd squarefree */
                    if (sqf(m) && ++s >= 2) break;
                }
                if (s < 2) {
                    if (s == 0) z[i]++; else o[i]++;
                    if (s == 0 || i != 3) {
                        #pragma omp critical
                        { printf("%s a(n) = %d: n = %llu\n", nm[i], s, (unsigned long long)n); fflush(stdout); }
                    }
                }
            }
        #pragma omp critical
        for (int i = 0; i < 4; i++) { zero[i] += z[i]; one[i] += o[i]; }
    }
    for (int i = 0; i < 4; i++)
        printf("[%s] n in [1, %llu]: %llu with a(n) = 0, %llu with a(n) = 1\n", nm[i], (unsigned long long)N,
               (unsigned long long)zero[i], (unsigned long long)one[i]);
    fprintf(stderr, "total %lds\n", (long)(time(0) - t0));
    return 0;
}
