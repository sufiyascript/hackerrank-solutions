
#include <stdio.h>
#include <string.h>

int palindromeIndex(char* s) {
    int left = 0;
    int right = strlen(s) - 1;

    while (left < right) {
        if (s[left] != s[right]) {

            int i = left + 1;
            int j = right;

            while (i < j && s[i] == s[j]) {
                i++;
                j--;
            }

            if (i >= j) {
                return left;
            }

            i = left;
            j = right - 1;

            while (i < j && s[i] == s[j]) {
                i++;
                j--;
            }

            if (i >= j) {
                return right;
            }

            return -1;
        }

        left++;
        right--;
    }

    return -1;
}

int main() {
    int q;
    scanf("%d", &q);

    while (q--) {
        char s[100005];
        scanf("%s", s);

        printf("%d\n", palindromeIndex(s));
    }

    return 0;
}
