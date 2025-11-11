#include <stdio.h>

#define MAX 20

// Function to check if page is already present
int is_present(int frames[], int n, int page) {
    for (int i = 0; i < n; i++)
        if (frames[i] == page)
            return 1;
    return 0;
}

// Find LRU index
int find_lru(int recent[], int n) {
    int min = recent[0], pos = 0;
    for (int i = 1; i < n; i++) {
        if (recent[i] < min) {
            min = recent[i];
            pos = i;
        }
    }
    return pos;
}

// Find Optimal replacement index
int find_optimal(int ref[], int frames[], int n, int index, int ref_len) {
    int farthest = index, pos = -1;

    for (int i = 0; i < n; i++) {
        int j;
        for (j = index; j < ref_len; j++) {
            if (frames[i] == ref[j])
                break;
        }
        if (j == ref_len) // Page not used again
            return i;
        if (j > farthest) {
            farthest = j;
            pos = i;
        }
    }
    return (pos == -1) ? 0 : pos;
}

// LRU Page Replacement
int LRU(int ref[], int ref_len, int frame_count) {
    int frames[MAX], recent[MAX], time = 0, page_faults = 0, count = 0;

    for (int i = 0; i < frame_count; i++)
        frames[i] = -1;

    for (int i = 0; i < ref_len; i++) {
        int page = ref[i];

        if (is_present(frames, frame_count, page)) {
            // Update usage time
            for (int j = 0; j < frame_count; j++)
                if (frames[j] == page)
                    recent[j] = ++time;
        } else {
            page_faults++;
            if (count < frame_count) {
                frames[count] = page;
                recent[count] = ++time;
                count++;
            } else {
                int pos = find_lru(recent, frame_count);
                frames[pos] = page;
                recent[pos] = ++time;
            }
        }
    }
    return page_faults;
}

// Optimal Page Replacement
int OPTIMAL(int ref[], int ref_len, int frame_count) {
    int frames[MAX], count = 0, page_faults = 0;

    for (int i = 0; i < frame_count; i++)
        frames[i] = -1;

    for (int i = 0; i < ref_len; i++) {
        int page = ref[i];
        if (is_present(frames, frame_count, page))
            continue;

        page_faults++;
        if (count < frame_count)
            frames[count++] = page;
        else {
            int pos = find_optimal(ref, frames, frame_count, i + 1, ref_len);
            frames[pos] = page;
        }
    }
    return page_faults;
}

int main() {
    int ref[] = {1, 2, 3, 4, 1, 2, 5, 1, 1, 2, 3, 4, 5};
    int ref_len = sizeof(ref) / sizeof(ref[0]);
    int frame_sizes[] = {3, 4};

    printf("Page Reference String: ");
    for (int i = 0; i < ref_len; i++)
        printf("%d ", ref[i]);
    printf("\n\nFrame\tOptimal\tLRU\n-------------------\n");

    for (int i = 0; i < 2; i++) {
        int frames = frame_sizes[i];
        int optimal_faults = OPTIMAL(ref, ref_len, frames);
        int lru_faults = LRU(ref, ref_len, frames);
        printf("%d\t%d\t%d\n", frames, optimal_faults, lru_faults);
    }

    return 0;
}
