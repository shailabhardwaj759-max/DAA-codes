
#include <stdio.h>

#define MAX 30
#define LIMIT 1000

int n, W;
int wt[MAX], val[MAX];
int bestBack = 0, bestBB = 0;
int dp[MAX + 1][LIMIT + 1];

struct Item
{
    int weight, value;
    double ratio;
} items[MAX];

void backtracking(int i, int weight, int value)
{
    if (weight > W)
        return;

    if (value > bestBack)
        bestBack = value;

    if (i == n)
        return;

    backtracking(i + 1, weight + wt[i], value + val[i]);
    backtracking(i + 1, weight, value);
}

void sortItems()
{
    for (int i = 0; i < n; i++)
    {
        items[i].weight = wt[i];
        items[i].value = val[i];
        items[i].ratio = (double)val[i] / wt[i];
    }

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (items[j].ratio < items[j + 1].ratio)
            {
                struct Item t = items[j];
                items[j] = items[j + 1];
                items[j + 1] = t;
            }
}

double bound(int i, int weight, int value)
{
    if (weight > W)
        return 0;

    double result = value;
    int remaining = W - weight;

    while (i < n && items[i].weight <= remaining)
    {
        remaining -= items[i].weight;
        result += items[i].value;
        i++;
    }

    if (i < n)
        result += items[i].ratio * remaining;

    return result;
}

void branchBound(int i, int weight, int value)
{
    if (weight > W)
        return;

    if (value > bestBB)
        bestBB = value;

    if (i == n)
        return;

    if (bound(i + 1, weight + items[i].weight,
              value + items[i].value) > bestBB)
        branchBound(i + 1,
                    weight + items[i].weight,
                    value + items[i].value);

    if (bound(i + 1, weight, value) > bestBB)
        branchBound(i + 1, weight, value);
}

int main()
{
    printf("Enter number of items: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of items");
        return 0;
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    if (W < 0 || W > LIMIT)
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

    // Backtracking
    backtracking(0, 0, 0);

    // Branch and Bound
    sortItems();
    branchBound(0, 0, 0);

    // Dynamic Programming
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

                dp[i][w] = include > exclude ?
                           include : exclude;
            }
            else
                dp[i][w] = dp[i - 1][w];
        }

    printf("\nBacktracking Result: %d", bestBack);
    printf("\nBranch and Bound Result: %d", bestBB);
    printf("\nDynamic Programming Result: %d", dp[n][W]);

    return 0;
}
