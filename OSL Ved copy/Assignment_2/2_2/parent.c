#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Function to sort the array (Insertion Sort)
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter the elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    insertionSort(arr, n);

    printf("Sorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("\n[Child] Executing new program for binary search...\n");

        // Convert sorted integers to strings for execve
        char *args[n + 3]; // +3 → program name, size, NULL
        args[0] = "./child"; // program to execute

        // Pass size as argument
        char sizeStr[10];
        sprintf(sizeStr, "%d", n);  //for conversion (destination, format, value)
        args[1] = sizeStr;

        // Convert each number to string
        for (int i = 0; i < n; i++) {
            char *numStr = malloc(10);  //We don’t know how many numbers will be in the array beforehand.
                                        // So, for each element we pass to execve, we dynamically allocate a small string buffer (malloc(10)) to store that number as a string.
            sprintf(numStr, "%d", arr[i]);
            args[i + 2] = numStr;
        }

        args[n + 2] = NULL; // Null terminate args

        // Execute the child program
        execve("./child", args, NULL);

        // If execve returns, it failed
        perror("execve failed");
        exit(1);
    } else {
        // Parent process
        wait(NULL);
        printf("\n[Parent] Child process has finished.\n");
    }

    return 0;
}
