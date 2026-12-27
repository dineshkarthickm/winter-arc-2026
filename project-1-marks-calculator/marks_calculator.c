#include <stdio.h>

int main() {
    int mark1, mark2, mark3, mark4, mark5;
    int total;
    float average;
    char grade;

    printf("STUDENT MARKS CALCULATOR\n");
    printf("-----------------------\n");

    printf("Enter marks for 5 subjects (out of 100):\n");
    scanf("%d", &mark1);
    scanf("%d", &mark2);
    scanf("%d", &mark3);
    scanf("%d", &mark4);
    scanf("%d", &mark5);

    /* Check that every mark is between 0 and 100. */
    if (mark1 < 0 || mark1 > 100 ||
        mark2 < 0 || mark2 > 100 ||
        mark3 < 0 || mark3 > 100 ||
        mark4 < 0 || mark4 > 100 ||
        mark5 < 0 || mark5 > 100) {
        printf("\nPlease enter marks only from 0 to 100.\n");
        return 1;
    }

    total = mark1 + mark2 + mark3 + mark4 + mark5;
    average = total / 5.0;

    /*
     * SAMPLE grade scale only.
     * Change these limits to match your college's official rules.
     */
    if (average >= 90) {
        grade = 'A';
    } else if (average >= 80) {
        grade = 'B';
    } else if (average >= 70) {
        grade = 'C';
    } else if (average >= 60) {
        grade = 'D';
    } else if (average >= 50) {
        grade = 'E';
    } else {
        grade = 'F';
    }

    printf("\n----- RESULT -----\n");
    printf("Total Marks = %d / 500\n", total);
    printf("Average = %.2f\n", average);
    printf("Sample Grade = %c\n", grade);

    return 0;
}
