#include <iostream>
#include <cstdlib>
#include <clocale>
using namespace std;

const int N = 8;
int queen[N];
int solutions = 0;


void show(int row, int col, char mark, const char* text) {
    cout << "\033[H\033[J";
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (queen[r] == c)                   cout << "Q ";
            else if (r == row && c == col)       cout << mark << " ";
            else                                 cout << ". ";
        }
        cout << endl;
    }
    cout << endl;
    if (row >= 0)
        cout << "Строка " << row + 1 << ", столбец " << col + 1 << ": ";
    cout << text << endl;
    cout << "Решений найдено: " << solutions << endl;
    cout << "Enter";
    cin.get();
}

// Можно ли поставить ферзя в (row, col)? Смотрим на ферзей в строках выше.
bool isSafe(int row, int col) {
    for (int r = 0; r < row; r++) {
        if (queen[r] == col) return false;                    // тот же столбец
        if (abs(queen[r] - col) == row - r) return false;     // та же диагональ
    }
    return true;
}

// Ставит ферзей, начиная со строки row
void solve(int row) {
    if (row == N) {                              // все 8 ферзей стоят
        solutions++;
        show(-1, -1, ' ', "Решение подходит");
        return;
    }
    for (int col = 0; col < N; col++) {
        show(row, col, '*', "проверяем");
        if (isSafe(row, col)) {
            queen[row] = col;                    // ставим ферзя
            show(row, col, 'Q', "клетка подходит, ставим ферзя");
            solve(row + 1);                      // рекурсия: следующая строка
            queen[row] = -1;                     // откат: убираем ферзя
            show(row, col, '-', "убираем ферзя");
        }
        else {
            show(row, col, '#', "клетка не подходит");
        }
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    for (int i = 0; i < N; i++) queen[i] = -1;
    solve(0);
    cout << "Решений: " << solutions << endl;
    return 0;
}