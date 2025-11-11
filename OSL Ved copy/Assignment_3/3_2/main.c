#include <stdio.h>
#include <stdlib.h>

struct process {
    int pid, at, bt, rt, ct, tat, wt;
};

void sort_by_arrival(struct process p[], int n) {
    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(p[j].at < p[i].at) {
                struct process t=p[i];
                p[i]=p[j];
                p[j]=t;
            }
}

// ================= FCFS ==================
void fcfs(struct process p[], int n) {
    sort_by_arrival(p,n);

    int time=0;
    float total_tat=0,total_wt=0;

    printf("\nGANTT CHART:\n_________________\n|");

    for(int i=0;i<n;i++){
        if(time < p[i].at) time=p[i].at;

        printf(" p%d |", p[i].pid);

        p[i].ct=time+p[i].bt;
        time=p[i].ct;

        p[i].tat=p[i].ct-p[i].at;
        p[i].wt=p[i].tat-p[i].bt;

        total_tat+=p[i].tat;
        total_wt+=p[i].wt;
    }

    printf("\n_________________\n");

    printf("%d ",p[0].at);
    for(int i=0;i<n;i++)
        printf("%d ",p[i].ct);

    printf("\nAverage waiting time for FCFS is: %.2f\n",total_wt/n);
    printf("Average turn-around time for FCFS is: %.2f\n",total_tat/n);
}



// ============= SJF PREEMPTIVE ==============
void sjf_preemptive(struct process p[], int n) {

    sort_by_arrival(p,n);

    for(int i=0;i<n;i++) p[i].rt=p[i].bt;
    int completed=0,time=0,last=-1;
    float total_tat=0,total_wt=0;

    printf("\nGANTT CHART:\n_________________\n|");

    while(completed<n) {
        int idx=-1,min_rt=9999;
        for(int i=0;i<n;i++){
            if(p[i].at<=time && p[i].rt>0 && p[i].rt<min_rt){
                min_rt=p[i].rt;
                idx=i;
            }
        }

        if(idx!=-1){
            if(last!=p[idx].pid){
                printf(" p%d |",p[idx].pid);
                last=p[idx].pid;
            }

            p[idx].rt--;
            time++;

            if(p[idx].rt==0){
                completed++;
                p[idx].ct=time;
                p[idx].tat=p[idx].ct-p[idx].at;
                p[idx].wt=p[idx].tat-p[idx].bt;
                total_tat+=p[idx].tat;
                total_wt+=p[idx].wt;
            }
        }
        else time++;
    }

    printf("\n_________________\n");

    printf("%d ",p[0].at);
    for(int i=0;i<n;i++)
        printf("%d ",p[i].ct);

    printf("\nAverage waiting time for SJF is: %.2f\n",total_wt/n);
    printf("Average turn-around time for SJF is: %.2f\n",total_tat/n);
}

// =============== MAIN =================
int main() {
    int n,choice;
    printf("Enter number of processes:");
    scanf("%d",&n);

    struct process original[n],p[n];

    printf("Process Arrival time Burst time\n");
    for(int i=0;i<n;i++){
        original[i].pid=i+1;
        printf("p%d ",i+1);
        scanf("%d %d",&original[i].at,&original[i].bt);
    }

    while(1){
        printf("\nEnter choice: 1. FCFS  2. SJF(preemptive)  3. Exit\n");
        scanf("%d",&choice);

        for(int i=0;i<n;i++) p[i]=original[i];

        switch(choice){
            case 1: fcfs(p,n); break;
            case 2: sjf_preemptive(p,n); break;
            case 3: exit(0);
            default: printf("Invalid choice\n");
        }
    }
}