/*
 * Chapter 11, prime-type conjectures: n is representable iff  A*(n - s) + C  is prime for some s in a sparse set S.
 *   q6m   A229835 (i)   n = (p-1)/6 + q,  q a strict partition number  <=>  6(n - q) + 1 prime   (n > 1)
 *   q6p   A229835 (ii)  n = (p+1)/6 + q                                <=>  6(n - q) - 1 prime   (n > 1)
 *   pp    A202650 (i)   n = p + p(k) + p(m), 0 < k <= m               <=>  n - s prime, s = p(k)+p(m)   (n > 3)
 * For each window of n, the values A*(n - s) + C for s <= D are looked up in a segmented odd-only bit sieve; larger s use
 * deterministic 64-bit Miller-Rabin.  Usage: ./segp MODE FROM TO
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
    static const u64 sp[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return 0;
    for (int i = 0; i < 12; i++) { if (n == sp[i]) return 1; if (n % sp[i] == 0) return 0; }
    u64 d = n - 1; int s = 0; while (!(d & 1)) { d >>= 1; s++; }
    static const u64 B[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (int i = 0; i < 7; i++) { u64 a = B[i] % n; if (!a) continue; u64 x = powmod(a, d, n); if (x == 1 || x == n - 1) continue;
        int ok = 0; for (int r = 1; r < s; r++) { x = mulmod(x, x, n); if (x == n - 1) { ok = 1; break; } } if (!ok) return 0; }
    return 1;
}
static int cmpu(const void *a, const void *b) { u64 x = *(u64 *)a, y = *(u64 *)b; return x < y ? -1 : x > y; }
int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: %s q6m|q6p|pp FROM TO\n", argv[0]); return 1; }
    const char *m = argv[1]; u64 from = strtoull(argv[2], 0, 10), to = strtoull(argv[3], 0, 10);
    u64 A = 1; int64_t C = 0; u64 n0 = 4;
    if (!strcmp(m, "q6m")) { A = 6; C = 1; n0 = 2; } else if (!strcmp(m, "q6p")) { A = 6; C = -1; n0 = 2; } else if (strcmp(m, "pp")) { fprintf(stderr, "unknown mode\n"); return 1; }
    if (from < n0) from = n0;
    int K = 3000; u128 *P = calloc(K + 1, 16), *Q = calloc(K + 1, 16); P[0] = Q[0] = 1;
    for (int k = 1; k <= K; k++) for (int n = k; n <= K; n++) { P[n] += P[n - k]; if (P[n] > (u128)to * 4) P[n] = (u128)to * 4; }
    for (int k = 1; k <= K; k++) for (int n = K; n >= k; n--) { Q[n] += Q[n - k]; if (Q[n] > (u128)to * 4) Q[n] = (u128)to * 4; }
    u64 *S = malloc(8 * 2000000); long nS = 0;
    if (A == 6) { for (int k = 0; k <= K && Q[k] <= to; k++) S[nS++] = (u64)Q[k]; }
    else for (int k = 1; k <= K && P[k] <= to; k++) for (int j = k; j <= K && P[k] + P[j] <= to; j++) S[nS++] = (u64)(P[k] + P[j]);
    qsort(S, nS, 8, cmpu); { long k = 0; for (long i = 0; i < nS; i++) if (!k || S[i] != S[k - 1]) S[k++] = S[i]; nS = k; }
    u64 vmax = A * to + 2, r = (u64)sqrtl((long double)vmax) + 2;
    char *c = calloc(r + 1, 1); u64 *PR = malloc(8 * (r + 1)); long np = 0;
    for (u64 p = 3; p <= r; p += 2) if (!c[p]) { PR[np++] = p; for (u64 q = p * p; q <= r; q += 2 * p) c[q] = 1; }
    const u64 W = 1ULL << 22, D = 1ULL << 18;            /* n per window; sparse values up to D use the sieve */
    u64 nwin = (to - from) / W + 1, nfail = 0, hard = 0, hardn = 0;
    time_t t0 = time(0);
    #pragma omp parallel reduction(+:nfail)
    {
        uint64_t *sv = malloc(((A * (W + D)) / 2 / 64 + 4) * 8);
        #pragma omp for schedule(dynamic, 1)
        for (u64 w = 0; w < nwin; w++) {
            u64 L = from + w * W, H = L + W - 1; if (H > to) H = to;
            u64 nlo = L > D ? L - D : 0;
            int64_t vlo_s = (int64_t)(A * nlo) + C; u64 vlo = vlo_s < 1 ? 1 : (u64)vlo_s; vlo |= 1;      /* odd */
            u64 vhi = A * H + (C > 0 ? C : 0);
            u64 len = (vhi - vlo) / 2 + 1;
            memset(sv, 0xff, (len / 64 + 1) * 8);
            if (vlo == 1) sv[0] &= ~1ULL;
            for (long k = 0; k < np && PR[k] * PR[k] <= vhi; k++) {
                u64 p = PR[k], st = (vlo + p - 1) / p * p; if (st < p * p) st = p * p; if (!(st & 1)) st += p;
                for (u64 q = st; q <= vhi; q += 2 * p) { u64 i = (q - vlo) >> 1; sv[i >> 6] &= ~(1ULL << (i & 63)); }
            }
            for (u64 n = L; n <= H; n++) {
                int ok = 0; long t = 0;
                for (long j = 0; j < nS && S[j] < n + (A == 6 ? 1 : 0); j++) {
                    t++;
                    int64_t vs = (int64_t)(A * (n - S[j])) + C; if (vs < 2) continue;
                    u64 v = (u64)vs;
                    if (v == 2) { ok = 1; break; }
                    if (!(v & 1)) continue;
                    if (v >= vlo) { u64 i = (v - vlo) >> 1; if (sv[i >> 6] >> (i & 63) & 1) { ok = 1; break; } }
                    else if (is_prime(v)) { ok = 1; break; }
                }
                if (!ok) { nfail++;
                    #pragma omp critical
                    { printf("NO REPRESENTATION: n = %llu\n", (unsigned long long)n); fflush(stdout); } }
                else if ((u64)t > hard) {
                    #pragma omp critical
                    if ((u64)t > hard) { hard = t; hardn = n; } }
            }
        }
        free(sv);
    }
    printf("[%s] n in [%llu, %llu]: %llu not representable; hardest n = %llu (needed %llu of %ld sparse values); %lds\n", m,
           (unsigned long long)from, (unsigned long long)to, (unsigned long long)nfail, (unsigned long long)hardn,
           (unsigned long long)hard, nS, (long)(time(0) - t0));
    return 0;
}
