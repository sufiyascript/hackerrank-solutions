
#include <stdio.h>
#include <string.h>

char* gameOfThrones(char* s) {
    int freq[26] = {0};
    int odd = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        freq[s[i] - 'a']++;
    }

    for (int i = 0; i < 26; i++) {
        if (freq[i] % 2 != 0) {
            odd++;
        }
    }

    if (odd <= 1) {
        return "YES";
    }

    return "NO";
}

int main() {
    char s[1000001];

    scanf("%1000000s", s);

    printf("%s\n", gameOfThrones(s));

    return 0;
}
