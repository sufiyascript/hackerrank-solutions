
#include <stdio.h>
#include <stdlib.h>

int activityNotifications(int expenditure_count, int* expenditure, int d) {
    int freq[201] = {0};
    int notifications = 0;

    for (int i = 0; i < d; i++) {
        freq[expenditure[i]]++;
    }

    for (int i = d; i < expenditure_count; i++) {
        int count = 0;
        int median1 = -1, median2 = -1;

        for (int j = 0; j <= 200; j++) {
            count += freq[j];

            if (median1 == -1 && count >= (d + 1) / 2) {
                median1 = j;
            }

            if (count >= (d + 2) / 2) {
                median2 = j;
                break;
            }
        }

        if (expenditure[i] >= median1 + median2) {
            notifications++;
        }

        freq[expenditure[i - d]]--;
        freq[expenditure[i]]++;
    }

    return notifications;
}

int main() {
    int n, d;
    scanf("%d %d", &n, &d);

    int expenditure[n];

    for (int i = 0; i < n; i++) {
        scanf("%d", &expenditure[i]);
    }

    int result = activityNotifications(n, expenditure, d);

    printf("%d\n", result);

    return 0;
}
