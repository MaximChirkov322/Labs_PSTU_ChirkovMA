

#include <iostream>                                 // ввод-вывод: cin, cout
#include <cstdlib>                                  // функция exit
#ifdef _WIN32                                       // если программа собирается в Windows
#include <windows.h>                                // функции настройки консоли
#endif                                              // конец условной вставки
using namespace std;                                // стандартное пространство имён

const int MAX_N = 100;                              // максимальное количество исходных элементов


// =====================================================================================
//  1. ОБЩИЕ ФУНКЦИИ (используются всеми структурами)
// =====================================================================================

int readInt()                                       // ввод одного целого числа с проверкой
{
    int x;                                          // вводимое число
    while (!(cin >> x))                             // пока ввод не удался
    {
        if (cin.eof())                              // если ввод закончился совсем
        {
            cout << endl << "Ввод завершён" << endl; // сообщение
            exit(0);                                // выход из программы
        }
        cin.clear();                                // сброс признака ошибки
        cin.ignore(1000, '\n');                     // пропуск неверно введённой строки
        cout << "Нужно ввести целое число: ";       // повторный запрос
    }
    return x;                                       // возврат введённого числа
}

bool goesBefore(int a, int b, bool ascending)       // должно ли число a стоять перед числом b
{
    if (ascending)                                  // сортировка по возрастанию
    {
        return a < b;                               // раньше стоит меньшее
    }
    return a > b;                                   // по убыванию раньше стоит большее
}


// =====================================================================================
//  2. ОДНОСВЯЗНЫЙ СПИСОК
// =====================================================================================

struct SNode                                        // узел односвязного списка
{
    int data;                                       // данные узла
    SNode* next;                                    // указатель на следующий узел
};

struct SList                                        // односвязный список
{
    SNode* head;                                    // указатель на головной узел (nullptr - список пуст)
};

SNode* sl_newNode(int value)                        // создание узла (вместо конструктора из презентации)
{
    SNode* p = new SNode;                           // выделение памяти под узел
    p->data = value;                                // запись данных
    p->next = nullptr;                              // следующего узла пока нет
    return p;                                       // возврат адреса узла
}

void sl_init(SList& list)                           // начальное состояние списка
{
    list.head = nullptr;                            // список пуст
}

int sl_size(SList& list)                            // количество элементов списка
{
    int count = 0;                                  // счётчик
    SNode* p = list.head;                           // начинаем с головы
    while (p != nullptr)                            // пока не конец списка
    {
        count++;                                    // считаем узел
        p = p->next;                                // переход к следующему узлу
    }
    return count;                                   // возврат количества
}

void sl_pushFront(SList& list, int value)           // добавление в начало списка
{
    SNode* newNode = sl_newNode(value);             // создаётся новый узел
    newNode->next = list.head;                      // его next указывает на текущую голову
    list.head = newNode;                            // голова обновляется на новый узел
}

void sl_pushBack(SList& list, int value)            // добавление в конец списка
{
    SNode* newNode = sl_newNode(value);             // создаётся новый узел
    if (list.head == nullptr)                       // если список пуст
    {
        list.head = newNode;                        // новый узел становится головой
        return;                                     // выход
    }
    SNode* current = list.head;                     // иначе идём от головы
    while (current->next != nullptr)                // до последнего узла
    {
        current = current->next;                    // переход к следующему узлу
    }
    current->next = newNode;                        // новый узел прикрепляется к последнему
}

void sl_popFront(SList& list)                       // удаление первого узла
{
    if (list.head == nullptr) return;               // если список пуст, ничего не делаем
    SNode* temp = list.head;                        // запоминаем текущую голову
    list.head = list.head->next;                    // голова сдвигается на второй узел
    delete temp;                                    // удаляется старый головной узел
}

SNode* sl_getAt(SList& list, int k)                 // адрес узла с индексом k
{
    if (k < 0) return nullptr;                      // неверный индекс
    int i = 0;                                      // номер текущего узла
    SNode* temp = list.head;                        // начинаем с головы
    while (temp != nullptr && i != k)               // идём, пока не дошли до нужного узла
    {
        temp = temp->next;                          // переход к следующему узлу
        i++;                                        // увеличиваем номер
    }
    return temp;                                    // узел или nullptr, если индекс слишком большой
}

void sl_insert(SList& list, int k, int value)       // добавление ПОСЛЕ элемента с индексом k
{
    SNode* left = sl_getAt(list, k);                // получаем узел с индексом k
    if (left == nullptr) return;                    // индекс ошибочен - выход
    SNode* temp = sl_newNode(value);                // создаём новый узел
    temp->next = left->next;                        // новый узел указывает на следующий за left
    left->next = temp;                              // left теперь указывает на новый узел
}

void sl_erase(SList& list, int k)                   // удаление узла с индексом k
{
    if (k < 0 || list.head == nullptr) return;      // неверный индекс или пустой список
    if (k == 0)                                     // удаляется головной узел
    {
        sl_popFront(list);                          // удаление первого узла
        return;                                     // выход
    }
    SNode* left = sl_getAt(list, k - 1);            // левый узел (перед удаляемым)
    if (left == nullptr || left->next == nullptr) return; // удаляемого узла нет
    SNode* temp = left->next;                       // удаляемый узел
    left->next = temp->next;                        // исключаем его из списка
    delete temp;                                    // освобождаем память
}

int sl_find(SList& list, int key)                   // индекс первого элемента с ключом key (или -1)
{
    int index = 0;                                  // номер текущего узла
    SNode* p = list.head;                           // начинаем с головы
    while (p != nullptr)                            // пока не конец списка
    {
        if (p->data == key) return index;           // нашли - возвращаем индекс
        p = p->next;                                // переход к следующему узлу
        index++;                                    // увеличиваем номер
    }
    return -1;                                      // такого ключа нет
}

bool sl_addAtIndex(SList& list, int index, int value) // добавление так, чтобы элемент получил индекс index
{
    if (index < 0 || index > sl_size(list)) return false; // индекс вне диапазона 0..size
    if (index == 0)                                 // в начало
    {
        sl_pushFront(list, value);                  // добавление в начало
    }
    else                                            // иначе - после элемента с индексом index-1
    {
        sl_insert(list, index - 1, value);          // вставка после предыдущего
    }
    return true;                                    // операция выполнена
}

