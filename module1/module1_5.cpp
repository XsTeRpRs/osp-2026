#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cout << "Enter text: ";
    getline(cin, s);

    int j = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == ' ' && j > 0 && s[j - 1] == ' ') {
            continue;
        }
        s[j] = s[i];
        j++;
    }
    s.resize(j);

    cout << "\"" << s << "\"" << endl;
    return 0;
}
