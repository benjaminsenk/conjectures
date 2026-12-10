/*
 * "n = x + y with f(x, y) prime" conjectures of Zhi-Wei Sun (2013), none with a stated verification bound.
 *
 *  mode  OEIS          statement (x, y > 0 unless stated)                        claimed for
 *  w1    A231561 (i)   n = x + y, x <= y, 2^x * y + 1 prime                      n > 1
 *  w2    A231561 (i)   n = x + y, 2^x * y^2 + 1 prime                            n > 1
 *  w3    A231561 (ii)  n = x + y, 2^x * y - 1 prime                              n > 2
 *  w4    A231561 (ii)  n = x + y, 2^x * y^2 - 1 prime                            n > 2
 *  p1    A233204 (i)   n = k + m, k < m, 2^k * prime(m) + 3 prime                n > 3
 *  p2    A233204 (i)   n = k + m, k <= m, 2^k * prime(m) - 3 prime               n > 2
 *  f1    A231555 (i)   n = x + y, x(x+1) + F(y) prime                            n > 1
 *  f2    A231555 (i)   n = x + y, x + F(y) prime                                 n > 1
 *  f3    A231555 (ii)  n = x + y, x(x+1)/2 + F(y) prime                          all n except 1, 7, 55
 *  f4    A231555 (ii)  n = x + y, x^2 + F(y) prime                               all n except 1, 10, 13, 20, 255
 * F(y) = Fibonacci numbers.  For each n the program tries the exponential variable (x, k or y) from 1 upward
 * and tests the value with deterministic 64-bit Miller-Rabin.  If every value that fits in 64 bits fails, n is
 * printed as HARD and finished with big integers by bigcheck.py.
 * Usage: ./witness MODE N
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
    static const u64 sp[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
    if (n < 2) return 0;
    for (int i = 0; i < 15; i++) { if (n == sp[i]) return 1; if (n % sp[i] == 0) return 0; }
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
static uint32_t *PR; static u64 nPR;                   /* PR[m] = prime(m), m >= 1 */
static u64 FIB[100]; static int nFIB;

static int bits128(u128 x) { int k = 0; while (x) { k++; x >>= 1; } return k; }
/* base * 2^a if it is below 2^64 (returns 1 and sets *out), else 0 */
static int shl64(u128 base, u64 a, u128 *out) { if (a >= 64 || bits128(base) + (int)a > 64) return 0; *out = base << a; return 1; }

/* 1 = witness found, 0 = none exists, 2 = none among 64-bit values (needs big integers) */
static int witness(int mode, u64 n) {
    int big = 0;
    for (u64 a = 1; a < n; a++) {
        u64 b = n - a; u128 v = 0;
        if ((mode == 1 || mode == 6) && a > b) break;              /* x <= y  /  k <= m */
        if (mode == 5 && a >= b) break;                             /* k < m */
        switch (mode) {
        case 1: if (!shl64(b, a, &v)) { big = 1; continue; } v += 1; break;
        case 2: if (!shl64((u128)b * b, a, &v)) { big = 1; continue; } v += 1; break;
        case 3: if (!shl64(b, a, &v)) { big = 1; continue; } v -= 1; break;
        case 4: if (!shl64((u128)b * b, a, &v)) { big = 1; continue; } v -= 1; break;
        case 5: if (!shl64(PR[b], a, &v)) { big = 1; continue; } v += 3; break;
        case 6: if (!shl64(PR[b], a, &v)) { big = 1; continue; } if (v < 3) continue; v -= 3; break;
        default: {                                       /* f-modes: a = y (Fibonacci index), b = x */
            if (a >= (u64)nFIB) { big = 1; continue; }
            u128 x = b, base = mode == 7 ? x * (x + 1) : mode == 8 ? x : mode == 9 ? x * (x + 1) / 2 : x * x;
            v = base + FIB[a]; break; }
        }
        if (v >> 64) { big = 1; continue; }
        if (is_prime((u64)v)) return 1;
    }
    return big ? 2 : 0;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s w1|w2|w3|w4|p1|p2|f1|f2|f3|f4 N\n", argv[0]); return 1; }
    const char *ms[] = {"", "w1", "w2", "w3", "w4", "p1", "p2", "f1", "f2", "f3", "f4"};
    int mode = 0; for (int i = 1; i <= 10; i++) if (!strcmp(argv[1], ms[i])) mode = i;
    if (!mode) { fprintf(stderr, "unknown mode\n"); return 1; }
    u64 N = strtoull(argv[2], 0, 10);
    { u64 a = 0, b = 1; FIB[0] = 0; nFIB = 1; while (nFIB < 93) { u64 c = a + b; a = b; b = c; FIB[nFIB++] = a; } }  /* FIB[y] = F(y) */
    if (mode == 5 || mode == 6) {                       /* prime(m) for m <= N */
        u64 lim = (u64)(N * (log((double)N + 3) + log(log((double)N + 3))) + 100);
        uint8_t *c = calloc(lim + 1, 1); PR = malloc(sizeof(uint32_t) * (N + 2)); nPR = 1;
        for (u64 i = 2; i <= lim && nPR <= N; i++) { if (c[i]) continue; PR[nPR++] = (uint32_t)i; if (i * i <= lim) for (u64 j = i * i; j <= lim; j += i) c[j] = 1; }
        free(c);
    }
    u64 n0 = (mode == 5) ? 4 : (mode == 3 || mode == 4 || mode == 6) ? 3 : (mode >= 9) ? 1 : 2;
    time_t t0 = time(0); u64 nfail = 0, nhard = 0;
    #pragma omp parallel for schedule(dynamic, 4096) reduction(+:nfail, nhard)
    for (u64 n = n0; n <= N; n++) {
        int r = witness(mode, n);
        if (r == 1) continue;
        #pragma omp critical
        { printf("%s: n = %llu\n", r == 2 ? "HARD" : "NO WITNESS", (unsigned long long)n); fflush(stdout); }
        if (r == 2) nhard++; else nfail++;
    }
    printf("[%s] n in [%llu, %llu]: %llu with no witness at all, %llu HARD (need big integers); %lds\n", argv[1],
           (unsigned long long)n0, (unsigned long long)N, (unsigned long long)nfail, (unsigned long long)nhard, (long)(time(0) - t0));
    return 0;
}