bool sl_insertBefore(SList& list, int key, int value) // добавление ПЕРЕД первым элементом с ключом key
{
    int index = sl_find(list, key);                 // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return sl_addAtIndex(list, index, value);       // вставка на место найденного элемента
}

bool sl_insertAfter(SList& list, int key, int value) // добавление ПОСЛЕ первого элемента с ключом key
{
    int index = sl_find(list, key);                 // ищем ключ
    if (index == -1) return false;                  // ключа нет
    sl_insert(list, index, value);                  // вставка после найденного элемента
    return true;                                    // операция выполнена
}

bool sl_eraseKey(SList& list, int key)              // удаление первого элемента с ключом key
{
    int index = sl_find(list, key);                 // ищем ключ
    if (index == -1) return false;                  // ключа нет
    sl_erase(list, index);                          // удаляем найденный элемент
    return true;                                    // операция выполнена
}

void sl_sort(SList& list, bool ascending)           // сортировка вставкой (перестановкой узлов)
{
    SNode* sorted = nullptr;                        // новый (отсортированный) список
    SNode* current = list.head;                     // берём узлы старого списка по одному
    while (current != nullptr)                      // пока узлы есть
    {
        SNode* nextNode = current->next;            // запоминаем следующий узел
        if (sorted == nullptr || goesBefore(current->data, sorted->data, ascending))
        {
            current->next = sorted;                 // вставка в начало нового списка
            sorted = current;                       // узел стал головой нового списка
        }
        else                                        // иначе ищем место внутри нового списка
        {
            SNode* p = sorted;                      // начинаем с головы нового списка
            while (p->next != nullptr && !goesBefore(current->data, p->next->data, ascending))
            {
                p = p->next;                        // идём дальше
            }
            current->next = p->next;                // вставка после узла p
            p->next = current;                      // p указывает на вставляемый узел
        }
        current = nextNode;                         // переход к следующему узлу старого списка
    }
    list.head = sorted;                             // отсортированный список становится основным
}

void sl_clear(SList& list)                          // уничтожение всех элементов
{
    while (list.head != nullptr)                    // пока список не пуст
    {
        sl_popFront(list);                          // удаляем первый узел
    }
}

void sl_print(SList& list)                          // вывод списка на экран
{
    cout << "Односвязный список: ";                 // заголовок
    if (list.head == nullptr)                       // если список пуст
    {
        cout << "пуст" << endl;                     // сообщение
        return;                                     // выход
    }
    SNode* p = list.head;                           // начинаем с головы
    while (p != nullptr)                            // пока не конец списка
    {
        cout << p->data << " -> ";                  // вывод данных узла и стрелки
        p = p->next;                                // переход к следующему узлу
    }
    cout << "NULL" << endl;                         // последний узел указывает на NULL
}


// =====================================================================================
//  3. ДВУСВЯЗНЫЙ СПИСОК
// =====================================================================================

struct DNode                                        // узел двусвязного списка
{
    int data;                                       // данные узла
    DNode* next;                                    // указатель на следующий узел
    DNode* prev;                                    // указатель на предыдущий узел
};

struct DList                                        // двусвязный список
{
    int size;                                       // количество элементов
    DNode* head;                                    // указатель на головной узел
    DNode* tail;                                    // указатель на хвостовой узел
};

DNode* dl_newNode(int value)                        // создание узла (вместо конструктора)
{
    DNode* p = new DNode;                           // выделение памяти под узел
    p->data = value;                                // запись данных
    p->next = nullptr;                              // следующего узла нет
    p->prev = nullptr;                              // предыдущего узла нет
    return p;                                       // возврат адреса узла
}

void dl_init(DList& list)                           // начальное состояние списка
{
    list.head = nullptr;                            // головы нет
    list.tail = nullptr;                            // хвоста нет
    list.size = 0;                                  // элементов нет
}

void dl_pushFront(DList& list, int value)           // добавление в начало
{
    DNode* newNode = dl_newNode(value);             // создание нового узла
    newNode->next = list.head;                      // связь с текущей головой
    if (list.head != nullptr)                       // если список не пуст
    {
        list.head->prev = newNode;                  // у старой головы prev указывает на новый узел
    }
    else                                            // если список был пуст
    {
        list.tail = newNode;                        // хвост - тоже новый узел
    }
    list.head = newNode;                            // голова обновляется
    list.size++;                                    // размер увеличивается
}

void dl_pushBack(DList& list, int value)            // добавление в конец
{
    DNode* newNode = dl_newNode(value);             // создание нового узла
    newNode->prev = list.tail;                      // связь с текущим хвостом
    if (list.tail != nullptr)                       // если список не пуст
    {
        list.tail->next = newNode;                  // у старого хвоста next указывает на новый узел
    }
    else                                            // если список был пуст
    {
        list.head = newNode;                        // голова - тоже новый узел
    }
    list.tail = newNode;                            // хвост обновляется
    list.size++;                                    // размер увеличивается
}

void dl_popFront(DList& list)                       // удаление первого элемента
{
    if (list.head == nullptr) return;               // список пуст - выход
    DNode* temp = list.head;                        // сохраняем текущую голову
    list.head = list.head->next;                    // голова сдвигается вперёд
    if (list.head != nullptr)                       // если элементы остались
    {
        list.head->prev = nullptr;                  // у новой головы нет предыдущего
    }
    else                                            // если список состоял из 1 элемента
    {
        list.tail = nullptr;                        // хвоста тоже нет
    }
    delete temp;                                    // удаление узла
    list.size--;                                    // размер уменьшается
}

void dl_popBack(DList& list)                        // удаление последнего элемента
{
    if (list.tail == nullptr) return;               // список пуст - выход
    DNode* temp = list.tail;                        // сохраняем текущий хвост
    list.tail = list.tail->prev;                    // хвост сдвигается назад
    if (list.tail != nullptr)                       // если элементы остались
    {
        list.tail->next = nullptr;                  // у нового хвоста нет следующего
    }
    else                                            // если список состоял из 1 элемента
    {
        list.head = nullptr;                        // головы тоже нет
    }
    delete temp;                                    // удаление узла
    list.size--;                                    // размер уменьшается
}

