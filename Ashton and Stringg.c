#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100005

static int sa[MAXN], rnk[MAXN], tmp_sa[MAXN], tmp_rnk[MAXN], cnt[MAXN], lcp[MAXN];

static void build_sa(const char *s, int n) {
    int i, len, p;
    for (i = 0; i < n; i++) {
        rnk[i] = (unsigned char)s[i];
        sa[i] = i;
    }

    for (len = 1; len < n; len <<= 1) {
        int m = n > 256 ? n : 256;

        /* Sort by second key: sa[i] + len */
        memset(cnt, 0, (size_t)(m + 1) * sizeof(int));
        for (i = 0; i < n; i++) {
            int key = (sa[i] + len < n) ? rnk[sa[i] + len] + 1 : 0;
            cnt[key]++;
        }
        for (i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
        for (i = n - 1; i >= 0; i--) {
            int key = (sa[i] + len < n) ? rnk[sa[i] + len] + 1 : 0;
            tmp_sa[--cnt[key]] = sa[i];
        }

        /* Sort by first key: rnk[i] */
        memset(cnt, 0, (size_t)(m + 1) * sizeof(int));
        for (i = 0; i < n; i++) cnt[rnk[tmp_sa[i]]]++;
        for (i = 1; i <= m; i++) cnt[i] += cnt[i - 1];
        for (i = n - 1; i >= 0; i--) {
            int idx = tmp_sa[i];
            sa[--cnt[rnk[idx]]] = idx;
        }

        /* Reassign ranks */
        tmp_rnk[sa[0]] = 0;
        p = 0;
        for (i = 1; i < n; i++) {
            int a = sa[i - 1], b = sa[i];
            int ra1 = rnk[a], rb1 = rnk[b];
            int ra2 = (a + len < n) ? rnk[a + len] : -1;
            int rb2 = (b + len < n) ? rnk[b + len] : -1;
            if (ra1 != rb1 || ra2 != rb2) p++;
            tmp_rnk[b] = p;
        }
        memcpy(rnk, tmp_rnk, (size_t)n * sizeof(int));
        if (p == n - 1) break;
    }
}

static void build_lcp(const char *s, int n) {
    int i, k = 0;
    for (i = 0; i < n; i++) rnk[sa[i]] = i;
    for (i = 0; i < n; i++) {
        if (rnk[i] == 0) {
            lcp[0] = 0;
            k = 0;
            continue;
        }
        int j = sa[rnk[i] - 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[rnk[i]] = k;
        if (k > 0) k--;
    }
}

char ashtonString(const char *s, long long k) {
    int n = (int)strlen(s);
    build_sa(s, n);
    build_lcp(s, n);

    for (int i = 0; i < n; i++) {
        int start = sa[i];
        int suff_len = n - start;
        int prev_lcp = (i == 0) ? 0 : lcp[i];
        if (suff_len <= prev_lcp) continue;

        long long total_chars =
            ((long long)suff_len * (suff_len + 1) / 2) -
            ((long long)prev_lcp * (prev_lcp + 1) / 2);

        if (k <= total_chars) {
            long long low = prev_lcp + 1, high = suff_len;
            while (low <= high) {
                long long mid = low + (high - low) / 2;
                long long chars_up_to_mid =
                    (mid * (mid + 1) / 2) -
                    ((long long)prev_lcp * (prev_lcp + 1) / 2);
                if (chars_up_to_mid >= k) {
                    long long prev_chars =
                        ((mid - 1) * mid / 2) -
                        ((long long)prev_lcp * (prev_lcp + 1) / 2);
                    if (k > prev_chars) {
                        return s[start + (int)(k - prev_chars - 1)];
                    }
                    high = mid - 1;
                } else {
                    low = mid + 1;
                }
            }
        }
        k -= total_chars;
    }
    return s[n - 1];
}

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    char *s = (char *)malloc(MAXN);
    if (!s) return 0;

    while (t--) {
        long long k;
        if (scanf("%100004s %lld", s, &k) != 2) break;
        printf("%c\n", ashtonString(s, k));
    }

    free(s);
    return 0;
}
