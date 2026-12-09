#include <iostream>
using namespace std;

int main() {
    int a = 10;
    int b = 20;
    int& r = a;  // r — ссылка на a

    r = b;   // a = 20 (через ссылку r меняем a)
    r++;     // a = 21

    std::cout << a << " " << b;

    // Вывод: 21 20
    // Объект, изменяемый через r: a (r — ссылка на a, все изменения r влияют на a)
    return 0;
}