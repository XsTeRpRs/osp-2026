#include <iostream>
#include <vector>
using namespace std;

int total = 0;

void printParts(int n, vector<int> &parts) {
    cout << n << " = ";
    for (int i = 0; i < (int)parts.size(); i++) {
        if (i > 0) {
            cout << " + ";
        }
        cout << parts[i];
    }
    cout << endl;
}

void partition(int rest, int minPart, vector<int> &parts, int n) {
    if (rest == 0) {
        printParts(n, parts);
        total++;
        return;
    }
    for (int p = minPart; p <= rest; p++) {
        parts.push_back(p);
        partition(rest - p, p, parts, n);
        parts.pop_back();
    }
}

int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;

    if (n <= 0) {
        cout << "n must be positive" << endl;
        return 0;
    }

    vector<int> parts;
    partition(n, 1, parts, n);
    cout << "Total: " << total << endl;
    return 0;
}
