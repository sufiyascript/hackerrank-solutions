#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 100005
#define MAXT 300015
#define LOGN 19

static char a[MAXN], b[MAXN], r_b[MAXN], T[MAXT];
static int sa[MAXT], rnk[MAXT], lcp[MAXT];
static int st[LOGN][MAXT], lg2[MAXT];
static int pal_a[MAXN], pal_r[MAXN];
static int rad_odd[MAXN], rad_even[MAXN];
static int na, nb, off_r, off_b, n_tot;

static void compute_max_pal_start(const char *s, int n, int *max_start) {
    for (int i = 0; i <= n; i++) max_start[i] = 0;

    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 1 : (rad_odd[l + r - i] < r - i + 1 ? rad_odd[l + r - i] : r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
        rad_odd[i] = k--;
        if (i + k > r) { l = i - k; r = i + k; }
    }
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 0 : (rad_even[l + r - i + 1] < r - i + 1 ? rad_even[l + r - i + 1] : r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        rad_even[i] = k--;
        if (i + k > r) { l = i - k - 1; r = i + k; }
    }

    for (int c = 0; c < n; c++) {
        int s1 = c - rad_odd[c] + 1, l1 = 2 * rad_odd[c] - 1;
        if (l1 > max_start[s1]) max_start[s1] = l1;
        if (rad_even[c] > 0) {
            int s2 = c - rad_even[c], l2 = 2 * rad_even[c];
            if (l2 > max_start[s2]) max_start[s2] = l2;
        }
    }
    for (int i = 1; i < n; i++) {
        if (max_start[i - 1] - 2 > max_start[i]) {
            max_start[i] = max_start[i - 1] - 2;
        }
    }
}

