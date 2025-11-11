#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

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

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

int main() {
    int n, choice;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter the elements:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("\n1) Demonstrate ORPHAN\n2) Demonstrate ZOMBIE\nEnter choice: ");
    scanf("%d", &choice);

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // CHILD - insertion sort
        printf("\n[Child] PID=%d, Parent PID=%d\n", getpid(), getppid());
        printf("[Child] Performing Insertion Sort...\n");
        insertionSort(arr, n);

        printf("[Child] Sorted Array (Insertion Sort): ");
        for (int i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n");

        if (choice == 1) {
            // ORPHAN DEMO
            sleep(8);   // parent will exit before this
            printf("[Child] After parent exit, new Parent PID=%d (init/systemd) → ORPHAN\n", getppid());
        }

        printf("[Child] Exiting...\n");
        exit(0);
    }

    else {
        // PARENT - bubble sort
        printf("\n[Parent] PID=%d, Child PID=%d\n", getpid(), pid);
        printf("[Parent] Performing Bubble Sort...\n");
        bubbleSort(arr, n);

        printf("[Parent] Sorted Array (Bubble Sort): ");
        for (int i = 0; i < n; i++) printf("%d ", arr[i]);
        printf("\n");

        if (choice == 1) {
            printf("[Parent] Exiting immediately → CHILD will become ORPHAN\n");
            exit(0);
        } else if (choice == 2) {
            printf("[Parent] Not calling wait(), sleeping 20s → CHILD will die but remain ZOMBIE\n");
            sleep(20);       // child exits instantly, parent not waiting → ZOMBIE
            wait(NULL);      // finally remove zombie
            printf("[Parent] After wait(), zombie cleared\n");
        }

        printf("[Parent] Exiting...\n");
    }

    return 0;
}