DNode* dl_getAt(DList& list, int k)                 // адрес узла с индексом k
{
    if (k < 0 || k >= list.size) return nullptr;    // проверка индекса
    DNode* temp;                                    // текущий узел
    int index;                                      // его номер
    if (k <= list.size / 2)                         // нужный узел ближе к голове
    {
        temp = list.head;                           // идём от головы
        index = 0;                                  // номер головы
        while (index < k)                           // пока не дошли до k
        {
            temp = temp->next;                      // шаг вперёд
            index++;                                // увеличиваем номер
        }
    }
    else                                            // нужный узел ближе к хвосту
    {
        temp = list.tail;                           // идём от хвоста
        index = list.size - 1;                      // номер хвоста
        while (index > k)                           // пока не дошли до k
        {
            temp = temp->prev;                      // шаг назад
            index--;                                // уменьшаем номер
        }
    }
    return temp;                                    // возврат найденного узла
}

void dl_insert(DList& list, int k, int value)       // добавление ПОСЛЕ элемента с индексом k
{
    DNode* current = dl_getAt(list, k);             // получаем узел с индексом k
    if (current == nullptr) return;                 // индекс ошибочен - выход
    DNode* newNode = dl_newNode(value);             // создаём новый узел
    newNode->next = current->next;                  // новый узел указывает на следующий
    newNode->prev = current;                        // и на предыдущий (current)
    if (current->next != nullptr)                   // если после current есть узел
    {
        current->next->prev = newNode;              // его prev указывает на новый узел
    }
    else                                            // иначе новый узел - последний
    {
        list.tail = newNode;                        // обновляем хвост
    }
    current->next = newNode;                        // current указывает на новый узел
    list.size++;                                    // размер увеличивается
}

void dl_erase(DList& list, int k)                   // удаление элемента с индексом k
{
    DNode* current = dl_getAt(list, k);             // получаем удаляемый узел
    if (current == nullptr) return;                 // индекс ошибочен - выход
    if (current->prev != nullptr)                   // если есть предыдущий узел
    {
        current->prev->next = current->next;        // он указывает на следующий за current
    }
    else                                            // иначе удаляется голова
    {
        list.head = current->next;                  // голова сдвигается
    }
    if (current->next != nullptr)                   // если есть следующий узел
    {
        current->next->prev = current->prev;        // он указывает на предыдущий перед current
    }
    else                                            // иначе удаляется хвост
    {
        list.tail = current->prev;                  // хвост сдвигается
    }
    delete current;                                 // удаляем узел
    list.size--;                                    // размер уменьшается
}

int dl_find(DList& list, int key)                   // индекс первого элемента с ключом key (или -1)
{
    int index = 0;                                  // номер текущего узла
    DNode* p = list.head;                           // начинаем с головы
    while (p != nullptr)                            // пока не конец списка
    {
        if (p->data == key) return index;           // нашли - возвращаем индекс
        p = p->next;                                // переход к следующему узлу
        index++;                                    // увеличиваем номер
    }
    return -1;                                      // такого ключа нет
}

bool dl_addAtIndex(DList& list, int index, int value) // добавление так, чтобы элемент получил индекс index
{
    if (index < 0 || index > list.size) return false; // индекс вне диапазона 0..size
    if (index == 0)                                 // в начало
    {
        dl_pushFront(list, value);                  // добавление в начало
    }
    else                                            // иначе - после элемента с индексом index-1
    {
        dl_insert(list, index - 1, value);          // вставка после предыдущего
    }
    return true;                                    // операция выполнена
}

bool dl_insertBefore(DList& list, int key, int value) // добавление ПЕРЕД первым элементом с ключом key
{
    int index = dl_find(list, key);                 // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return dl_addAtIndex(list, index, value);       // вставка на место найденного элемента
}

bool dl_insertAfter(DList& list, int key, int value) // добавление ПОСЛЕ первого элемента с ключом key
{
    int index = dl_find(list, key);                 // ищем ключ
    if (index == -1) return false;                  // ключа нет
    dl_insert(list, index, value);                  // вставка после найденного элемента
    return true;                                    // операция выполнена
}

bool dl_eraseKey(DList& list, int key)              // удаление первого элемента с ключом key
{
    int index = dl_find(list, key);                 // ищем ключ
    if (index == -1) return false;                  // ключа нет
    dl_erase(list, index);                          // удаляем найденный элемент
    return true;                                    // операция выполнена
}

void dl_sort(DList& list, bool ascending)           // сортировка вставкой (сдвигом значений назад по prev)
{
    DNode* current = list.head;                     // начинаем с головы
    if (current != nullptr) current = current->next; // сортировку начинаем со второго элемента
    while (current != nullptr)                      // пока элементы есть
    {
        int key = current->data;                    // вставляемое значение
        DNode* p = current->prev;                   // идём назад от предыдущего узла
        while (p != nullptr && goesBefore(key, p->data, ascending))
        {
            p->next->data = p->data;                // сдвигаем значение на один узел вперёд
            p = p->prev;                            // шаг назад
        }
        if (p == nullptr)                           // дошли до начала списка
        {
            list.head->data = key;                  // значение ставится в голову
        }
        else                                        // иначе
        {
            p->next->data = key;                    // значение ставится после узла p
        }
        current = current->next;                    // переход к следующему элементу
    }
}

void dl_clear(DList& list)                          // уничтожение всех элементов
{
    while (list.head != nullptr)                    // пока список не пуст
    {
        dl_popFront(list);                          // удаляем первый узел
    }
}

void dl_print(DList& list)                          // вывод списка на экран в обе стороны
{
    cout << "Двусвязный список (слева направо): ";  // заголовок
    if (list.head == nullptr)                       // если список пуст
    {
        cout << "пуст" << endl;                     // сообщение
        return;                                     // выход
    }
    cout << "NULL <-> ";                            // слева от головы - NULL
    DNode* p = list.head;                           // начинаем с головы
    while (p != nullptr)                            // идём по ссылкам next
    {
        cout << p->data << " <-> ";                 // вывод данных узла
        p = p->next;                                // переход вперёд
    }
    cout << "NULL" << endl;                         // справа от хвоста - NULL
    cout << "Двусвязный список (справа налево): ";  // проверка ссылок prev
    cout << "NULL <-> ";                            // справа от хвоста - NULL
    p = list.tail;                                  // начинаем с хвоста
    while (p != nullptr)                            // идём по ссылкам prev
    {
        cout << p->data << " <-> ";                 // вывод данных узла
        p = p->prev;                                // переход назад
    }
    cout << "NULL" << endl;                         // слева от головы - NULL
}


