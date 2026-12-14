#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll_no;
    char name[13];
    float marks;
};

int main() {
    int n, i;
    char choice;
    struct Student *ptr, *temp;

    printf("Enter number of students: ");
    scanf("%d", &n);

    ptr = (struct Student *)malloc(n * sizeof(struct Student));
    if (ptr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter roll, name, marks: ");
        scanf("%d %19s %f", &(ptr + i)->roll_no, (ptr + i)->name, &(ptr + i)->marks);
    }

    float sum = 0.0f;
    struct Student *topper = ptr;
    for (i = 0; i < n; i++) {
        sum += (ptr + i)->marks;
        if ((ptr + i)->marks > topper->marks) {
            topper = (ptr + i);
        }
    }

    printf("Average marks: %.2f\n", sum / n);
    printf("Topper: %s (Roll %d, Marks %.2f)\n",
           topper->name, topper->roll_no, topper->marks);

    printf("Add 2 more students? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        int new_n = n + 2;
        temp = (struct Student *)realloc(ptr, new_n * sizeof(struct Student));
        if (temp == NULL) {
            printf("Memory reallocation failed!\n");
            free(ptr);
            return 1;
        }
        ptr = temp;

        for (i = n; i < new_n; i++) {
            printf("Enter roll, name, marks: ");
            scanf("%d %19s %f", &(ptr + i)->roll_no, (ptr + i)->name, &(ptr + i)->marks);
        }
        n = new_n;

        sum = 0.0f;
        topper = ptr;
        for (i = 0; i < n; i++) {
            sum += (ptr + i)->marks;
            if ((ptr + i)->marks > topper->marks) {
                topper = (ptr + i);
            }
        }
        printf("Updated average marks: %.2f\n", sum / n);
        printf("Updated topper: %s (Roll %d, Marks %.2f)\n",
               topper->name, topper->roll_no, topper->marks);
    }

    free(ptr);
    ptr = NULL;

    return 0;
}
