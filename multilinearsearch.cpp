#include <iostream>
#include <thread>
#include <random>
using namespace std;


class ParallelSearch
{
private:
  
    int arr[1000000];
    int key;
    bool found;

public:
   
    ParallelSearch()
    {
        found = false;

        mt19937 rng(time(0));
        uniform_int_distribution<int> dist(1, 1000000);

        for (int i = 0; i < 1000000; i++)
            arr[i] = dist(rng);
    }

   
    void getInput()
    {
        while (true)
        {
            cout << "Enter a number to search: ";

            if (cin >> key)
            {
                if (cin.peek() == '\n')
                    break;
            }

            cout << "Invalid input! Enter a valid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

   
    void worker(int id, int start, int end)
    {
        for (int i = start; i < end; i++)
        {
            if (arr[i] == key)
            {
                cout << "Thread " << id
                     << " found at index " << i << endl;
                found = true;
            }
        }
    }
    

   
    void startSearch()
    {
        thread t1(&ParallelSearch::worker,this, 1, 0, 200000);
        thread t2(&ParallelSearch::worker, this, 2, 200000, 400000);
        thread t3(&ParallelSearch::worker, this, 3, 400000, 600000);
        thread t4(&ParallelSearch::worker, this, 4, 600000, 800000);
        thread t5(&ParallelSearch::worker, this, 5, 800000, 1000000);

        t1.join();
        t2.join();
        t3.join();
        t4.join();
        t5.join();

        if (!found)
            cout << "Element not found\n";

        cout << "\nSearch completed.\n";
    }
};

int main()
{
    ParallelSearch obj;

    obj.getInput();
    obj.startSearch();
  
    return 0;
}



