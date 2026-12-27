#include <stdio.h>

int main() {
    int mark1, mark2, mark3, mark4, mark5;
    int total;

    printf("STUDENT MARKS CALCULATOR\n");
    printf("-----------------------\n");

    printf("Enter marks for 5 subjects (out of 100):\n");
    scanf("%d", &mark1);
    scanf("%d", &mark2);
    scanf("%d", &mark3);
    scanf("%d", &mark4);
    scanf("%d", &mark5);

    total = mark1 + mark2 + mark3 + mark4 + mark5;

    printf("\nTotal Marks = %d / 500\n", total);

    return 0;
}
