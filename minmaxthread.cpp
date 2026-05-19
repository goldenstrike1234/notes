#include <iostream>
#include <vector>
#include <thread>
#include <climits>
#include <ctime>
#include <random>
#include <chrono>
#include <mutex>
using namespace std;

class MinMaxThread {

public:

    const int N = 1000000;

    vector<int> arr = vector<int>(N);

    int globalMin = INT_MAX;
    int globalMax = INT_MIN;

    mutex printMutex;

    void findMinMax(int start, int end) {

        {
            lock_guard<mutex> lock(printMutex);
            cout << "Thread ID: " << this_thread::get_id() << endl;
        }

        int localMin = INT_MAX;
        int localMax = INT_MIN;

        for (int i = start; i < end; i++) {
            if (arr[i] < localMin) localMin = arr[i];
            if (arr[i] > localMax) localMax = arr[i];
        }

        if (localMin < globalMin) globalMin = localMin;
        if (localMax > globalMax) globalMax = localMax;
    }

    void run() {

        mt19937 rng(time(0));
        uniform_int_distribution<int> dist(1, 1000000);

        clock_t cpu_start = clock();
        auto wall_start = chrono::high_resolution_clock::now();

        for (int i = 0; i < N; i++) {
            arr[i] = dist(rng);
        }

        thread t1(&MinMaxThread::findMinMax, this, 0, 200000);
        thread t2(&MinMaxThread::findMinMax, this, 200000, 400000);
        thread t3(&MinMaxThread::findMinMax, this, 400000, 600000);
        thread t4(&MinMaxThread::findMinMax, this, 600000, 800000);
        thread t5(&MinMaxThread::findMinMax, this, 800000, 1000000);

        t1.join();
        t2.join();
        t3.join();
        t4.join();
        t5.join();

        auto wall_end = chrono::high_resolution_clock::now();
        clock_t cpu_end = clock();

        double cpu_ms = (cpu_end - cpu_start) * 1000.0 / CLOCKS_PER_SEC;
        double wall_ms = chrono::duration<double, milli>(wall_end - wall_start).count();

        cout << "Min: " << globalMin << endl;
        cout << "Max: " << globalMax << endl;
        cout << "CPU Time: " << cpu_ms << " ms" << endl;
        cout << "Wall Time: " << wall_ms << " ms" << endl;
    }
};

int main() {

    MinMaxThread obj;
    obj.run();

    return 0;
}