static void build_sa_lcp(const char *s, int n) {
    static int cnt[MAXT], sa2[MAXT], rnk2[MAXT];
    int m = (n > 256) ? n : 256;

    for (int i = 0; i < m; i++) cnt[i] = 0;
    for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) sa[--cnt[(unsigned char)s[i]]] = i;

    rnk[sa[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; i++) {
        if (s[sa[i]] != s[sa[i - 1]]) classes++;
        rnk[sa[i]] = classes - 1;
    }

    for (int h = 1; classes < n; h <<= 1) {
        int p = 0;
        for (int i = n - h; i < n; i++) sa2[p++] = i;
        for (int i = 0; i < n; i++) if (sa[i] >= h) sa2[p++] = sa[i] - h;

        for (int i = 0; i < classes; i++) cnt[i] = 0;
        for (int i = 0; i < n; i++) cnt[rnk[sa2[i]]]++;
        for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[rnk[sa2[i]]]] = sa2[i];

        rnk2[sa[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; i++) {
            int c1 = rnk[sa[i]], p1 = rnk[sa[i - 1]];
            int c2 = (sa[i] + h < n) ? rnk[sa[i] + h] : -1;
            int p2 = (sa[i - 1] + h < n) ? rnk[sa[i - 1] + h] : -1;
            if (c1 != p1 || c2 != p2) classes++;
            rnk2[sa[i]] = classes - 1;
        }
        memcpy(rnk, rnk2, n * sizeof(int));
    }

    for (int i = 0, k = 0; i < n; i++) {
        if (rnk[i] == n - 1) { k = 0; lcp[rnk[i]] = 0; continue; }
        int j = sa[rnk[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[rnk[i]] = k;
        if (k > 0) k--;
    }

    for (int i = 0; i < n - 1; i++) st[0][i] = lcp[i];
    for (int j = 1; (1 << j) <= n - 1; j++) {
        for (int i = 0; i + (1 << j) <= n - 1; i++) {
            int x = st[j - 1][i], y = st[j - 1][i + (1 << (j - 1))];
            st[j][i] = (x < y) ? x : y;
        }
    }
}

static inline int query_lcp(int i, int j) {
    if (i == j) return n_tot - i;
    int l = rnk[i], r = rnk[j];
    if (l > r) { int t = l; l = r; r = t; }
    r--;
    int k = lg2[r - l + 1];
    int x = st[k][l], y = st[k][r - (1 << k) + 1];
    return (x < y) ? x : y;
}

static inline void get_seg(int idx, int pa, int la, int pr, int lr, int *tpos, int *slen) {
    if (idx < la) {
        *tpos = pa + idx;
        *slen = la - idx;
    } else {
        int rem = idx - la;
        *tpos = off_b + (nb - (pr + lr)) + rem;
        *slen = lr - rem;
    }
}

static int is_lex_smaller(int pa1, int la1, int pr1, int lr1,
                          int pa2, int la2, int pr2, int lr2) {
    if (pa2 < 0) return 1;
    int total = la1 + lr1;
    int idx = 0;
    while (idx < total) {
        int t1, l1, t2, l2;
        get_seg(idx, pa1, la1, pr1, lr1, &t1, &l1);
        get_seg(idx, pa2, la2, pr2, lr2, &t2, &l2);
        int step = (l1 < l2) ? l1 : l2;
        int c = query_lcp(t1, t2);
        if (c < step) return T[t1 + c] < T[t2 + c];
        idx += step;
    }
    return 0;
}

static int best_len, b_pa, b_la, b_pr, b_lr;

static void try_cand(int pa, int la, int pr, int lr) {
    int total = la + lr;
    if (total > best_len || (total == best_len && is_lex_smaller(pa, la, pr, lr, b_pa, b_la, b_pr, b_lr))) {
        best_len = total;
        b_pa = pa; b_la = la; b_pr = pr; b_lr = lr;
    }
}

int main(void) {
    lg2[1] = 0;
    for (int i = 2; i < MAXT; i++) lg2[i] = lg2[i >> 1] + 1;

    int q;
    if (scanf("%d", &q) != 1) return 0;

    while (q--) {
        if (scanf("%100000s %100000s", a, b) != 2) return 0;
        na = (int)strlen(a);
        nb = (int)strlen(b);

        for (int i = 0; i < nb; i++) r_b[i] = b[nb - 1 - i];
        r_b[nb] = '\0';

        compute_max_pal_start(a, na, pal_a);
        compute_max_pal_start(r_b, nb, pal_r);

        int p = 0;
        for (int i = 0; i < na; i++) T[p++] = a[i];
        T[p++] = '#';
        off_r = p;
        for (int i = 0; i < nb; i++) T[p++] = r_b[i];
        T[p++] = '$';
        off_b = p;
        for (int i = 0; i < nb; i++) T[p++] = b[i];
        T[p] = '\0';
        n_tot = p;

        build_sa_lcp(T, n_tot);

        best_len = 0;
        b_pa = -1; b_la = 0; b_pr = -1; b_lr = 0;

        for (int dir = 0; dir < 2; dir++) {
            int last_r = -1, last_a = -1;
            for (int idx = 0; idx < n_tot; idx++) {
                int i = (dir == 0) ? idx : (n_tot - 1 - idx);
                int pos = sa[i];
                if (pos < na) {
                    if (last_r != -1) {
                        int common = query_lcp(pos, off_r + last_r);
                        if (common > 0) {
                            /* Check both: center from a and center from r_b */
                            try_cand(pos, common + pal_a[pos + common], last_r, common);
                            try_cand(pos, common, last_r, common + pal_r[last_r + common]);
                        }
                    }
                    last_a = pos;
                } else if (pos >= off_r && pos < off_r + nb) {
                    int ir = pos - off_r;
                    if (last_a != -1) {
                        int common = query_lcp(last_a, off_r + ir);
                        if (common > 0) {
                            try_cand(last_a, common + pal_a[last_a + common], ir, common);
                            try_cand(last_a, common, ir, common + pal_r[ir + common]);
                        }
                    }
                    last_r = ir;
                }
            }
        }

        if (best_len == 0) {
            puts("-1");
        } else {
            for (int i = 0; i < b_la; i++) putchar(a[b_pa + i]);
            for (int i = b_lr - 1; i >= 0; i--) putchar(r_b[b_pr + i]);
            putchar('\n');
        }
    }
    return 0;
}
