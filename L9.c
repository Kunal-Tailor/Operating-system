#include <stdio.h>

int main() {
int capacity, n;

printf("Enter memory capacity: ");
scanf("%d", &capacity);

printf("Enter number of pages: ");
scanf("%d", &n);

int pages[n];
printf("Enter page reference string: ");
for (int i = 0; i < n; i++) {
scanf("%d", &pages[i]);
}

int frames[capacity];
int time[capacity];
int i, j;

for (i = 0; i < capacity; i++) {
frames[i] = -1;
time[i] = 0;
}

int hits = 0, faults = 0, current_time = 0;

for (i = 0; i < n; i++) {
int page = pages[i];
int found = 0;

for (j = 0; j < capacity; j++) {
if (frames[j] == page) {
hits++;
current_time++;
time[j] = current_time;
found = 1;
break;
}
}

if (!found) {
faults++;
current_time++;

int lru_index = 0;

int min_time = time[0];
for (j = 1; j < capacity; j++) {
if (time[j] < min_time) {
min_time = time[j];
lru_index = j;
}
}

frames[lru_index] = page;
time[lru_index] = current_time;
}
}

printf("Total page faults = %d\n", faults);
printf("Total page Hits = %d\n", hits);
printf("Ratio of faults by frames = %.2f\n", (float)faults / capacity);
printf("Ratio of hits by frames = %.2f\n", (float)hits / capacity);
if (faults > 0)
printf("Ratio of hits by faults = %.2f\n", (float)hits / faults);
else
printf("Ratio of hits by faults = N/A (no faults)\n");

return 0;
}