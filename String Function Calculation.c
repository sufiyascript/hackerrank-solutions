#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100005
#define MAX_STATES (MAX_LEN * 2 + 5)
#define ALPHA 26

static int next_state[MAX_STATES][ALPHA];
static int link_state[MAX_STATES];
static int state_len[MAX_STATES];
static long long occ_cnt[MAX_STATES];
static int order_idx[MAX_STATES];
static int cnt_sort[MAX_LEN + 5];

int main(void) {
    static char s[MAX_LEN * 2];
    if (scanf("%200000s", s) != 1) {
        return 0;
    }

    int n = (int)strlen(s);
    int sz = 1;
    int last = 0;

    link_state[0] = -1;
    state_len[0] = 0;
    occ_cnt[0] = 0;
    memset(next_state[0], -1, sizeof(next_state[0]));

    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        int cur = sz++;
        state_len[cur] = state_len[last] + 1;
        occ_cnt[cur] = 1;
        memset(next_state[cur], -1, sizeof(next_state[cur]));

        int p = last;
        while (p != -1 && next_state[p][c] == -1) {
            next_state[p][c] = cur;
            p = link_state[p];
        }

        if (p == -1) {
            link_state[cur] = 0;
        } else {
            int q = next_state[p][c];
            if (state_len[p] + 1 == state_len[q]) {
                link_state[cur] = q;
            } else {
                int clone = sz++;
                state_len[clone] = state_len[p] + 1;
                memcpy(next_state[clone], next_state[q], sizeof(next_state[q]));
                link_state[clone] = link_state[q];
                occ_cnt[clone] = 0;

                while (p != -1 && next_state[p][c] == q) {
                    next_state[p][c] = clone;
                    p = link_state[p];
                }
                link_state[q] = clone;
                link_state[cur] = clone;
            }
        }
        last = cur;
    }

    /* Counting sort states by state_len */
    for (int i = 0; i < sz; i++) {
        cnt_sort[state_len[i]]++;
    }
    for (int i = 1; i <= n; i++) {
        cnt_sort[i] += cnt_sort[i - 1];
    }
    for (int i = 0; i < sz; i++) {
        order_idx[--cnt_sort[state_len[i]]] = i;
    }

    /* Propagate occurrence counts from longer substrings to suffix links */
    for (int i = sz - 1; i > 0; i--) {
        int v = order_idx[i];
        int p = link_state[v];
        if (p != -1) {
            occ_cnt[p] += occ_cnt[v];
        }
    }

    long long ans = 0;
    for (int v = 1; v < sz; v++) {
        long long val = (long long)state_len[v] * occ_cnt[v];
        if (val > ans) {
            ans = val;
        }
    }

    printf("%lld\n", ans);
    return 0;
}
