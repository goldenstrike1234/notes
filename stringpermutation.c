#include <stdio.h>
#include <string.h>
#include <ctype.h>

void swap(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
}

// Avoid duplicate permutations
int shouldSwap(char str[], int start, int curr) {

    for (int i = start; i < curr; i++) {
        if (str[i] == str[curr]) {
            return 0;
        }
    }

    return 1;
}

// Generate permutations using backtracking
void permutations(char str[], int i, int n) {

    // Base case
    if (i == n - 1) {
        printf("%s\n", str);
        return;
    }

    for (int j = i; j < n; j++) {

        if (shouldSwap(str, i, j)) {

            // Swap characters
            swap(&str[i], &str[j]);

            // Recursive call
            permutations(str, i + 1, n);

            // Backtracking
            swap(&str[i], &str[j]);
        }
    }
}

// Validate input
int isValid(char str[]) {

    int len = strlen(str);

    // Empty input
    if (len == 0) {
        return 0;
    }

    // Length check
    if (len > 6) {
        return 0;
    }

    // Alphabet check
    for (int i = 0; i < len; i++) {

        if (!isalpha(str[i])) {
            return 0;
        }
    }

    return 1;
}

int main() {

    char str[100];

    while (1) {

        printf("Enter a string (only alphabets, max 6 letters): ");

        scanf("%99s", str);

        if (!isValid(str)) {

            printf("Invalid input.\n");
            printf("Rules:\n");
            printf("1. Only alphabets allowed\n");
            printf("2. Maximum length = 6\n\n");

            continue;
        }

        break;
    }

    printf("\nPermutations:\n");

    permutations(str, 0, strlen(str));

    return 0;
}

