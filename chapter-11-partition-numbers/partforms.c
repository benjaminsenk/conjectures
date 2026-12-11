/*
 * Chapter 11: n = (dense binary part B) + (one partition-type number), existence only.
 *   sq_q   A280386        B = x^2 + y^2                        X = strict partition numbers q(k) (A000009)
 *   oct_q  A280472        B = x(3x-2) + y(3y+2)               X = q(k)
 *   pent_p A280455        B = x(3x-1)/2 + y(3y+1)/2           X = p(z), z >= 1 (A000041)
 *   tri_p  A280455 (note) B = x(x+1)/2 + y(y+1)/2             X = p(z), z >= 0
 * All for every n >= 1; variables are nonnegative integers.  Usage: ./partforms MODE LIMIT
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 *B, L;
static void pairs(u64 (*f)(u64), u64 (*g)(u64)) {
    u64 amax = 0; while (f(amax + 1) <= L) amax++;
    #pragma omp parallel for schedule(dynamic, 64)
    for (u64 a = 0; a <= amax; a++) { u64 fa = f(a);
        for (u64 b = 0; ; b++) { u64 v = fa + g(b); if (v > L) break; __atomic_fetch_or(&B[v >> 6], 1ULL << (v & 63), __ATOMIC_RELAXED); } }
}
static u64 sq(u64 x) { return x * x; }
static u64 o1(u64 x) { return x * (3 * x - 2); }
static u64 o2(u64 x) { return x * (3 * x + 2); }
static u64 p1(u64 x) { return x * (3 * x - 1) / 2; }
static u64 p2(u64 x) { return x * (3 * x + 1) / 2; }
static u64 tr(u64 x) { return x * (x + 1) / 2; }
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s sq_q|oct_q|pent_p|tri_p LIMIT\n", argv[0]); return 1; }
    const char *m = argv[1]; L = strtoull(argv[2], 0, 10);
    B = calloc(L / 64 + 1, 8); if (!B) { fprintf(stderr, "out of memory\n"); return 1; }
    time_t t0 = time(0);
    /* partition numbers p(k) and strict partition numbers q(k), k = 0..K, exact while <= L */
    int K = 2000; u128 *P = calloc(K + 1, 16), *Q = calloc(K + 1, 16);
    P[0] = Q[0] = 1;
    for (int k = 1; k <= K; k++) for (int n = k; n <= K; n++) { P[n] += P[n - k]; if (P[n] > (u128)L * 4) P[n] = (u128)L * 4; }
    for (int k = 1; k <= K; k++) for (int n = K; n >= k; n--) { Q[n] += Q[n - k]; if (Q[n] > (u128)L * 4) Q[n] = (u128)L * 4; }
    u64 X[4096]; int nx = 0;
    int usep = !strcmp(m, "pent_p") || !strcmp(m, "tri_p"), z0 = !strcmp(m, "pent_p") ? 1 : 0;
    for (int k = z0; k <= K; k++) { u128 v = usep ? P[k] : Q[k]; if (v > L) break; if (!nx || X[nx - 1] != (u64)v) X[nx++] = (u64)v; }
    if (!strcmp(m, "sq_q")) pairs(sq, sq); else if (!strcmp(m, "oct_q")) pairs(o1, o2);
    else if (!strcmp(m, "pent_p")) pairs(p1, p2); else if (!strcmp(m, "tri_p")) pairs(tr, tr);
    else { fprintf(stderr, "unknown mode\n"); return 1; }
    fprintf(stderr, "[%s] B built in %lds; %d sparse values (largest %llu)\n", m, (long)(time(0) - t0), nx, (unsigned long long)X[nx - 1]);
    u64 nf = 0, hard = 0, hardn = 0;
    #pragma omp parallel for schedule(dynamic, 1 << 16) reduction(+:nf)
    for (u64 n = 1; n <= L; n++) {
        int j, ok = 0;
        for (j = 0; j < nx && X[j] <= n; j++) { u64 r = n - X[j]; if (B[r >> 6] >> (r & 63) & 1) { ok = 1; break; } }
        if (!ok) { nf++;
            #pragma omp critical
            { printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)n); fflush(stdout); } }
        else if ((u64)j + 1 > hard) {
            #pragma omp critical
            if ((u64)j + 1 > hard) { hard = j + 1; hardn = n; } }
    }
    printf("[%s] n in [1, %llu]: %llu not representable; hardest n = %llu (needed %llu of %d); %lds\n", m, (unsigned long long)L,
           (unsigned long long)nf, (unsigned long long)hardn, (unsigned long long)hard, nx, (long)(time(0) - t0));
    return 0;
}
