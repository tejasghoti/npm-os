#include<stdio.h>
#include<stdlib.h>

#define DISK_SIZE 500


void sort(int requests[],int n){
    for(int i=0;i<n;i++){
        for(int j=0;j<n-1-i;j++){
            if(requests[j]>requests[j+1]){
                int temp=requests[j];
                requests[j]=requests[j+1];
                requests[j+1]=temp;
            }
        }
    }
}



void CSCAN(int requests[],int n,int head){
    int total=0;
    int left[100],right[100];
    int lCount=0;
    int rCount=0;


    for(int i=0;i<n;i++){
        if(requests[i]>=head){
            right[rCount++]=requests[i];
        }else{
            left[lCount++]=requests[i];
        }
    }
    sort(right,rCount);
    sort(left,lCount);



   printf("SCAN ORDER:\n");

for(int i=0;i<rCount;i++){
    printf("%d ", right[i]);
    total += abs(head-right[i]);
    head = right[i];
}

total += abs((DISK_SIZE - 1) - head);
head = 0;
printf("%d ", head);

for(int i=0; i<lCount; i++){
    printf("%d ", left[i]);
    total += abs(head-left[i]);
    head = left[i];
}

printf("\nTotal cylinder movements %d\n", total);
printf("Average seek distance %d\n", total/n);
}

void CLOOK(int requests[],int n,int head){
    int total=0;
    int left[100],right[100];
    int lCount=0;
    int rCount=0;


    for(int i=0;i<n;i++){
        if(requests[i]>=head){
            right[rCount++]=requests[i];
        }else{
            left[lCount++]=requests[i];
        }
    }
    sort(right,rCount);
    sort(left,lCount);



   printf("LOOK ORDER:\n");

for(int i=0;i<rCount;i++){
    printf("%d ", right[i]);
    total += abs(head-right[i]);
    head = right[i];
}
    head=left[0];
    printf("%d ",head);


    for(int i=1;i<lCount;i++){
        printf("%d ",left[i]);
        total+=abs(head-left[i]);
        head=left[i];
      
    }


printf("\nTotal cylinder movements %d\n", total);
printf("Average seek distance %d\n", total/n);
}

int main(){
    int head=85;
    int requests[]={ 10, 229, 39, 400, 18, 145, 120, 480, 20, 250};

int n = sizeof(requests)/sizeof(requests[0]);
    printf("Initial head position %d\n",head);
    CSCAN(requests,n,head);
    CLOOK(requests,n,head);


    printf("LOOK is better");
    return 0;

}