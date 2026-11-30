
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXC 26

typedef long long ll;

typedef struct {
    int left, right;
    ll sum;
} Node;

int (*go)[MAXC];
int *failLink, *queueArr;
int *head, *nextGene, *terminal;
int *root;

Node *tree;
int treeCount = 0;

int newNode() {
    return ++treeCount;
}

int update(int old, int l, int r, int pos, ll val) {
    int cur = newNode();
    tree[cur] = tree[old];
    tree[cur].sum += val;

    if (l != r) {
        int mid = (l + r) / 2;

        if (pos <= mid)
            tree[cur].left = update(tree[old].left,
                                    l, mid, pos, val);
        else
            tree[cur].right = update(tree[old].right,
                                     mid + 1, r, pos, val);
    }

    return cur;
}

ll query(int node, int l, int r, int ql, int qr) {
    if (!node || qr < l || r < ql)
        return 0;

    if (ql <= l && r <= qr)
        return tree[node].sum;

    int mid = (l + r) / 2;

    return query(tree[node].left, l, mid, ql, qr) +
           query(tree[node].right, mid + 1, r, ql, qr);
}

int main() {
    int n, s;

    scanf("%d", &n);

    char **genes = malloc(n * sizeof(char *));
    ll *health = malloc(n * sizeof(ll));

    int totalLen = 1;

    for (int i = 0; i < n; i++) {
        genes[i] = malloc(2000005);
        scanf("%s", genes[i]);
        totalLen += strlen(genes[i]);
    }

    for (int i = 0; i < n; i++)
        scanf("%lld", &health[i]);

    go = calloc(totalLen, sizeof(*go));
    failLink = calloc(totalLen, sizeof(int));
    queueArr = malloc(totalLen * sizeof(int));
    head = malloc(totalLen * sizeof(int));
    nextGene = malloc(n * sizeof(int));
    terminal = malloc(n * sizeof(int));
    root = calloc(totalLen, sizeof(int));

    for (int i = 0; i < totalLen; i++)
        head[i] = -1;

    // Build Trie
    int nodes = 1;

    for (int i = 0; i < n; i++) {
        int v = 0;

        for (int j = 0; genes[i][j]; j++) {
            int c = genes[i][j] - 'a';

            if (!go[v][c])
                go[v][c] = nodes++;

            v = go[v][c];
        }

        terminal[i] = v;
        nextGene[i] = head[v];
        head[v] = i;
    }

    // Build Aho-Corasick Failure Links
    int front = 0, back = 0;

    for (int c = 0; c < MAXC; c++) {
        if (go[0][c])
            queueArr[back++] = go[0][c];
    }

    while (front < back) {
        int v = queueArr[front++];

        for (int c = 0; c < MAXC; c++) {
            int u = go[v][c];

            if (u) {
                failLink[u] = go[failLink[v]][c];
                queueArr[back++] = u;
            } else {
                go[v][c] = go[failLink[v]][c];
            }
        }
    }

    // Persistent Segment Tree
    int logN = 1;

    while ((1 << logN) < n)
        logN++;

    int capacity = n * (logN + 1) + 5;

    tree = calloc(capacity, sizeof(Node));

    ll *geneHealth = health;

    // Root versions in BFS order
    for (int i = 0; i < back; i++) {
        int v = queueArr[i];

        root[v] = root[failLink[v]];

        for (int g = head[v]; g != -1; g = nextGene[g]) {
            root[v] = update(root[v], 0, n - 1,
                             g, geneHealth[g]);
        }
    }

    // Process DNA strands
    scanf("%d", &s);

    ll minHealth = 0, maxHealth = 0;

    for (int i = 0; i < s; i++) {
        int first, last;
        char dna[2000005];

        scanf("%d %d %s", &first, &last, dna);

        ll total = 0;
        int v = 0;

        for (int j = 0; dna[j]; j++) {
            int c = dna[j] - 'a';

            v = go[v][c];

            total += query(root[v], 0, n - 1,
                           first, last);
        }

        if (i == 0) {
            minHealth = maxHealth = total;
        } else {
            if (total < minHealth)
                minHealth = total;

            if (total > maxHealth)
                maxHealth = total;
        }
    }

    printf("%lld %lld\n", minHealth, maxHealth);

    return 0;
}
