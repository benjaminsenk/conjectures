/*
 * Chapter 9: conjectures of the form  n = c1*u^e1 + c2*v^e2 + c3*w^e3 + B^k  (u, v >= 0, w >= w0, k >= 0)
 * from OEIS A280153 (Zhi-Wei Sun, 2016):
 *   (i)   x^3 + 2y^3 + z^2 + 4^k, x >= 1          -> every n > 1
 *   (ii)  x^2 + 2y^2 + z^3 + 8^k                  -> every n >= 1
 *   (iii) a x^3 + b y^2 + c z^2 + 4^k (b <= c)    -> every n >= 1  iff (a,b,c) is one of 15 listed triples
 * Dense part D = {c1 u^e1 + c2 v^e2} is a bitset; sparse part S = {c3 w^e3 + B^k}.
 *
 * Usage: ./forms c1 e1 c2 e2 c3 e3 w0 B FROM LIMIT [maxprint]
 *   reports every n in [FROM, LIMIT] that is not representable (stops printing after maxprint, default 50)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <omp.h>
typedef uint64_t u64;
static u64 pw(u64 b, int e) { u64 r = 1; while (e--) r *= b; return r; }
static int cmpu(const void *a, const void *b) { u64 x = *(u64 *)a, y = *(u64 *)b; return x < y ? -1 : x > y; }
int main(int argc, char **argv) {
    if (argc < 11) { fprintf(stderr, "usage: %s c1 e1 c2 e2 c3 e3 w0 B FROM LIMIT [maxprint]\n", argv[0]); return 1; }
    u64 c1 = atoll(argv[1]), c2 = atoll(argv[3]), c3 = atoll(argv[5]), w0 = atoll(argv[7]), Bs = atoll(argv[8]);
    int e1 = atoi(argv[2]), e2 = atoi(argv[4]), e3 = atoi(argv[6]);
    u64 from = strtoull(argv[9], 0, 10), L = strtoull(argv[10], 0, 10);
    long maxprint = argc > 11 ? atol(argv[11]) : 50;
    u64 *D = calloc(L / 64 + 1, 8); if (!D) { fprintf(stderr, "out of memory\n"); return 1; }
    time_t t0 = time(0);
    u64 umax = 0; while (c1 * pw(umax + 1, e1) <= L) umax++;
    #pragma omp parallel for schedule(dynamic, 64)
    for (u64 u = 0; u <= umax; u++) {
        u64 a = c1 * pw(u, e1);
        for (u64 v = 0; ; v++) { u64 s = a + c2 * pw(v, e2); if (s > L) break; __atomic_fetch_or(&D[s >> 6], 1ULL << (s & 63), __ATOMIC_RELAXED); }
    }
    u64 *S = malloc(sizeof(u64) * 4000000); long ns = 0;
    for (u64 w = w0; c3 * pw(w, e3) <= L; w++) for (u64 t = 1; c3 * pw(w, e3) + t <= L; t *= Bs) { S[ns++] = c3 * pw(w, e3) + t; if (Bs == 1) break; }
    qsort(S, ns, 8, cmpu);
    fprintf(stderr, "dense part built in %lds, |S| = %ld\n", (long)(time(0) - t0), ns);
    u64 nf = 0, hard = 0, hardn = 0; long printed = 0;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nf)
    for (u64 n = from; n <= L; n++) {
        long j; int ok = 0;
        for (j = 0; j < ns && S[j] <= n; j++) { u64 r = n - S[j]; if (D[r >> 6] >> (r & 63) & 1) { ok = 1; break; } }
        if (!ok) {
            nf++;
            #pragma omp critical
            { if (printed++ < maxprint) { printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)n); fflush(stdout); } }
        } else if ((u64)j + 1 > hard) {
            #pragma omp critical
            if ((u64)j + 1 > hard) { hard = j + 1; hardn = n; }
        }
    }
    printf("[%llu*u^%d + %llu*v^%d + %llu*w^%d (w>=%llu) + %llu^k] n in [%llu, %llu]: %llu not representable; hardest n = %llu (needed %llu of %ld); %lds\n",
           (unsigned long long)c1, e1, (unsigned long long)c2, e2, (unsigned long long)c3, e3, (unsigned long long)w0, (unsigned long long)Bs,
           (unsigned long long)from, (unsigned long long)L, (unsigned long long)nf, (unsigned long long)hardn, (unsigned long long)hard, ns, (long)(time(0) - t0));
    return 0;
}
