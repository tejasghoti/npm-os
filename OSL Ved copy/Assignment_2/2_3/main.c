#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Function to check if a number is prime
int isPrime(int num) {
    if (num < 2) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

// Function to generate and print first n prime numbers
void printPrimes(int n) {
    int count = 0, num = 2;
    while (count < n) {
        if (isPrime(num)) {
            printf("%d ", num);
            count++;
        }
        num++;
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <positive_integer>\n", argv[0]);
        exit(1);
    }

    int n = atoi(argv[1]);  // convert argument to integer
    if (n <= 0) {
        fprintf(stderr, "Error: Please provide a positive integer.\n");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("[Child] PID = %d, Parent PID = %d\n", getpid(), getppid());
        printf("[Child] First %d prime numbers are:\n", n);
        printPrimes(n);
        printf("[Child] Finished generating primes.\n");
        exit(0);
    } else {
        // Parent process
        printf("[Parent] PID = %d, Child PID = %d\n", getpid(), pid);
        printf("[Parent] Waiting for child to complete...\n");
        wait(NULL);
        printf("[Parent] Child process finished. Exiting.\n");
    }

    return 0;
}
