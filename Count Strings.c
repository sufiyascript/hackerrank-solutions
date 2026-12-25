#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MOD 1000000007LL
#define MAX_NFA 300
#define MAX_DFA 300

typedef struct {
    int to;
    char ch;
} Edge;

Edge adj[MAX_NFA][4];
int adj_cnt[MAX_NFA];
int nfa_states;

typedef struct {
    int start, end;
} NFA;

int new_state() {
    adj_cnt[nfa_states] = 0;
    return nfa_states++;
}

void add_edge(int u, int v, char ch) {
    adj[u][adj_cnt[u]++] = (Edge){v, ch};
}

NFA parse(const char* s, int* pos) {
    if (s[*pos] == 'a' || s[*pos] == 'b') {
        char c = s[(*pos)++];
        int u = new_state();
        int v = new_state();
        add_edge(u, v, c);
        return (NFA){u, v};
    }

    (*pos)++; // '('
    NFA first = parse(s, pos);

    if (s[*pos] == '*') {
        (*pos) += 2; // "*)"
        int u = new_state();
        int v = new_state();
        add_edge(u, first.start, '\0');
        add_edge(u, v, '\0');
        add_edge(first.end, first.start, '\0');
        add_edge(first.end, v, '\0');
        return (NFA){u, v};
    } else if (s[*pos] == '|') {
        (*pos)++; // '|'
        NFA second = parse(s, pos);
        (*pos)++; // ')'
        int u = new_state();
        int v = new_state();
        add_edge(u, first.start, '\0');
        add_edge(u, second.start, '\0');
        add_edge(first.end, v, '\0');
        add_edge(second.end, v, '\0');
        return (NFA){u, v};
    } else {
        NFA second = parse(s, pos);
        (*pos)++; // ')'
        add_edge(first.end, second.start, '\0');
        return (NFA){first.start, second.end};
    }
}

// Represent NFA state sets using bitmasks (up to 300 states -> 5 uint64_t)
typedef struct {
    unsigned long long bits[5];
} StateSet;

void set_bit(StateSet* s, int idx) {
    s->bits[idx >> 6] |= (1ULL << (idx & 63));
}

bool get_bit(const StateSet* s, int idx) {
    return (s->bits[idx >> 6] & (1ULL << (idx & 63))) != 0;
}

bool is_empty(const StateSet* s) {
    for (int i = 0; i < 5; i++) if (s->bits[i]) return false;
    return true;
}

bool is_equal(const StateSet* a, const StateSet* b) {
    for (int i = 0; i < 5; i++) if (a->bits[i] != b->bits[i]) return false;
    return true;
}

StateSet epsilon_closure(StateSet initial) {
    StateSet res = initial;
    int q[MAX_NFA], head = 0, tail = 0;
    for (int i = 0; i < nfa_states; i++) {
        if (get_bit(&res, i)) q[tail++] = i;
    }
    while (head < tail) {
        int u = q[head++];
        for (int i = 0; i < adj_cnt[u]; i++) {
            if (adj[u][i].ch == '\0' && !get_bit(&res, adj[u][i].to)) {
                set_bit(&res, adj[u][i].to);
                q[tail++] = adj[u][i].to;
            }
        }
    }
    return res;
}

StateSet move_nfa(const StateSet* curr, char c) {
    StateSet next = {{0}};
    for (int u = 0; u < nfa_states; u++) {
        if (get_bit(curr, u)) {
            for (int i = 0; i < adj_cnt[u]; i++) {
                if (adj[u][i].ch == c) {
                    set_bit(&next, adj[u][i].to);
                }
            }
        }
    }
    return epsilon_closure(next);
}

void multiply(int n, long long A[MAX_DFA][MAX_DFA], long long B[MAX_DFA][MAX_DFA], long long C[MAX_DFA][MAX_DFA]) {
    long long temp[MAX_DFA][MAX_DFA] = {{0}};
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            if (A[i][k] == 0) continue;
            for (int j = 0; j < n; j++) {
                temp[i][j] = (temp[i][j] + A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = temp[i][j];
}

void power(int n, long long A[MAX_DFA][MAX_DFA], long long p, long long res[MAX_DFA][MAX_DFA]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            res[i][j] = (i == j) ? 1 : 0;

    while (p > 0) {
        if (p & 1) multiply(n, res, A, res);
        multiply(n, A, A, A);
        p >>= 1;
    }
}

void solve() {
    char R[105];
    long long L;
    if (scanf("%s %lld", R, &L) != 2) return;

    nfa_states = 0;
    int pos = 0;
    NFA nfa = parse(R, &pos);

    StateSet dfa_states[MAX_DFA];
    int dfa_cnt = 0;
    long long mat[MAX_DFA][MAX_DFA] = {{0}};

    StateSet start_set = {{0}};
    set_bit(&start_set, nfa.start);
    dfa_states[dfa_cnt++] = epsilon_closure(start_set);

    int q[MAX_DFA], head = 0, tail = 0;
    q[tail++] = 0;

    char chars[2] = {'a', 'b'};
    while (head < tail) {
        int u = q[head++];
        for (int c_idx = 0; c_idx < 2; c_idx++) {
            StateSet nxt = move_nfa(&dfa_states[u], chars[c_idx]);
            if (is_empty(&nxt)) continue;

            int v = -1;
            for (int i = 0; i < dfa_cnt; i++) {
                if (is_equal(&dfa_states[i], &nxt)) {
                    v = i;
                    break;
                }
            }
            if (v == -1) {
                v = dfa_cnt;
                dfa_states[dfa_cnt++] = nxt;
                q[tail++] = v;
            }
            mat[u][v]++;
        }
    }

    long long matL[MAX_DFA][MAX_DFA];
    power(dfa_cnt, mat, L, matL);

    long long ans = 0;
    for (int i = 0; i < dfa_cnt; i++) {
        if (get_bit(&dfa_states[i], nfa.end)) {
            ans = (ans + matL[0][i]) % MOD;
        }
    }
    printf("%lld\n", ans);
}

int main() {
    int T;
    if (scanf("%d", &T) == 1) {
        while (T--) solve();
    }
    return 0;
}
