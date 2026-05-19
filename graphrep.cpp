#include <iostream>
using namespace std;

#define V 5

int main() {
    int graph[V][V] = {
        {0,2,0,6,0},
        {2,0,3,8,5},
        {0,3,0,0,7},
        {6,8,0,0,9},
        {0,5,7,9,0}
    };

    cout << "Graph Representation:\n\n";

    for (int i = 0; i < V; i++) {
        cout << i << " -> ";
        for (int j = 0; j < V; j++) {
            if (graph[i][j] != 0) {
                cout << "(" << j << ", w=" << graph[i][j] << ") ";
            }
        }
        cout << endl;
    }

    return 0;
}