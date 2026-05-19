#include <iostream>
#include <thread>
#include <random>
#include <atomic>

using namespace std;

class QuickSort {

public:

    static atomic<int> thread_count;
    static int MAX_THREADS;

    int partition(int arr[], int low, int high) {

        int pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }

        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        return i + 1;
    }

    void quickSort(int arr[], int low, int high) {

        if (low >= high)
            return;

        int p = partition(arr, low, high);

        if (thread_count < MAX_THREADS) {

            thread_count += 2;

            thread t1([&]() {
                quickSort(arr, low, p - 1);
                thread_count--;
            });

            thread t2([&]() {
                quickSort(arr, p + 1, high);
                thread_count--;
            });

            t1.join();
            t2.join();
        }
        else {
            // sequential
            quickSort(arr, low, p - 1);
            quickSort(arr, p + 1, high);
        }
    }
};

atomic<int> QuickSort::thread_count(0);
int QuickSort::MAX_THREADS = thread::hardware_concurrency();

int main() {

    const int n = 100000;
    int arr[n];

    mt19937 rng(time(0));
    uniform_int_distribution<int> dist(1, 1000000);

    // generate random numbers
    for (int i = 0; i < n; i++) {
        arr[i] = dist(rng);
    }

    cout << "Generated 1 lakh random numbers\n";

    QuickSort obj;

    obj.quickSort(arr, 0, n - 1);

    cout << "\nTop 20 sorted elements:\n";

    for (int i = 0; i < 20; i++)
        cout << arr[i] << " ";

    cout << endl;

    return 0;
}

