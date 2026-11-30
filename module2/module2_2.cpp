#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

struct Equation {
    double a;
    double b;
    double c;
};

void input(Equation &e) {
    cout << "Enter a: ";
    cin >> e.a;
    while (e.a == 0) {
        cout << "a must not be 0. Enter a: ";
        cin >> e.a;
    }
    cout << "Enter b: ";
    cin >> e.b;
    cout << "Enter c: ";
    cin >> e.c;
}

void print(Equation e) {
    cout << e.a << "x^2 + " << e.b << "x + " << e.c << " = 0" << endl;
}

double value(Equation e, double x) {
    return e.a * x * x + e.b * x + e.c;
}

int roots(Equation e, double &x1, double &x2) {
    double D = e.b * e.b - 4 * e.a * e.c;
    if (D > 0) {
        x1 = (-e.b - sqrt(D)) / (2 * e.a);
        x2 = (-e.b + sqrt(D)) / (2 * e.a);
        if (x1 > x2) {
            swap(x1, x2);
        }
        return 2;
    } else if (D == 0) {
        x1 = -e.b / (2 * e.a);
        x2 = x1;
        return 1;
    } else {
        return 0;
    }
}

void vertex(Equation e, double &xv, double &yv) {
    xv = -e.b / (2 * e.a);
    yv = value(e, xv);
}

Equation randomEquation() {
    Equation e;
    e.a = 0;
    while (e.a == 0) {
        e.a = rand() % 21 - 10;
    }
    e.b = rand() % 21 - 10;
    e.c = rand() % 21 - 10;
    return e;
}

void create(string filename, int n) {
    ofstream fout(filename, ios::binary);
    for (int i = 0; i < n; i++) {
        Equation e = randomEquation();
        fout.write((char*)&e, sizeof(e));
    }
    fout.close();
}

void process(string filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Cannot open file " << filename << endl;
        return;
    }

    Equation e;
    double left = 0, right = 0;
    bool found = false;

    while (fin.read((char*)&e, sizeof(e))) {
        print(e);
        double x1, x2;
        int count = roots(e, x1, x2);

        if (count == 0) {
            cout << "   No real roots" << endl;
        } else {
            cout << "   Roots: " << x1;
            if (count == 2) {
                cout << ", " << x2;
            }
            cout << endl;

            if (!found) {
                left = x1;
                right = x2;
                found = true;
            } else {
                left = min(left, x1);
                right = max(right, x2);
            }
        }
    }
    fin.close();

    if (found) {
        cout << "Minimal segment with all real roots: ["
             << left << ", " << right << "]" << endl;
    } else {
        cout << "No equation has real roots" << endl;
    }
}

int main() {
    srand(time(0));

    Equation e;
    input(e);
    print(e);

    double x;
    cout << "Enter x: ";
    cin >> x;
    cout << "f(" << x << ") = " << value(e, x) << endl;

    double x1, x2;
    int count = roots(e, x1, x2);
    if (count == 2) {
        cout << "x1 = " << x1 << ", x2 = " << x2 << endl;
    } else if (count == 1) {
        cout << "x = " << x1 << endl;
    } else {
        cout << "No real roots" << endl;
    }

    double xv, yv;
    vertex(e, xv, yv);
    cout << "Vertex: (" << xv << ", " << yv << ")" << endl;

    int n;
    cout << endl << "How many random equations? N = ";
    cin >> n;

    create("equations.bin", n);
    cout << endl << "Equations from file:" << endl;
    process("equations.bin");

    return 0;
}
