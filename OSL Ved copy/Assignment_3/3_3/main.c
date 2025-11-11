#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct process{
    int pid;
    int arrivalTime, burstTime, remainingTime;
    int completionTime, turnAroundTime, waitingTime;
};

void sortByArrival(struct process p[], int n){
    for(int i=0;i<n-1;i++){
        for(int j=i+1;j<n;j++){
            if(p[j].arrivalTime < p[i].arrivalTime){
                struct process t=p[i]; p[i]=p[j]; p[j]=t;
            }
        }
    }
}

void printTable(struct process p[], int n){
    printf("\nProcess Arrival     Burst       Waiting     Turnaround     Completion\n");
    printf("---------------------------------------------------------------------\n");

    for(int i=0;i<n;i++){
        printf("p%d      %d           %d           %d           %d              %d\n",
            p[i].pid,p[i].arrivalTime,p[i].burstTime,p[i].waitingTime,p[i].turnAroundTime,p[i].completionTime);
    }
}

void FCFS(struct process p[], int n){
    sortByArrival(p,n);
    
    int currentTime=0;
    float totalWT=0,totalTAT=0;
    int gantt[n+1]; int g=0;

    printf("\nGANTT CHART:\n_________________________\n|");

    for(int i=0;i<n;i++){
        if(currentTime < p[i].arrivalTime)
            currentTime = p[i].arrivalTime;

        printf(" p%d |",p[i].pid);

        currentTime += p[i].burstTime;
        p[i].completionTime=currentTime;

        p[i].turnAroundTime=p[i].completionTime - p[i].arrivalTime;
        p[i].waitingTime=p[i].turnAroundTime - p[i].burstTime;

        totalWT+=p[i].waitingTime;
        totalTAT+=p[i].turnAroundTime;

        gantt[g++] = currentTime;
    }

    printf("\n_________________________\n0   ");
    for(int i=0;i<g;i++) printf("%d   ",gantt[i]);

    printTable(p,n);

    printf("\nAverage Waiting Time for FCFS: %.2f",totalWT/n);
    printf("\nAverage Turnaround Time for FCFS: %.2f\n",totalTAT/n);
}

void RoundRobin(struct process p[], int n, int tq){
    sortByArrival(p,n);

    for(int i=0;i<n;i++) p[i].remainingTime=p[i].burstTime;

    int currentTime=0,completed=0;
    float totalWT=0,totalTAT=0;
    int ganttTime[500],g=0;

    printf("\nGANTT CHART:\n_________________________\n|");

    while(completed<n){
        int didRun=0;
        for(int i=0;i<n;i++){
            if(p[i].remainingTime>0 && p[i].arrivalTime<=currentTime){
                didRun=1;
                printf(" p%d |",p[i].pid);

                if(p[i].remainingTime > tq){
                    p[i].remainingTime -= tq;
                    currentTime+=tq;
                }else{
                    currentTime += p[i].remainingTime;
                    p[i].remainingTime=0;
                    p[i].completionTime=currentTime;
                    p[i].turnAroundTime=p[i].completionTime - p[i].arrivalTime;
                    p[i].waitingTime=p[i].turnAroundTime - p[i].burstTime;
                    totalWT+=p[i].waitingTime;
                    totalTAT+=p[i].turnAroundTime;
                    completed++;
                }
                ganttTime[g++]=currentTime;
            }
        }
        if(!didRun) currentTime++;
    }

    printf("\n_________________________\n0   ");
    for(int i=0;i<g;i++) printf("%d   ",ganttTime[i]);

    printTable(p,n);

    printf("\nAverage Waiting Time for Round Robin: %.2f",totalWT/n);
    printf("\nAverage Turnaround Time for Round Robin: %.2f\n",totalTAT/n);
}

int main(){
    int n,choice;
    printf("Enter the number of processes: ");
    scanf("%d",&n);

    struct process p[n],backup[n];

    printf("Enter Arrival time and Burst time:\n");
    for(int i=0;i<n;i++){
        p[i].pid=i+1;
        printf("p%d: ",p[i].pid);
        scanf("%d %d",&p[i].arrivalTime,&p[i].burstTime);
        backup[i]=p[i];
    }

    while(1){
        printf("\nEnter your choice:\n1. FCFS\n2. Round Robin (time quantum = 2)\n3. Exit\nChoice: ");
        scanf("%d",&choice);

        for(int i=0;i<n;i++) p[i]=backup[i];

        switch(choice){
            case 1: FCFS(p,n); break;
            case 2: RoundRobin(p,n,2); break;
            case 3: exit(0);
            default: printf("Invalid Choice\n");
        }
    }
}