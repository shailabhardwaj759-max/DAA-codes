
#include <stdio.h>
#include <limits.h>

int main()
{
    int n, p[20];
    int m[20][20];

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    if (n < 1 || n > 19)
    {
        printf("Invalid number of matrices");
        return 0;
    }

    printf("Enter %d dimensions:\n", n + 1);

    for (int i = 0; i <= n; i++)
    {
        scanf("%d", &p[i]);

        if (p[i] <= 0)
        {
            printf("Dimensions must be positive");
            return 0;
        }
    }

    for (int i = 1; i <= n; i++)
        m[i][i] = 0;

    for (int L = 2; L <= n; L++)
    {
        for (int i = 1; i <= n - L + 1; i++)
        {
            int j = i + L - 1;
            m[i][j] = INT_MAX;

            for (int k = i; k < j; k++)
            {
                long long cost = (long long)m[i][k]
                    + m[k + 1][j]
                    + (long long)p[i - 1] * p[k] * p[j];

                if (cost < m[i][j])
                    m[i][j] = (int)cost;
            }
        }
    }

    printf("Minimum number of multiplications = %d",
           m[1][n]);

    return 0;
}
