#include <stdio.h>
#include <stdlib.h>

int isSafe(int n,int m, int alloc[n][m],int need[n][m],int avail[m],int safeSeq[n] ){
    int finish[n];
    int work[m];

    for(int i=0;i<n;i++){
        finish[i]=0;
    }
    for(int i=0;i<m;i++){
        work[i]=avail[i];
    }


    int count=0;

    while(count<n){
        int found=0;

        for(int i=0;i<n;i++){
            if(finish[i]==0){
                int flag=0;
                for(int j=0;j<m;j++){
                    if(need[i][j]>work[j]){
                        flag=1;
                        break;
                    }
                }

                if(flag==0){
                    for(int j=0;j<m;j++){
                        work[j]+=alloc[i][j];
                    }

                    safeSeq[count++]=i;
                    finish[i]=1;
                    found=1;
                }
            }
        }

        if(!found)return 0;
    }
    return 1;
}


int main(){
//     int n,m,i,j,k;

//     printf("Enter number of process:");
//     scanf("%d",&n);

//     printf("Enter number of resources:");
//     scanf("%d",&m);

//     int alloc[n][m],max[n][m];
//     int avail[m];
//     int need[n][m];
//     int safeSeq[n];

// printf("enter allocation matrix:\n");

//     for(int i=0;i<n;i++){
//         for(int j=0;j<m;j++){
//             scanf("%d",&alloc[i][j]);
//         }
//     }

//     printf("enter max matrix:\n");
//      for(int i=0;i<n;i++){
//         for(int j=0;j<m;j++){
//             scanf("%d",&max[i][j]);
//         }
//     }


//     printf("enter available:\n");

//         for(int j=0;j<m;j++){
//             scanf("%d",&avail[j]);
//         }

// //calculating need matrix
//         for(int i=0;i<n;i++){
//         for(int j=0;j<m;j++){
//            need[i][j]=max[i][j]-alloc[i][j];
//         }
//     }
// printf("Need Matrix:\n");

//     for(int i=0;i<n;i++){
//         for(int j=0;j<m;j++){
//            printf("%d ",need[i][j]);
//            printf("\n");
//         }
//     }


//     if(isSafe(n,m,alloc,need,avail,safeSeq)){
//         printf("\n SYstem is safe\n Following is the safe Sequence\n");
//         for(int i=0;i<n;i++){
//             printf("P%d ",safeSeq[i]);

//         }
//         printf("\n");
//     }else{
//         printf("System is not safe");
//     }


//     return 0;



int n,m,i,j,k;

FILE *fp=fopen("state.txt","r");

if(!fp){
    printf("file does not exist");
    return 1;
}

fscanf(fp,"%d",n);
fscanf(fp,"%d",m);

int alloc[n][m],need[n][m],max[n][m];
int avail[m],safeSeq[n];

for(int i=0;i<n;i++){
    for(int j=0;j<m;j++){
        fscanf(fp,"%d",&alloc[i][j]);
    }
}

for(int i=0;i<n;i++){
    for(int j=0;j<m;j++){
        fscanf(fp,"%d",&max[i][j]);
    }
}

  for(int j=0;j<m;j++){
        fscanf(fp,"%d",&avail[j]);
    }


    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            need[i][j]=max[i][j]-alloc[i][j];
        }
    }


    printf("Need matrxi:\n");

  for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            printf("%d ",need[i][j]);
        }
    }

    if(isSafe(n,m,alloc,need,avail,safeSeq)){
        printf("System is safe\n");
        printf("Safe sequence:");

        for(int i=0;i<n;i++){
            printf("%d ",safeSeq[i]);
        }

    }else{
        printf("system is not safae");
    }


    int p;
    int req[m];


    printf("Enter the process number :");
    scanf("%d",&p);

    printf("Ente the request vectore");
    for(int i=0;i<m;i++){
        scanf("%d",&req[i]);
    }

    for(int i=0;i<n;i++){
        if(req[i]>avail[i]){
            printf("error");
            return 0;
        }
    }
    for(int i=0;i<n;i++){
        if(req[i]>need[p][i]){
            printf("error");
            return 0;
        }
    }


    //pretned

    for(int i=0;i<m;i++){
        avail[i]-=req[i];
        alloc[p][i]+=req[i];
        need[p][i]-=req[i];
    }


     if(isSafe(n,m,alloc,need,avail,safeSeq)){
        printf("System is safe\n");
        printf("Safe sequence:");

        for(int i=0;i<n;i++){
            printf("%d ",safeSeq[i]);
        }

    }else{
        printf("system is not safae");
    }

    return 0;


    




}