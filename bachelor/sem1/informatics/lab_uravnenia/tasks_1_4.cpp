#include <iostream>
#include <cstdarg>
#include <clocale>

using namespace std;

// === ЗАДАНИЕ 1: Функция с умалчиваемыми параметрами (фамилия, курс, группа) ===
struct Student
{
    const char* lastName;
    int course;
    const char* group;
};

void printStudent(
    const char* lastName = "Иванов",
    int course = 1,
    const char* group = "ИВТ-26-2б")
{
    Student s = { lastName, course, group };
    cout << "Студент: " << s.lastName << ", курс " << s.course << ", группа " << s.group << endl;
}

// === ЗАДАНИЕ 2: Функция с переменным числом параметров (максимум на чётных местах: 2, 4, 6...) ===
double maxEvenPos(int count, ...)
{
    va_list args;
    va_start(args, count);

    double maxVal = 0.0;
    bool hasEven = false;
    for (int i = 1; i <= count; i++)
    {
        double cur = va_arg(args, double);
        if (i % 2 == 0)
        {
            if (!hasEven || cur > maxVal)
            {
                maxVal = cur;
                hasEven = true;
            }
        }
    }

    va_end(args);
    return maxVal;
}

// === ЗАДАНИЕ 3: Перегруженные функции (удаление элемента с заданным ключом из динамического массива) ===
void removeByKey(int*& arr, int& size, int key)
{
    int pos = -1;
    for (int i = 0; i < size; i++)
        if (arr[i] == key) { pos = i; break; }
    if (pos == -1) return;
    int* res = new int[size - 1];
    for (int i = 0, j = 0; i < size; i++)
        if (i != pos) res[j++] = arr[i];
    delete[] arr;
    arr = res;
    size--;
}

void removeByKey(double*& arr, int& size, double key)
{
    int pos = -1;
    for (int i = 0; i < size; i++)
        if (arr[i] == key) { pos = i; break; }
    if (pos == -1) return;
    double* res = new double[size - 1];
    for (int i = 0, j = 0; i < size; i++)
        if (i != pos) res[j++] = arr[i];
    delete[] arr;
    arr = res;
    size--;
}

void removeByKey(char*& arr, int& size, char key)
{
    int pos = -1;
    for (int i = 0; i < size; i++)
        if (arr[i] == key) { pos = i; break; }
    if (pos == -1) return;
    char* res = new char[size - 1];
    for (int i = 0, j = 0; i < size; i++)
        if (i != pos) res[j++] = arr[i];
    delete[] arr;
    arr = res;
    size--;
}

// === ЗАДАНИЕ 4: Шаблон функции (удаление элемента с заданным ключом из динамического массива) ===
template <typename T>
void removeByKeyTemplate(T*& arr, int& size, T key)
{
    int pos = -1;
    for (int i = 0; i < size; i++)
        if (arr[i] == key) { pos = i; break; }
    if (pos == -1) return;
    T* res = new T[size - 1];
    for (int i = 0, j = 0; i < size; i++)
        if (i != pos) res[j++] = arr[i];
    delete[] arr;
    arr = res;
    size--;
}

template <typename T>
void printArr(const T* arr, int size)
{
    for (int i = 0; i < size; i++) cout << arr[i] << " ";
    cout << endl;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    cout << "=== ЗАДАНИЕ 1: Функция с умалчиваемыми параметрами ===\n";
    cout << "1) Все параметры заданы явно:    ";
    printStudent("Петров", 2, "ПИ-25-1б");
    cout << "2) Все параметры опущены:        ";
    printStudent();
    cout << "3) Часть задана, часть опущена:  ";
    printStudent("Сидоров", 3);
    cout << endl;

    cout << "=== ЗАДАНИЕ 2: Функция с переменным числом параметров (чётные места) ===\n";
    cout << "maxEven(4: 99.0, 4.5, 50.0, 12.1)                       = " << maxEvenPos(4, 99.0, 4.5, 50.0, 12.1) << endl;
    cout << "maxEven(6: 1.0, 9.8, 30.0, 25.4, 7.7, 14.2)             = " << maxEvenPos(6, 1.0, 9.8, 30.0, 25.4, 7.7, 14.2) << endl;
    cout << "maxEven(7: 100, -1.0, 0, 8.2, 4.1, 19.3, 60.0)          = " << maxEvenPos(7, 100.0, -1.0, 0.0, 8.2, 4.1, 19.3, 60.0) << endl;
    cout << endl;

    cout << "=== ЗАДАНИЕ 3: Перегруженные функции (удаление по ключу: int, double, char) ===\n";
    int n1 = 5; int* aInt = new int[n1]{ 10, 20, 30, 40, 50 };
    removeByKey(aInt, n1, 30);
    cout << "int    (удаление ключа 30):  "; printArr(aInt, n1);

    int n2 = 5; double* aDbl = new double[n2]{ 1.1, 2.2, 3.3, 4.4, 5.5 };
    removeByKey(aDbl, n2, 2.2);
    cout << "double (удаление ключа 2.2): "; printArr(aDbl, n2);

    int n3 = 5; char* aChr = new char[n3]{ 'A', 'B', 'C', 'D', 'E' };
    removeByKey(aChr, n3, 'D');
    cout << "char   (удаление ключа 'D'): "; printArr(aChr, n3);
    cout << endl;

    cout << "=== ЗАДАНИЕ 4: Шаблон функции (удаление по ключу: int, double, char) ===\n";
    removeByKeyTemplate(aInt, n1, 10);
    cout << "int    (удаление ключа 10):  "; printArr(aInt, n1);

    removeByKeyTemplate(aDbl, n2, 5.5);
    cout << "double (удаление ключа 5.5): "; printArr(aDbl, n2);

    removeByKeyTemplate(aChr, n3, 'B');
    cout << "char   (удаление ключа 'B'): "; printArr(aChr, n3);

    delete[] aInt;
    delete[] aDbl;
    delete[] aChr;
    return 0;
}
