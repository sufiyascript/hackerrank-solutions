#include <stdio.h>
#include <string.h>

#define MOD 1000000007LL
#define MAXN 100005

static long long fact[MAXN + 1];
static long long inv_fact[MAXN + 1];
static int pref[MAXN + 1][26];
static int n_len = 0;

static long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1LL;
    base %= mod;
    while (exp > 0) {
        if (exp & 1LL) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

void initialize(const char *s) {
    n_len = (int)strlen(s);

    fact[0] = 1LL;
    for (int i = 1; i <= n_len; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    inv_fact[n_len] = mod_pow(fact[n_len], MOD - 2, MOD);
    for (int i = n_len; i >= 1; i--) {
        inv_fact[i - 1] = (inv_fact[i] * i) % MOD;
    }

    for (int c = 0; c < 26; c++) {
        pref[0][c] = 0;
    }

    for (int i = 0; i < n_len; i++) {
        int idx = s[i] - 'a';
        for (int c = 0; c < 26; c++) {
            pref[i + 1][c] = pref[i][c];
        }
        if (idx >= 0 && idx < 26) {
            pref[i + 1][idx]++;
        }
    }
}

long long answerQuery(int l, int r) {
    int total_pairs = 0;
    int odd_count = 0;
    long long denom = 1LL;

    for (int c = 0; c < 26; c++) {
        int cnt = pref[r][c] - pref[l - 1][c];
        int pairs = cnt / 2;
        total_pairs += pairs;
        denom = (denom * inv_fact[pairs]) % MOD;
        if (cnt % 2 == 1) {
            odd_count++;
        }
    }

    long long ways = (fact[total_pairs] * denom) % MOD;
    if (odd_count > 0) {
        ways = (ways * odd_count) % MOD;
    }

    return ways;
}

int main(void) {
    static char s[MAXN];
    if (scanf("%100004s", s) != 1) {
        return 0;
    }

    initialize(s);

    int q;
    if (scanf("%d", &q) != 1) {
        return 0;
    }

    for (int i = 0; i < q; i++) {
        int l, r;
        scanf("%d %d", &l, &r);
        printf("%lld\n", answerQuery(l, r));
    }

    return 0;
}
