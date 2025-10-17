#include <stdio.h>
#include <string.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

void LRS(char S[]) {
    int n = strlen(S);
    int L[n + 1][n + 1];

    // Build LRS table (similar to LCS, but i != j)
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0)
                L[i][j] = 0;
            else if (S[i - 1] == S[j - 1] && i != j)
                L[i][j] = 1 + L[i - 1][j - 1];
            else
                L[i][j] = max(L[i - 1][j], L[i][j - 1]);
        }
    }

    // Print cost matrix
    printf("\nCost Matrix (LRS Lengths):\n");
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            printf("%2d ", L[i][j]);
        }
        printf("\n");
    }

    // Reconstruct the LRS string
    int index = L[n][n];
    char lrs[index + 1];
    lrs[index] = '\0';

    int i = n, j = n;
    while (i > 0 && j > 0) {
        if (S[i - 1] == S[j - 1] && i != j) {
            lrs[index - 1] = S[i - 1];
            i--;
            j--;
            index--;
        } else if (L[i - 1][j] > L[i][j - 1])
            i--;
        else
            j--;
    }

    printf("\nLength of LRS: %d\n", L[n][n]);
    printf("LRS: %s\n", lrs);
}

int main() {
    char S[] = "AABCBDC";
    printf("TASK 2: Longest Repeating Subsequence (LRS)\n");
    printf("S = %s\n", S);

    LRS(S);
    return 0;
}
