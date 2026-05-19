#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 12

// Check valid integer
int isInteger(char *s) {

    if (s[0] == '\0')
        return 0;

    for (int i = 0; s[i]; i++) {
        if (!isdigit(s[i]))
            return 0;
    }
    return 1;
}

// Check safe position
int isSafe(int v, int graph[MAX][MAX], int path[], int pos, int V) {

    if (graph[path[pos - 1]][v] == 0)
        return 0;

    for (int i = 0; i < pos; i++) {
        if (path[i] == v)
            return 0;
    }

    return 1;
}

// Backtracking
int hamiltonianCycle(int graph[MAX][MAX], int path[], int pos, int V) {

    if (pos == V) {
        return graph[path[pos - 1]][path[0]] == 1;
    }

    for (int v = 1; v < V; v++) {

        if (isSafe(v, graph, path, pos, V)) {

            path[pos] = v;

            if (hamiltonianCycle(graph, path, pos + 1, V))
                return 1;

            path[pos] = -1;
        }
    }

    return 0;
}

int main() {

    char input[100];
    int V;

    // Node validation
    while (1) {

        printf("Enter number of nodes (max 12): ");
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

    int graph[MAX][MAX] = {0};

    printf("\nEnter adjacency matrix (0 or 1):\n");

    for (int i = 0; i < V; i++) {

        for (int j = i; j < V; j++) {

            // diagonal always 0
            if (i == j) {
                graph[i][j] = 0;
                continue;
            }

            while (1) {

                printf("Edge between %d and %d: ", i + 1, j + 1);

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
    int path[MAX];
    for (int i = 0; i < V; i++)
        path[i] = -1;
    path[0] = 0;
    if (!hamiltonianCycle(graph, path, 1, V)) {
        printf("\nNo Hamiltonian Cycle exists.\n");
    } else {
        printf("\nHamiltonian Cycle:\n");

        for (int i = 0; i < V; i++)
            printf("%d -> ", path[i] + 1);

        printf("%d\n", path[0] + 1);
    }
    return 0;
}