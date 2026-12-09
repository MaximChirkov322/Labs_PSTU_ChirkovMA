#include <iostream>
#include <string>
#include <clocale>
using namespace std;

struct Node {
    char  data;
    Node* next_ptr;
};

struct Stack {
    Node* head;
    int   size;
};

void SetNode(Node*& temp, char data, Node* next_ptr) {
    temp = new Node;
    temp->next_ptr = next_ptr;
    temp->data = data;
}

void SetStack(Stack& MyStack) {
    MyStack.head = nullptr;
    MyStack.size = 0;
}

void Push(Stack& MyStack, const char& data) {
    Node* new_node;
    SetNode(new_node, data, MyStack.head);
    MyStack.head = new_node;
    MyStack.size++;
}

void Pop(Stack& MyStack) {
    if (MyStack.head != nullptr) {
        Node* delete_element = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete delete_element;
        MyStack.size--;
    }
}

void ClearStack(Stack& MyStack) {
    while (MyStack.head != nullptr) {
        Node* delete_element = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete delete_element;
        MyStack.size--;
    }
}

bool IsOpen(char c) {
    return c == '(' || c == '[' || c == '{';
}

bool IsPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

int main() {
    setlocale(LC_ALL, "RUS");

    Stack MyStack;
    SetStack(MyStack);

    string s;
    cout << "Введите строку из скобок: ";
    cin >> s;

    bool ok = true;
    int n = s.length();

    for (int i = 0; i < n && ok; i++) {
        if (IsOpen(s[i])) {
            Push(MyStack, s[i]);
        }
        else if (MyStack.head == nullptr || !IsPair(MyStack.head->data, s[i])) {
            ok = false;
        }
        else {
            Pop(MyStack);
        }
    }

    if (ok && MyStack.head == nullptr)
        cout << "Все скобки расположены верно" << endl;
    else
        cout << "Ошибка: скобки расположены неверно" << endl;

    ClearStack(MyStack);
    return 0;
}
