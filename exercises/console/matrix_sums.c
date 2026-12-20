#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int rows, columns;
    printf("Enter the numbers of rows and columns: ");
    if (scanf("%d %d", &rows, &columns) != 2 || rows <= 0 || columns <= 0) {
        fputs("Expected two positive dimensions.\n", stderr);
        return 1;
    }

    long long *row_sums = calloc((size_t)rows, sizeof(*row_sums));
    long long *column_sums = calloc((size_t)columns, sizeof(*column_sums));
    if (!row_sums || !column_sums) {
        free(row_sums);
        free(column_sums);
        fputs("Could not allocate space for the sums.\n", stderr);
        return 1;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            int value;
            printf("A[%d][%d] element: ", i, j);
            if (scanf("%d", &value) != 1) {
                free(row_sums);
                free(column_sums);
                fputs("Expected an integer element.\n", stderr);
                return 1;
            }
            row_sums[i] += value;
            column_sums[j] += value;
        }
    }

    puts("Row sums:");
    for (int i = 0; i < rows; ++i) {
        printf("%lld%c", row_sums[i], i == rows - 1 ? '\n' : ' ');
    }
    puts("Column sums:");
    for (int j = 0; j < columns; ++j) {
        printf("%lld%c", column_sums[j], j == columns - 1 ? '\n' : ' ');
    }

    free(row_sums);
    free(column_sums);
    return 0;
}
