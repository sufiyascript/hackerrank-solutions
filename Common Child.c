#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int commonChild(const char *s1, const char *s2) {
    int n = (int)strlen(s1);
    int m = (int)strlen(s2);

    // Use two 1D arrays to keep memory usage small and fast
    int *prev = (int *)calloc((size_t)m + 1, sizeof(int));
    int *curr = (int *)calloc((size_t)m + 1, sizeof(int));

    if (!prev || !curr) {
        free(prev);
        free(curr);
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        curr[0] = 0;
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                curr[j] = prev[j - 1] + 1;
            } else {
                curr[j] = max_int(prev[j], curr[j - 1]);
            }
        }
        // Swap row pointers for the next iteration
        int *temp = prev;
        prev = curr;
        curr = temp;
    }

    int ans = prev[m];
    free(prev);
    free(curr);
    return ans;
}

int main(void) {
    char *s1 = NULL;
    char *s2 = NULL;
    size_t cap1 = 0, cap2 = 0;

    if (getline(&s1, &cap1, stdin) != -1) {
        s1[strcspn(s1, "\r\n")] = '\0';
    }
    if (getline(&s2, &cap2, stdin) != -1) {
        s2[strcspn(s2, "\r\n")] = '\0';
    }

    if (s1 && s2) {
        printf("%d\n", commonChild(s1, s2));
    }

    free(s1);
    free(s2);
    return 0;
}
