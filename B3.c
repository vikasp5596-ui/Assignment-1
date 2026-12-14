#include <stdio.h>

typedef struct {
    int degree;
    float coef[16]; 
} polynomial;


polynomial add(polynomial a, polynomial b) {
    polynomial c;
    int max_deg = (a.degree > b.degree) ? a.degree : b.degree;
    c.degree = max_deg;
	int exp;
    for ( exp = max_deg; exp >= 0; exp--) {
        float ca = (exp <= a.degree) ? a.coef[a.degree - exp] : 0.0f;
        float cb = (exp <= b.degree) ? b.coef[b.degree - exp] : 0.0f;
        c.coef[max_deg - exp] = ca + cb;
    }
    return c;
}


void display(polynomial p) {
    int first = 1,i;
    for ( i = 0; i <= p.degree; i++) {
        float c = p.coef[i];
        int exp = p.degree - i;

        if (c == 0.0f) continue;

        if (!first) {
            if (c > 0) printf(" + ");
            else {
                printf(" - ");
                c = -c;
            }
        } else {
            if (c < 0) {
                printf("-");
                c = -c;
            }
            first = 0;
        }

        if (exp == 0) {
            printf("%g", c);
        } else if (exp == 1) {
            printf("%gx", c);
        } else {
            printf("%gx^%d", c, exp);
        }
    }
    if (first) printf("0");
    printf("\n");
}

int main() {
    polynomial a, b, sum;
	int i;
    
    printf("Enter degree of Polynomial A: ");
    scanf("%d", &a.degree);
    printf("Enter %d coefficients (highest power to constant): ", a.degree + 1);
    for ( i = 0; i <= a.degree; i++) {
        scanf("%f", &a.coef[i]);
    }

    printf("Enter degree of Polynomial B: ");
    scanf("%d", &b.degree);
    printf("Enter %d coefficients (highest power to constant): ", b.degree + 1);
    for (i = 0; i <= b.degree; i++) {
        scanf("%f", &b.coef[i]);
    }

    sum = add(a, b);

    printf("A(x) = ");
    display(a);
    printf("B(x) = ");
    display(b);
    printf("Sum  = ");
    display(sum);

    return 0;
}
