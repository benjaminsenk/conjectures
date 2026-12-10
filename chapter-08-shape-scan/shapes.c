/*
 * Chapter 8: open Sun conjectures of the shape (dense part B) + (sparse part X).
 * n is representable iff (target - x) is in B for some x in X.  B is a bitset, X a sorted list.
 *
 *  mode   OEIS           target m(n)   B                                   X
 *  pi1    A262976 (i)    n, n >= 1     y^2 + pi(z^2), y >= 0, z >= 1       2^x, x >= 0
 *  pi2    A262976 (ii)   n, n >= 1     pi(y^2) + pi(z^2), y, z >= 1        2^x, x >= 0
 *  phi    A262985        n, n >= 4     phi(y^2) + z(z+1)/2, y, z >= 1      2^x, x >= 1
 *  k5z    A275675        n, n >= 1     4^k (1 + x^2 + y^2)                 5 z^2
 *  k5x    A275676 (i)    n, n >= 1     4^k (1 + 5x^2 + y^2), x <= y        z^2
 *  q4a    A282426 (i)    n, n >= 1     4y^2 + z^2                          x^4 + 3^k, 0 <= k <= 4
 *  q4b    A282426 (ii)   n, n >= 1     y^2 + z^2                           x^4 + 2^k, 0 <= k <= 5
 *  q4c    A282426 (iii)  n, n >= 1     y^3 + z^2                           4x^4 + 3^k
 *  s12    A308661 C1     12n+5, n >= 0 c^2 + d^2                           (2^a 5^b)^2, a >= 1
 *  s24    A308661 C2     24n+10, n >= 0 a^2 + b^2                          (2^c 3^d)^2, d >= 1
 * pi(m) = number of primes <= m; phi = Euler's totient; all variables are integers >= 0 unless stated.
 *
 * Usage: ./shapes MODE L      (B and X built up to L; every n whose target m(n) <= L is checked)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

typedef uint64_t u64;
static u64 *B, L;
static inline void setb(u64 v) { __atomic_fetch_or(&B[v >> 6], 1ULL << (v & 63), __ATOMIC_RELAXED); }
static inline int getb(u64 v) { return B[v >> 6] >> (v & 63) & 1; }
typedef struct { u64 *v; long n, cap; } vec;
static void push(vec *a, u64 x) { if (a->n == a->cap) { a->cap = a->cap ? 2 * a->cap : 1024; a->v = realloc(a->v, a->cap * 8); } a->v[a->n++] = x; }
static int cmpu(const void *a, const void *b) { u64 x = *(u64 *)a, y = *(u64 *)b; return x < y ? -1 : x > y; }
static void sortu(vec *a) {
    qsort(a->v, a->n, 8, cmpu);
    long k = 0; for (long i = 0; i < a->n; i++) if (!k || a->v[i] != a->v[k - 1]) a->v[k++] = a->v[i];
    a->n = k;
}
/* all sums P[i] + Q[j] <= L (both sorted ascending) into B; sym: only j >= i */
static void pairs(vec *P, vec *Q, int sym) {
    #pragma omp parallel for schedule(dynamic, 64)
    for (long i = 0; i < P->n; i++)
        for (long j = sym ? i : 0; j < Q->n; j++) { u64 v = P->v[i] + Q->v[j]; if (v > L) break; setb(v); }
}
static u64 isqrt_(u64 x) { u64 r = (u64)sqrtl((long double)x); while (r * r > x) r--; while ((r + 1) * (r + 1) <= x) r++; return r; }

