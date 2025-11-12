#include <stdio.h>

int main() {
int frames, n;
int pages[100], memory[20];
int i, j, faults = 0, hits = 0, index = 0;
int found;

printf("Enter memory capacity: ");
scanf("%d", &frames);

printf("Enter number of pages: ");
scanf("%d", &n);

printf("Enter page reference string: ");
for (i = 0; i < n; i++) {
scanf("%d", &pages[i]);
}

// Initialising the memory array as -1
for (i = 0; i < frames; i++) {

memory[i] = -1;
}

for (i = 0; i < n; i++) {
found = 0;
for (j = 0; j < frames; j++) {
if (memory[j] == pages[i]) {
found = 1;
hits++;
break;
}
}
if (!found) {
memory[index] = pages[i];
index = (index + 1) % frames;
faults++;
}
}

printf("Total page faults =%d\n", faults);
printf("Total page Hits =%d\n", hits);
printf("Ratio of faults by frames = %.2f\n", (float)faults / frames);
printf("Ratio of hits by frames = %.2f\n", (float)hits / frames);
printf("Ratio of hits by faults = %.2f\n", (float)hits / faults);

return 0;

}