// =====================================================================================
//  4. СТЕК
// =====================================================================================

struct StNode                                       // узел стека
{
    int data;                                       // информация
    StNode* next_ptr;                               // указатель на следующий (нижележащий) узел
};

struct Stack                                        // стек
{
    StNode* head;                                   // вершина стека
    int size;                                       // количество элементов
};

void st_setNode(StNode*& temp, int data, StNode* next_ptr) // SetNode: создание и заполнение узла
{
    temp = new StNode;                              // создание нового узла
    temp->next_ptr = next_ptr;                      // установка указателя на следующий узел
    temp->data = data;                              // установка данных в узел
}

void st_setStack(Stack& s)                          // SetStack: начальное состояние стека
{
    s.head = nullptr;                               // вершины нет
    s.size = 0;                                     // элементов нет
}

bool st_isEmpty(Stack& s)                           // проверка на пустоту
{
    return s.head == nullptr;                       // стек пуст, если вершины нет
}

void st_push(Stack& s, int data)                    // Push: добавление на вершину
{
    StNode* new_node;                               // указатель на новый узел
    st_setNode(new_node, data, s.head);             // создание узла, он ссылается на текущую вершину
    s.head = new_node;                              // новый узел становится вершиной
    s.size++;                                       // размер увеличивается
}

void st_pop(Stack& s)                               // Pop: снятие элемента с вершины
{
    if (s.head != nullptr)                          // проверка на пустоту
    {
        StNode* delete_element = s.head;            // запоминаем адрес вершины
        s.head = s.head->next_ptr;                  // вершиной становится следующий узел
        delete delete_element;                      // освобождение памяти
        s.size--;                                   // размер уменьшается
    }
}

void st_clearStack(Stack& s)                        // ClearStack: удаление всех элементов
{
    while (s.head != nullptr)                       // пока стек не пуст
    {
        st_pop(s);                                  // снимаем элемент с вершины
    }
}

void st_show(Stack& s)                              // Show: вывод стека на экран
{
    cout << "Стек (слева вершина): ";               // заголовок
    if (s.head == nullptr)                          // если стек пуст
    {
        cout << "пуст" << endl;                     // сообщение
        return;                                     // выход
    }
    cout << "вершина -> ";                          // подпись вершины
    StNode* temp = s.head;                          // начинаем с вершины
    while (temp != nullptr)                         // пока не дно
    {
        cout << temp->data << " -> ";               // вывод данных узла
        temp = temp->next_ptr;                      // переход к следующему узлу
    }
    cout << "дно" << endl;                          // подпись дна
}

void st_moveTop(Stack& from, Stack& to, int count)  // переносит count верхних элементов из from в to
{
    for (int i = 0; i < count; i++)                 // count раз
    {
        st_push(to, from.head->data);               // кладём верхний элемент на вершину to
        st_pop(from);                               // снимаем его с from
    }
}

int st_find(Stack& s, int key)                      // индекс (от вершины) первого элемента с ключом key
{
    int index = 0;                                  // номер текущего узла
    StNode* temp = s.head;                          // начинаем с вершины
    while (temp != nullptr)                         // пока не дно
    {
        if (temp->data == key) return index;        // нашли - возвращаем индекс
        temp = temp->next_ptr;                      // переход к следующему узлу
        index++;                                    // увеличиваем номер
    }
    return -1;                                      // такого ключа нет
}

bool st_addAtIndex(Stack& s, int index, int value)  // добавление так, чтобы элемент получил индекс index
{
    if (index < 0 || index > s.size) return false;  // индекс вне диапазона 0..size
    Stack aux;                                      // вспомогательный стек
    st_setStack(aux);                               // делаем его пустым
    st_moveTop(s, aux, index);                      // снимаем index верхних элементов
    st_push(s, value);                              // кладём новый элемент
    st_moveTop(aux, s, index);                      // возвращаем снятые элементы на место
    return true;                                    // операция выполнена
}

bool st_erase(Stack& s, int index)                  // удаление элемента с индексом index
{
    if (index < 0 || index >= s.size) return false; // индекс вне диапазона 0..size-1
    Stack aux;                                      // вспомогательный стек
    st_setStack(aux);                               // делаем его пустым
    st_moveTop(s, aux, index);                      // снимаем index верхних элементов
    st_pop(s);                                      // снимаем удаляемый элемент
    st_moveTop(aux, s, index);                      // возвращаем снятые элементы на место
    return true;                                    // операция выполнена
}

bool st_insertBefore(Stack& s, int key, int value)  // добавление ПЕРЕД (ближе к вершине) первым элементом с ключом key
{
    int index = st_find(s, key);                    // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return st_addAtIndex(s, index, value);          // вставка на место найденного элемента
}

bool st_insertAfter(Stack& s, int key, int value)   // добавление ПОСЛЕ (ближе ко дну) первого элемента с ключом key
{
    int index = st_find(s, key);                    // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return st_addAtIndex(s, index + 1, value);      // вставка следом за найденным элементом
}

bool st_eraseKey(Stack& s, int key)                 // удаление первого элемента с ключом key
{
    int index = st_find(s, key);                    // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return st_erase(s, index);                      // удаляем найденный элемент
}

void st_sort(Stack& s, bool ascending)              // сортировка вставкой с помощью вспомогательного стека
{
    Stack tmp;                                      // стек, в котором накапливается результат
    st_setStack(tmp);                               // делаем его пустым
    while (!st_isEmpty(s))                          // пока в исходном стеке есть элементы
    {
        int x = s.head->data;                       // берём верхний элемент
        st_pop(s);                                  // снимаем его с исходного стека
        int moved = 0;                              // сколько элементов временно переложили
        while (!st_isEmpty(tmp) && goesBefore(tmp.head->data, x, ascending))
        {
            st_push(s, tmp.head->data);             // элемент, который должен стоять выше x, откладываем в s
            st_pop(tmp);                            // и снимаем его с результата
            moved++;                                // считаем отложенные
        }
        st_push(tmp, x);                            // кладём x на своё место в результат
        while (moved > 0)                           // возвращаем отложенные элементы
        {
            st_push(tmp, s.head->data);             // кладём элемент обратно в результат
            st_pop(s);                              // снимаем его с исходного стека
            moved--;                                // уменьшаем счётчик
        }
    }
    s = tmp;                                        // результат становится основным стеком
}


