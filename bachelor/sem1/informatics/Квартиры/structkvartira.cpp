#include <iostream>
#include <clocale>
using namespace std;

struct Apartment {
    int price;
    int floor;
    int size;
    string street;
};

int main(){
    Apartment v[3]; // Создание массива структур на 10 элементов
    for (int i = 0; i < 3; i++) // Поочерёдно заполняем каждую структуру
    {
        cout << "Цена за квартиру:";
        cin >> v[i].price;
        cout << "Этаж: ";
        cin >> v[i].floor;
        cout << "Площадь квартиры: ";
        cin >> v[i].size;
        cout << "Улица: ";
        cin >> v[i].street;
        cout << endl;
    }

    int price;
    cout << "\n\nЗа какую цену вы ищите квартиру: ";
    cin >> price; // Интересующая нас цена квартиры
    for (int i = 0; i < 3; i++)
    {
        if (price == v[i].price) // Сравниваем интересующую цену с реальными ценами
        {
            cout << "Цена за квартиру: " << v[i].price << endl;
            cout << "Этаж: " << v[i].floor << endl;
            cout << "Площадь квартиры: " << v[i].size << endl;
            cout << "Улица и номер дома: " << v[i].street << endl;
        }
    }
}