/*
 * Chapter 3: direct (per-n) searches.
 *
 * mode xyz   A352286 Conj. 1: n = w + x^2 + 2y^2 + 3z^2 + xyz (w in {0,1}, x,y,z >= 0) fails only for
 *            n = 106, 744, 5469, 331269.  Equivalently: for every other n, n or n-1 lies in
 *            S = {x^2 + 2y^2 + 3z^2 + xyz}.  For fixed (y,z), m in S needs
 *            x^2 + (yz) x + (2y^2 + 3z^2 - m) = 0 to have a root x >= 0, i.e. the discriminant
 *            D = (yz)^2 - 4(2y^2 + 3z^2 - m) is a perfect square with sqrt(D) >= yz and sqrt(D) == yz (mod 2).
 * mode pow2  A231577: every n > 1 is x + y (x, y > 0) with 2^x + y(y+1)/2 prime.
 *            Witnesses with x <= 62 are found here (deterministic 64-bit Miller-Rabin); any n with no such
 *            witness is printed as "HARD" and finished by bigcheck.py with big integers.
 *
 * mode xyzbits  A352286 again, faster: enumerate every (x,y,z) with value <= TO into a bitset of S, then
 *            report n with neither n nor n-1 in S.  (FROM is ignored.)
 *
 * Usage: ./direct xyz|xyzbits|pow2 FROM TO
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

typedef unsigned __int128 u128;

/* ---------- A352286 ---------- */
static inline int is_square(uint64_t d, uint64_t *r) {
    uint64_t s = (uint64_t)sqrtl((long double)d);
    while (s * s > d) s--;
    while ((s + 1) * (s + 1) <= d) s++;
    *r = s; return s * s == d;
}
/* is m = x^2 + 2y^2 + 3z^2 + xyz ?  Tries at most `cap` (y,z) pairs (cap = 0: no limit).
   Returns 1 = yes, 0 = no (full scan), 2 = gave up at the cap. */
static int in_S(uint64_t m, uint64_t *work, uint64_t cap) {
    uint64_t w = 0;
    for (uint64_t z = 0; 3 * z * z <= m; z++)
        for (uint64_t y = 0; 2 * y * y + 3 * z * z <= m; y++) {
            uint64_t c = m - 2 * y * y - 3 * z * z;      /* x^2 + (yz) x = c */
            uint64_t b = y * z, r; w++;
            if (cap && w > cap) { *work += w; return 2; }
            u128 D = (u128)b * b + 4 * (u128)c;
            if (D >> 64) { fprintf(stderr, "overflow\n"); exit(2); }
            if (is_square((uint64_t)D, &r) && r >= b && ((r - b) & 1) == 0) { *work += w; return 1; }
        }
    *work += w; return 0;
}

