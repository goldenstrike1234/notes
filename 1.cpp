#include <iostream>
#include <random>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <thread>

using namespace std;
using namespace std::chrono;

int minimum;
int maximum;


void findMin(int* array, int n)
{
    minimum = array[0];
    for(int i = 1; i < n; i++)
    {
        if(array[i] < minimum)
        {
            minimum = array[i];
        }
    }
}

void findMax(int* array, int n)
{
    maximum = array[0];
    for(int i = 1; i < n; i++)
    {
        if(array[i] > maximum)
        {
            maximum = array[i];
        }
    }
}

int main()
{
    auto now = system_clock::now();
    time_t now_c = system_clock::to_time_t(now);

    cout << "Start Timestamp: "
         << put_time(localtime(&now_c), "%Y-%m-%d %H:%M:%S")
         << endl;

    const int n = 1000000;
    int* array = new int[n];

    mt19937 generator(high_resolution_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist(1,1000000);

    for(int i = 0; i < n; i++)
    {
        array[i] = dist(generator);
    }

    // create threads
    std::thread t1(findMin, array, n);
    std::thread t2(findMax, array, n);

    // wait for threads
    t1.join();
    t2.join();

    cout << "Minimum element: " << minimum << endl;
    cout << "Maximum element: " << maximum << endl;

    now = system_clock::now();
    now_c = system_clock::to_time_t(now);

    cout << "End Timestamp: "
         << put_time(localtime(&now_c), "%Y-%m-%d %H:%M:%S")
         << endl;

    delete[] array;

    return 0;
}

