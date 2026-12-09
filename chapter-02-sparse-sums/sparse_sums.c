/*
 * Counterexample search for "sparse sum" conjectures of Zhi-Wei Sun:
 *     n = (member of a dense-ish base set B) + (member of a tiny exponential set X).
 * Several close relatives of these have recently been disproved just beyond
 * their verification bounds (A303639 at n = 800322180, A303540 at n = 210107364447,
 * A157225 at n = 716993899).
 *
 * Modes (B = base set, X = exponential pair set):
 *   pent3  A303401  B = {a(3a-1)/2 + b(3b-1)/2},  X = {3^c + 3^d}          n > 1
 *   hexm2  A303432  B = {a(2a-1) + b(2b-1)},      X = {2^c + 2^d}          n > 1  (Conj. 1)
 *   hexp2  A303432  B = {a(2a+1) + b(2b+1)},      X = {2^c + 2^d}          n > 1  (Conj. 2)
 *   hexx2  A303432  B = {a(2a-1) + b(2b+1)},      X = {2^c + 2^d}          n > 1  (Conj. 3)
 *   cat    A303543  B = {a^2 + b^2},              X = {C(k) + C(m), k,m >= 1}  n > 1  (C = Catalan)
 *   p11    A157237  B = {primes p == 1 (mod 6)},  X = {2^x + 11*2^y, x,y >= 1}
 *                   tested on odd N = 2n-1; conjectured zeros: n < 16 or n in {18,21,24,51,84,1011,59586}
 *   p7     A157225  B = {primes p == 5 (mod 6)},  X = {2^x + 7*2^y, x,y >= 1}   (control: this twin conjecture
 *                   is already DISPROVED at n = 716993899, N = 1433987797; the search must find it)
 * All variables a,b,c,d,... are nonnegative integers.
 *
 * Usage: ./sparse_sums MODE LIMIT      (checks every n <= LIMIT; for p11, every odd N <= LIMIT)
 * Prints every n with no representation, then a summary line.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

static uint64_t *B, LIM;
static inline void setb(uint64_t v) { __atomic_fetch_or(&B[v >> 6], 1ULL << (v & 63), __ATOMIC_RELAXED); }
static inline int getb(uint64_t v) { return B[v >> 6] >> (v & 63) & 1; }

typedef uint64_t (*poly)(uint64_t);
static uint64_t pent(uint64_t a) { return a * (3 * a - 1) / 2; }     /* a = 0 gives 0 */
static uint64_t hexm(uint64_t a) { return a * (2 * a - 1); }
static uint64_t hexp(uint64_t a) { return a * (2 * a + 1); }
static uint64_t sq(uint64_t a)   { return a * a; }

static void build_pair_set(poly f, poly g, int symmetric) {
    uint64_t amax = 0; while (f(amax + 1) <= LIM) amax++;
    #pragma omp parallel for schedule(dynamic, 64)
    for (uint64_t a = 0; a <= amax; a++) {
        uint64_t fa = f(a);
        for (uint64_t b = symmetric ? a : 0; ; b++) {
            uint64_t v = fa + g(b);
            if (v > LIM) break;
            setb(v);
        }
    }
}

static void build_primes_mod6(int r6) {            /* segmented sieve of Eratosthenes */
    uint64_t r = (uint64_t)sqrtl((long double)LIM) + 2;
    char *c = calloc(r + 1, 1); uint64_t *P = malloc(sizeof(uint64_t) * (r + 1)); long np = 0;
    for (uint64_t p = 2; p <= r; p++) if (!c[p]) { P[np++] = p; for (uint64_t q = p * p; q <= r; q += p) c[q] = 1; }
    free(c);
    const uint64_t SEG = 1 << 22;
    #pragma omp parallel
    {
        char *s = malloc(SEG);
        #pragma omp for schedule(dynamic, 1)
        for (uint64_t lo = 0; lo <= LIM; lo += SEG) {
            uint64_t hi = lo + SEG - 1; if (hi > LIM) hi = LIM;
            memset(s, 1, hi - lo + 1);
            for (long i = 0; i < np && P[i] * P[i] <= hi; i++) {
                uint64_t p = P[i], st = (lo + p - 1) / p * p; if (st < p * p) st = p * p;
                for (uint64_t q = st; q <= hi; q += p) s[q - lo] = 0;
            }
            for (uint64_t v = lo; v <= hi; v++) if (s[v - lo] && v >= 2 && v % 6 == (uint64_t)r6) setb(v);
        }
        free(s);
    }
    free(P);
}

