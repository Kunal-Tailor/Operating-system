// ##################################################
// 1) 
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
void sortAscending(int arr[], int n) {
for (int i = 0; i < n-1; i++)
for (int j = 0; j < n-i-1; j++)
if (arr[j] > arr[j+1]) {
int temp = arr[j];
arr[j] = arr[j+1];
arr[j+1] = temp;
}
}
void sortDescending(int arr[], int n) {
for (int i = 0; i < n-1; i++)
for (int j = 0; j < n-i-1; j++)
if (arr[j] < arr[j+1]) {
int temp = arr[j];
arr[j] = arr[j+1];
arr[j+1] = temp;
}

}
void printArray(int arr[], int n) {
for (int i = 0; i < n; i++)
printf("%d ", arr[i]);
printf("\n");

}
void fork_example(int arr[], int n)
{
if (fork() == 0) {
printf("Hello from Child\n");
printf("Sorting numbers in descending order:\n");
sortDescending(arr, n);
printArray(arr, n);
}
else{
wait(NULL);
printf("Hello from Parent\n");
printf("Sorting numbers in ascending order:\n");
sortAscending(arr, n);
printArray(arr, n);
}
}
int main() {
int n;
printf("Enter number of elements: ");

scanf("%d", &n);
int arr[n];
printf("Enter %d numbers:\n", n);
for (int i = 0; i < n; i++)
scanf("%d", &arr[i]);
fork_example( arr, n);
return 0;
}

2) ZOMBIE PROCESS:-
#include<stdio.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<unistd.h>
#include<stdlib.h>
int main(void)
{
pid_t pid;
if((pid=fork())<0)
{
printf("\tfork error\n");
}
else

{
if(pid==0)

{
printf("child process id is %d\n",getpid());
}
else
{
sleep(10);
printf("*parent\n");
system("ps -axj | tail");
}
}
exit(0);
}

3) ORPHAN PROCESS:-
#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>
int main(void)
{
int pid=fork();
if(pid>0)
{
printf("parent process id%d\n",getpid());
printf("child process id %d\n", pid);
}
else if(pid ==0)

{
sleep(10);
printf("child process id %d\n",getpid());
printf("parent process id%d\n",getppid());
}
return(0);
}
#############################################