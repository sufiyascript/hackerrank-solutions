
#include <stdio.h>
#include <string.h>

int stringConstruction(char* s) {
    int visited[26] = {0};
    int cost = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        int index = s[i] - 'a';

        if (visited[index] == 0) {
            visited[index] = 1;
            cost++;
        }
    }

    return cost;
}

int main() {
    int n;
    scanf("%d", &n);

    char s[100001];

    for (int i = 0; i < n; i++) {
        scanf("%s", s);
        printf("%d\n", stringConstruction(s));
    }

    return 0;
}
