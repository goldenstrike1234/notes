#include <iostream>
#include <string>
using namespace std;

class Kruskal {

    struct Edge {
        int u, v, w;
    };

public:

    int isInteger(string s) {
        if (s.empty()) return 0;

        for (int i = 0; i < s.length(); i++)
            if (!isdigit(s[i]))
                return 0;

        return 1;
    }

    int find(int parent[], int i) {
        while (parent[i] != i)
            i = parent[i];

        return i;
    }

    void unionSet(int parent[], int x, int y) {
        parent[x] = y;
    }

    void kruskal(int **graph, int V) {

        Edge edges[100];
        int e = 0;

        // Matrix -> Edge List
        for (int i = 0; i < V; i++)
            for (int j = i + 1; j < V; j++)
                if (graph[i][j] > 0)
                    edges[e++] = {i, j, graph[i][j]};

        // Sort edges
        for (int i = 0; i < e - 1; i++)
            for (int j = 0; j < e - i - 1; j++)
                if (edges[j].w > edges[j + 1].w)
                    swap(edges[j], edges[j + 1]);

        int parent[100];

        for (int i = 0; i < V; i++)
            parent[i] = i;

        cout << "\nMST Edges:\n";

        int count = 0;

        for (int i = 0; i < e && count < V - 1; i++) {

            int set_u = find(parent, edges[i].u);
            int set_v = find(parent, edges[i].v);

            // No cycle
            if (set_u != set_v) {

                cout << edges[i].u + 1
                     << " - "
                     << edges[i].v + 1
                     << " : "
                     << edges[i].w << endl;

                unionSet(parent, set_u, set_v);
                count++;
            }
        }
    }
};

int main() {

    string input;
    int V;

    Kruskal obj;

    // Vertex validation
    while (1) {

        cout << "Enter vertices: ";
        cin >> input;

        if (!obj.isInteger(input)) {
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

    // Input matrix
    for (int i = 0; i < V; i++) {

        for (int j = i + 1; j < V; j++) {

            while (1) {

                cout << "Weight between "
                     << i + 1
                     << " and "
                     << j + 1
                     << " : ";

                cin >> input;

                if (!obj.isInteger(input)) {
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

    obj.kruskal(graph, V);

    return 0;
}


//////. simple kruskal code 

#include <iostream>
using namespace std;
class Kruskal {


struct Edge {
    int u, v, w;
};
public:
int find(int parent[], int i) {
    while (parent[i] != i)
        i = parent[i];
    return i;
}

void unionSet(int parent[], int x, int y) {
    parent[x] = y;
}

void kruskal(int **graph, int V) {

    Edge *edges = new Edge[V * V];
    int e = 0;

    // Step 1: matrix → edge list
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (graph[i][j] > 0) {
                edges[e++] = {i, j, graph[i][j]};
            }
        }
    }

    // Step 2: sort edges
    for (int i = 0; i < e - 1; i++) {
        for (int j = 0; j < e - i - 1; j++) {
            if (edges[j].w > edges[j + 1].w) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    int *parent = new int[V];
    for (int i = 0; i < V; i++)
        parent[i] = i;

    cout << "\nMST Edges:\n";

    int count = 0;

    // Step 3: pick edges
    for (int i = 0; i < e && count < V - 1; i++) {

        int u = edges[i].u;
        int v = edges[i].v;

        int set_u = find(parent, u);
        int set_v = find(parent, v);

        if (set_u != set_v) {
            cout << u << " - " << v << " : " << edges[i].w << endl;
            unionSet(parent, set_u, set_v);
            count++;
        }
    }

    
}
};

int main() {
    int V;

    cout << "Enter number of vertices: ";
    cin >> V;

    if (V <= 0) {
        cout << "Invalid\n";
        return 0;
    }

    
    int **graph = new int*[V];
    for (int i = 0; i < V; i++)
        graph[i] = new int[V];

    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cin >> graph[i][j];
        }
    }
    Kruskal obj;
    obj.kruskal(graph, V);
    return 0;
}
