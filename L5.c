
#include<stdio.h>
#include<sys/types.h>
#include<sys/ipc.h>
#include<unistd.h>
#include<stdlib.h>
#define MAX 20

int main(){
int filedes[2],n;
char string [MAX];
char line[MAX];
pid_t pid;

printf("Enter the string to be given to the parent\n");
fflush(stdin);

scanf("%s", string);

if((pipe(filedes))<0){
printf("\n Pipe creation error");

exit(0);
}

if((pid=fork())<0){
printf("\n fork error");
exit(0);
}

if(pid>0){
close(filedes[0]);
write(filedes[1], string, MAX);
}

if(pid==0){
close(filedes[1]);
n=read(filedes[0], line, MAX);
line[n]='\0';
printf("\n\n Data read by child is: %s", line);
}

exit(0);

}

/*

computer@computerVY:~$ gedit Lab5.c
^C
computer@computerVY:~$ gcc Lab5.c
computer@computerVY:~$ ./a.out
Enter the string to be given to the parent
Kunal

Data read by child is: Kunalcomputer@computerVY:~$ gedit Lab5.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#define MAX 100

int main() {
int pipe1[2], pipe2[2];
pid_t pid;
char parent_msg[MAX], child_msg[MAX], buffer[MAX];
int n;

if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
perror("Pipe creation failed");
exit(1);
}

if ((pid = fork()) < 0) {
perror("Fork failed");
exit(1);
}

if (pid > 0) { // Parent process
close(pipe1[0]); // close reading end of pipe1
close(pipe2[1]); // close writing end of pipe2

printf("Enter a message for child: ");
scanf("%s", parent_msg);

write(pipe1[1], parent_msg, MAX);

n = read(pipe2[0], buffer, MAX);
if (n > 0) {
buffer[n] = '\0';
printf("Data read by parent is: %s\n", buffer);
}
}
else { // Child process
close(pipe1[1]); // close writing end of pipe1
close(pipe2[0]); // close reading end of pipe2

n = read(pipe1[0], buffer, MAX);

if (n > 0) {
buffer[n] = '\0';
printf("Data read by child is: %s\n", buffer);
}

printf("Enter a message for parent: ");
scanf("%s", child_msg);

write(pipe2[1], child_msg, MAX);
}

return 0;
}

/*

computer@computerVY:~$ gedit lab5b.c
^C
computer@computerVY:~$ gcc lab5b.c
computer@computerVY:~$ ./a.out
Enter a message for child: Kunal
Data read by child is: Kunal
Enter a message for parent: Bye
Data read by parent is: Bye
computer@computerVY:~$ gedit lab5b.c

*/
