#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_steady(const int count[256], int target) {
    return count['A'] <= target &&
           count['C'] <= target &&
           count['G'] <= target &&
           count['T'] <= target;
}

int steadyGene(const char *gene) {
    int n = (int)strlen(gene);
    int target = n / 4;
    int count[256] = {0};

    for (int i = 0; i < n; i++) {
        count[(unsigned char)gene[i]]++;
    }

    if (is_steady(count, target)) {
        return 0;
    }

    int ans = n;
    int left = 0;

    for (int right = 0; right < n; right++) {
        count[(unsigned char)gene[right]]--;

        while (left <= right && is_steady(count, target)) {
            int len = right - left + 1;
            if (len < ans) {
                ans = len;
            }
            count[(unsigned char)gene[left]]++;
            left++;
        }
    }

    return ans;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    char *gene = (char *)malloc((size_t)n + 1);
    if (!gene) {
        return 1;
    }

    if (scanf("%s", gene) != 1) {
        free(gene);
        return 0;
    }

    printf("%d\n", steadyGene(gene));

    free(gene);
    return 0;
}