/* ---------- A231577 ---------- */
static inline uint64_t mulmod(uint64_t a, uint64_t b, uint64_t m) { return (u128)a * b % m; }
static uint64_t powmod(uint64_t a, uint64_t e, uint64_t m) {
    uint64_t r = 1; a %= m;
    while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; }
    return r;
}
static const uint32_t SP[] = {3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
static int is_prime(uint64_t n) {                    /* deterministic for n < 2^64 */
    if (n < 2) return 0;
    if (!(n & 1)) return n == 2;
    for (int i = 0; i < 24; i++) { if (n == SP[i]) return 1; if (n % SP[i] == 0) return 0; }
    uint64_t d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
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
static int64_t pow2_witness(uint64_t n) {            /* smallest x <= 62, -2 if none with x <= 62, -1 if none at all */
    for (uint64_t x = 1; x < n; x++) {
        uint64_t y = n - x;
        if ((y & 3) == 0 || (y & 3) == 3) continue;  /* T(y) even -> 2^x + T(y) even */
        if (x >= 63) return -2;                      /* needs big integers: deferred to bigcheck.py */
        u128 v = ((u128)1 << x) + (u128)y * (y + 1) / 2;
        if (v >> 64) { fprintf(stderr, "overflow at n=%llu\n", (unsigned long long)n); exit(2); }
        if (is_prime((uint64_t)v)) return (int64_t)x;
    }
    return -1;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s xyz|pow2 FROM TO\n", argv[0]); return 1; }
    int xyz = !strcmp(argv[1], "xyz");
    if (!strcmp(argv[1], "xyzbits")) {
        uint64_t N = strtoull(argv[3], 0, 10);
        uint64_t *S = calloc(N / 64 + 2, 8);
        if (!S) { fprintf(stderr, "out of memory\n"); return 1; }
        time_t t0 = time(0);
        uint64_t zmax = 0; while (3 * (zmax + 1) * (zmax + 1) <= N) zmax++;
        #pragma omp parallel for schedule(dynamic, 1)
        for (uint64_t z = 0; z <= zmax; z++)
            for (uint64_t y = 0; 2 * y * y + 3 * z * z <= N; y++)
                for (uint64_t x = 0; ; x++) {
                    uint64_t v = x * x + 2 * y * y + 3 * z * z + x * y * z;
                    if (v > N) break;
                    __atomic_fetch_or(&S[v >> 6], 1ULL << (v & 63), __ATOMIC_RELAXED);
                }
        fprintf(stderr, "S built up to %llu in %lds\n", (unsigned long long)N, (long)(time(0) - t0));
        uint64_t nz = 0;
        #define INS(m) (S[(m) >> 6] >> ((m) & 63) & 1)
        for (uint64_t n = 1; n <= N; n++)
            if (!INS(n) && !INS(n - 1)) { nz++; printf("a(n) = 0: n = %llu\n", (unsigned long long)n); }
        printf("[A352286] checked n in [1, %llu]: %llu with a(n) = 0; %lds\n",
               (unsigned long long)N, (unsigned long long)nz, (long)(time(0) - t0));
        return 0;
    }
    uint64_t from = strtoull(argv[2], 0, 10), to = strtoull(argv[3], 0, 10);
    time_t t0 = time(0);
    uint64_t nfail = 0, worst = 0, argworst = 0;

    if (xyz) {
        /* S-membership computed once per m in blocks; n fails iff neither n nor n-1 is in S */
        const uint64_t BLK = 1 << 20;
        if (from < 1) from = 1;
        uint64_t nblk = (to - from) / BLK + 1;
        #pragma omp parallel for schedule(dynamic, 1) reduction(+:nfail)
        for (uint64_t bi = 0; bi < nblk; bi++) {
            uint64_t lo = from + bi * BLK, hi = lo + BLK - 1; if (hi > to) hi = to;
            char *in = malloc(hi - lo + 2);
            uint64_t lw = 0, lwn = 0;
            for (uint64_t m = lo - 1; m <= hi; m++) {
                uint64_t w = 0; in[m - (lo - 1)] = (char)in_S(m, &w, 4096);
                if (in[m - (lo - 1)] == 1 && w > lw) { lw = w; lwn = m; }
            }
            for (uint64_t n = lo; n <= hi; n++) {
                char *a = &in[n - lo + 1], *b = &in[n - lo];
                if (*a == 1 || *b == 1) continue;
                uint64_t w = 0;                          /* both capped or absent: settle with full scans */
                if (*a == 2) *a = (char)in_S(n, &w, 0);
                if (*a != 1 && *b == 2) *b = (char)in_S(n - 1, &w, 0);
                if (*a != 1 && *b != 1) {
                    nfail++;
                    #pragma omp critical
                    { printf("a(n) = 0: n = %llu\n", (unsigned long long)n); fflush(stdout); }
                }
            }
            #pragma omp critical
            if (lw > worst) { worst = lw; argworst = lwn; }
            free(in);
        }
        printf("[A352286] checked n in [%llu, %llu]: %llu with a(n) = 0; most (y,z) pairs needed for a member of S: %llu at m = %llu; %lds\n",
               (unsigned long long)from, (unsigned long long)to, (unsigned long long)nfail,
               (unsigned long long)worst, (unsigned long long)argworst, (long)(time(0) - t0));
    } else {
        if (from < 2) from = 2;
        #pragma omp parallel for schedule(dynamic, 4096) reduction(+:nfail)
        for (uint64_t n = from; n <= to; n++) {
            int64_t w = pow2_witness(n);
            if (w == -2) {
                #pragma omp critical
                { printf("HARD: n = %llu\n", (unsigned long long)n); fflush(stdout); }
            } else if (w < 0) {
                nfail++;
                #pragma omp critical
                { printf("COUNTEREXAMPLE: n = %llu\n", (unsigned long long)n); fflush(stdout); }
            } else if ((uint64_t)w > worst) {
                #pragma omp critical
                if ((uint64_t)w > worst) { worst = w; argworst = n; }
            }
        }
        printf("[A231577] checked n in [%llu, %llu]: %llu counterexamples; largest minimal x (<= 62) = %llu at n = %llu; %lds\n",
               (unsigned long long)from, (unsigned long long)to, (unsigned long long)nfail,
               (unsigned long long)worst, (unsigned long long)argworst, (long)(time(0) - t0));
    }
    return 0;
}
