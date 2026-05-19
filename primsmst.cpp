#include <iostream>
#include <string>
using namespace std;

class Prim {

public:

    int isInteger(string s) {

        if (s.empty())
            return 0;

        for (int i = 0; i < s.length(); i++)
            if (!isdigit(s[i]))
                return 0;

        return 1;
    }

    void prim(int **graph, int V) {

        int selected[100] = {0};
        int edges = 0, x, y;

        selected[0] = 1;

        cout << "\nEdge : Weight\n";

        while (edges < V - 1) {

            int min = 999;

            for (int i = 0; i < V; i++) {

                if (selected[i]) {

                    for (int j = 0; j < V; j++) {

                        if (!selected[j] && graph[i][j] && min > graph[i][j]) {

                            min = graph[i][j];
                            x = i;
                            y = j;
                        }
                    }
                }
            }

            cout << x + 1
                 << " - "
                 << y + 1
                 << " : "
                 << graph[x][y]
                 << endl;

            selected[y] = 1;
            edges++;
        }
    }
};

int main() {

    Prim obj;
    string input;
    int V;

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

    obj.prim(graph, V);

    return 0;
}

