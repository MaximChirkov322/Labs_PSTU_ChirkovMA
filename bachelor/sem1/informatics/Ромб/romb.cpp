#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    int d, mid, left, right;
    cout << "Введите диагональ ромба: " << endl;
    cin >> d;
    mid = d / 2;
    for (int i = 0; i < d; i++)
    {
        left = abs(mid - i);
        right = d - 1 - left;
        for (int j = 0; j < d; j++)
        {
            if (j < left || j > right) 
            {
                cout << ' ';
            }
            else if (j == left || j == right) 
            {
                cout << '1';
            }
            else 
            {
                cout << '0';
            }
        }
        cout << endl;
    }
    return 0;
}