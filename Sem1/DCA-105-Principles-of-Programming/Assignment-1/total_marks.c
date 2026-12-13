#include <stdio.h>

int totalMarks(int a, int b)
{
    return a + b;
}

void addBonus(int *marks)
{
    *marks = *marks + 2;
}

int main(void)
{
    int total = totalMarks(35, 40);
    printf("Before bonus: %d\n", total);
    addBonus(&total);
    printf("After bonus: %d\n", total);
    return 0;
}
