#include <stdio.h>

int main(void)
{
    int value;
    printf("Enter an integer from 0 to 255: ");
    if (scanf("%d", &value) != 1 || value < 0 || value > 255) {
        fputs("Expected an integer from 0 to 255.\n", stderr);
        return 1;
    }

    int bits[8];
    for (int i = 0; i < 8; ++i) {
        bits[i] = value % 2;
        value /= 2;
    }
    for (int i = 7; i >= 0; --i) {
        printf("%d", bits[i]);
    }
    putchar('\n');
    return 0;
}
