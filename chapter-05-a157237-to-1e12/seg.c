/*
 * Segmented counterexample search for Sun's 2009 conjectures
 *   A157237: every odd N > 30 except 35, 41, 47, 101, 167, 2021, 119171 is p + 2^x + 11*2^y,
 *            p prime == 1 (mod 6), x, y >= 1                                  (mode p11)
 *   A157225: the twin with 7*2^y and p == 5 (mod 6); already disproved           (mode p7, control)
 *
 * For each odd N in [FROM, TO], try the values s = 2^x + K*2^y in increasing order and stop at the first
 * one with N - s prime and == r (mod 6). Primality of N - s comes from a segmented sieve of
 * [L - D, L + W) when s <= D, and otherwise from deterministic 64-bit Miller-Rabin.
 *
 * Usage: ./seg p11|p7 FROM TO        prints every odd N with no representation, then a summary
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

typedef uint64_t u64; typedef unsigned __int128 u128;

static inline u64 mulmod(u64 a, u64 b, u64 m) { return (u128)a * b % m; }
static u64 powmod(u64 a, u64 e, u64 m) { u64 r = 1; a %= m; while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; } return r; }
static int is_prime(u64 n) {
    static const u64 sp[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; i++) { if (n == sp[i]) return 1; if (n % sp[i] == 0) return 0; }
    u64 d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
    static const u64 B[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (int i = 0; i < 7; i++) {
        u64 a = B[i] % n; if (!a) continue;
        u64 x = powmod(a, d, n); if (x == 1 || x == n - 1) continue;
        int ok = 0; for (int r = 1; r < s; r++) { x = mulmod(x, x, n); if (x == n - 1) { ok = 1; break; } }
        if (!ok) return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s p11|p7 FROM TO\n", argv[0]); return 1; }
    int p11 = !strcmp(argv[1], "p11");
    u64 K = p11 ? 11 : 7, R6 = p11 ? 1 : 5;
    u64 from = strtoull(argv[2], 0, 10) | 1, to = strtoull(argv[3], 0, 10);
    /* sparse values s = 2^x + K*2^y, x,y >= 1, sorted */
    u64 S[8192]; int nS = 0;
    for (u64 a = 2; a <= to; a *= 2) for (u64 b = 2 * K; a + b <= to; b *= 2) S[nS++] = a + b;
    for (int i = 1; i < nS; i++) { u64 v = S[i]; int j = i - 1; while (j >= 0 && S[j] > v) { S[j + 1] = S[j]; j--; } S[j + 1] = v; }
    { int k = 0; for (int i = 0; i < nS; i++) if (!k || S[i] != S[k - 1]) S[k++] = S[i]; nS = k; }   /* e.g. 2 + 7*4 = 16 + 7*2 */
    /* for odd N, keep only the s with N - s == R6 (mod 6); the list depends on N mod 6 (1, 3 or 5) */
    u64 *Sr[6]; int nSr[6] = {0};
    for (int rN = 1; rN < 6; rN += 2) {
        Sr[rN] = malloc(nS * 8);
        for (int i = 0; i < nS; i++) if ((rN + 6 - S[i] % 6) % 6 == R6) Sr[rN][nSr[rN]++] = S[i];
    }
    /* base primes up to sqrt(TO) */
    u64 r = (u64)sqrtl((long double)to) + 2;
    char *c = calloc(r + 1, 1); u64 *P = malloc((r + 1) * 8); long np = 0;
    for (u64 p = 2; p <= r; p++) if (!c[p]) { P[np++] = p; for (u64 q = p * p; q <= r; q += p) c[q] = 1; }
    free(c);

    const u64 W = 1ULL << 23, D = 1ULL << 21;               /* window and sieve look-back (cache-sized) */
    u64 nwin = (to - from) / W + 1, nfail = 0, hard = 0, hardN = 0, mr_calls = 0;
    time_t t0 = time(0);
    #pragma omp parallel reduction(+:nfail, mr_calls)
    {
        uint64_t *sv = malloc(((W + D) / 2 / 64 + 2) * 8);   /* bit i <-> base + 2i */
        #pragma omp for schedule(dynamic, 1)
        for (u64 w = 0; w < nwin; w++) {
            u64 L = from + w * W, H = L + W - 1; if (H > to) H = to;
            u64 base = L > D ? ((L - D) | 1) : 1;              /* odd only: sv[i] <-> base + 2i */
            u64 len = (H - base) / 2 + 1;
            memset(sv, 0xff, (len / 64 + 1) * 8);
            if (base == 1) sv[0] &= ~1ULL;                     /* 1 is not prime */
            for (long k = 1; k < np && P[k] * P[k] <= H; k++) {  /* odd primes */
                u64 p = P[k], st = (base + p - 1) / p * p; if (st < p * p) st = p * p;
                if (!(st & 1)) st += p;
                for (u64 q = st; q <= H; q += 2 * p) { u64 i = (q - base) >> 1; sv[i >> 6] &= ~(1ULL << (i & 63)); }
            }
            for (u64 N = L; N <= H; N += 2) {
                int ok = 0, t = 0;
                const u64 *SS = Sr[N % 6]; int ns = nSr[N % 6];
                for (int j = 0; j < ns && SS[j] < N; j++) {
                    u64 m = N - SS[j]; t++;
                    if (m >= base) { u64 i = (m - base) >> 1; if (sv[i >> 6] >> (i & 63) & 1) { ok = 1; break; } }
                    else { mr_calls++; if (is_prime(m)) { ok = 1; break; } }
                }
                if (!ok) {
                    nfail++;
                    #pragma omp critical
                    { printf("NO REPRESENTATION: N = %llu (n = %llu)\n", (unsigned long long)N, (unsigned long long)(N + 1) / 2); fflush(stdout); }
                } else if ((u64)t > hard) {
                    #pragma omp critical
                    if ((u64)t > hard) { hard = t; hardN = N; }
                }
            }
            if (w % 4096 == 4095) {
                #pragma omp critical
                { fprintf(stderr, "progress: window %llu/%llu, %lds\n", (unsigned long long)w + 1, (unsigned long long)nwin, (long)(time(0) - t0)); }
            }
        }
        free(sv);
    }
    printf("[%s] odd N in [%llu, %llu]: %llu without representation; hardest N = %llu (needed %llu of the %d values with the right residue mod 6, out of %d); "
           "%llu Miller-Rabin calls; %lds\n", argv[1], (unsigned long long)from, (unsigned long long)to,
           (unsigned long long)nfail, (unsigned long long)hardN, (unsigned long long)hard, nSr[hardN % 6], nS,
           (unsigned long long)mr_calls, (long)(time(0) - t0));
    return 0;
}
