
#include <stdio.h>
#include <limits.h>

struct Process {
int pid, at, bt, rem_bt, ct, wt, tat;
};

void sortByArrival(struct Process p[], int n) {
struct Process temp;
for (int i = 0; i < n - 1; i++) {
for (int j = i + 1; j < n; j++) {
if (p[i].at > p[j].at) {
temp = p[i];
p[i] = p[j];
p[j] = temp;
}
}
}
}

void inputProcesses(struct Process p[], int n) {
for (int i = 0; i < n; i++) {
p[i].pid = i + 1;
printf("Enter Arrival Time and Burst Time for P%d: ", p[i].pid);
scanf("%d %d", &p[i].at, &p[i].bt);
p[i].rem_bt = p[i].bt;
}
}

void fcfs(struct Process p[], int n) {
int time = 0;
for (int i = 0; i < n; i++) {
if (time < p[i].at)
time = p[i].at;
p[i].ct = time + p[i].bt;
p[i].tat = p[i].ct - p[i].at;
p[i].wt = p[i].tat - p[i].bt;
time = p[i].ct;
}
}

void printGanttChartFCFS(struct Process p[], int n) {
printf("\nGantt Chart (FCFS):\n ");
for (int i = 0; i < n; i++) printf("--------");
printf("-\n|");
for (int i = 0; i < n; i++) printf(" P%d |", p[i].pid);

printf("\n ");
for (int i = 0; i < n; i++) printf("--------");
printf("-\n");

int time = (p[0].at > 0) ? p[0].at : 0;
printf("%d", time);
for (int i = 0; i < n; i++) {
if (time < p[i].at) time = p[i].at;
time += p[i].bt;
printf(" %d", time);
}
printf("\n");
}

int timeline[1000];

void sjfPreemptive(struct Process p[], int n) {
int completed = 0, time = 0, minIndex = -1, minRemBT;
int isCompleted[100] = {0};

for (int i = 0; i < 1000; i++) timeline[i] = -1;

while (completed < n) {
minRemBT = INT_MAX;
minIndex = -1;

for (int i = 0; i < n; i++) {
if (p[i].at <= time && !isCompleted[i] && p[i].rem_bt < minRemBT && p[i].rem_bt > 0) {
minRemBT = p[i].rem_bt;
minIndex = i;
}
}

if (minIndex == -1) {
timeline[time] = -1;
time++;
continue;
}

p[minIndex].rem_bt--;
timeline[time] = p[minIndex].pid;
time++;

if (p[minIndex].rem_bt == 0) {
p[minIndex].ct = time;
p[minIndex].tat = p[minIndex].ct - p[minIndex].at;
p[minIndex].wt = p[minIndex].tat - p[minIndex].bt;
isCompleted[minIndex] = 1;
completed++;
}
}
}

void printGanttChartPreemptive(struct Process p[], int n) {
printf("\nGantt Chart (SJF Preemptive):\n");

int maxTime = 0;
for (int i = 0; i < n; i++) {
if (p[i].ct > maxTime) maxTime = p[i].ct;
}

// Top bar
printf(" ");
for (int i = 0; i < maxTime; i++) {
printf("------");
}
printf("\n|");

for (int i = 0; i < maxTime; i++) {
if (timeline[i] == -1)
printf(" Idle |");
else
printf(" P%-2d|", timeline[i]);
}
printf("\n ");

for (int i = 0; i < maxTime; i++) {
printf("------");

}
printf("\n");

printf("0");
for (int i = 1; i <= maxTime; i++) {
printf(" %d", i);
}
printf("\n");
}

void printResults(struct Process p[], int n) {
float totalWT = 0, totalTAT = 0;
printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");
for (int i = 0; i < n; i++) {
totalWT += p[i].wt;
totalTAT += p[i].tat;
printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
}
printf("\nAverage Waiting Time: %.2f", totalWT / n);
printf("\nAverage Turnaround Time: %.2f\n", totalTAT / n);
}

int main() {
int choice, n;

struct Process p[100];

while (1) {
printf("\n--- CPU Scheduling Menu ---\n");
printf("1. FCFS\n");
printf("2. SJF Preemptive\n");
printf("3. Exit\n");
printf("Enter your choice: ");
scanf("%d", &choice);

if (choice == 3) {
printf("Exiting...\n");
break;
}

printf("Enter number of processes: ");
scanf("%d", &n);
inputProcesses(p, n);

sortByArrival(p, n);

switch (choice) {
case 1:
fcfs(p, n);
printGanttChartFCFS(p, n);
printResults(p, n);

break;

case 2:
sjfPreemptive(p, n);
printGanttChartPreemptive(p, n);
printResults(p, n);
break;

default:
printf("Invalid choice! Try again.\n");
}
}

return 0;
}