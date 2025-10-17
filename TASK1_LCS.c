#include <stdio.h>
#include <string.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

void LCS(char X[], char Y[]) {
    int m = strlen(X);
    int n = strlen(Y);
    int L[m + 1][n + 1];     // Cost matrix
    char direction[m + 1][n + 1];  // Direction matrix

    // Build the LCS matrix
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0) {
                L[i][j] = 0;
                direction[i][j] = '0';
            }
            else if (X[i - 1] == Y[j - 1]) {
                L[i][j] = L[i - 1][j - 1] + 1;
                direction[i][j] = 'D'; 
            }
            else if (L[i - 1][j] >= L[i][j - 1]) {
                L[i][j] = L[i - 1][j];
                direction[i][j] = 'U'; 
            }
            else {
                L[i][j] = L[i][j - 1];
                direction[i][j] = 'L'; 
            }
        }
    }

    // Print cost matrix
    printf("\nCost Matrix (L values):\n");
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            printf("%2d ", L[i][j]);
        }
        printf("\n");
    }

    // Print direction matrix
    printf("\nDirection Matrix:\n");
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (direction[i][j] == 'D') printf("D ");
            else if (direction[i][j] == 'U') printf("U ");
            else if (direction[i][j] == 'L') printf("L ");
            else printf(". ");
        }
        printf("\n");
    }

    // Traceback to find the LCS string
    int index = L[m][n];
    char lcs[index + 1];
    lcs[index] = '\0';

    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcs[index - 1] = X[i - 1];
            i--;
            j--;
            index--;
        }
        else if (L[i - 1][j] > L[i][j - 1])
            i--;
        else
            j--;
    }

    printf("\nLength of LCS: %d\n", L[m][n]);
    printf("LCS: %s\n", lcs);
}

int main() {
    char X[] = "AGCCCTAAGGGCTACCTAGCTT";
    char Y[] = "GACAGCCTACAAGCGTTAGCTTG";

    printf("TASK 1: Longest Common Subsequence (LCS)\n");
    printf("X = %s\nY = %s\n", X, Y);
    
    LCS(X, Y);

    return 0;
}
