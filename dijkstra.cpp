#include <iostream>
#include <string>
using namespace std;

// Minimum distance node
int minDistance(int dist[], bool visited[], int V) {

    int min = 999999, index = -1;

    for (int i = 0; i < V; i++)
        if (!visited[i] && dist[i] <= min) {
            min = dist[i];
            index = i;
        }

    return index;
}

// Integer validation
int isInteger(string s) {

    if (s.empty())
        return 0;

    for (int i = 0; i < s.length(); i++)
        if (!isdigit(s[i]))
            return 0;

    return 1;
}

void dijkstra(int **graph, int V, int src) {

    int *dist = new int[V];
    bool *visited = new bool[V];
    int *parent = new int[V];

    for (int i = 0; i < V; i++) {

        dist[i] = 999999;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {

        int u = minDistance(dist, visited, V);
        visited[u] = true;

        for (int v = 0; v < V; v++) {

            if (graph[u][v] > 0 &&
                !visited[v] &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\nNode\tDistance\tPath\n";

    for (int i = 0; i < V; i++) {

        cout << i + 1
             << "\t"
             << dist[i]
             << "\t\t";

        int temp = i;
        string path = "";

        while (temp != -1) {

            path = to_string(temp + 1)
                 + (path == "" ? "" : " -> " + path);

            temp = parent[temp];
        }

        cout << path << endl;
    }
}

int main() {

    string input;
    int V;

    // Vertex Input
    while (1) {

        cout << "Enter vertices: ";
        cin >> input;

        if (!isInteger(input)) {
            cout << "Invalid input.\n";
            continue;
        }

        V = stoi(input);

        if (V <= 0) {
            cout << "Invalid range.\n";
            continue;
        }

        break;
    }

    int **graph = new int*[V];

    for (int i = 0; i < V; i++) {

        graph[i] = new int[V];

        for (int j = 0; j < V; j++)
            graph[i][j] = 0;
    }

    cout << "\n0 = No Connection\n";

    // Matrix Input
    for (int i = 0; i < V; i++) {

        for (int j = i + 1; j < V; j++) {

            while (1) {

                cout << "Weight between "
                     << i + 1
                     << " and "
                     << j + 1
                     << " : ";

                cin >> input;

                if (!isInteger(input)) {
                    cout << "Invalid input.\n";
                    continue;
                }

                int val = stoi(input);

                if (val < 0) {
                    cout << "Negative not allowed.\n";
                    continue;
                }

                graph[i][j] = graph[j][i] = val;
                break;
            }
        }
    }

    int src;

    while (1) {

        cout << "\nEnter source vertex: ";
        cin >> input;

        if (!isInteger(input)) {
            cout << "Invalid input.\n";
            continue;
        }

        src = stoi(input);

        if (src <= 0 || src > V) {
            cout << "Invalid source.\n";
            continue;
        }

        break;
    }

    dijkstra(graph, V, src - 1);

    return 0;
}