// =====================================================================================
//  5. ОЧЕРЕДЬ
// =====================================================================================

struct QNode                                        // узел очереди
{
    int key;                                        // ключ (в презентации строка, здесь число)
    QNode* next;                                    // указатель на следующий элемент
};

struct Queue                                        // очередь
{
    QNode* head;                                    // первый элемент (голова)
    QNode* tail;                                    // последний элемент (хвост)
    int size;                                       // текущий размер очереди
};

void qu_setQueue(Queue& q)                          // начальное состояние очереди
{
    q.head = nullptr;                               // головы нет
    q.tail = nullptr;                               // хвоста нет
    q.size = 0;                                     // элементов нет
}

bool qu_isEmpty(Queue& q)                           // QueueIsEmpty: очередь пуста?
{
    return q.size == 0;                             // пуста, если размер равен 0
}

void qu_pushBack(Queue& q, int key)                 // PushBack: добавление в конец очереди
{
    QNode* new_node = new QNode;                    // создаём новый узел
    new_node->key = key;                            // записываем ключ
    new_node->next = nullptr;                       // он будет последним
    if (!qu_isEmpty(q))                             // если очередь не пуста
    {
        q.tail->next = new_node;                    // добавляем в конец очереди
        q.tail = new_node;                          // обновляем указатель на хвост
    }
    else                                            // если очередь пуста
    {
        q.head = new_node;                          // голова указывает на новый узел
        q.tail = new_node;                          // хвост указывает на новый узел
    }
    q.size++;                                       // размер очереди увеличивается
}

void qu_pop(Queue& q)                               // Pop: удаление элемента из начала очереди
{
    if (q.head == nullptr) return;                  // очередь пуста - выход
    QNode* temp = q.head;                           // сохраняем ссылку на удаляемый узел
    q.head = temp->next;                            // перенаправляем head на следующий узел
    if (q.head == nullptr)                          // если очередь опустела
    {
        q.tail = nullptr;                           // хвоста тоже нет
    }
    q.size--;                                       // уменьшаем счётчик элементов
    delete temp;                                    // освобождаем память
}

void qu_rotate(Queue& q, int count)                 // переносит count элементов из начала в конец очереди
{
    for (int i = 0; i < count; i++)                 // count раз
    {
        qu_pushBack(q, q.head->key);                // переносим ключ первого элемента в конец
        qu_pop(q);                                  // удаляем его из начала
    }
}

void qu_clear(Queue& q)                             // удаление всех элементов
{
    while (!qu_isEmpty(q))                          // пока очередь не пуста
    {
        qu_pop(q);                                  // удаляем элемент из начала
    }
}

void qu_show(Queue& q)                              // вывод очереди на экран
{
    cout << "Очередь: ";                            // заголовок
    if (qu_isEmpty(q))                              // если очередь пуста
    {
        cout << "пуста" << endl;                    // сообщение
        return;                                     // выход
    }
    cout << "начало -> ";                           // подпись начала
    QNode* p = q.head;                              // начинаем с головы
    while (p != nullptr)                            // пока не конец очереди
    {
        cout << p->key << " -> ";                   // вывод ключа
        p = p->next;                                // переход к следующему элементу
    }
    cout << "конец" << endl;                        // подпись конца
}

int qu_find(Queue& q, int key)                      // индекс (от начала) первого элемента с ключом key
{
    int index = 0;                                  // номер текущего элемента
    QNode* p = q.head;                              // начинаем с головы
    while (p != nullptr)                            // пока не конец очереди
    {
        if (p->key == key) return index;            // нашли - возвращаем индекс
        p = p->next;                                // переход к следующему элементу
        index++;                                    // увеличиваем номер
    }
    return -1;                                      // такого ключа нет
}

bool qu_addAtIndex(Queue& q, int index, int value)  // AddElements: добавление элемента с индексом index
{
    if (index < 0 || index > q.size) return false;  // индекс вне диапазона 0..size
    int n = q.size;                                 // размер до добавления
    qu_rotate(q, index);                            // первые index элементов переносим в конец
    qu_pushBack(q, value);                          // добавляем новый элемент в конец
    qu_rotate(q, n - index);                        // остальные элементы переносим в конец (порядок восстановлен)
    return true;                                    // операция выполнена
}

bool qu_erase(Queue& q, int index)                  // удаление элемента с индексом index
{
    if (index < 0 || index >= q.size) return false; // индекс вне диапазона 0..size-1
    int n = q.size;                                 // размер до удаления
    qu_rotate(q, index);                            // первые index элементов переносим в конец
    qu_pop(q);                                      // удаляем нужный элемент из начала
    qu_rotate(q, n - index - 1);                    // остальные элементы переносим в конец
    return true;                                    // операция выполнена
}

bool qu_insertBefore(Queue& q, int key, int value)  // добавление ПЕРЕД первым элементом с ключом key
{
    int index = qu_find(q, key);                    // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return qu_addAtIndex(q, index, value);          // вставка на место найденного элемента
}

bool qu_insertAfter(Queue& q, int key, int value)   // добавление ПОСЛЕ первого элемента с ключом key
{
    int index = qu_find(q, key);                    // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return qu_addAtIndex(q, index + 1, value);      // вставка следом за найденным элементом
}

bool qu_removeElement(Queue& q, int key)            // RemoveElement: удаление первого элемента с ключом key
{
    int index = qu_find(q, key);                    // ищем ключ
    if (index == -1) return false;                  // ключа нет
    return qu_erase(q, index);                      // удаляем найденный элемент
}

