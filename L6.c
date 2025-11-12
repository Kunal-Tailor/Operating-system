#include <stdio.h>

int main(){
int n,m;//n=process and m=resources
int i,j;
printf("Enter the number of processes: ");
scanf("%d",&n);
printf("Enter the number of resources: ");
scanf("%d",&m);

int alloc[n][m],max[n][m],avail[m];

char resources[m];
for(i=0;i<m;i++){
resources[i]='A'+i;
}

printf("Enter Allocation Matrix (%d x %d):\n",n,m);
for(j=0;j<m;j++){
printf("%3c",resources[j]);

}
printf("\n");
for(i=0;i<n;i++){
printf("P%d ",i);
for(j=0;j<m;j++){
scanf("%3d",&alloc[i][j]);
}
}

printf("Enter Max Matrix (%d x %d):\n",n,m);
for(j=0;j<m;j++){
printf("%3c",resources[j]);
}
printf("\n");
for(i=0;i<n;i++){
printf("P%d ",i);
for(j=0;j<m;j++){
scanf("%3d",&max[i][j]);
}
}

printf("Enter Available Resources (%d):\n",m);
for(i=0;i<m;i++){
scanf("%3d",&avail[i]);
}

int need[n][m];
for(i=0;i<n;i++){
for(j=0;j<m;j++){
need[i][j]=max[i][j]-alloc[i][j];
}
}

printf("\nNeed Matrix:\n ");
for(j=0;j<m;j++){
printf("%3c",resources[j]);
}
printf("\n");
for(i=0;i<n;i++){
printf("P%d ",i);
for(j=0;j<m;j++){
printf("%3d",need[i][j]);
}
printf("\n");
}

// Banker's Safety Algorithm
int work[m];
int finish[n];
for(i=0;i<m;i++){
work[i] = avail[i];
}

for(i=0;i<n;i++){
finish[i] = 0;
}

printf("\nInitial Finish Flags: ");
for(i=0;i<n;i++){
printf("%d ", finish[i]);
}
printf("\n");

int count = 0, seq_index = 0;
int sequence[n];

while(count < n){
int found = 0;
for(i=0;i<n;i++){
if(finish[i] == 0){
int can_finish = 1;
for(j=0;j<m;j++){
if(need[i][j] > work[j]){
can_finish = 0;
break;
}
}
if(can_finish){
printf("\nProcess P%d can finish.\n", i);

printf("Work before releasing resources: ");
for(j=0;j<m;j++){
printf("%d ", work[j]);
}
printf("\n");

for(j=0;j<m;j++){
work[j] += alloc[i][j];
}

printf("Work after releasing resources: ");
for(j=0;j<m;j++){
printf("%d ", work[j]);
}
printf("\n");

finish[i] = 1;
sequence[seq_index++] = i;
found = 1;
count++;

printf("Finish Flags now: ");
for(j=0;j<n;j++){
printf("%d ", finish[j]);
}
printf("\n");

}
}
}
if(found == 0){
break;
}
}

if(count == n){
printf("\nSystem is in a SAFE state.\nSafe sequence is: ");
for(i=0;i<n;i++){
printf("P%d ", sequence[i]);
}
printf("\n");
}
else{
printf("\nSystem is NOT in a safe state.\n");
}

return 0;
}