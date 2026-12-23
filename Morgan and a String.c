#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100005

/* Returns 1 if suffix (a + i) is lexicographically <= suffix (b + j), else 0 */
static int pick_first_is_a(const char *a, int i, int n,
                           const char *b, int j, int m) {
    while (i < n && j < m) {
        if (a[i] != b[j]) {
            return a[i] < b[j];
        }
        i++;
        j++;
    }
    /* Sentinel comparison: exhausted string behaves as having '[' ('Z' + 1) */
    char ca = (i < n) ? a[i] : ('Z' + 1);
    char cb = (j < m) ? b[j] : ('Z' + 1);
    return ca <= cb;
}

void morgan_and_string(const char *a, const char *b, char *out) {
    int n = (int)strlen(a);
    int m = (int)strlen(b);
    int i = 0, j = 0, k = 0;

    while (i < n && j < m) {
        if (a[i] < b[j]) {
            out[k++] = a[i++];
        } else if (a[i] > b[j]) {
            out[k++] = b[j++];
        } else {
            if (pick_first_is_a(a, i, n, b, j, m)) {
                char c = a[i];
                while (i < n && a[i] == c) {
                    out[k++] = a[i++];
                }
            } else {
                char c = b[j];
                while (j < m && b[j] == c) {
                    out[k++] = b[j++];
                }
            }
        }
    }

    while (i < n) {
        out[k++] = a[i++];
    }
    while (j < m) {
        out[k++] = b[j++];
    }
    out[k] = '\0';
}

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) {
        return 0;
    }

    char *a = (char *)malloc(MAX_LEN);
    char *b = (char *)malloc(MAX_LEN);
    char *out = (char *)malloc(2 * MAX_LEN);
    if (!a || !b || !out) {
        free(a);
        free(b);
        free(out);
        return 1;
    }

    for (int tc = 0; tc < t; tc++) {
        if (scanf("%100004s %100004s", a, b) != 2) {
            break;
        }
        morgan_and_string(a, b, out);
        printf("%s\n", out);
    }

    free(a);
    free(b);
    free(out);
    return 0;
}