void qu_sort(Queue& q, bool ascending)              // сортировка вставкой с помощью второй очереди
{
    Queue sorted;                                   // очередь для результата
    qu_setQueue(sorted);                            // делаем её пустой
    while (!qu_isEmpty(q))                          // пока в исходной очереди есть элементы
    {
        int x = q.head->key;                        // берём первый элемент
        qu_pop(q);                                  // удаляем его из исходной очереди
        int n = sorted.size;                        // сколько элементов уже отсортировано
        int i = 0;                                  // сколько элементов прошли
        while (i < n && goesBefore(sorted.head->key, x, ascending))
        {
            qu_rotate(sorted, 1);                   // элемент, который стоит раньше x, переносим в конец
            i++;                                    // считаем пройденные
        }
        qu_pushBack(sorted, x);                     // добавляем x на своё место
        qu_rotate(sorted, n - i);                   // остальные элементы переносим в конец
    }
    q = sorted;                                     // результат становится основной очередью
}


// =====================================================================================
//  6. ДИАЛОГ С ПОЛЬЗОВАТЕЛЕМ
// =====================================================================================

// ------------------------------ односвязный список ------------------------------

void runSingleList()                                // выполнение всех операций над односвязным списком
{
    SList list;                                     // сам список
    sl_init(list);                                  // делаем его пустым
    int n, index, count, key, value, dir;           // вводимые параметры

    cout << "Сколько исходных элементов (1-" << MAX_N << "): ";   // запрос количества
    n = readInt();                                  // ввод количества
    if (n < 1 || n > MAX_N)                         // проверка количества
    {
        cout << "Недопустимое количество" << endl;  // сообщение
        return;                                     // выход
    }
    for (int i = 1; i <= n; i++)                    // ввод исходных элементов
    {
        cout << "Элемент " << i << ": ";            // запрос элемента
        value = readInt();                          // ввод значения
        sl_pushBack(list, value);                   // добавление в конец списка
    }
    sl_print(list);                                 // показываем список

    cout << endl << "1. Добавление в начало. Значение: ";   // запрос значения
    value = readInt();                              // ввод значения
    sl_pushFront(list, value);                      // добавление в начало
    sl_print(list);                                 // показываем список

    cout << endl << "2. Добавление в конец. Значение: ";    // запрос значения
    value = readInt();                              // ввод значения
    sl_pushBack(list, value);                       // добавление в конец
    sl_print(list);                                 // показываем список

    cout << endl << "3. Добавление по индексу (0-" << sl_size(list) << "). Индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Значение: ";                           // запрос значения
    value = readInt();                              // ввод значения
    if (!sl_addAtIndex(list, index, value))         // добавление по индексу
    {
        cout << "Недопустимый индекс. Список не изменён" << endl;   // сообщение об ошибке
    }
    sl_print(list);                                 // показываем список

    cout << endl << "4. Добавление ПЕРЕД элементом с ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!sl_insertBefore(list, key, value))         // добавление перед ключом
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    sl_print(list);                                 // показываем список

    cout << endl << "5. Добавление ПОСЛЕ элемента с ключом. Ключ: ";    // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!sl_insertAfter(list, key, value))          // добавление после ключа
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    sl_print(list);                                 // показываем список

    cout << endl << "6. Удаление элемента с заданным ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    if (!sl_eraseKey(list, key))                    // удаление по ключу
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    sl_print(list);                                 // показываем список

    cout << endl << "7. Удаление нескольких элементов. Начальный индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов удалить: ";          // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || count < 1 || index + count > sl_size(list))   // проверка диапазона
    {
        cout << "Недопустимые параметры. Список не изменён" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            sl_erase(list, index);                  // удаляем элемент с индексом index
        }
    }
    sl_print(list);                                 // показываем список

    cout << endl << "8. Добавление нескольких элементов. Начальный индекс (0-" << sl_size(list) << "): ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов добавить: ";         // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || index > sl_size(list) || count < 1 || count > MAX_N)   // проверка параметров
    {
        cout << "Недопустимые параметры. Список не изменён" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            cout << "Значение " << i + 1 << ": ";   // запрос значения
            value = readInt();                      // ввод значения
            sl_addAtIndex(list, index + i, value);  // добавление на место index + i
        }
    }
    sl_print(list);                                 // показываем список

    cout << endl << "9. Сортировка вставкой. 1 - по возрастанию, 2 - по убыванию: ";   // запрос направления
    dir = readInt();                                // ввод направления
    sl_sort(list, dir != 2);                        // сортировка (всё, кроме 2, - по возрастанию)
    sl_print(list);                                 // показываем список

    cout << endl << "10. Удалить все элементы? 1 - да, 0 - нет: ";   // запрос подтверждения
    dir = readInt();                                // ввод ответа
    if (dir == 1)                                   // если пользователь подтвердил
    {
        sl_clear(list);                             // удаление всех элементов
    }
    sl_print(list);                                 // показываем список
    sl_clear(list);                                 // освобождение памяти перед выходом
}

// ------------------------------ двусвязный список ------------------------------

