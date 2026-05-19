#include <iostream>
using namespace std;

class Demo {
public:
    int operator()(int x) {
        return x * 2;
    }
};

int main() {

    Demo obj;

    int result = obj(5);

    cout << result << endl;

    return 0;
}
