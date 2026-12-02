
#include <stdio.h>
#include <stdlib.h>

long long mergeSort(int arr[], int temp[], int left, int right)
{
    long long shifts = 0;

    if (left < right)
    {
        int mid = left + (right - left) / 2;

        shifts += mergeSort(arr, temp, left, mid);
        shifts += mergeSort(arr, temp, mid + 1, right);

        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right)
        {
            if (arr[i] <= arr[j])
                temp[k++] = arr[i++];
            else
            {
                temp[k++] = arr[j++];
                shifts += mid - i + 1;
            }
        }

        while (i <= mid)
            temp[k++] = arr[i++];

        while (j <= right)
            temp[k++] = arr[j++];

        for (i = left; i <= right; i++)
            arr[i] = temp[i];
    }

    return shifts;
}

int main()
{
    int t;
    scanf("%d", &t);

    while (t--)
    {
        int n;
        scanf("%d", &n);

        int *arr = malloc(n * sizeof(int));
        int *temp = malloc(n * sizeof(int));

        for (int i = 0; i < n; i++)
            scanf("%d", &arr[i]);

        long long result = mergeSort(arr, temp, 0, n - 1);

        printf("%lld\n", result);

        free(arr);
        free(temp);
    }

    return 0;
}
