/*
 * Chapter 3: bitset searches (same method as chapter 2's sparse_sums.c).
 *
 * Modes (B = base set stored as a bitset, X = small set tried for each n):
 *   q33   A308934 Conj. 1:  B = {x^2 + 2y^2},  X = {s^2 + t^2 : s >= t, both of the form 2^a 3^b}     n > 1
 *   q35   A308934 Conj. 2:  B = {x^2 + 2y^2},  X = {s^2 + t^2 : s = 2^a 3^b, t = 2^c 5^d}           n > 1
 *   r449  A275471:          B = {4^k (1 + x^2 + y^2) : x <= y, x == y (mod 2)} = {4^k (1 + 2(u^2+v^2))},
 *                           X = {z^2}; conjectured: every n >= 1 except n = 449
 * All variables are nonnegative integers.
 * Usage: ./sums3 MODE LIMIT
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
static uint64_t sq(uint64_t a)   { return a * a; }
static uint64_t sq2(uint64_t a)  { return 2 * a * a; }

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

static uint64_t *X; static long nX, capX; static int start_override;
static int cmpu(const void *a, const void *b) { uint64_t x = *(uint64_t *)a, y = *(uint64_t *)b; return x < y ? -1 : x > y; }
static void addXbig(uint64_t v) { if (nX == capX) { capX = capX ? 2 * capX : 4096; X = realloc(X, capX * sizeof *X); } X[nX++] = v; }
static void finishX(void) {
    qsort(X, nX, sizeof *X, cmpu);
    long k = 0; for (long i = 0; i < nX; i++) if (!k || X[i] != X[k - 1]) X[k++] = X[i];
    nX = k;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s q33|q35|r449 LIMIT\n", argv[0]); return 1; }
    const char *mode = argv[1]; LIM = strtoull(argv[2], 0, 10);
    B = calloc(LIM / 64 + 1, 8);
    if (!B) { fprintf(stderr, "out of memory\n"); return 1; }
    time_t t0 = time(0);
    int p11 = 0;
    if (!strcmp(mode, "q33") || !strcmp(mode, "q35")) {
        build_pair_set(sq, sq2, 0);
        uint64_t S3[4096], S5[4096]; int n3 = 0, n5 = 0;
        for (uint64_t p = 1; p * p <= LIM; p *= 2) for (uint64_t q = p; q * q <= LIM; q *= 3) S3[n3++] = q;
        for (uint64_t p = 1; p * p <= LIM; p *= 2) for (uint64_t q = p; q * q <= LIM; q *= 5) S5[n5++] = q;
        int q35 = !strcmp(mode, "q35");
        for (int i = 0; i < n3; i++)
            for (int j = 0; j < (q35 ? n5 : n3); j++) {
                uint64_t s1 = S3[i], t = q35 ? S5[j] : S3[j];
                if (!q35 && t > s1) continue;
                if (s1 * s1 + t * t <= LIM) addXbig(s1 * s1 + t * t);
            }
    } else if (!strcmp(mode, "r449")) {
        start_override = 1;
        uint64_t half = (LIM - 1) / 2;                 /* 1 + 2s <= LIM */
        uint64_t umax = 0; while ((umax + 1) * (umax + 1) <= half) umax++;
        #pragma omp parallel for schedule(dynamic, 64)
        for (uint64_t u = 0; u <= umax; u++)
            for (uint64_t v = u; ; v++) {
                uint64_t s2 = u * u + v * v; if (s2 > half) break;
                for (uint64_t t = 1 + 2 * s2; t <= LIM; t *= 4) setb(t);
            }
        for (uint64_t z = 0; z * z <= LIM; z++) addXbig(z * z);
    } else { fprintf(stderr, "unknown mode\n"); return 1; }
    finishX();
    fprintf(stderr, "[%s] base set built in %lds, |X| = %ld\n", mode, (long)(time(0) - t0), nX);

    t0 = time(0);
    uint64_t start = p11 ? 1 : (start_override ? 1 : 2), step = p11 ? 2 : 1, nfail = 0, hard = 0, hardn = 0;
    uint64_t count = (LIM - start) / step + 1;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nfail)
    for (uint64_t i = 0; i < count; i++) {
        uint64_t n = start + i * step;
        int ok = 0, t = 0;
        for (long j = 0; j < nX && X[j] < n + (p11 ? 0 : 1); j++) {   /* p11: p >= 7 > 0, so x < N */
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
    printf(p11 ? "[%s] checked odd N up to %llu: %llu without representation; hardest represented N = %llu (needed %llu of %ld X-values); %lds\n"
                : "[%s] checked up to %llu: %llu without representation; hardest represented n = %llu (needed %llu of %ld X-values); %lds\n",
           mode, (unsigned long long)LIM, (unsigned long long)nfail, (unsigned long long)hardn,
           (unsigned long long)hard, nX, (long)(time(0) - t0));
    return 0;
}
