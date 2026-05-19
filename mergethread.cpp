#include <iostream>
#include <thread>
#include <random>
#include <atomic>

using namespace std;

class MergeSort {

public:

    static atomic<int> thread_count;
    static int MAX_THREADS;

    void merge(int arr[], int l, int m, int r) {

        static int temp[100000];

        int i = l;
        int j = m + 1;
        int k = l;

        while (i <= m && j <= r) {
            if (arr[i] < arr[j])
                temp[k++] = arr[i++];
            else
                temp[k++] = arr[j++];
        }

        while (i <= m)
            temp[k++] = arr[i++];

        while (j <= r)
            temp[k++] = arr[j++];

        for (int x = l; x <= r; x++)
            arr[x] = temp[x];
    }

    
void mergeSort(int arr[], int l, int r) {

    if (l >= r)
        return;

    int mid = (l + r) / 2;

    if (thread_count < MAX_THREADS) {

        thread_count += 2;

        thread t1([&]() {
            mergeSort(arr, l, mid);
            thread_count--;
        });

        thread t2([&]() {
            mergeSort(arr, mid + 1, r);
            thread_count--;
        });

        t1.join();
        t2.join();

       
        merge(arr, l, mid, r);

    }
    else {

        mergeSort(arr, l, mid);
        mergeSort(arr, mid + 1, r);
        merge(arr, l, mid, r);
    }
}
};

atomic<int> MergeSort::thread_count(0);
int MergeSort::MAX_THREADS = thread::hardware_concurrency();

int main() {

    const int n = 100000;
    int arr[n];

    mt19937 rng(time(0));
    uniform_int_distribution<int> dist(1, 1000000);

    for (int i = 0; i < n; i++)
        arr[i] = dist(rng);

    cout << "Generated 1 lakh random numbers\n";

    MergeSort obj;

    obj.mergeSort(arr, 0, n - 1);

    cout << "\nTop 20 sorted elements:\n";

    for (int i = 0; i < 20; i++)
        cout << arr[i] << " ";

    cout << endl;

    return 0;
}


