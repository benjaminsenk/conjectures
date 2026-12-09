/*
 * OEIS A387991 (Zhi-Wei Sun, Oct 2025):
 *   Conjecture: every integer n >= 3070 can be written as
 *       i*p_i + j*p_j + k*p_k + m*p_m      (1 <= i <= j <= k <= m),
 *   where p_t is the t-th prime.  Verified by the author for n <= 2*10^5.
 *
 * Usage:
 *   ./four_kpk count LIMIT     exact representation counts a(n) for n <= LIMIT
 *   ./four_kpk search LIMIT    report every n in [3070, LIMIT] with NO representation
 *
 * Search method: precompute a bitset P2 of all sums s_a + s_b (s_t = t*p_t).
 * For each n, try n - s_m - s_k for descending m >= k until the remainder lies in P2.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <omp.h>

static uint64_t *S; static long K;           /* S[0..K-1] = t*p_t <= LIMIT */

static void build_terms(uint64_t limit) {
    uint64_t plim = 1000;
    for (;;) {
        char *comp = calloc(plim + 1, 1);
        long cnt = 0, cap = 1024; S = malloc(cap * sizeof *S);
        int enough = 0;
        for (uint64_t p = 2; p <= plim; p++) {
            if (comp[p]) continue;
            for (uint64_t q = p * p; q <= plim; q += p) comp[q] = 1;
            cnt++;
            if ((uint64_t)cnt * p > limit) { enough = 1; break; }
            if (cnt > cap) { cap *= 2; S = realloc(S, cap * sizeof *S); }
            S[cnt - 1] = (uint64_t)cnt * p;
        }
        free(comp);
        if (enough) { K = cnt - 1; return; }
        free(S); plim *= 4;
    }
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s count|search LIMIT\n", argv[0]); return 1; }
    uint64_t limit = strtoull(argv[2], 0, 10);
    build_terms(limit);
    fprintf(stderr, "terms t*p_t <= %llu: %ld (largest %llu)\n",
            (unsigned long long)limit, K, (unsigned long long)S[K - 1]);

    if (!strcmp(argv[1], "count")) {    /* enumerate all sorted quadruples once */
        long *a = calloc(limit + 1, sizeof *a);
        for (long m = 0; m < K; m++)
            for (long k = 0; k <= m && S[m] + S[k] <= limit; k++)
                for (long j = 0; j <= k && S[m] + S[k] + S[j] <= limit; j++)
                    for (long i = 0; i <= j && S[m] + S[k] + S[j] + S[i] <= limit; i++)
                        a[S[m] + S[k] + S[j] + S[i]]++;
        for (uint64_t n = 1; n <= limit; n++) printf("%llu %ld\n", (unsigned long long)n, a[n]);
        return 0;
    }

    /* bitset of pair sums */
    uint64_t words = limit / 64 + 1;
    uint64_t *P2 = calloc(words, 8);
    if (!P2) { fprintf(stderr, "out of memory\n"); return 1; }
    for (long a = 0; a < K; a++)
        for (long b = 0; b <= a && S[a] + S[b] <= limit; b++) {
            uint64_t v = S[a] + S[b]; P2[v >> 6] |= 1ULL << (v & 63);
        }
    fprintf(stderr, "pair bitset built\n");

    time_t t0 = time(0);
    uint64_t start = 3070, nfail = 0, maxtries = 0, argmax = 0;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nfail)
    for (uint64_t n = start; n <= limit; n++) {
        /* top index with S[m] <= n */
        long lo = 0, hi = K - 1;
        while (lo < hi) { long mid = (lo + hi + 1) / 2; if (S[mid] <= n) lo = mid; else hi = mid - 1; }
        uint64_t tries = 0; int ok = 0;
        for (long m = lo; m >= 0 && !ok; m--)
        {
            uint64_t rest = n - S[m];            /* largest k <= m with S[k] <= rest */
            long a = 0, b = m;
            if (S[0] > rest) continue;
            while (a < b) { long mid = (a + b + 1) / 2; if (S[mid] <= rest) a = mid; else b = mid - 1; }
            for (long k = a; k >= 0; k--) {
                uint64_t r = n - S[m] - S[k]; tries++;
                if (P2[r >> 6] >> (r & 63) & 1) { ok = 1; break; }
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
    printf("checked n in [%llu, %llu]: %llu counterexamples; hardest n = %llu (%llu tries); %lds\n",
           (unsigned long long)start, (unsigned long long)limit, (unsigned long long)nfail,
           (unsigned long long)argmax, (unsigned long long)maxtries, (long)(time(0) - t0));
    return 0;
}
