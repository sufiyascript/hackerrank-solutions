#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void build_sa_and_lcp(const char *s, int n, int *sa, int *lcp) {
    int *rank = (int *)malloc((size_t)n * sizeof(int));
    int *tmp = (int *)malloc((size_t)n * sizeof(int));
    int *cnt = (int *)malloc((size_t)(n > 256 ? n : 256) * sizeof(int));

    int alphabet = 256;
    memset(cnt, 0, (size_t)alphabet * sizeof(int));
    for (int i = 0; i < n; ++i) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < alphabet; ++i) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; --i) sa[--cnt[(unsigned char)s[i]]] = i;

    rank[sa[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (s[sa[i]] != s[sa[i - 1]]) classes++;
        rank[sa[i]] = classes - 1;
    }

    int *pn = (int *)malloc((size_t)n * sizeof(int));
    for (int h = 0; (1 << h) < n; ++h) {
        int shift = 1 << h;
        for (int i = 0; i < n; ++i) {
            pn[i] = sa[i] - shift;
            if (pn[i] < 0) pn[i] += n;
        }

        memset(cnt, 0, (size_t)classes * sizeof(int));
        for (int i = 0; i < n; ++i) cnt[rank[pn[i]]]++;
        for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) sa[--cnt[rank[pn[i]]]] = pn[i];

        tmp[sa[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; ++i) {
            int cur1 = rank[sa[i]];
            int cur2 = rank[(sa[i] + shift) % n];
            int prv1 = rank[sa[i - 1]];
            int prv2 = rank[(sa[i - 1] + shift) % n];
            if (cur1 != prv1 || cur2 != prv2) classes++;
            tmp[sa[i]] = classes - 1;
        }
        memcpy(rank, tmp, (size_t)n * sizeof(int));
        if (classes == n) break;
    }

    /* Kasai's algorithm for LCP */
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    int k = 0;
    lcp[0] = 0;
    for (int i = 0; i < n; ++i) {
        if (rank[i] == 0) {
            k = 0;
            continue;
        }
        int j = sa[rank[i] - 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[rank[i]] = k;
        if (k > 0) k--;
    }

    free(rank);
    free(tmp);
    free(cnt);
    free(pn);
}

static char ashton_string(const char *s, long long k) {
    int n = (int)strlen(s);
    int *sa = (int *)malloc((size_t)n * sizeof(int));
    int *lcp = (int *)malloc((size_t)n * sizeof(int));

    build_sa_and_lcp(s, n, sa, lcp);

    char ans = s[0];
    for (int i = 0; i < n; ++i) {
        long long len = (long long)n - sa[i];
        long long prev_lcp = lcp[i];
        if (prev_lcp >= len) continue;

        long long start = prev_lcp + 1;
        long long cnt = len - prev_lcp;
        long long sum_len = cnt * start + (cnt * (cnt - 1)) / 2;

        if (k <= sum_len) {
            long long lo = 0, hi = cnt - 1;
            while (lo < hi) {
                long long mid = lo + (hi - lo) / 2;
                long long m_cnt = mid + 1;
                long long pref = m_cnt * start + (m_cnt * (m_cnt - 1)) / 2;
                if (pref < k) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            long long prev_pref = (lo == 0) ? 0 : (lo * start + (lo * (lo - 1)) / 2);
            long long offset = k - prev_pref - 1;
            ans = s[sa[i] + offset];
            break;
        }
        k -= sum_len;
    }

    free(sa);
    free(lcp);
    return ans;
}

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    char *s = (char *)malloc(200005);
    while (t--) {
        long long k;
        if (scanf("%200000s", s) != 1) break;
        if (scanf("%lld", &k) != 1) break;
        printf("%c\n", ashton_string(s, k));
    }

    free(s);
    return 0;
}
