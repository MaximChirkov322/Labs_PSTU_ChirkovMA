#include <iostream>
using namespace std;

int *makemassiv(int n)                        // формирование массива
{
    int *a = new int[n];                     // выделяем память
    int i;
    cout << "Введите элементы:" << endl;
    for (i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    return a;
}

void printmassiv(const int *a, int n)         // печать массива
{
    int i;
    for (i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }
    cout << endl;
}

int *deleteKey(int *a, int &n, int key)      // удаление элемента с ключом key
{
    int i = 0;
    int j;
    int *b;
    while (i < n && a[i] != key)             // ищем первый элемент, равный key
    {
        i++;
    }
    if (i < n)                               // если элемент найден
    {
        b = new int[n - 1];                  // новый массив на 1 короче
        for (j = 0; j < i; j++)
        {
            b[j] = a[j];                     // элементы до удаляемого
        }
        for (j = i + 1; j < n; j++)
        {
            b[j - 1] = a[j];                 // элементы после удаляемого
        }
        delete[] a;                          // удаляем старый массив
        a = b;
        n--;
    }
    return a;
}

int *addKey(int *a, int &n, int key)         // добавление элемента key в конец
{
    int j;
    int *b = new int[n + 1];                 // новый массив на 1 длиннее
    for (j = 0; j < n; j++)
    {
        b[j] = a[j];
    }
    b[n] = key;                              // новый элемент
    delete[] a;                              // удаляем старый массив
    a = b;
    n++;
    return a;
}

void deletemassiv(int *a)                     // удаление массива
{
    delete[] a;
}

int main()
{
    int n, key;
    int *a;
    cout << "Введите размер массива:" << endl;
    cin >> n;
    a = makemassiv(n);
    cout << "Исходный массив:" << endl;
    printmassiv(a, n);
    cout << "Введите ключ для удаления:" << endl;
    cin >> key;
    a = deleteKey(a, n, key);
    cout << "После удаления:" << endl;
    printmassiv(a, n);
    cout << "Введите ключ для добавления:" << endl;
    cin >> key;
    a = addKey(a, n, key);
    cout << "После добавления:" << endl;
    printmassiv(a, n);
    deletemassiv(a);
    return 0;
}
