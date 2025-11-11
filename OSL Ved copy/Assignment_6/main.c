#include <stdio.h>

#define MAX_PAGES 13
#define MAX_FRAMES 4

// ---------- LRU PAGE REPLACEMENT ----------
int lru(int pages[], int n, int frameCount) {
    int frames[MAX_FRAMES], timeStamp[MAX_FRAMES];
    int pageFaults = 0, counter = 0;

    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
        timeStamp[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        int found = 0;

        // Check if page exists in frame
        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                timeStamp[j] = counter++;  // Update timestamp
                break;
            }
        }

        // Page not found, replace least recently used
        if (!found) {
            int lruIndex = 0;
            for (int j = 1; j < frameCount; j++) {
                if (timeStamp[j] < timeStamp[lruIndex])
                    lruIndex = j;
            }

            frames[lruIndex] = pages[i];
            timeStamp[lruIndex] = counter++;
            pageFaults++;
        }
    }

    return pageFaults;
}

// ---------- OPTIMAL PAGE REPLACEMENT ----------
int findOptimalReplaceIndex(int pages[], int frames[], int n, int currIndex, int frameCount) {
    int farthest = currIndex, pos = -1;

    for (int i = 0; i < frameCount; i++) {
        int j;
        for (j = currIndex; j < n; j++) {
            if (frames[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    pos = i;
                }
                break;
            }
        }

        // Page not referenced again in the future
        if (j == n)
            return i;
    }

    // If all are referenced, replace farthest one
    if (pos == -1)
        return 0;
    return pos;
}

int optimal(int pages[], int n, int frameCount) {
    int frames[MAX_FRAMES];
    int pageFaults = 0;

    for (int i = 0; i < frameCount; i++)
        frames[i] = -1;

    for (int i = 0; i < n; i++) {
        int found = 0;

        // Check if page exists in frame
        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        // Page not found, replace using optimal policy
        if (!found) {
            int pos = findOptimalReplaceIndex(pages, frames, n, i + 1, frameCount);
            frames[pos] = pages[i];
            pageFaults++;
        }
    }

    return pageFaults;
}

// ---------- MAIN ----------
int main() {
    int pages[MAX_PAGES] = {1, 2, 3, 4, 1, 2, 5, 1, 1, 2, 3, 4, 5};
    int n = MAX_PAGES;

    printf("=== PAGE REPLACEMENT ALGORITHMS (Optimal | LRU) ===\n\n");

    printf("Page Reference String:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", pages[i]);
    printf("\n\n");

    // Frame sizes 3 and 4 as per question
    int frameSizes[2] = {3, 4};

    printf("Frames | OPTIMAL Faults | LRU Faults\n");
    printf("-----------------------------------\n");

    for (int i = 0; i < 2; i++) {
        int fCount = frameSizes[i];
        int optFaults = optimal(pages, n, fCount);
        int lruFaults = lru(pages, n, fCount);
        printf("  %d\t|\t%2d\t\t|\t%2d\n", fCount, optFaults, lruFaults);
    }

    return 0;
}