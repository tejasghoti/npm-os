#include <stdio.h>
#include <stdlib.h>

struct process {
    int pid, arrivalTime, burstTime, completionTime, turnAroundTime, waitingTime, isDone;
};

void sortByArrival(struct process p[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-1-i; j++) {
            if(p[j].arrivalTime > p[j+1].arrivalTime) {
                struct process temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
            }
        }
    }
}

void FCFS(struct process p[], int n) {
    int currentTime = 0;
    float totalWaitingTime=0, totalTurnAroundTime=0;

    printf("\nGANTT CHART\n");
    printf("_________________\n|");

    for(int i=0;i<n;i++){
        if(currentTime < p[i].arrivalTime)
            currentTime = p[i].arrivalTime;

        currentTime += p[i].burstTime;
        p[i].completionTime = currentTime;

        p[i].turnAroundTime = p[i].completionTime - p[i].arrivalTime;
        p[i].waitingTime = p[i].turnAroundTime - p[i].burstTime;

        totalWaitingTime += p[i].waitingTime;
        totalTurnAroundTime += p[i].turnAroundTime;

        printf(" P%d |", p[i].pid);
    }

    printf("\n_________________\n0 ");
    currentTime = 0;
    for(int i=0;i<n;i++){
        if(currentTime < p[i].arrivalTime) currentTime = p[i].arrivalTime;
        currentTime += p[i].burstTime;
        printf("%d ", currentTime);
    }

    printf("\nAverage Waiting Time: %.2f", totalWaitingTime/n);
    printf("\nAverage Turn Around Time: %.2f\n", totalTurnAroundTime/n);
}

void SJF(struct process p[], int n) {
    int currentTime=0, completedCount=0;
    float totalWaitingTime=0, totalTurnAroundTime=0;
    int order[n], orderCount=0;

    for(int i=0;i<n;i++) p[i].isDone=0;

    printf("\nGANTT CHART\n");
    printf("_________________\n|");

    while(completedCount<n){
        int selectedIndex=-1, minBurstTime=99999;

        for(int i=0;i<n;i++){
            if(p[i].arrivalTime<=currentTime && !p[i].isDone && p[i].burstTime<minBurstTime){
                selectedIndex=i;
                minBurstTime=p[i].burstTime;
            }
        }

        if(selectedIndex==-1){ currentTime++; continue; }

        printf(" P%d |", p[selectedIndex].pid);

        currentTime+=p[selectedIndex].burstTime;
        p[selectedIndex].completionTime=currentTime;

        p[selectedIndex].turnAroundTime=p[selectedIndex].completionTime - p[selectedIndex].arrivalTime;
        p[selectedIndex].waitingTime=p[selectedIndex].turnAroundTime - p[selectedIndex].burstTime;

        p[selectedIndex].isDone=1;
        totalWaitingTime+=p[selectedIndex].waitingTime;
        totalTurnAroundTime+=p[selectedIndex].turnAroundTime;
        order[orderCount++] = selectedIndex;
        completedCount++;
    }

    printf("\n_________________\n0 ");
    currentTime=0;
    for(int i=0;i<orderCount;i++){
        if(currentTime < p[order[i]].arrivalTime) currentTime = p[order[i]].arrivalTime;
        currentTime += p[order[i]].burstTime;
        printf("%d ", currentTime);
    }

    printf("\nAverage Waiting Time: %.2f", totalWaitingTime/n);
    printf("\nAverage Turn Around Time: %.2f\n", totalTurnAroundTime/n);
}

int main() {
    int n, choice;
    printf("Enter number of processes: ");
    scanf("%d",&n);

    struct process p[n], backup[n];

    printf("Process Arrival Burst\n");
    for(int i=0;i<n;i++){
        p[i].pid=i+1;
        printf("p%d ",p[i].pid);
        scanf("%d%d",&p[i].arrivalTime,&p[i].burstTime);
        backup[i]=p[i];
    }

    sortByArrival(p,n);

    while(1){
        printf("\n1.FCFS\n2.SJF (Non Preemptive)\n3.Exit\nEnter choice: ");
        scanf("%d",&choice);

        for(int i=0;i<n;i++) p[i]=backup[i];

        switch(choice){
            case 1: FCFS(p,n); break;
            case 2: SJF(p,n); break;
            case 3: exit(0);
            default: printf("Invalid\n");
        }
    }
}