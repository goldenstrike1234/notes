#include <iostream>
#include <thread>
#include <random>
#include <atomic>
#include <mutex>

using namespace std;

class LinearSearch {

public:

    static const int N = 1000000;

    int arr[N];

    atomic<bool> found;
    atomic<int> foundIndex;
    atomic<int> foundByThread;

    atomic<int> lastChecked[5];

    mutex m;

    LinearSearch() {

        found = false;
        foundIndex = -1;
        foundByThread = -1;

        for (int i = 0; i < 5; i++)
            lastChecked[i] = -1;
    }

    void search(int tid, int start, int end, int key) {

        m.lock();

        cout << "Thread "
             << tid
             << " started\n";

        m.unlock();

        for (int i = start; i < end && !found; i++) {

            lastChecked[tid - 1] = i;

            if (arr[i] == key) {

                found = true;
                foundIndex = i;
                foundByThread = tid;

                break;
            }
        }
    }

    void run() {

        mt19937 rng(time(0));
        uniform_int_distribution<int> dist(1, 1000000);

        for (int i = 0; i < N; i++)
            arr[i] = dist(rng);

        int key;

        // Input Validation
        while (true) {

            cout << "Enter element to search: ";

            if (cin >> key)
                break;

            cout << "Invalid input! Enter integer only.\n";

            cin.clear();
            cin.ignore(10000, '\n');
        }

        thread t1(&LinearSearch::search, this, 1, 0, 200000, key);
        thread t2(&LinearSearch::search, this, 2, 200000, 400000, key);
        thread t3(&LinearSearch::search, this, 3, 400000, 600000, key);
        thread t4(&LinearSearch::search, this, 4, 600000, 800000, key);
        thread t5(&LinearSearch::search, this, 5, 800000, 1000000, key);

        t1.join();
        t2.join();
        t3.join();
        t4.join();
        t5.join();

        cout << "\nResult:\n";

        if (found) {

            cout << "Element found at index: "
                 << foundIndex << endl;

            cout << "Found by thread: "
                 << foundByThread << endl;
        }
        else {

            cout << "Element not found\n";
        }

        cout << "\nThread Progress:\n";

        for (int i = 0; i < 5; i++) {

            cout << "Thread "
                 << i + 1
                 << " stopped at index "
                 << lastChecked[i]
                 << endl;
        }
    }
};

int main() {

    LinearSearch obj;
    obj.run();

    return 0;
}