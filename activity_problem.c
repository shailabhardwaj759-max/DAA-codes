
#include <stdio.h>

int main() {
    int n, i, j, temp;
    
    printf("Enter number of activities: ");
    scanf("%d", &n);

    int start[n], finish[n];

    printf("Enter start and finish time of each activity:\n");
    for (i = 0; i < n; i++) {
        printf("Activity %d: ", i + 1);
        scanf("%d %d", &start[i], &finish[i]);
    }

    // Sort activities by finish time using Bubble Sort
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (finish[j] > finish[j + 1]) {
                temp = finish[j];
                finish[j] = finish[j + 1];
                finish[j + 1] = temp;

                temp = start[j];
                start[j] = start[j + 1];
                start[j + 1] = temp;
            }
        }
    }

    printf("\nSelected activities: A1");
    int last = 0;
    int count = 1;

    // Select compatible activities
    for (i = 1; i < n; i++) {
        if (start[i] >= finish[last]) {
            printf(" A%d", i + 1);
            last = i;
            count++;
        }
    }

    printf("\nTotal activities selected: %d\n", count);

    return 0;
}
