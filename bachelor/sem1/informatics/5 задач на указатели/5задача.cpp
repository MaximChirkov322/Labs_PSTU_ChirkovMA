#include <iostream>
using namespace std;

int main() {
    int a = 2, b = 5, c = 8;
    int* p = &a;    // p → a
    int& r = a;     // r — ссылка на a
    int copy = *p;  // copy = 2
    *p = b;         // a = 5  (p → a)
    p = &c;         // p → c
    r = *p;         // r = c = 8 → a = 8 (r — ссылка на a)
    *p = b + copy;  // c = 5 + 2 = 7  (p → c)
    p = &b;         // p → b
    *p = r - copy;  // b = 8 - 2 = 6  (p → b, r = a = 8)
    r++;            // a = 9  (r — ссылка на a)
    cout << a << " " << b << " " << c << " " << copy;

    // Вывод: 9 6 7 2
    //
    // Куда указывает p в конце: p → b
    // Что обозначает r: r — ссылка на a (псевдоним a), r == a == 9
    return 0;
}