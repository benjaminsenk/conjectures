/*
 * OEIS A211165 (Zhi-Wei Sun, 2012): number of ways to write n = p + q + F where
 *   p is a prime with p-1 and p+1 both practical,
 *   q is a prime with q+2 also prime (lesser twin prime),
 *   F is a Fibonacci number.
 * Conjecture: a(n) > 0 for all n > 5.  Verified by Sun for n <= 300000.
 *
 * Method: sieve primes and practical numbers (Stewart-Sierpinski criterion via a smallest-prime-factor sieve)
 * up to N+2, build the sumset {p + q} as a bitset by enumerating pairs, then test n - F for every Fibonacci F.
 * Usage: ./a211165 N [count]     ("count" prints a(n) for n = 1..N instead, for validation against OEIS)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <omp.h>
typedef uint64_t u64; typedef uint32_t u32;

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s N [count]\n", argv[0]); return 1; }
    u64 N = strtoull(argv[1], 0, 10); int countmode = argc > 2;
    u64 M = N + 3;
    time_t t0 = time(0);
    u32 *spf = calloc(M + 1, 4);                       /* smallest prime factor */
    for (u64 i = 2; i <= M; i++) if (!spf[i]) for (u64 j = i; j <= M; j += i) if (!spf[j]) spf[j] = i;
    /* practical: n = 1, or n even with p_{i+1} <= 1 + sigma(p_1^e_1 ... p_i^e_i) for each prime in increasing order */
    uint8_t *prac = calloc(M + 1, 1);
    #pragma omp parallel for schedule(dynamic, 1 << 16)
    for (u64 n = 1; n <= M; n++) {
        if (n == 1) { prac[n] = 1; continue; }
        if (n & 1) continue;
        u64 m = n, sigma = 1; int ok = 1;
        while (m > 1) {
            u64 p = spf[m];
            if (p > sigma + 1) { ok = 0; break; }
            u64 pk = 1, s = 1; while (m % p == 0) { m /= p; pk *= p; s += pk; }
            sigma *= s;
        }
        prac[n] = ok;
    }
    #define ISP(k) ((k) >= 2 && spf[k] == (k))
    u64 *P = malloc(8 * (M / 2 + 2)), *Q = malloc(8 * (M / 2 + 2)); long np = 0, nq = 0;
    for (u64 k = 2; k <= N; k++) if (ISP(k)) {
        if (prac[k - 1] && prac[k + 1]) P[np++] = k;
        if (ISP(k + 2)) Q[nq++] = k;
    }
    fprintf(stderr, "sieves done in %lds: |P| = %ld, |Q| = %ld\n", (long)(time(0) - t0), np, nq);
    u64 F[100]; int nf = 0; { u64 a = 0, b = 1; while (a <= N) { if (!nf || F[nf - 1] != a) F[nf++] = a; u64 c = a + b; a = b; b = c; } }

    if (countmode) {                                    /* exact a(n), small N only */
        long *cnt = calloc(N + 1, sizeof(long));
        for (long i = 0; i < np; i++) for (long j = 0; j < nq && P[i] + Q[j] <= N; j++)
            for (int f = 0; f < nf && P[i] + Q[j] + F[f] <= N; f++) cnt[P[i] + Q[j] + F[f]]++;
        for (u64 n = 1; n <= N; n++) printf("%ld%s", cnt[n], n < N ? "," : "\n");
        return 0;
    }
    u64 *B = calloc(N / 64 + 1, 8);
    #pragma omp parallel for schedule(dynamic, 256)
    for (long i = 0; i < np; i++) for (long j = 0; j < nq && P[i] + Q[j] <= N; j++) { u64 v = P[i] + Q[j]; __atomic_fetch_or(&B[v >> 6], 1ULL << (v & 63), __ATOMIC_RELAXED); }
    fprintf(stderr, "sumset built, %lds\n", (long)(time(0) - t0));
    u64 nfail = 0, hard = 0, hardn = 0;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nfail)
    for (u64 n = 6; n <= N; n++) {
        int ok = 0, t = 0;
        for (int f = 0; f < nf && F[f] <= n; f++) { t++; u64 r = n - F[f]; if (B[r >> 6] >> (r & 63) & 1) { ok = 1; break; } }
        if (!ok) {
            nfail++;
            #pragma omp critical
            { printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)n); fflush(stdout); }
        } else if ((u64)t > hard) {
            #pragma omp critical
            if ((u64)t > hard) { hard = t; hardn = n; }
        }
    }
    printf("[A211165] n in [6, %llu]: %llu not representable; hardest n = %llu (needed %llu of %d Fibonacci numbers); %lds\n",
           (unsigned long long)N, (unsigned long long)nfail, (unsigned long long)hardn, (unsigned long long)hard, nf, (long)(time(0) - t0));
    return 0;
}
