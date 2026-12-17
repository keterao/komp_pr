#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

#define ROWS 8
#define COLS 5

static void fill_matrix(int b[ROWS][COLS])
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            b[i][j] = rand() % 101 - 50; /* от -50 до 50 */
        }
    }
}

static void print_matrix(int b[ROWS][COLS])
{
    int i, j;
    printf("matrix B(%dx%d):\n", ROWS, COLS);
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%5d", b[i][j]);
        }
        printf("\n");
    }
}

static void find_extrema_matrix(int b[ROWS][COLS],
                                int *min_val, int *min_row, int *min_col,
                                int *max_val, int *max_row, int *max_col)
{
    int i, j;

    *min_val = *max_val = b[0][0];
    *min_row = *min_col = 0;
    *max_row = *max_col = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (b[i][j] < *min_val) {
                *min_val = b[i][j];
                *min_row = i;
                *min_col = j;
            }
            if (b[i][j] > *max_val) {
                *max_val = b[i][j];
                *max_row = i;
                *max_col = j;
            }
        }
    }
}

EXPORT void run_matrix(void)
{
    static int seeded = 0;
    int b[ROWS][COLS];
    int min_val, min_row, min_col;
    int max_val, max_row, max_col;

    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = 1;
    }

    fill_matrix(b);
    print_matrix(b);

    find_extrema_matrix(b,
                        &min_val, &min_row, &min_col,
                        &max_val, &max_row, &max_col);

    printf("\nresult for matrix B(%dx%d):\n", ROWS, COLS);
    printf("min: %d, index: [%d][%d] (0-based)\n",
           min_val, min_row, min_col);
    printf("max: %d, index: [%d][%d] (0-based)\n",
           max_val, max_row, max_col);
}