/*
 * A351617 (Zhi-Wei Sun, 2022): every n > 0 is c^w + x^2 + 2y^2 + 3z^2 + xyz (w,x,y,z >= 0) for c = 11 (part i)
 * and for each c in {3, 4, 5, 7, 8} (part ii).  Verified by Sun for n <= 3*10^5.
 *
 * Enumerates S = {x^2 + 2y^2 + 3z^2 + xyz} <= N into a bitset (same as chapter 3's A352286 code), then for
 * each c reports every n <= N such that n - c^w is in S for no w.
 * Usage: ./xyzpow N
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <omp.h>
typedef uint64_t u64;
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s N\n", argv[0]); return 1; }
    u64 N = strtoull(argv[1], 0, 10);
    u64 *S = calloc(N / 64 + 2, 8); if (!S) { fprintf(stderr, "out of memory\n"); return 1; }
    time_t t0 = time(0);
    u64 zmax = 0; while (3 * (zmax + 1) * (zmax + 1) <= N) zmax++;
    #pragma omp parallel for schedule(dynamic, 1)
    for (u64 z = 0; z <= zmax; z++)
        for (u64 y = 0; 2 * y * y + 3 * z * z <= N; y++)
            for (u64 x = 0; ; x++) {
                u64 v = x * x + 2 * y * y + 3 * z * z + x * y * z;
                if (v > N) break;
                __atomic_fetch_or(&S[v >> 6], 1ULL << (v & 63), __ATOMIC_RELAXED);
            }
    fprintf(stderr, "S built to %llu in %lds\n", (unsigned long long)N, (long)(time(0) - t0));
    #define INS(m) (S[(m) >> 6] >> ((m) & 63) & 1)
    u64 notS = 0; for (u64 m = 0; m <= N; m++) notS += !INS(m);
    printf("numbers <= %llu not in S: %llu (%.4f%%)\n", (unsigned long long)N, (unsigned long long)notS, 100.0 * notS / (N + 1));
    int C[] = {11, 3, 4, 5, 7, 8};
    for (int ci = 0; ci < 6; ci++) {
        u64 c = C[ci], P[64]; int np = 0;
        for (u64 p = 1; p <= N; p *= c) P[np++] = p;
        u64 nf = 0, hard = 0, hardn = 0;
        #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nf)
        for (u64 n = 1; n <= N; n++) {
            int ok = 0, t = 0;
            for (int i = 0; i < np && P[i] <= n; i++) { t++; if (INS(n - P[i])) { ok = 1; break; } }
            if (!ok) {
                nf++;
                #pragma omp critical
                { printf("c = %llu: NO REPRESENTATION: n = %llu\n", (unsigned long long)c, (unsigned long long)n); fflush(stdout); }
            } else if ((u64)t > hard) {
                #pragma omp critical
                if ((u64)t > hard) { hard = t; hardn = n; }
            }
        }
        printf("[c = %llu] n in [1, %llu]: %llu without representation; hardest n = %llu (needed w up to %llu)\n",
               (unsigned long long)c, (unsigned long long)N, (unsigned long long)nf, (unsigned long long)hardn, (unsigned long long)hard - 1);
        fflush(stdout);
    }
    fprintf(stderr, "total %lds\n", (long)(time(0) - t0));
    return 0;
}
