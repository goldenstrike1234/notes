#include <iostream>
using namespace std;

class Fibonacci {
    int dp[100];

public:
    Fibonacci() {
        for(int i = 0; i < 100; i++)
            dp[i] = -1;
    }

    int fib(int n) {
        if(n <= 1)
            return n;

        if(dp[n] != -1)
            return dp[n];

        dp[n] = fib(n-1) + fib(n-2);
        return dp[n];
    }
};

int main() {
    Fibonacci f;

    int n;
    cout << "Enter n (0 to 99): ";
    cin >> n;

    // ✅ Input validation
    if(n < 0 || n >= 100) {
        cout << "Invalid input! Enter value between 0 and 99.\n";
        return 0;
    }

    cout << "Fibonacci = " << f.        fib(n);

    return 0;
}

