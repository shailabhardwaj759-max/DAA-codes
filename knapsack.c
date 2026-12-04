
#include <stdio.h>

int main()
{
    int n, W;
    int wt[100], val[100], used[100] = {0};
    int dp[101][1001];

    printf("Enter number of items: ");
    scanf("%d", &n);

    if (n < 1 || n > 100)
    {
        printf("Invalid number of items");
        return 0;
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    if (W < 0 || W > 1000)
    {
        printf("Invalid capacity");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("Enter weight and value of item %d: ", i + 1);
        scanf("%d%d", &wt[i], &val[i]);

        if (wt[i] <= 0 || val[i] < 0)
        {
            printf("Invalid item data");
            return 0;
        }
    }

    // Greedy approach
    int remaining = W, greedyValue = 0;

    for (int count = 0; count < n; count++)
    {
        int best = -1;

        for (int i = 0; i < n; i++)
        {
            if (!used[i] && wt[i] <= remaining)
            {
                if (best == -1 ||
                    (long long)val[i] * wt[best] >
                    (long long)val[best] * wt[i])
                    best = i;
            }
        }

        if (best == -1)
            break;

        used[best] = 1;
        remaining -= wt[best];
        greedyValue += val[best];
    }

    // Dynamic Programming approach
    for (int i = 0; i <= n; i++)
        for (int w = 0; w <= W; w++)
        {
            if (i == 0 || w == 0)
                dp[i][w] = 0;

            else if (wt[i - 1] <= w)
            {
                int include = val[i - 1] +
                              dp[i - 1][w - wt[i - 1]];

                int exclude = dp[i - 1][w];

                dp[i][w] = include > exclude ? include : exclude;
            }
            else
                dp[i][w] = dp[i - 1][w];
        }

    printf("\nGreedy Maximum Value: %d", greedyValue);
    printf("\nDP Maximum Value: %d", dp[n][W]);

    return 0;
}
