
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef long long ll;

typedef struct {
    int limit;
    int id;
    int sign;
    char *dna;
} Event;

int (*trie)[26];
int *failLink, *head, *nextNode;
int *tin, *tout, *terminal;
ll *bit;

int nodes = 1, timer = 0;

void insert(char *s, int id) {
    int v = 0;

    for (int i = 0; s[i]; i++) {
        int c = s[i] - 'a';

        if (!trie[v][c])
            trie[v][c] = nodes++;

        v = trie[v][c];
    }

    terminal[id] = v;
}

void buildAC(int *queue) {
    int front = 0, rear = 0;

    for (int c = 0; c < 26; c++) {
        int u = trie[0][c];

        if (u)
            queue[rear++] = u;
    }

    while (front < rear) {
        int v = queue[front++];

        for (int c = 0; c < 26; c++) {
            int u = trie[v][c];

            if (u) {
                failLink[u] = trie[failLink[v]][c];
                queue[rear++] = u;
            } else {
                trie[v][c] = trie[failLink[v]][c];
            }
        }
    }
}

void buildEuler(int n) {
    for (int v = 1; v < n; v++) {
        int p = failLink[v];

        nextNode[v] = head[p];
        head[p] = v;
    }

    int *stack = malloc(n * sizeof(int));
    int *current = malloc(n * sizeof(int));

    int top = 0;

    stack[0] = 0;
    current[0] = head[0];
    tin[0] = ++timer;

    while (top >= 0) {
        int v = stack[top];
        int u = current[v];

        if (u != -1) {
            current[v] = nextNode[u];

            stack[++top] = u;
            current[u] = head[u];
            tin[u] = ++timer;
        } else {
            tout[v] = timer;
            top--;
        }
    }

    free(stack);
    free(current);
}

void update(int i, ll val, int n) {
    while (i <= n) {
        bit[i] += val;
        i += i & -i;
    }
}

ll query(int i) {
    ll sum = 0;

    while (i > 0) {
        sum += bit[i];
        i -= i & -i;
    }

    return sum;
}

void rangeUpdate(int l, int r, ll val, int n) {
    update(l, val, n);
    update(r + 1, -val, n);
}

int compare(const void *a, const void *b) {
    const Event *x = a;
    const Event *y = b;

    if (x->limit < y->limit) return -1;
    if (x->limit > y->limit) return 1;

    return 0;
}

int main() {
    int n, s;

    scanf("%d", &n);

    char **genes = malloc(n * sizeof(char *));
    int *health = malloc(n * sizeof(int));
    terminal = malloc(n * sizeof(int));

    char *temp = malloc(2000005);
    int totalLen = 1;

    for (int i = 0; i < n; i++) {
        scanf("%s", temp);

        int len = strlen(temp);

        genes[i] = malloc(len + 1);
        strcpy(genes[i], temp);

        totalLen += len;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &health[i]);

    trie = calloc(totalLen, sizeof(*trie));

    failLink = calloc(totalLen, sizeof(int));
    head = malloc(totalLen * sizeof(int));
    nextNode = malloc(totalLen * sizeof(int));

    tin = malloc(totalLen * sizeof(int));
    tout = malloc(totalLen * sizeof(int));

    bit = calloc(totalLen + 2, sizeof(ll));

    for (int i = 0; i < totalLen; i++)
        head[i] = -1;

    for (int i = 0; i < n; i++)
        insert(genes[i], i);

    int *queue = malloc(nodes * sizeof(int));

    buildAC(queue);
    buildEuler(nodes);

    scanf("%d", &s);

    Event *events = malloc(2 * s * sizeof(Event));

    for (int i = 0; i < s; i++) {
        int first, last;

        scanf("%d %d %s", &first, &last, temp);

        char *dna = malloc(strlen(temp) + 1);
        strcpy(dna, temp);

        events[2 * i].limit = last;
        events[2 * i].id = i;
        events[2 * i].sign = 1;
        events[2 * i].dna = dna;

        events[2 * i + 1].limit = first - 1;
        events[2 * i + 1].id = i;
        events[2 * i + 1].sign = -1;
        events[2 * i + 1].dna = dna;
    }

    qsort(events, 2 * s, sizeof(Event), compare);

    ll *answers = calloc(s, sizeof(ll));

    int added = 0;

    for (int i = 0; i < 2 * s; i++) {
        int limit = events[i].limit;

        while (added <= limit) {
            int v = terminal[added];

            rangeUpdate(
                tin[v],
                tout[v],
                health[added],
                nodes
            );

            added++;
        }

        int v = 0;
        ll total = 0;

        char *dna = events[i].dna;

        for (int j = 0; dna[j]; j++) {
            int c = dna[j] - 'a';

            v = trie[v][c];

            total += query(tin[v]);
        }

        answers[events[i].id] +=
            events[i].sign * total;
    }

    ll minimum = LLONG_MAX;
    ll maximum = LLONG_MIN;

    for (int i = 0; i < s; i++) {
        if (answers[i] < minimum)
            minimum = answers[i];

        if (answers[i] > maximum)
            maximum = answers[i];
    }

    printf("%lld %lld\n", minimum, maximum);

    return 0;
}
