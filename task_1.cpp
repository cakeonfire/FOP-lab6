#include <iostream>

using namespace std;

int a = 20;
int b = 10;


int sum() {
    return a + b;
}


int main(void) {
    int a = 1;
    int b = 2;

    cout << "sum a+b = " << sum() << endl;

    return 0;
}
