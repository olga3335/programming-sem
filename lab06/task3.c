#include <stdio.h>
#include <stdlib.h>

static int get_sym(int * const *rows, int n, int r, int c) {
    if (rows == NULL || r < 0 || c < 0 || r >= n || c >= n) {
        return 0;
    }
    if (r >= c) {
        return rows[r][c];
    }
    return rows[c][r];
}

static void set_sym(int **rows, int n, int r, int c, int val) {
    if (rows == NULL || r < 0 || c < 0 || r >= n || c >= n) {
        return;
    }
    if (r >= c) {
        rows[r][c] = val;
    } else {
        rows[c][r] = val;
    }
}

static void free_sym_matrix(int ***rows_ptr, int n) {
    if (rows_ptr == NULL || *rows_ptr == NULL) {
        return;
    }

    int **rows = *rows_ptr;
    for (int i = 0; i < n; i++) {
        free(rows[i]);
        rows[i] = NULL;
    }

    free(rows);
    *rows_ptr = NULL;
}

int main(void) {
    int n;

    printf("--- Laboratorna robota #6, Zavdannya 3 (Variant 6) ---\n");
    printf("Vvedit rozmir symetrychnoi matrytsi N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Pomylka: nepravylnyi rozmir matrytsi!\n");
        return 1;
    }

    int **rows = (int **)calloc((size_t)n, sizeof(int *));
    if (rows == NULL) {
        printf("Pomylka: nedostatno RAM pid ryadky matrytsi!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        size_t row_len = (size_t)(i + 1);
        rows[i] = (int *)calloc(row_len, sizeof(int));
        if (rows[i] == NULL) {
            printf("Pomylka: nedostatno RAM pid %d-i ryadok!\n", i);
            free_sym_matrix(&rows, i);
            return 1;
        }
    }

    printf("Vvedit elementy na ta nyzhche golovnoi diagonaly (ryadok i, stovpets j <= i):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) {
            int val;
            printf("  a[%d][%d] = ", i, j);
            if (scanf("%d", &val) != 1) {
                printf("Pomylka vvodu!\n");
                free_sym_matrix(&rows, n);
                return 1;
            }
            set_sym(rows, n, i, j, val);
        }
    }

    printf("\nVidnovlena symetrychna matrytsya %dx%d:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%5d", get_sym(rows, n, i, j));
        }
        printf("\n");
    }

    free_sym_matrix(&rows, n);

    return 0;
}