void runDoubleList()                                // выполнение всех операций над двусвязным списком
{
    DList list;                                     // сам список
    dl_init(list);                                  // делаем его пустым
    int n, index, count, key, value, dir;           // вводимые параметры

    cout << "Сколько исходных элементов (1-" << MAX_N << "): ";   // запрос количества
    n = readInt();                                  // ввод количества
    if (n < 1 || n > MAX_N)                         // проверка количества
    {
        cout << "Недопустимое количество" << endl;  // сообщение
        return;                                     // выход
    }
    for (int i = 1; i <= n; i++)                    // ввод исходных элементов
    {
        cout << "Элемент " << i << ": ";            // запрос элемента
        value = readInt();                          // ввод значения
        dl_pushBack(list, value);                   // добавление в конец списка
    }
    dl_print(list);                                 // показываем список

    cout << endl << "1. Добавление в начало. Значение: ";   // запрос значения
    value = readInt();                              // ввод значения
    dl_pushFront(list, value);                      // добавление в начало
    dl_print(list);                                 // показываем список

    cout << endl << "2. Добавление в конец. Значение: ";    // запрос значения
    value = readInt();                              // ввод значения
    dl_pushBack(list, value);                       // добавление в конец
    dl_print(list);                                 // показываем список

    cout << endl << "3. Добавление по индексу (0-" << list.size << "). Индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Значение: ";                           // запрос значения
    value = readInt();                              // ввод значения
    if (!dl_addAtIndex(list, index, value))         // добавление по индексу
    {
        cout << "Недопустимый индекс. Список не изменён" << endl;   // сообщение об ошибке
    }
    dl_print(list);                                 // показываем список

    cout << endl << "4. Добавление ПЕРЕД элементом с ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!dl_insertBefore(list, key, value))         // добавление перед ключом
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    dl_print(list);                                 // показываем список

    cout << endl << "5. Добавление ПОСЛЕ элемента с ключом. Ключ: ";    // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!dl_insertAfter(list, key, value))          // добавление после ключа
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    dl_print(list);                                 // показываем список

    cout << endl << "6. Удаление элемента с заданным ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    if (!dl_eraseKey(list, key))                    // удаление по ключу
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    dl_print(list);                                 // показываем список

    cout << endl << "7. Удаление нескольких элементов. Начальный индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов удалить: ";          // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || count < 1 || index + count > list.size)   // проверка диапазона
    {
        cout << "Недопустимые параметры. Список не изменён" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            dl_erase(list, index);                  // удаляем элемент с индексом index
        }
    }
    dl_print(list);                                 // показываем список

    cout << endl << "8. Добавление нескольких элементов. Начальный индекс (0-" << list.size << "): ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов добавить: ";         // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || index > list.size || count < 1 || count > MAX_N)   // проверка параметров
    {
        cout << "Недопустимые параметры. Список не изменён" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            cout << "Значение " << i + 1 << ": ";   // запрос значения
            value = readInt();                      // ввод значения
            dl_addAtIndex(list, index + i, value);  // добавление на место index + i
        }
    }
    dl_print(list);                                 // показываем список

    cout << endl << "9. Сортировка вставкой. 1 - по возрастанию, 2 - по убыванию: ";   // запрос направления
    dir = readInt();                                // ввод направления
    dl_sort(list, dir != 2);                        // сортировка (всё, кроме 2, - по возрастанию)
    dl_print(list);                                 // показываем список

    cout << endl << "10. Удалить все элементы? 1 - да, 0 - нет: ";   // запрос подтверждения
    dir = readInt();                                // ввод ответа
    if (dir == 1)                                   // если пользователь подтвердил
    {
        dl_clear(list);                             // удаление всех элементов
    }
    dl_print(list);                                 // показываем список
    dl_clear(list);                                 // освобождение памяти перед выходом
}

// ------------------------------ стек ------------------------------

void runStack()                                     // выполнение всех операций над стеком
{
    Stack s;                                        // сам стек
    st_setStack(s);                                 // делаем его пустым
    int n, index, count, key, value, dir;           // вводимые параметры

    cout << "Индекс 0 - вершина стека, индексы растут к дну." << endl;   // пояснение
    cout << "Сколько исходных элементов (1-" << MAX_N << "): ";   // запрос количества
    n = readInt();                                  // ввод количества
    if (n < 1 || n > MAX_N)                         // проверка количества
    {
        cout << "Недопустимое количество" << endl;  // сообщение
        return;                                     // выход
    }
    for (int i = 1; i <= n; i++)                    // ввод исходных элементов
    {
        cout << "Элемент " << i << " (кладётся на вершину): ";   // запрос элемента
        value = readInt();                          // ввод значения
        st_push(s, value);                          // Push: элемент кладётся на вершину
    }
    st_show(s);                                     // показываем стек

    cout << endl << "1. Добавление в начало (на вершину). Значение: ";   // запрос значения
    value = readInt();                              // ввод значения
    st_push(s, value);                              // Push
    st_show(s);                                     // показываем стек

    cout << endl << "2. Добавление в конец (на дно). Значение: ";    // запрос значения
    value = readInt();                              // ввод значения
    st_addAtIndex(s, s.size, value);                // вставка на место с индексом size (дно)
    st_show(s);                                     // показываем стек

    cout << endl << "3. Добавление по индексу (0-" << s.size << "). Индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Значение: ";                           // запрос значения
    value = readInt();                              // ввод значения
    if (!st_addAtIndex(s, index, value))            // добавление по индексу
    {
        cout << "Недопустимый индекс. Стек не изменён" << endl;   // сообщение об ошибке
    }
    st_show(s);                                     // показываем стек

    cout << endl << "4. Добавление ПЕРЕД элементом с ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!st_insertBefore(s, key, value))            // добавление перед ключом
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    st_show(s);                                     // показываем стек

    cout << endl << "5. Добавление ПОСЛЕ элемента с ключом. Ключ: ";    // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!st_insertAfter(s, key, value))             // добавление после ключа
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    st_show(s);                                     // показываем стек

    cout << endl << "6. Удаление элемента с заданным ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    if (!st_eraseKey(s, key))                       // удаление по ключу
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    st_show(s);                                     // показываем стек

    cout << endl << "7. Удаление нескольких элементов. Начальный индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов удалить: ";          // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || count < 1 || index + count > s.size)   // проверка диапазона
    {
        cout << "Недопустимые параметры. Стек не изменён" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            st_erase(s, index);                     // удаляем элемент с индексом index
        }
    }
    st_show(s);                                     // показываем стек

    cout << endl << "8. Добавление нескольких элементов. Начальный индекс (0-" << s.size << "): ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов добавить: ";         // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || index > s.size || count < 1 || count > MAX_N)   // проверка параметров
    {
        cout << "Недопустимые параметры. Стек не изменён" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            cout << "Значение " << i + 1 << ": ";   // запрос значения
            value = readInt();                      // ввод значения
            st_addAtIndex(s, index + i, value);     // добавление на место index + i
        }
    }
    st_show(s);                                     // показываем стек

    cout << endl << "9. Сортировка вставкой. 1 - по возрастанию, 2 - по убыванию: ";   // запрос направления
    dir = readInt();                                // ввод направления
    st_sort(s, dir != 2);                           // сортировка (всё, кроме 2, - по возрастанию)
    st_show(s);                                     // показываем стек

    cout << endl << "10. Удалить все элементы? 1 - да, 0 - нет: ";   // запрос подтверждения
    dir = readInt();                                // ввод ответа
    if (dir == 1)                                   // если пользователь подтвердил
    {
        st_clearStack(s);                           // ClearStack: удаление всех элементов
    }
    st_show(s);                                     // показываем стек
    st_clearStack(s);                               // освобождение памяти перед выходом
}

