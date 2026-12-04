
#include <stdio.h>

int board[11][11], n, solutions = 0;

int isSafe(int row, int col)
{
    for (int i = 0; i < row; i++)
        if (board[i][col])
            return 0;

    for (int i = row - 1, j = col - 1;
         i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return 0;

    for (int i = row - 1, j = col + 1;
         i >= 0 && j < n; i--, j++)
        if (board[i][j])
            return 0;

    return 1;
}

int solve(int row)
{
    if (row == n)
    {
        solutions++;

        printf("\nSolution %d:\n", solutions);

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
                printf("%d ", board[i][j]);

            printf("\n");
        }

        return 1;
    }

    for (int col = 0; col < n; col++)
    {
        if (isSafe(row, col))
        {
            board[row][col] = 1;

            solve(row + 1);

            board[row][col] = 0;
        }
    }

    return 0;
}

int main()
{
    printf("Enter number of queens: ");
    scanf("%d", &n);

    if (n < 1 || n > 10)
    {
        printf("Enter N between 1 and 10");
        return 0;
    }

    solve(0);

    if (solutions == 0)
        printf("No solution exists");

    else
        printf("\nTotal solutions: %d", solutions);

    return 0;
}
