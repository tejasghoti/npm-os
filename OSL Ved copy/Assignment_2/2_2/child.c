#include <stdio.h>
#include <stdlib.h>

// Binary Search Function
int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: ./child <size> <sorted_numbers...>\n");
        exit(1);
    }

    int n = atoi(argv[1]);  //atoi() = ASCII to Integer
//                          It converts a string (like "123") back into an integer (like 123).
    int arr[n];
    for (int i = 0; i < n; i++) {
        arr[i] = atoi(argv[i + 2]);
    }

    printf("\n[Child] Received sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    int key;
    printf("[Child] Enter element to search: ");
    scanf("%d", &key);

    int result = binarySearch(arr, n, key);
    if (result != -1)
        printf("[Child] Element %d found at index %d\n", key, result);
    else
        printf("[Child] Element %d not found in array\n", key);

    return 0;
}
