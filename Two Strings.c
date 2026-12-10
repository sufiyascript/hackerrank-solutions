#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100005

const char* twoStrings(const char* s1, const char* s2) {
    bool seen[26] = {false};

    for (size_t i = 0; s1[i] != '\0'; i++) {
        if (s1[i] >= 'a' && s1[i] <= 'z') {
            seen[s1[i] - 'a'] = true;
        }
    }

    for (size_t i = 0; s2[i] != '\0'; i++) {
        if (s2[i] >= 'a' && s2[i] <= 'z') {
            if (seen[s2[i] - 'a']) {
                return "YES";
            }
        }
    }

    return "NO";
}

int main(void) {
    int p;
    if (scanf("%d", &p) != 1) {
        return 0;
    }

    char s1[MAX_LEN];
    char s2[MAX_LEN];

    for (int t = 0; t < p; t++) {
        if (scanf("%100004s %100004s", s1, s2) == 2) {
            printf("%s\n", twoStrings(s1, s2));
        }
    }

    return 0;
}
