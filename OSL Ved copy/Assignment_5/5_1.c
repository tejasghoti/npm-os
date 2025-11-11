#include <stdio.h>

int isSafe(int n, int m, int alloc[n][m], int need[n][m], int avail[m], int safeSeq[n])
{
    int finish[n];
    int work[m];

    for(int i=0;i<m;i++) work[i] = avail[i];
    for(int i=0;i<n;i++) finish[i] = 0;

    int count = 0;

    while(count < n)
    {
        int found = 0;
        for(int i=0;i<n;i++)
        {
            if(finish[i] == 0)
            {
                int flag = 0;
                for(int j=0;j<m;j++)
                {
                    if(need[i][j] > work[j])
                    {
                        flag = 1;
                        break;
                    }
                }

                if(flag == 0)
                {
                    for(int k=0;k<m;k++)
                        work[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if(!found) return 0;  // unsafe
    }
    return 1; // safe
}

int main(){

    int n, m, i, j;
    printf("Enter number of processes : ");
    scanf("%d",&n);

    printf("Enter number of resources : ");
    scanf("%d",&m);

    int alloc[n][m], max[n][m], avail[m], need[n][m], safeSeq[n];

    printf("Enter allocation matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<m;j++)
            scanf("%d",&alloc[i][j]);

    printf("Enter maximum requirement matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<m;j++)
            scanf("%d",&max[i][j]);

    printf("Enter available resources:\n");
    for(j=0;j<m;j++)
        scanf("%d",&avail[j]);

    for(i=0;i<n;i++)
        for(j=0;j<m;j++)
            need[i][j] = max[i][j] - alloc[i][j];

    printf("\nNeed Matrix:\n");
    for(i=0;i<n;i++){
        for(j=0;j<m;j++)
            printf("%d ",need[i][j]);
        printf("\n");
    }

    if(isSafe(n,m,alloc,need,avail,safeSeq))
    {
        printf("\nSystem is in SAFE state.\nSafe Sequence: < ");
        for(i=0;i<n;i++) printf("P%d ",safeSeq[i]);
        printf(">\n");
    }
    else {
        printf("\nSystem is in UNSAFE STATE.\n");
    }

    return 0;
}