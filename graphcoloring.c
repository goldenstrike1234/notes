#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 20

int graph[MAX][MAX];
int color[MAX];
int V;

// Integer validation
int isInteger(char *s) {

    if (s[0] == '\0')
        return 0;

    for (int i = 0; s[i]; i++) {

        if (!isdigit(s[i]))
            return 0;
    }

    return 1;
}

// Check safe color
int isSafe(int node, int c) {

    for (int i = 0; i < V; i++) {

        if (graph[node][i] == 1 &&
            color[i] == c)

            return 0;
    }

    return 1;
}

// Backtracking
int solve(int node, int m) {

    // All nodes colored
    if (node == V)
        return 1;

    for (int c = 1; c <= m; c++) {

        if (isSafe(node, c)) {

            color[node] = c;

            if (solve(node + 1, m))
                return 1;

            // Backtrack
            color[node] = 0;
        }
    }

    return 0;
}

int main() {

    char input[100];

    // Node validation
    while (1) {

        printf("Enter number of nodes (max 20): ");
        scanf("%s", input);

        if (!isInteger(input)) {
            printf("Invalid input.\n");
            continue;
        }

        V = atoi(input);

        if (V <= 0 || V > MAX) {
            printf("Invalid range.\n");
            continue;
        }

        break;
    }

    // Initialize graph
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            graph[i][j] = 0;
        }
    }

    printf("\nEnter adjacency matrix (0 or 1):\n");

    for (int i = 0; i < V; i++) {

        for (int j = i; j < V; j++) {

            // diagonal always 0
            if (i == j) {
                graph[i][j] = 0;
                continue;
            }

            while (1) {

                printf("Edge between %d and %d: ",
                       i + 1, j + 1);

                scanf("%s", input);

                // character validation
                if (!isInteger(input)) {
                    printf("Invalid input. Enter 0 or 1 only.\n");
                    continue;
                }

                int val = atoi(input);

                if (val != 0 && val != 1) {
                    printf("Only 0 or 1 allowed.\n");
                    continue;
                }

                // symmetric assignment
                graph[i][j] = val;
                graph[j][i] = val;

                break;
            }
        }
    }

    int minColors = 0;

    // Try colors from 1 to V
    for (int m = 1; m <= V; m++) {

        // reset colors
        for (int i = 0; i < V; i++)
            color[i] = 0;

        if (solve(0, m)) {

            minColors = m;
            break;
        }
    }

    printf("\nMinimum colors used: %d\n",
           minColors);

    printf("\nColor Assignment:\n");

    for (int i = 0; i < V; i++) {

        printf("Node %d -> Color %d\n",
               i + 1,
               color[i]);
    }

    return 0;
}