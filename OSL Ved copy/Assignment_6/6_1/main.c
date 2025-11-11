#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PAGES 20     // Length of page reference string
#define MAX_PAGE_NUM 10  // Page numbers range from 0 to 9
#define MAX_FRAMES 7     // Max number of frames

// ---------- Generate Random Page Reference String ----------
void generatePageReference(int pages[], int n) {
    for (int i = 0; i < n; i++) {
        pages[i] = rand() % MAX_PAGE_NUM;
    }
}

// ---------- FIFO PAGE REPLACEMENT ----------
int fifo(int pages[], int n, int frameCount) {
    int frames[MAX_FRAMES];
    int pageFaults = 0;
    int nextToReplace = 0;

    for (int i = 0; i < frameCount; i++)
        frames[i] = -1;

    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        if (!found) {
            frames[nextToReplace] = pages[i];
            nextToReplace = (nextToReplace + 1) % frameCount;
            pageFaults++;
        }
    }

    return pageFaults;
}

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

        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                timeStamp[j] = counter++;
                break;
            }
        }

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

// ---------- MAIN FUNCTION ----------
int main() {
    int pages[MAX_PAGES];
    srand(time(0));  // Seed for random number generation

    generatePageReference(pages, MAX_PAGES);

    printf("=== PAGE REPLACEMENT ALGORITHMS (FIFO | LRU) ===\n\n");

    printf("Page Reference String (%d pages):\n", MAX_PAGES);
    for (int i = 0; i < MAX_PAGES; i++)
        printf("%d ", pages[i]);
    printf("\n\n");

    printf("Frames | FIFO Faults | LRU Faults\n");
    printf("-------------------------------\n");

    for (int frameCount = 1; frameCount <= MAX_FRAMES; frameCount++) {
        int fifoFaults = fifo(pages, MAX_PAGES, frameCount);
        int lruFaults = lru(pages, MAX_PAGES, frameCount);

        printf("  %d\t|\t%2d\t|\t%2d\n", frameCount, fifoFaults, lruFaults);
    }

    return 0;
}