// Білет №19. Формування подвійного переліку концертної програми
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Один виступ — повний запис
struct Performance {
    int code = 0;
    string artist;
    string song;
    string stage;
    int duration = 0;   // хвилини
};

const int COL_WIDTH = 25;

// Кількість символів у рядку UTF-8 (кирилиця займає 2 байти на символ,
// тому setw для неї вирівнює неправильно)
size_t utf8Length(const string& s) {
    size_t len = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) ++len;   // рахуємо лише перші байти символів
    }
    return len;
}

// Виводить текст і доповнює пробілами до ширини колонки
void printCell(const string& text) {
    cout << text;
    size_t len = utf8Length(text);
    for (size_t i = len; i < COL_WIDTH; ++i) cout << ' ';
}

// Розбирає рядок "401;The_Waves;Morning_Light;Main;35"
bool parsePerformance(const string& line, Performance& p) {
    stringstream ss(line);
    string codeStr, durationStr;

    if (!getline(ss, codeStr, ';') || !getline(ss, p.artist, ';') ||
        !getline(ss, p.song, ';') || !getline(ss, p.stage, ';') ||
        !getline(ss, durationStr)) {
        return false;
    }
    try {
        p.code = stoi(codeStr);
        p.duration = stoi(durationStr);
    } catch (...) {
        return false;
    }
    return p.duration >= 0;
}

void printTable(const string& title, const vector<Performance>& list) {
    cout << title << '\n';
    printCell("Код"); printCell("Виконавець"); printCell("Композиція");
    printCell("Сцена"); cout << "Тривалість" << '\n';
    for (const auto& p : list) {
        printCell(to_string(p.code)); printCell(p.artist); printCell(p.song);
        printCell(p.stage); cout << p.duration << '\n';
    }
}

// Формує НОВИЙ масив: усі виступи, потім ще раз усі в тому ж порядку.
// Початковий список передається за const-посиланням, тож змінити його неможливо.
vector<Performance> makeDoubleProgram(const vector<Performance>& original) {
    vector<Performance> result;
    result.reserve(original.size() * 2);
    for (int round = 0; round < 2; ++round) {
        for (const auto& p : original) {
            result.push_back(p);   // копіюється повний запис
        }
    }
    return result;
}

int main() {
    int n = 0;
    if (!(cin >> n) || n <= 0) {
        cerr << "Помилка: кількість виступів має бути додатним цілим числом\n";
        return 1;
    }
    string line;
    getline(cin, line);   // дочитуємо залишок рядка після числа

    vector<Performance> program;
    program.reserve(n);
    while ((int)program.size() < n && getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // файли з Windows
        if (line.empty()) continue;
        Performance p;
        if (!parsePerformance(line, p)) {
            cerr << "Помилка формату рядка: " << line << '\n';
            return 1;
        }
        program.push_back(p);
    }
    if ((int)program.size() != n) {
        cerr << "Помилка: введено " << program.size() << " записів замість " << n << '\n';
        return 1;
    }

    const vector<Performance> doubled = makeDoubleProgram(program);

    printTable("Початкова програма:", program);
    cout << '\n';
    printTable("Програма повторної трансляції:", doubled);
    return 0;
}
