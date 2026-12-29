#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXN 605
#define MOD1 1000000007ULL
#define MOD2 1000000009ULL
#define BASE1 131ULL
#define BASE2 137ULL

typedef struct {
    uint64_t h1;
    uint64_t h2;
} Hash;

static uint64_t p1[MAXN * 2], p2[MAXN * 2];
static uint64_t f1[2][MAXN], f2[2][MAXN]; /* forward prefix hashes */
static uint64_t b1[2][MAXN], b2[2][MAXN]; /* backward suffix hashes */

static Hash *all_hashes = NULL;
static size_t h_cnt = 0, h_cap = 0;

static void push_hash(Hash h) {
    if (h_cnt == h_cap) {
        h_cap = h_cap ? h_cap * 2 : 16384;
        all_hashes = (Hash *)realloc(all_hashes, h_cap * sizeof(Hash));
    }
    all_hashes[h_cnt++] = h;
}

static int cmp_hash(const void *a, const void *b) {
    const Hash *x = (const Hash *)a;
    const Hash *y = (const Hash *)b;
    if (x->h1 != y->h1) return (x->h1 < y->h1) ? -1 : 1;
    if (x->h2 != y->h2) return (x->h2 < y->h2) ? -1 : 1;
    return 0;
}

static void build_hashes(char g[2][MAXN], int n) {
    for (int r = 0; r < 2; r++) {
        f1[r][0] = f2[r][0] = 0;
        for (int i = 0; i < n; i++) {
            uint64_t v = (uint64_t)(g[r][i] - 'a' + 1);
            f1[r][i + 1] = (f1[r][i] * BASE1 + v) % MOD1;
            f2[r][i + 1] = (f2[r][i] * BASE2 + v) % MOD2;
        }
        b1[r][n] = b2[r][n] = 0;
        for (int i = n - 1; i >= 0; i--) {
            uint64_t v = (uint64_t)(g[r][i] - 'a' + 1);
            b1[r][i] = (b1[r][i + 1] * BASE1 + v) % MOD1;
            b2[r][i] = (b2[r][i + 1] * BASE2 + v) % MOD2;
        }
    }
}

/* Hash of row r from l to r_end-1 (left to right) */
static inline Hash get_fwd(int r, int l, int r_end) {
    int len = r_end - l;
    uint64_t h1 = (f1[r][r_end] + MOD1 - (f1[r][l] * p1[len]) % MOD1) % MOD1;
    uint64_t h2 = (f2[r][r_end] + MOD2 - (f2[r][l] * p2[len]) % MOD2) % MOD2;
    return (Hash){h1, h2};
}

/* Hash of row r from r_end-1 down to l (right to left) */
static inline Hash get_bwd(int r, int l, int r_end) {
    int len = r_end - l;
    uint64_t h1 = (b1[r][l] + MOD1 - (b1[r][r_end] * p1[len]) % MOD1) % MOD1;
    uint64_t h2 = (b2[r][l] + MOD2 - (b2[r][r_end] * p2[len]) % MOD2) % MOD2;
    return (Hash){h1, h2};
}

static inline Hash concat_h(Hash a, int len_b, Hash b) {
    uint64_t h1 = (a.h1 * p1[len_b] + b.h1) % MOD1;
    uint64_t h2 = (a.h2 * p2[len_b] + b.h2) % MOD2;
    return (Hash){h1, h2};
}

static void solve_orientation(char g[2][MAXN], int n) {
    build_hashes(g, n);

    for (int L = 0; L <= n; L++) {
        /* 1. Left U-turn covering columns [0..L-1] */
        /* Starts at (0, L-1) -> goes left to (0,0) -> (1,0) -> goes right to (1, L-1) */
        Hash left_h = {0, 0};
        if (L > 0) {
            Hash top_bwd = get_bwd(0, 0, L);
            Hash bot_fwd = get_fwd(1, 0, L);
            left_h = concat_h(top_bwd, L, bot_fwd);
        }

        /* 2. Middle zig-zag starting at row 1 on column L */
        Hash mid_h = left_h;
        int cur_r = 1;
        for (int R = L; R <= n; R++) {
            /* 3. Right U-turn covering columns [R..n-1] */
            /* Enters at (cur_r, R) -> goes right to (cur_r, n-1) -> (1-cur_r, n-1) -> goes left to (1-cur_r, R) */
            Hash total = mid_h;
            if (R < n) {
                int len_r = n - R;
                Hash r1 = get_fwd(cur_r, R, n);
                Hash r2 = get_bwd(1 - cur_r, R, n);
                total = concat_h(total, len_r, r1);
                total = concat_h(total, len_r, r2);
            }
            push_hash(total);

            /* Extend middle zig-zag by column R */
            if (R < n) {
                uint64_t v1 = (uint64_t)(g[cur_r][R] - 'a' + 1);
                uint64_t v2 = (uint64_t)(g[1 - cur_r][R] - 'a' + 1);
                mid_h.h1 = (mid_h.h1 * BASE1 + v1) % MOD1;
                mid_h.h2 = (mid_h.h2 * BASE2 + v1) % MOD2;
                mid_h.h1 = (mid_h.h1 * BASE1 + v2) % MOD1;
                mid_h.h2 = (mid_h.h2 * BASE2 + v2) % MOD2;
                cur_r = 1 - cur_r;
            }
        }
    }
}

static void swap_rows(char g[2][MAXN], int n) {
    for (int i = 0; i < n; i++) {
        char t = g[0][i];
        g[0][i] = g[1][i];
        g[1][i] = t;
    }
}

static void reverse_cols(char g[2][MAXN], int n) {
    for (int r = 0; r < 2; r++) {
        for (int i = 0, j = n - 1; i < j; i++, j--) {
            char t = g[r][i];
            g[r][i] = g[r][j];
            g[r][j] = t;
        }
    }
}

int main(void) {
    int P;
    if (scanf("%d", &P) != 1) return 0;

    p1[0] = p2[0] = 1;
    for (int i = 1; i < MAXN * 2; i++) {
        p1[i] = (p1[i - 1] * BASE1) % MOD1;
        p2[i] = (p2[i - 1] * BASE2) % MOD2;
    }

    for (int tc = 0; tc < P; tc++) {
        int n;
        char g[2][MAXN];
        if (scanf("%d %s %s", &n, g[0], g[1]) != 3) return 0;

        h_cnt = 0;

        /* Orientation 1: Original */
        solve_orientation(g, n);

        /* Orientation 2: Rows swapped */
        swap_rows(g, n);
        solve_orientation(g, n);

        /* Orientation 3: Columns reversed (with rows swapped) */
        reverse_cols(g, n);
        solve_orientation(g, n);

        /* Orientation 4: Columns reversed (original rows) */
        swap_rows(g, n);
        solve_orientation(g, n);

        qsort(all_hashes, h_cnt, sizeof(Hash), cmp_hash);

        size_t distinct = 0;
        for (size_t i = 0; i < h_cnt; i++) {
            if (i == 0 || all_hashes[i].h1 != all_hashes[i - 1].h1 ||
                all_hashes[i].h2 != all_hashes[i - 1].h2) {
                distinct++;
            }
        }
        printf("%zu\n", distinct);
    }

    free(all_hashes);
    return 0;
}
