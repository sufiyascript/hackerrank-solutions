#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long ull;

static const ull BASE1 = 1315423911ULL;
static const ull MOD1  = 1000000007ULL;
static const ull BASE2 = 2654435761ULL;
static const ull MOD2  = 1000000009ULL;

static ull *pow1, *pow2;
static ull *pref1, *pref2;

static void build_hashes(const char *s, int n) {
    pow1[0] = 1;
    pow2[0] = 1;
    pref1[0] = 0;
    pref2[0] = 0;

    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        pow1[i + 1] = (pow1[i] * BASE1) % MOD1;
        pow2[i + 1] = (pow2[i] * BASE2) % MOD2;
        pref1[i + 1] = (pref1[i] * BASE1 + c) % MOD1;
        pref2[i + 1] = (pref2[i] * BASE2 + c) % MOD2;
    }
}

static inline ull get_hash1(int l, int r) {
    ull res = (pref1[r] + MOD1 - (pref1[l] * pow1[r - l]) % MOD1) % MOD1;
    return res;
}

static inline ull get_hash2(int l, int r) {
    ull res = (pref2[r] + MOD2 - (pref2[l] * pow2[r - l]) % MOD2) % MOD2;
    return res;
}

/* Returns 1 if substring s[i .. i+len-1] occurs in s[0..i] (i.e. starts at p <= i - len). */
static int exists_earlier(int i, int len, int n) {
    if (len <= 0) return 1;
    if (i + len > n) return 0;
    int max_start = i - len;
    if (max_start < 0) return 0;

    ull h1 = get_hash1(i, i + len);
    ull h2 = get_hash2(i, i + len);

    /* Check candidates via hash table / open addressing for O(1) average lookup */
    int cap = 1;
    while (cap < (max_start + 1) * 2) cap <<= 1;
    int mask = cap - 1;

    ull *keys1 = (ull *)malloc((size_t)cap * sizeof(ull));
    ull *keys2 = (ull *)malloc((size_t)cap * sizeof(ull));
    unsigned char *used = (unsigned char *)calloc((size_t)cap, 1);

    for (int p = 0; p <= max_start; p++) {
        ull k1 = get_hash1(p, p + len);
        ull k2 = get_hash2(p, p + len);
        int idx = (int)((k1 * 1315423911ULL + k2) & (ull)mask);
        while (used[idx]) {
            if (keys1[idx] == k1 && keys2[idx] == k2) break;
            idx = (idx + 1) & mask;
        }
        used[idx] = 1;
        keys1[idx] = k1;
        keys2[idx] = k2;
    }

    int idx = (int)((h1 * 1315423911ULL + h2) & (ull)mask);
    int found = 0;
    while (used[idx]) {
        if (keys1[idx] == h1 && keys2[idx] == h2) {
            found = 1;
            break;
        }
        idx = (idx + 1) & mask;
    }

    free(keys1);
    free(keys2);
    free(used);
    return found;
}

static long long solve_case(int n, long long a, long long b, const char *s) {
    const long long INF = (long long)4e18;

    pow1  = (ull *)malloc((size_t)(n + 1) * sizeof(ull));
    pow2  = (ull *)malloc((size_t)(n + 1) * sizeof(ull));
    pref1 = (ull *)malloc((size_t)(n + 1) * sizeof(ull));
    pref2 = (ull *)malloc((size_t)(n + 1) * sizeof(ull));

    build_hashes(s, n);

    long long *dp = (long long *)malloc((size_t)(n + 1) * sizeof(long long));
    for (int i = 0; i <= n; i++) dp[i] = INF;
    dp[0] = 0;

    for (int i = 0; i < n; i++) {
        /* Operation 1: append single character */
        if (dp[i] + a < dp[i + 1]) {
            dp[i + 1] = dp[i] + a;
        }

        /* Binary search largest len such that s[i..i+len-1] occurs in s[0..i-1] */
        int lo = 1, hi = n - i;
        if (hi > i) hi = i;
        int best_len = 0;

        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (exists_earlier(i, mid, n)) {
                best_len = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }

        /* Operation 2: copy any length L in [1..best_len] */
        if (best_len > 0) {
            long long copy_cost = dp[i] + b;
            for (int len = 1; len <= best_len; len++) {
                if (copy_cost < dp[i + len]) {
                    dp[i + len] = copy_cost;
                }
            }
        }
    }

    long long ans = dp[n];

    free(dp);
    free(pow1);
    free(pow2);
    free(pref1);
    free(pref2);
    return ans;
}

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    while (t--) {
        int n;
        long long a, b;
        if (scanf("%d %lld %lld", &n, &a, &b) != 3) return 0;

        char *s = (char *)malloc((size_t)n + 1);
        if (scanf("%s", s) != 1) {
            free(s);
            return 0;
        }

        printf("%lld\n", solve_case(n, a, b, s));
        free(s);
    }
    return 0;
}
