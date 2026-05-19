#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char X[MAX], Y[MAX];
int dp[MAX][MAX];

// Validate input
int isValid(char str[]) {

    if (strlen(str) == 0)
        return 0;

    for (int i = 0; str[i]; i++) {

        if (!isalpha(str[i]))
            return 0;
    }

    return 1;
}

// Build DP table
void buildDp() {

    int m = strlen(X);
    int n = strlen(Y);

    for (int i = 1; i <= m; i++) {

        for (int j = 1; j <= n; j++) {

            if (X[i - 1] == Y[j - 1])

                dp[i][j] =
                1 + dp[i - 1][j - 1];

            else {

                if (dp[i - 1][j] > dp[i][j - 1])

                    dp[i][j] = dp[i - 1][j];

                else

                    dp[i][j] = dp[i][j - 1];
            }
        }
    }
}

// Print LCS
void printLcs() {

    int i = strlen(X);
    int j = strlen(Y);

    char res[MAX];
    int k = 0;

    while (i > 0 && j > 0) {

        if (X[i - 1] == Y[j - 1]) {

            res[k++] = X[i - 1];

            i--;
            j--;
        }

        else if (dp[i - 1][j] > dp[i][j - 1])

            i--;

        else

            j--;
    }

    printf("LCS: ");

    for (int x = k - 1; x >= 0; x--)

        printf("%c", res[x]);

    printf("\n");
}

int main() {

    while (1) {

        printf("Enter first string: ");
        scanf("%s", X);

        if (!isValid(X)) {

            printf("Only alphabets allowed.\n");
            continue;
        }

        break;
    }

    while (1) {

        printf("Enter second string: ");
        scanf("%s", Y);

        if (!isValid(Y)) {

            printf("Only alphabets allowed.\n");
            continue;
        }

        break;
    }

    buildDp();

    printf("Length: %d\n",
           dp[strlen(X)][strlen(Y)]);

    printLcs();

    return 0;
}