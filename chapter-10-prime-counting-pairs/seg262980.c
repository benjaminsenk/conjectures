/*
 * OEIS A262980 (Zhi-Wei Sun, 2015): every n > 2 is p + 2^k + pi(2^m), p prime, k, m >= 0  (pi = prime-counting).
 * Verified by Sun for n <= 2*10^8.
 * Same segmented-sieve method as chapter 5: for each n, try s = 2^k + pi(2^m) in increasing order and stop at the
 * first s with n - s prime.  pi(2^m) values are taken from OEIS A007053 (exact values, m = 0..52).
 * Usage: ./seg262980 FROM TO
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
    if (argc < 3) { fprintf(stderr, "usage: %s FROM TO\n", argv[0]); return 1; }
    u64 from = strtoull(argv[1], 0, 10), to = strtoull(argv[2], 0, 10); if (from < 3) from = 3;
    static const u64 PI2[] = {0,1,2,4,6,11,18,31,54,97,172,309,564,1028,1900,3512,6542,12251,23000,43390,82025,155611,
        295947,564163,1077871,2063689,3957809,7603553,14630843,28192750,54400028,105097565,203280221,393615806,762939111,
        1480206279,2874398515ULL,5586502348ULL,10866266172ULL,21151907950ULL,41203088796ULL,80316571436ULL,156661034233ULL,
        305761713237ULL,597116381732ULL,1166746786182ULL,2280998753949ULL,4461632979717ULL,8731188863470ULL};  /* A007053 */
    u64 S[8192]; int nS = 0;
    for (u64 a = 1; a <= to; a *= 2) for (int m = 0; m < 49 && a + PI2[m] <= to; m++) S[nS++] = a + PI2[m];
    for (int i = 1; i < nS; i++) { u64 v = S[i]; int j = i - 1; while (j >= 0 && S[j] > v) { S[j + 1] = S[j]; j--; } S[j + 1] = v; }
    { int k = 0; for (int i = 0; i < nS; i++) if (!k || S[i] != S[k - 1]) S[k++] = S[i]; nS = k; }   /* e.g. 2 + 7*4 = 16 + 7*2 */
    /* base primes up to sqrt(TO) */
    u64 r = (u64)sqrtl((long double)to) + 2;
    char *c = calloc(r + 1, 1); u64 *P = malloc((r + 1) * 8); long np = 0;
    for (u64 p = 2; p <= r; p++) if (!c[p]) { P[np++] = p; for (u64 q = p * p; q <= r; q += p) c[q] = 1; }
    free(c);

    const u64 W = 1ULL << 24, D = 1ULL << 21;               /* window and sieve look-back (cache-sized) */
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
            for (u64 N = L; N <= H; N++) {
                int ok = 0, t = 0;
                for (int j = 0; j < nS && S[j] < N; j++) {
                    u64 m = N - S[j]; t++;
                    if (m == 2) { ok = 1; break; }
                    if (!(m & 1)) continue;
                    if (m >= base) { u64 i = (m - base) >> 1; if (sv[i >> 6] >> (i & 63) & 1) { ok = 1; break; } }
                    else { mr_calls++; if (is_prime(m)) { ok = 1; break; } }
                }
                if (!ok) {
                    nfail++;
                    #pragma omp critical
                    { printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)N); fflush(stdout); }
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
    printf("[A262980] n in [%llu, %llu]: %llu without representation; hardest n = %llu (needed %llu of %d values); "
           "%llu Miller-Rabin calls; %lds\n", (unsigned long long)from, (unsigned long long)to,
           (unsigned long long)nfail, (unsigned long long)hardN, (unsigned long long)hard, nS,
           (unsigned long long)mr_calls, (long)(time(0) - t0));
    return 0;
}
