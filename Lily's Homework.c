
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int index;
} Pair;

int compareAsc(const void *a, const void *b) {
    Pair *x = (Pair *)a;
    Pair *y = (Pair *)b;

    return (x->value > y->value) - (x->value < y->value);
}

int compareDesc(const void *a, const void *b) {
    Pair *x = (Pair *)a;
    Pair *y = (Pair *)b;

    return (y->value > x->value) - (y->value < x->value);
}

int countSwaps(Pair arr[], int n) {
    int visited[n];
    int swaps = 0;

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    for (int i = 0; i < n; i++) {
        if (visited[i])
            continue;

        int cycle = 0;
        int j = i;

        while (!visited[j]) {
            visited[j] = 1;
            j = arr[j].index;
            cycle++;
        }

        if (cycle > 1)
            swaps += cycle - 1;
    }

    return swaps;
}

int lilysHomework(int n, int arr[]) {
    Pair asc[n], desc[n];

    for (int i = 0; i < n; i++) {
        asc[i].value = arr[i];
        asc[i].index = i;

        desc[i].value = arr[i];
        desc[i].index = i;
    }

    qsort(asc, n, sizeof(Pair), compareAsc);
    qsort(desc, n, sizeof(Pair), compareDesc);

    int a = countSwaps(asc, n);
    int b = countSwaps(desc, n);

    return (a < b) ? a : b;
}

int main() {
    int n;
    scanf("%d", &n);

    int arr[n];

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("%d\n", lilysHomework(n, arr));

    return 0;
}
