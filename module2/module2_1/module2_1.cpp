#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

int main() {
    ifstream fin("input.txt");
    if (!fin) {
        cout << "Cannot open input.txt" << endl;
        return 0;
    }

    int n;
    fin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        fin >> a[i];
    }
    fin.close();

    if (n <= 0) {
        cout << "Array is empty" << endl;
        return 0;
    }

    vector<int> leaders;
    int maxRight = a[n - 1];
    leaders.push_back(a[n - 1]);
    for (int i = n - 2; i >= 0; i--) {
        if (a[i] > maxRight) {
            leaders.push_back(a[i]);
            maxRight = a[i];
        }
    }

    cout << "Leaders: ";
    for (int i = (int)leaders.size() - 1; i >= 0; i--) {
        cout << leaders[i] << " ";
    }
    cout << endl;
    return 0;
}
