
#include <stdio.h>
#include <string.h>

#define MAX 500

void naive(char text[], char pat[])
{
    int n = strlen(text);
    int m = strlen(pat);
    int found = 0;

    printf("\nNaive String Matching:\n");

    for (int i = 0; i <= n - m; i++)
    {
        int j;

        for (j = 0; j < m; j++)
            if (text[i + j] != pat[j])
                break;

        if (j == m)
        {
            printf("Pattern found at index %d\n", i);
            found = 1;
        }
    }

    if (!found)
        printf("Pattern not found\n");
}

void rabinKarp(char text[], char pat[])
{
    int n = strlen(text);
    int m = strlen(pat);
    int d = 256, q = 101;
    int h = 1, p = 0, t = 0;
    int found = 0;

    printf("\nRabin-Karp String Matching:\n");

    if (m > n)
    {
        printf("Pattern not found\n");
        return;
    }

    for (int i = 0; i < m - 1; i++)
        h = (h * d) % q;

    for (int i = 0; i < m; i++)
    {
        p = (d * p + pat[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (int i = 0; i <= n - m; i++)
    {
        if (p == t)
        {
            int j;

            for (j = 0; j < m; j++)
                if (text[i + j] != pat[j])
                    break;

            if (j == m)
            {
                printf("Pattern found at index %d\n", i);
                found = 1;
            }
        }

        if (i < n - m)
        {
            t = (d * (t - text[i] * h) +
                 text[i + m]) % q;

            if (t < 0)
                t += q;
        }
    }

    if (!found)
        printf("Pattern not found\n");
}

void computeLPS(char pat[], int m, int lps[])
{
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < m)
    {
        if (pat[i] == pat[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
                len = lps[len - 1];
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void KMP(char text[], char pat[])
{
    int n = strlen(text);
    int m = strlen(pat);
    int lps[MAX];
    int i = 0, j = 0, found = 0;

    printf("\nKMP String Matching:\n");

    if (m > n)
    {
        printf("Pattern not found\n");
        return;
    }

    computeLPS(pat, m, lps);

    while (i < n)
    {
        if (text[i] == pat[j])
        {
            i++;
            j++;
        }

        if (j == m)
        {
            printf("Pattern found at index %d\n", i - j);
            found = 1;
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pat[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    if (!found)
        printf("Pattern not found\n");
}

int main()
{
    char text[MAX], pat[MAX];

    printf("Enter text (without spaces): ");
    scanf("%499s", text);

    printf("Enter pattern (without spaces): ");
    scanf("%499s", pat);

    if (strlen(pat) == 0)
    {
        printf("Pattern cannot be empty");
        return 0;
    }

    naive(text, pat);
    rabinKarp(text, pat);
    KMP(text, pat);

    return 0;
}
