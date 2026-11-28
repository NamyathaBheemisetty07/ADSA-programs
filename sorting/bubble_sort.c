/*
 * Bubble Sort in C (ADSA)
 *
 * Repeatedly compares adjacent elements and swaps them if they are
 * in the wrong order. After each pass, the largest remaining element
 * "bubbles up" to its correct position at the end.
 *
 * Time Complexity : Best O(n) (already sorted, with the swapped flag)
 *                   Average/Worst O(n^2)
 * Space Complexity: O(1)
 * Stable          : Yes
 * In-place        : Yes
 */

#include <stdio.h>

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;

        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }

        /* No swaps in this pass => array is already sorted */
        if (!swapped)
            break;
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Before sorting: ");
    printArray(arr, n);

    bubbleSort(arr, n);

    printf("After sorting : ");
    printArray(arr, n);

    return 0;
}
