#include <iostream>
#include <vector>
#include <random>
#include <ctime>
#include <chrono>
using namespace std;

class MinMax {

public:

    void run() {

        int n = 1000000;
        int data[n];

        mt19937 rng(time(0));
        uniform_int_distribution<int> dist(1, 1000000);

        clock_t cpu_start = clock();
        auto wall_start = chrono::high_resolution_clock::now();

        for (int i = 0; i < n; i++) {
            data[i] = dist(rng);
        }

        int minVal = data[0];
        int maxVal = data[0];

        for (int i = 1; i < n; i++) {
            if (data[i] < minVal) minVal = data[i];
            if (data[i] > maxVal) maxVal = data[i];
        }

        auto wall_end = chrono::high_resolution_clock::now();
        clock_t cpu_end = clock();

        double cpu_ms = (cpu_end - cpu_start) * 1000.0 / CLOCKS_PER_SEC;
        double wall_ms = chrono::duration<double, milli>(wall_end - wall_start).count();

        cout << "Min: " << minVal << endl;
        cout << "Max: " << maxVal << endl;
        cout << "CPU Time: " << cpu_ms << " ms" << endl;
        cout << "Wall Time: " << wall_ms << " ms" << endl;
    }
};

int main() {

    MinMax obj;
    obj.run();

    return 0;
}

