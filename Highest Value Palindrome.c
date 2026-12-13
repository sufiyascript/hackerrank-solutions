#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char* highestValuePalindrome(const char* s, int n, int k) {
    char* res = (char*)malloc((size_t)n + 1);
    if (!res) return NULL;
    strcpy(res, s);

    bool* changed = (bool*)calloc((size_t)n, sizeof(bool));
    if (!changed) {
        free(res);
        return NULL;
    }

    int left = 0;
    int right = n - 1;

    // Pass 1: Force palindrome validity with minimum changes
    while (left < right) {
        if (res[left] != res[right]) {
            char higher = (res[left] > res[right]) ? res[left] : res[right];
            res[left] = higher;
            res[right] = higher;
            changed[left] = true;
            k--;
            if (k < 0) {
                free(changed);
                char* impossible = (char*)malloc(3);
                if (impossible) strcpy(impossible, "-1");
                free(res);
                return impossible;
            }
        }
        left++;
        right--;
    }

    // Pass 2: Upgrade pairs to '9' using remaining changes
    left = 0;
    right = n - 1;
    while (left < right) {
        if (res[left] != '9') {
            if (changed[left] && k >= 1) {
                res[left] = '9';
                res[right] = '9';
                k--;
            } else if (!changed[left] && k >= 2) {
                res[left] = '9';
                res[right] = '9';
                k -= 2;
            }
        }
        left++;
        right--;
    }

    // If n is odd and changes remain, set the middle digit to '9'
    if (n % 2 == 1 && k > 0) {
        res[n / 2] = '9';
    }

    free(changed);
    return res;
}

int main(void) {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;

    char* s = (char*)malloc((size_t)n + 1);
    if (!s) return 0;

    if (scanf("%s", s) != 1) {
        free(s);
        return 0;
    }

    char* ans = highestValuePalindrome(s, n, k);
    if (ans) {
        printf("%s\n", ans);
        free(ans);
    }

    free(s);
    return 0;
}
