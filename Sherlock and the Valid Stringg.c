
#include <stdio.h>
#include <string.h>

int main() {
    char s[100001];
    int freq[26] = {0};
    int count[100001] = {0};

    scanf("%100000s", s);

    int n = strlen(s);

    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }

    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            count[freq[i]]++;
        }
    }

    int distinct = 0;
    int f1 = 0, f2 = 0;
    int c1 = 0, c2 = 0;

    for (int i = 1; i <= n; i++) {
        if (count[i] > 0) {
            distinct++;

            if (distinct == 1) {
                f1 = i;
                c1 = count[i];
            } else if (distinct == 2) {
                f2 = i;
                c2 = count[i];
            } else {
                printf("NO\n");
                return 0;
            }
        }
    }

    if (distinct == 1) {
        printf("YES\n");
    }
    else if (distinct == 2) {
        if ((f1 == 1 && c1 == 1) ||
            (f2 == 1 && c2 == 1) ||
            (f1 - f2 == 1 && c1 == 1) ||
            (f2 - f1 == 1 && c2 == 1)) {
            printf("YES\n");
        } else {
            printf("NO\n");
        }
    }
    else {
        printf("NO\n");
    }

    return 0;
}
