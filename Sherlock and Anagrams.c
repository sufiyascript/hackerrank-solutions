#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// qsort ke liye comparator function
int cmp_char(const void *a, const void *b) {
    char ca = *(const char *)a;
    char cb = *(const char *)b;
    return (ca > cb) - (ca < cb);
}

int cmp_str(const void *a, const void *b) {
    const char *sa = *(const char * const *)a;
    const char *sb = *(const char * const *)b;
    return strcmp(sa, sb);
}

int sherlockAndAnagrams(char* s) {
    int n = (int)strlen(s);
    int max_subs = n * (n + 1) / 2;
    char **subs = (char **)malloc((size_t)max_subs * sizeof(char *));
    int idx = 0;

    // Sabhi substrings nikal kar unhe sort kar lo
    for (int start = 0; start < n; start++) {
        for (int len = 1; start + len <= n; len++) {
            char *sub = (char *)malloc((size_t)(len + 1));
            memcpy(sub, s + start, (size_t)len);
            sub[len] = '\0';
            qsort(sub, (size_t)len, sizeof(char), cmp_char);
            subs[idx++] = sub;
        }
    }

    // Sorted substrings ko group karne ke liye sort karo
    qsort(subs, (size_t)idx, sizeof(char *), cmp_str);

    long long total_pairs = 0;
    int i = 0;
    while (i < idx) {
        long long count = 1;
        while (i + 1 < idx && strcmp(subs[i], subs[i + 1]) == 0) {
            count++;
            i++;
        }
        total_pairs += (count * (count - 1)) / 2;
        i++;
    }

    // Memory free karna mat bhoolna
    for (int k = 0; k < idx; k++) {
        free(subs[k]);
    }
    free(subs);

    return (int)total_pairs;
}

int main() {
    int q;
    if (scanf("%d", &q) != 1) return 0;

    char s[105];
    for (int t = 0; t < q; t++) {
        scanf("%104s", s);
        printf("%d\n", sherlockAndAnagrams(s));
    }
    return 0;
}