// ------------------------------ очередь ------------------------------

void runQueue()                                     // выполнение всех операций над очередью
{
    Queue q;                                        // сама очередь
    qu_setQueue(q);                                 // делаем её пустой
    int n, index, count, key, value, dir;           // вводимые параметры

    cout << "Индекс 0 - начало очереди." << endl;   // пояснение
    cout << "Сколько исходных элементов (1-" << MAX_N << "): ";   // запрос количества
    n = readInt();                                  // ввод количества
    if (n < 1 || n > MAX_N)                         // проверка количества
    {
        cout << "Недопустимое количество" << endl;  // сообщение
        return;                                     // выход
    }
    for (int i = 1; i <= n; i++)                    // ввод исходных элементов
    {
        cout << "Элемент " << i << ": ";            // запрос элемента
        value = readInt();                          // ввод значения
        qu_pushBack(q, value);                      // PushBack: добавление в конец очереди
    }
    qu_show(q);                                     // показываем очередь

    cout << endl << "1. Добавление в начало. Значение: ";   // запрос значения
    value = readInt();                              // ввод значения
    qu_addAtIndex(q, 0, value);                     // вставка на место с индексом 0
    qu_show(q);                                     // показываем очередь

    cout << endl << "2. Добавление в конец. Значение: ";    // запрос значения
    value = readInt();                              // ввод значения
    qu_pushBack(q, value);                          // PushBack
    qu_show(q);                                     // показываем очередь

    cout << endl << "3. Добавление по индексу (0-" << q.size << "). Индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Значение: ";                           // запрос значения
    value = readInt();                              // ввод значения
    if (!qu_addAtIndex(q, index, value))            // добавление по индексу
    {
        cout << "Недопустимый индекс. Очередь не изменена" << endl;   // сообщение об ошибке
    }
    qu_show(q);                                     // показываем очередь

    cout << endl << "4. Добавление ПЕРЕД элементом с ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!qu_insertBefore(q, key, value))            // добавление перед ключом
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    qu_show(q);                                     // показываем очередь

    cout << endl << "5. Добавление ПОСЛЕ элемента с ключом. Ключ: ";    // запрос ключа
    key = readInt();                                // ввод ключа
    cout << "Значение нового элемента: ";           // запрос значения
    value = readInt();                              // ввод значения
    if (!qu_insertAfter(q, key, value))             // добавление после ключа
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    qu_show(q);                                     // показываем очередь

    cout << endl << "6. Удаление элемента с заданным ключом. Ключ: ";   // запрос ключа
    key = readInt();                                // ввод ключа
    if (!qu_removeElement(q, key))                  // RemoveElement: удаление по ключу
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;   // сообщение об ошибке
    }
    qu_show(q);                                     // показываем очередь

    cout << endl << "7. Удаление нескольких элементов. Начальный индекс: ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов удалить: ";          // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || count < 1 || index + count > q.size)   // проверка диапазона
    {
        cout << "Недопустимые параметры. Очередь не изменена" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            qu_erase(q, index);                     // удаляем элемент с индексом index
        }
    }
    qu_show(q);                                     // показываем очередь

    cout << endl << "8. Добавление нескольких элементов. Начальный индекс (0-" << q.size << "): ";   // запрос индекса
    index = readInt();                              // ввод индекса
    cout << "Сколько элементов добавить: ";         // запрос количества
    count = readInt();                              // ввод количества
    if (index < 0 || index > q.size || count < 1 || count > MAX_N)   // проверка параметров
    {
        cout << "Недопустимые параметры. Очередь не изменена" << endl;   // сообщение об ошибке
    }
    else                                            // параметры верные
    {
        for (int i = 0; i < count; i++)             // count раз
        {
            cout << "Значение " << i + 1 << ": ";   // запрос значения
            value = readInt();                      // ввод значения
            qu_addAtIndex(q, index + i, value);     // добавление на место index + i
        }
    }
    qu_show(q);                                     // показываем очередь

    cout << endl << "9. Сортировка вставкой. 1 - по возрастанию, 2 - по убыванию: ";   // запрос направления
    dir = readInt();                                // ввод направления
    qu_sort(q, dir != 2);                           // сортировка (всё, кроме 2, - по возрастанию)
    qu_show(q);                                     // показываем очередь

    cout << endl << "10. Удалить все элементы? 1 - да, 0 - нет: ";   // запрос подтверждения
    dir = readInt();                                // ввод ответа
    if (dir == 1)                                   // если пользователь подтвердил
    {
        qu_clear(q);                                // удаление всех элементов
    }
    qu_show(q);                                     // показываем очередь
    qu_clear(q);                                    // освобождение памяти перед выходом
}


// =====================================================================================
//  7. ГЛАВНАЯ ФУНКЦИЯ
// =====================================================================================

int main()                                          // главная функция программы
{
#ifdef _WIN32                                       // только для Windows
    SetConsoleCP(65001);                            // ввод с клавиатуры в кодировке UTF-8
    SetConsoleOutputCP(65001);                      // вывод на экран в кодировке UTF-8
#endif                                              // конец условной вставки
    int choice;                                     // выбранная структура
    cout << "Выберите структуру:" << endl;          // заголовок меню
    cout << "1 - односвязный список" << endl;       // пункт 1
    cout << "2 - двусвязный список" << endl;        // пункт 2
    cout << "3 - стек" << endl;                     // пункт 3
    cout << "4 - очередь" << endl;                  // пункт 4
    cout << "Ваш выбор: ";                          // запрос выбора
    choice = readInt();                             // ввод выбора
    if (choice == 1)                                // односвязный список
    {
        runSingleList();                            // операции над односвязным списком
    }
    else if (choice == 2)                           // двусвязный список
    {
        runDoubleList();                            // операции над двусвязным списком
    }
    else if (choice == 3)                           // стек
    {
        runStack();                                 // операции над стеком
    }
    else if (choice == 4)                           // очередь
    {
        runQueue();                                 // операции над очередью
    }
    else                                            // неверный номер
    {
        cout << "Такой структуры нет" << endl;      // сообщение
    }
    return 0;                                       // завершение программы
}
