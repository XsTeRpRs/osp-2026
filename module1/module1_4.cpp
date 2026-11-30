#include <iostream>
using namespace std;

int main() {
    double x0, y0, a, b;
    cout << "Enter point (x y): ";
    cin >> x0 >> y0;
    cout << "Enter a and b: ";
    cin >> a >> b;

    if (a == 0 && b == 0) {
        cout << "This is not a line" << endl;
        return 0;
    }

    double t = (a * x0 + b * y0 - 1) / (a * a + b * b);
    double px = x0 - a * t;
    double py = y0 - b * t;

    cout << "Projection: (" << px << ", " << py << ")" << endl;
    return 0;
}
