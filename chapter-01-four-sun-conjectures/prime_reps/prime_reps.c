/*
 * Two prime-representation conjectures of Zhi-Wei Sun (arXiv:1211.1588).
 *
 * mode "nk"  -- OEIS A185636: for every n > 1 there is k in {0,...,n-1}
 *               with n+k and n+k^2 both prime.  (OEIS: verified for n <= 10^8.)
 * mode "xy"  -- OEIS A232174 ($200 prize): every n > 1 is x+y (x,y > 0)
 *               with x+n*y and x^2+n*y^2 both prime.  (OEIS b-file: n <= 10^4.)
 *
 * Usage: ./prime_reps nk|xy FROM TO      prints counterexamples and a summary line
 *        ./prime_reps xycount TO         exact a(n) of A232174 for validation
 *        ./prime_reps nkcount TO         exact a(n) of A185636 for validation
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <omp.h>

typedef unsigned __int128 u128;

static inline uint64_t mulmod(uint64_t a, uint64_t b, uint64_t m) { return (u128)a * b % m; }
static uint64_t powmod(uint64_t a, uint64_t e, uint64_t m) {
    uint64_t r = 1; a %= m;
    while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; }
    return r;
}
static const uint32_t SP[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
/* deterministic Miller-Rabin for all 64-bit n */
static int is_prime(uint64_t n) {
    if (n < 2) return 0;
    for (int i = 0; i < 25; i++) { if (n == SP[i]) return 1; if (n % SP[i] == 0) return 0; }
    if (n < 10201) return 1;
    uint64_t d = n - 1; int s = 0;
    while (!(d & 1)) { d >>= 1; s++; }
    static const uint64_t B[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (int i = 0; i < 7; i++) {
        uint64_t a = B[i] % n; if (!a) continue;
        uint64_t x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        int ok = 0;
        for (int r = 1; r < s; r++) { x = mulmod(x, x, n); if (x == n - 1) { ok = 1; break; } }
        if (!ok) return 0;
    }
    return 1;
}

/* returns smallest witness k (>=0) or -1; *overflow set if a value exceeded 64 bits */
static int64_t nk_witness(uint64_t n) {
    if (is_prime(n)) return 0;
    for (uint64_t k = (n & 1) ? 2 : 1; k < n; k += 2) {
        if (!is_prime(n + k)) continue;
        u128 v = (u128)k * k + n;
        if (v >> 64) { fprintf(stderr, "overflow at n=%llu\n", (unsigned long long)n); exit(2); }
        if (is_prime((uint64_t)v)) return (int64_t)k;
    }
    return -1;
}

static int64_t xy_witness(uint64_t n) {              /* returns y or -1 */
    for (uint64_t y = 1; y < n; y++) {
        uint64_t x = n - y;
        u128 a = (u128)n * y + x, b = (u128)n * y * y + (u128)x * x;
        if ((a >> 64) || (b >> 64)) { fprintf(stderr, "overflow at n=%llu\n", (unsigned long long)n); exit(2); }
        if (is_prime((uint64_t)a) && is_prime((uint64_t)b)) return (int64_t)y;
    }
    return -1;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "see header for usage\n"); return 1; }
    if (!strcmp(argv[1], "xycount") || !strcmp(argv[1], "nkcount")) {
        uint64_t to = strtoull(argv[2], 0, 10);
        for (uint64_t n = 1; n <= to; n++) {
            long c = 0;
            if (argv[1][0] == 'x') {
                for (uint64_t y = 1; y < n; y++) { uint64_t x = n - y;
                    c += is_prime(x + n * y) && is_prime(x * x + n * y * y); }
            } else {
                for (uint64_t k = 0; k < n; k++) c += is_prime(n + k) && is_prime(n + k * k);
            }
            printf("%llu %ld\n", (unsigned long long)n, c);
        }
        return 0;
    }
    int mode_nk = !strcmp(argv[1], "nk");
    uint64_t from = strtoull(argv[2], 0, 10), to = strtoull(argv[3], 0, 10);
    if (from < 2) from = 2;
    time_t t0 = time(0);
    uint64_t nfail = 0; int64_t worst = 0; uint64_t argworst = 0;
    #pragma omp parallel for schedule(dynamic, 4096) reduction(+:nfail)
    for (uint64_t n = from; n <= to; n++) {
        int64_t w = mode_nk ? nk_witness(n) : xy_witness(n);
        if (w < 0) {
            nfail++;
            #pragma omp critical
            { printf("COUNTEREXAMPLE: n = %llu\n", (unsigned long long)n); fflush(stdout); }
        } else if (w > worst) {
            #pragma omp critical
            if (w > worst) { worst = w; argworst = n; }
        }
    }
    printf("%s: checked n in [%llu, %llu]: %llu counterexamples; largest minimal witness %s = %lld at n = %llu; %lds\n",
           mode_nk ? "A185636 (n+k, n+k^2)" : "A232174 (x+ny, x^2+ny^2)",
           (unsigned long long)from, (unsigned long long)to, (unsigned long long)nfail,
           mode_nk ? "k" : "y", (long long)worst, (unsigned long long)argworst, (long)(time(0) - t0));
    return 0;
}
