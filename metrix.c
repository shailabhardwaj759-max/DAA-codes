
#include <stdio.h>

#define MAX 16

void traditional(int a[MAX][MAX], int b[MAX][MAX],
                 int c[MAX][MAX], int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
        {
            c[i][j] = 0;
            for (int k = 0; k < n; k++)
                c[i][j] += a[i][k] * b[k][j];
        }
}

void add(int a[MAX][MAX], int b[MAX][MAX],
         int c[MAX][MAX], int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            c[i][j] = a[i][j] + b[i][j];
}

void sub(int a[MAX][MAX], int b[MAX][MAX],
         int c[MAX][MAX], int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            c[i][j] = a[i][j] - b[i][j];
}

void strassen(int a[MAX][MAX], int b[MAX][MAX],
              int c[MAX][MAX], int n)
{
    if (n == 1)
    {
        c[0][0] = a[0][0] * b[0][0];
        return;
    }

    int h = n / 2;
    int a11[MAX][MAX], a12[MAX][MAX];
    int a21[MAX][MAX], a22[MAX][MAX];
    int b11[MAX][MAX], b12[MAX][MAX];
    int b21[MAX][MAX], b22[MAX][MAX];
    int m1[MAX][MAX], m2[MAX][MAX];
    int m3[MAX][MAX], m4[MAX][MAX];
    int m5[MAX][MAX], m6[MAX][MAX], m7[MAX][MAX];
    int x[MAX][MAX], y[MAX][MAX];
    int c11[MAX][MAX], c12[MAX][MAX];
    int c21[MAX][MAX], c22[MAX][MAX];

    for (int i = 0; i < h; i++)
        for (int j = 0; j < h; j++)
        {
            a11[i][j] = a[i][j];
            a12[i][j] = a[i][j + h];
            a21[i][j] = a[i + h][j];
            a22[i][j] = a[i + h][j + h];

            b11[i][j] = b[i][j];
            b12[i][j] = b[i][j + h];
            b21[i][j] = b[i + h][j];
            b22[i][j] = b[i + h][j + h];
        }

    add(a11, a22, x, h);
    add(b11, b22, y, h);
    strassen(x, y, m1, h);

    add(a21, a22, x, h);
    strassen(x, b11, m2, h);

    sub(b12, b22, y, h);
    strassen(a11, y, m3, h);

    sub(b21, b11, y, h);
    strassen(a22, y, m4, h);

    add(a11, a12, x, h);
    strassen(x, b22, m5, h);

    sub(a21, a11, x, h);
    add(b11, b12, y, h);
    strassen(x, y, m6, h);

    sub(a12, a22, x, h);
    add(b21, b22, y, h);
    strassen(x, y, m7, h);

    add(m1, m4, x, h);
    sub(x, m5, y, h);
    add(y, m7, c11, h);

    add(m3, m5, c12, h);
    add(m2, m4, c21, h);

    sub(m1, m2, x, h);
    add(x, m3, y, h);
    add(y, m6, c22, h);

    for (int i = 0; i < h; i++)
        for (int j = 0; j < h; j++)
        {
            c[i][j] = c11[i][j];
            c[i][j + h] = c12[i][j];
            c[i + h][j] = c21[i][j];
            c[i + h][j + h] = c22[i][j];
        }
}

void display(int a[MAX][MAX], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }
}

int main()
{
    int a[MAX][MAX], b[MAX][MAX];
    int c[MAX][MAX], d[MAX][MAX];
    int n;

    printf("Enter matrix order (1, 2, 4, 8 or 16): ");
    scanf("%d", &n);

    if (n < 1 || n > MAX || (n & (n - 1)) != 0)
    {
        printf("Invalid matrix order");
        return 0;
    }

    printf("Enter first matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    printf("Enter second matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &b[i][j]);

    traditional(a, b, c, n);
    strassen(a, b, d, n);

    printf("\nTraditional Multiplication:\n");
    display(c, n);

    printf("\nStrassen Multiplication:\n");
    display(d, n);

    return 0;
}
