#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* highestValuePalindrome(char* s, int n, int k) {
    char* res = (char*)malloc((size_t)n + 1);
    int* changed = (int*)calloc((size_t)n, sizeof(int));
    if (!res || !changed) {
        free(res);
        free(changed);
        return NULL;
    }

    strcpy(res, s);

    int left = 0;
    int right = n - 1;

    // Pass 1: Minimum changes needed to make res a palindrome
    while (left < right) {
        if (res[left] != res[right]) {
            char max_ch = (res[left] > res[right]) ? res[left] : res[right];
            res[left] = max_ch;
            res[right] = max_ch;
            changed[left] = 1;
            changed[right] = 1;
            k--;
        }
        left++;
        right--;
    }

    if (k < 0) {
        free(changed);
        free(res);
        char* neg = (char*)malloc(3);
        if (neg) strcpy(neg, "-1");
        return neg;
    }

    // Pass 2: Upgrade pairs to '9' for the largest possible value
    left = 0;
    right = n - 1;
    while (left < right) {
        if (res[left] != '9') {
            if (changed[left] || changed[right]) {
                if (k >= 1) {
                    res[left] = '9';
                    res[right] = '9';
                    k -= 1;
                }
            } else {
                if (k >= 2) {
                    res[left] = '9';
                    res[right] = '9';
                    k -= 2;
                }
            }
        }
        left++;
        right--;
    }

    // Middle digit for odd-length strings
    if (n % 2 == 1 && k > 0) {
        res[n / 2] = '9';
    }

    free(changed);
    return res;
}

int main(void) {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) {
        return 0;
    }

    char* s = (char*)malloc((size_t)n + 1);
    if (!s) {
        return 0;
    }

    if (scanf("%s", s) == 1) {
        char* ans = highestValuePalindrome(s, n, k);
        if (ans) {
            printf("%s\n", ans);
            free(ans);
        }
    }

    free(s);
    return 0;
}
