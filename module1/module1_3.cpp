#include <iostream>
using namespace std;

int main() {
    long long n;
    cout << "Enter n: ";
    cin >> n;

    bool negative = n < 0;
    if (negative) {
        n = -n;
    }

    long long rev = 0;
    while (n > 0) {
        rev = rev * 10 + n % 10;
        n /= 10;
    }

    if (negative) {
        rev = -rev;
    }

    cout << rev << endl;
    return 0;
}
