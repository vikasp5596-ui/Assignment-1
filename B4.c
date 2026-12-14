

#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS  50
#define MAX_COLS  50
#define MAX_TERMS (MAX_ROWS * MAX_COLS + 1)

typedef struct {
    int row;
    int col;
    int value;
} term;

static void print_triples(const term m[], const char *title) {
    int count = m[0].value;
    printf("\n%s\n", title);
    printf("+-------+-----+-----+-------+\n");
    printf("| Index | Row | Col | Value |\n");
    printf("+-------+-----+-----+-------+\n");
    printf("| %5d | %3d | %3d | %5d |  <-- Header (Rows, Cols, Terms)\n",
           0, m[0].row, m[0].col, m[0].value);
    printf("+-------+-----+-----+-------+\n");
    for (int i = 1; i <= count; i++) {
        printf("| %5d | %3d | %3d | %5d |\n",
               i, m[i].row, m[i].col, m[i].value);
    }
    printf("+-------+-----+-----+-------+\n");
}


void fast_transpose(term a[], term b[]) {
    int row_terms[MAX_COLS];
    int starting_pos[MAX_COLS];
    int num_cols  = a[0].col;
    int num_terms = a[0].value;

    
    b[0].row   = num_cols;
    b[0].col   = a[0].row;
    b[0].value = num_terms;

    if (num_terms <= 0) {
        printf("\nMatrix has no non-zero terms; transpose is empty.\n");
        return;
    }

    
    for (int i = 0; i < num_cols; i++) {
        row_terms[i] = 0;
    }
    for (int i = 1; i <= num_terms; i++) {
        row_terms[a[i].col]++;
    }

   
    starting_pos[0] = 1;
    for (int i = 1; i < num_cols; i++) {
        starting_pos[i] = starting_pos[i - 1] + row_terms[i - 1];
    }

   
    printf("\nInternal Fast Transpose Arrays (computed before placement):\n");
    printf("Column Index  :");
    for (int i = 0; i < num_cols; i++) {
        printf(" %4d", i);
    }
    printf("\nrow_terms[]   :");
    for (int i = 0; i < num_cols; i++) {
        printf(" %4d", row_terms[i]);
    }
    printf("\nstarting_pos[]:");
    for (int i = 0; i < num_cols; i++) {
        printf(" %4d", starting_pos[i]);
    }
    printf("\n");

   
    for (int i = 1; i <= num_terms; i++) {
        int j = starting_pos[a[i].col]++;
        b[j].row   = a[i].col;
        b[j].col   = a[i].row;
        b[j].value = a[i].value;
    }
}


static int is_row_major_ordered(const term b[]) {
    int count = b[0].value;
    for (int i = 1; i < count; i++) {
        if (b[i].row > b[i + 1].row) {
            return 0;
        }
        if (b[i].row == b[i + 1].row && b[i].col >= b[i + 1].col) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    int rows = 0, cols = 0;
    term a[MAX_TERMS];
    term b[MAX_TERMS];

    printf("Enter number of rows and columns (max %d x %d): ", MAX_ROWS, MAX_COLS);
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows <= 0 || cols <= 0 || rows > MAX_ROWS || cols > MAX_COLS) {
        fprintf(stderr, "Error: Invalid matrix dimensions.\n");
        return EXIT_FAILURE;
    }

    a[0].row   = rows;
    a[0].col   = cols;
    a[0].value = 0;

    printf("Enter matrix elements (%d x %d) in row-major order:\n", rows, cols);
    int k = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int val = 0;
            if (scanf("%d", &val) != 1) {
                fprintf(stderr, "Error: Invalid matrix element at (%d, %d).\n", i, j);
                return EXIT_FAILURE;
            }
            if (val != 0) {
                a[k].row   = i;
                a[k].col   = j;
                a[k].value = val;
                k++;
            }
        }
    }
    a[0].value = k - 1;

    print_triples(a, "Original Sparse Matrix (Array of Triples):");

    fast_transpose(a, b);

    print_triples(b, "Fast Transposed Sparse Matrix (Array of Triples):");

    if (is_row_major_ordered(b)) {
        printf("\nVerification: Transposed triples are ALREADY in strict row-major order (no sorting applied).\n");
    } else {
        printf("\nVerification FAILED: Transposed triples are not in row-major order.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
