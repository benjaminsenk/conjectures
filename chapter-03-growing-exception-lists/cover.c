/*
 * A231577 covering search.  For n = x + y, f(x) = 2^x + y(y+1)/2.
 * For an odd prime p, 2^x mod p has period d_p = ord_p(2) and y(y+1)/2 mod p has period p in y,
 * so "p divides f(x)" depends only on x mod p*d_p.  Parity kills every x with y == 0 or 3 (mod 4).
 * If, for some n, every x >= 1 is killed by a finite set of primes (and f(x) never equals the prime
 * itself), then n is a counterexample to Sun's conjecture, proved by a covering system.
 *
 * This program sieves x = 1..XMAX with all primes <= PMAX and reports, for each n in [FROM, TO],
 * the first x that survives (could be prime).  n with no survivor up to XMAX are printed as CANDIDATE.
 *
 * Usage: ./cover FROM TO XMAX PMAX
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <omp.h>

int main(int argc, char **argv) {
    if (argc < 5) { fprintf(stderr, "usage: %s FROM TO XMAX PMAX\n", argv[0]); return 1; }
    uint64_t from = strtoull(argv[1], 0, 10), to = strtoull(argv[2], 0, 10);
    int XMAX = atoi(argv[3]), PMAX = atoi(argv[4]);
    int P[2000], D[2000], np = 0;
    unsigned short *pw[2000], *tm[2000];
    for (int p = 3; p <= PMAX; p += 2) {
        int pr = 1; for (int q = 3; q * q <= p; q += 2) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        int d = 1, v = 2; while (v != 1) { v = v * 2 % p; d++; }
        P[np] = p; D[np] = d;
        pw[np] = malloc(d * sizeof(unsigned short)); v = 1;
        for (int i = 0; i < d; i++) { pw[np][i] = v; v = v * 2 % p; }      /* pw[x mod d] = 2^x mod p */
        tm[np] = malloc(p * sizeof(unsigned short));
        for (int y = 0; y < p; y++) tm[np][y] = (uint64_t)y * (y + 1) / 2 % p; /* T(y) mod p */
        np++;
    }
    uint64_t worst = 0, worstn = 0, ncand = 0;
    #pragma omp parallel for schedule(dynamic, 4096) reduction(+:ncand)
    for (uint64_t n = from; n <= to; n++) {
        int found = 0;
        for (int x = 1; x <= XMAX && (uint64_t)x < n; x++) {
            uint64_t y = n - x;
            if ((y & 3) == 0 || (y & 3) == 3) continue;
            int killed = 0;
            for (int i = 0; i < np; i++) {
                int p = P[i];
                if ((pw[i][x % D[i]] + tm[i][y % p]) % p == 0) {
                    /* f(x) == p itself would be prime, not killed; only possible when f is tiny */
                    if (x < 40 && ((uint64_t)1 << x) + (y * (y + 1) / 2) == (uint64_t)p) continue;
                    killed = 1; break;
                }
            }
            if (!killed) {
                found = 1;
                if ((uint64_t)x > worst) {
                    #pragma omp critical
                    if ((uint64_t)x > worst) { worst = x; worstn = n; }
                }
                break;
            }
        }
        if (!found && n > (uint64_t)XMAX + 1) {
            ncand++;
            #pragma omp critical
            { printf("CANDIDATE: n = %llu (no survivor x <= %d with primes <= %d)\n",
                     (unsigned long long)n, XMAX, PMAX); fflush(stdout); }
        }
    }
    printf("[cover] n in [%llu, %llu], x <= %d, primes <= %d: %llu candidates; latest first survivor x = %llu at n = %llu\n",
           (unsigned long long)from, (unsigned long long)to, XMAX, PMAX, (unsigned long long)ncand,
           (unsigned long long)worst, (unsigned long long)worstn);
    return 0;
}