/* pi(z^2) for z = 1.. while pi(z^2) <= L, via a segmented sieve over consecutive squares */
static void pi_of_squares(vec *out) {
    u64 zmax = 2; { long double x = 4; while (1) { long double pi = x / (logl(x) - 1.1L); if (pi > 1.05L * L) break; x *= 1.02L; } zmax = (u64)sqrtl(x) + 2; }
    u64 top = zmax * zmax, r = isqrt_(top) + 1;
    char *c = calloc(r + 1, 1); vec P = {0};
    for (u64 p = 2; p <= r; p++) if (!c[p]) { push(&P, p); for (u64 q = p * p; q <= r; q += p) c[q] = 1; }
    free(c);
    u64 *cnt = calloc(zmax + 1, 8);                       /* cnt[z] = #primes in ((z-1)^2, z^2] */
    const u64 CH = 256;
    #pragma omp parallel
    {
        uint8_t *s = malloc(1 << 25);
        #pragma omp for schedule(dynamic, 1)
        for (u64 z0 = 1; z0 <= zmax; z0 += CH) {
            u64 z1 = z0 + CH - 1; if (z1 > zmax) z1 = zmax;
            u64 lo = (z0 - 1) * (z0 - 1) + 1, hi = z1 * z1;
            for (u64 a = lo; a <= hi; a += (1 << 25)) {
                u64 b = a + (1 << 25) - 1; if (b > hi) b = hi;
                memset(s, 1, b - a + 1);
                for (u64 i = a; i <= b && i < 2; i++) s[i - a] = 0;
                for (long k = 0; k < P.n && P.v[k] * P.v[k] <= b; k++) {
                    u64 p = P.v[k], st = (a + p - 1) / p * p; if (st < p * p) st = p * p;
                    for (u64 q = st; q <= b; q += p) s[q - a] = 0;
                }
                u64 z = z0; while (z * z < a) z++;
                for (u64 i = a; i <= b; i++) { while (z * z < i) z++; if (s[i - a]) cnt[z]++; }
            }
        }
        free(s);
    }
    u64 acc = 0;
    for (u64 z = 1; z <= zmax; z++) { acc += cnt[z]; if (acc > L) break; push(out, acc); }
    free(cnt); free(P.v);
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s MODE L\n", argv[0]); return 1; }
    const char *m = argv[1]; L = strtoull(argv[2], 0, 10);
    B = calloc(L / 64 + 1, 8); if (!B) { fprintf(stderr, "out of memory\n"); return 1; }
    vec X = {0}, P = {0}, Q = {0};
    u64 mul = 1, add = 0, n0 = 1;                         /* target m(n) = mul*n + add, n >= n0 */
    time_t t0 = time(0);
    u64 r = isqrt_(L);
    if (!strcmp(m, "pi1") || !strcmp(m, "pi2")) {
        pi_of_squares(&Q);
        fprintf(stderr, "pi(z^2) <= L for z = 1..%ld (pi(%ld^2) = %llu), %lds\n", Q.n, Q.n, (unsigned long long)Q.v[Q.n - 1], (long)(time(0) - t0));
        fprintf(stderr, "pi(z^2), z = 1..12:"); for (int i = 0; i < 12 && i < Q.n; i++) fprintf(stderr, " %llu", (unsigned long long)Q.v[i]); fprintf(stderr, "\n");
        if (!strcmp(m, "pi1")) { for (u64 y = 0; y <= r; y++) push(&P, y * y); pairs(&P, &Q, 0); }
        else pairs(&Q, &Q, 1);
        for (u64 x = 1; x <= L; x *= 2) push(&X, x);
    } else if (!strcmp(m, "phi")) {
        u64 ymax = 3 * r + 10;                                 /* y*phi(y) <= L needs y up to ~2.3 sqrt(L) */ u64 *ph = malloc((ymax + 1) * 8);
        for (u64 i = 0; i <= ymax; i++) ph[i] = i;
        for (u64 p = 2; p <= ymax; p++) if (ph[p] == p) for (u64 q = p; q <= ymax; q += p) ph[q] -= ph[q] / p;
        for (u64 y = 1; y <= ymax; y++) if (y * ph[y] <= L) push(&P, y * ph[y]);
        sortu(&P);
        for (u64 z = 1; z * (z + 1) / 2 <= L; z++) push(&Q, z * (z + 1) / 2);
        pairs(&P, &Q, 0); free(ph);
        for (u64 x = 2; x <= L; x *= 2) push(&X, x);
        n0 = 4;
    } else if (!strcmp(m, "k5z") || !strcmp(m, "k5x")) {
        int five = !strcmp(m, "k5x");
        #pragma omp parallel for schedule(dynamic, 64)
        for (u64 x = 0; x <= r; x++)
            for (u64 y = x; ; y++) {
                u64 v = (five ? 5 * x * x : x * x) + y * y + 1; if (v > L) break;
                for (u64 t = v; t <= L; t *= 4) setb(t);
            }
        if (five) for (u64 z = 0; z <= r; z++) push(&X, z * z);
        else for (u64 z = 0; 5 * z * z <= L; z++) push(&X, 5 * z * z);
    } else if (!strcmp(m, "q4a") || !strcmp(m, "q4b")) {
        int a = !strcmp(m, "q4a");
        for (u64 y = 0; y <= r; y++) { push(&P, (a ? 4 : 1) * y * y); push(&Q, y * y); }
        sortu(&P); pairs(&P, &Q, 0);
        for (u64 x = 0; x * x * x * x <= L; x++) for (u64 k = 0, t = 1; k <= (u64)(a ? 4 : 5); k++, t *= (a ? 3 : 2)) if (x * x * x * x + t <= L) push(&X, x * x * x * x + t);
    } else if (!strcmp(m, "q4c")) {
        for (u64 y = 0; y * y * y <= L; y++) push(&P, y * y * y);
        for (u64 z = 0; z <= r; z++) push(&Q, z * z);
        pairs(&P, &Q, 0);
        for (u64 x = 0; 4 * x * x * x * x <= L; x++) for (u64 t = 1; 4 * x * x * x * x + t <= L; t *= 3) push(&X, 4 * x * x * x * x + t);
    } else if (!strcmp(m, "s12") || !strcmp(m, "s24")) {
        for (u64 y = 0; y <= r; y++) push(&P, y * y);
        pairs(&P, &P, 1);
        int s12 = !strcmp(m, "s12");
        for (u64 a = s12 ? 2 : 1; a <= r; a *= 2) for (u64 b = s12 ? a : 3 * a; b <= r; b *= (s12 ? 5 : 3)) push(&X, b * b);
        mul = s12 ? 12 : 24; add = s12 ? 5 : 10; n0 = 0;
    } else { fprintf(stderr, "unknown mode\n"); return 1; }
    sortu(&X);
    fprintf(stderr, "[%s] B built in %lds; |X| = %ld\n", m, (long)(time(0) - t0), X.n);

    t0 = time(0);
    u64 nmax = (L - add) / mul, nf = 0, hard = 0, hardn = 0;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nf)
    for (u64 n = n0; n <= nmax; n++) {
        u64 t = mul * n + add; long j; int ok = 0;
        for (j = 0; j < X.n && X.v[j] <= t; j++) if (getb(t - X.v[j])) { ok = 1; break; }
        if (!ok) {
            nf++;
            #pragma omp critical
            { printf("NO REPRESENTATION: n = %llu (m = %llu)\n", (unsigned long long)n, (unsigned long long)t); fflush(stdout); }
        } else if ((u64)j + 1 > hard) {
            #pragma omp critical
            if ((u64)j + 1 > hard) { hard = j + 1; hardn = n; }
        }
    }
    printf("[%s] n in [%llu, %llu] (targets up to %llu): %llu without representation; hardest n = %llu (needed %llu of %ld X-values); %lds\n",
           m, (unsigned long long)n0, (unsigned long long)nmax, (unsigned long long)(mul * nmax + add), (unsigned long long)nf,
           (unsigned long long)hardn, (unsigned long long)hard, X.n, (long)(time(0) - t0));
    return 0;
}
