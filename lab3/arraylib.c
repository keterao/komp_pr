#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

#define N 35

static void fill_array(int *a, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        a[i] = rand() % 101 - 50; /* от -50 до 50 */
    }
}

static void print_array(const int *a, int n)
{
    int i;
    printf("massive A(%d):\n", n);
    for (i = 0; i < n; i++) {
        printf("%4d", a[i]);
        if ((i + 1) % 10 == 0)
            printf("\n");
    }
    if (n % 10 != 0)
        printf("\n");
}

static void find_extrema_array(const int *a, int n,
                               int *min_val, int *min_idx,
                               int *max_val, int *max_idx)
{
    int i;

    *min_val = *max_val = a[0];
    *min_idx = *max_idx = 0;

    for (i = 1; i < n; i++) {
        if (a[i] < *min_val) {
            *min_val = a[i];
            *min_idx = i;
        }
        if (a[i] > *max_val) {
            *max_val = a[i];
            *max_idx = i;
        }
    }
}

EXPORT void run_array(void)
{
    static int seeded = 0;
    int a[N];
    int min_val, min_idx, max_val, max_idx;

    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = 1;
    }

    fill_array(a, N);
    print_array(a, N);

    find_extrema_array(a, N, &min_val, &min_idx, &max_val, &max_idx);

    printf("\nresult for massive a(%d):\n", N);
    printf("min: %d, index: %d (0-based)\n", min_val, min_idx);
    printf("max: %d, index: %d (0-based)\n", max_val, max_idx);
}