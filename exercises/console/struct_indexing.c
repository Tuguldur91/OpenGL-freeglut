#include <stdio.h>

struct Record {
    int values[2];
    double number;
};

int main(void)
{
    struct Record record = {{0, 0}, 3.14};
    int index;
    printf("Enter an array index (0 or 1): ");
    if (scanf("%d", &index) != 1 || index < 0 || index >= 2) {
        fputs("Expected an array index of 0 or 1.\n", stderr);
        return 1;
    }

    record.values[index] = 42;
    printf("values[%d] = %d, number = %.2f\n", index, record.values[index], record.number);
    return 0;
}