static uint64_t X[4096]; static int nX;
static int cmpu(const void *a, const void *b) { uint64_t x = *(uint64_t *)a, y = *(uint64_t *)b; return x < y ? -1 : x > y; }
static void addX(uint64_t v) { if (v <= LIM) X[nX++] = v; }
static void finishX(void) {
    qsort(X, nX, sizeof *X, cmpu);
    int k = 0; for (int i = 0; i < nX; i++) if (!k || X[i] != X[k - 1]) X[k++] = X[i];
    nX = k;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s pent3|hexm2|hexp2|hexx2|cat|p11|p7 LIMIT\n", argv[0]); return 1; }
    const char *mode = argv[1]; LIM = strtoull(argv[2], 0, 10);
    B = calloc(LIM / 64 + 1, 8);
    if (!B) { fprintf(stderr, "out of memory\n"); return 1; }
    time_t t0 = time(0);
    int p11 = 0;
    if (!strcmp(mode, "pent3") ) {
        build_pair_set(pent, pent, 1);
        for (uint64_t x = 1; x <= LIM; x *= 3) for (uint64_t y = x; y <= LIM; y *= 3) addX(x + y);
    } else if (!strncmp(mode, "hex", 3)) {
        if (!strcmp(mode, "hexm2")) build_pair_set(hexm, hexm, 1);
        else if (!strcmp(mode, "hexp2")) build_pair_set(hexp, hexp, 1);
        else if (!strcmp(mode, "hexx2")) build_pair_set(hexm, hexp, 0);
        else { fprintf(stderr, "unknown mode\n"); return 1; }
        for (uint64_t x = 1; x <= LIM; x *= 2) for (uint64_t y = x; y <= LIM; y *= 2) addX(x + y);
    } else if (!strcmp(mode, "cat")) {
        build_pair_set(sq, sq, 1);
        uint64_t C[64]; int nc = 0; C[0] = 1;                    /* C(0) = 1, C(k+1) = C(k)*2(2k+1)/(k+2) */
        for (uint64_t k = 0; C[k] <= LIM; k++) { C[k + 1] = C[k] * 2 * (2 * k + 1) / (k + 2); nc = k + 1; }
        for (int i = 1; i < nc; i++) for (int j = i; j < nc; j++) addX(C[i] + C[j]);
    } else if (!strcmp(mode, "p11")) {
        p11 = 1; build_primes_mod6(1);
        for (uint64_t x = 2; x <= LIM; x *= 2) for (uint64_t y = 22; x + y <= LIM; y *= 2) addX(x + y);
    } else if (!strcmp(mode, "p7")) {
        p11 = 1; build_primes_mod6(5);
        for (uint64_t x = 2; x <= LIM; x *= 2) for (uint64_t y = 14; x + y <= LIM; y *= 2) addX(x + y);
    } else { fprintf(stderr, "unknown mode\n"); return 1; }
    finishX();
    fprintf(stderr, "[%s] base set built in %lds, |X| = %d\n", mode, (long)(time(0) - t0), nX);

    t0 = time(0);
    uint64_t start = p11 ? 1 : 2, step = p11 ? 2 : 1, nfail = 0, hard = 0, hardn = 0;
    uint64_t count = (LIM - start) / step + 1;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nfail)
    for (uint64_t i = 0; i < count; i++) {
        uint64_t n = start + i * step;
        int ok = 0, t = 0;
        for (int j = 0; j < nX && X[j] < n + (p11 ? 0 : 1); j++) {   /* p11: p >= 7 > 0, so x < N */
            t++;
            if (getb(n - X[j])) { ok = 1; break; }
        }
        if (!ok) {
            nfail++;
            #pragma omp critical
            { if (p11) printf("NO REPRESENTATION: N = %llu (n = %llu)\n", (unsigned long long)n, (unsigned long long)(n + 1) / 2);
              else printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)n);
              fflush(stdout); }
        } else if ((uint64_t)t > hard) {
            #pragma omp critical
            if ((uint64_t)t > hard) { hard = t; hardn = n; }
        }
    }
    printf(p11 ? "[%s] checked odd N up to %llu: %llu without representation; hardest represented N = %llu (needed %llu of %d X-values); %lds\n"
                : "[%s] checked up to %llu: %llu without representation; hardest represented n = %llu (needed %llu of %d X-values); %lds\n",
           mode, (unsigned long long)LIM, (unsigned long long)nfail, (unsigned long long)hardn,
           (unsigned long long)hard, nX, (long)(time(0) - t0));
    return 0;
}
