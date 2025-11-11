#include <stdio.h>

int isSafe(int n, int m, int alloc[n][m], int need[n][m], int avail[m], int safeSeq[n]) {

    int finish[n];
    int work[m];

    for (int i = 0; i < m; i++) work[i] = avail[i];
    for (int i = 0; i < n; i++) finish[i] = 0;

    int count = 0;

    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int flag = 0;
                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        flag = 1;
                        break;
                    }
                }

                if (flag == 0) {
                    for (int k = 0; k < m; k++)
                        work[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) break;
    }
    return (count == n);
}

int main() {
    int n, m;
    int i, j;

    FILE *fp = fopen("state.txt", "r");
    if (!fp) {
        printf("Error: Could not open file state.txt\n");
        return 1;
    }

    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &m);

    int alloc[n][m], max[n][m], avail[m];
    int need[n][m], safeSeq[n];

    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            fscanf(fp, "%d", &alloc[i][j]);

    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            fscanf(fp, "%d", &max[i][j]);

    for (i = 0; i < m; i++)
        fscanf(fp, "%d", &avail[i]);

    fclose(fp);

    // Need = Max - Alloc
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    printf("\n--- Initial System State ---\n");

    // first safety check
    if (isSafe(n, m, alloc, need, avail, safeSeq)) {
        printf("\n✅ System is SAFE.\nSafe Sequence: < ");
        for (i = 0; i < n; i++) printf("P%d ", safeSeq[i]);
        printf(">\n");
    } else {
        printf("\n⚠️ System is UNSAFE!\n");
    }

    // NEW REQUEST
    int p;
    printf("\nEnter process number making request (0 to %d): ", n-1);
    scanf("%d", &p);

    int req[m];
    printf("Enter request vector of %d resources: ", m);
    for (i = 0; i < m; i++) scanf("%d", &req[i]);

    // check <= need
    for (i = 0; i < m; i++) {
        if (req[i] > need[p][i]) {
            printf("\n❌ exceeds max claim!\n");
            return 0;
        }
    }

    // check <= avail
    for (i = 0; i < m; i++) {
        if (req[i] > avail[i]) {
            printf("\n❌ not available now.\n");
            return 0;
        }
    }

    // pretend allocate
    for (i = 0; i < m; i++) {
        avail[i] -= req[i];
        alloc[p][i] += req[i];
        need[p][i] -= req[i];
    }

    // second check using same function
    if (isSafe(n, m, alloc, need, avail, safeSeq)) {
        printf("\n✅ Request can be granted safely.\nNew Safe Sequence: < ");
        for (i = 0; i < n; i++) printf("P%d ", safeSeq[i]);
        printf(">\n");
    } else {
        printf("\n🚫 Request leads to UNSAFE state.\n");
    }

    return 0;
}