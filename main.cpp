#include <iostream>
#include <string>
#include <windows.h>
#include "MyContainers.h"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== Тест 1: Стек на базі Двосторонньої черги (MyDeque), тип int ===" << endl;
    MyStack<int, MyDeque<int>> dequeStack;

    dequeStack.push(10);
    dequeStack.push(20);
    dequeStack.push(30);
    cout << dequeStack << endl;

    cout << "Видаляємо елемент (pop). Верхівка була: " << dequeStack.top() << endl;
    dequeStack.pop();
    cout << dequeStack << endl;

    cout << "\nВведіть одне ціле число для додавання у стек: ";
    cin >> dequeStack;
    cout << dequeStack << endl;


    cout << "\n\n=== Тест 2: Стек на базі Черги (MyQueue), тип string ===" << endl;
    MyStack<string, MyQueue<string>> queueStack;

    queueStack.push("Перший");
    queueStack.push("Другий");
    queueStack.push("Третій");

    cout << queueStack << endl;

    cout << "Видаляємо елемент (pop). Верхівка була: " << queueStack.top() << endl;
    queueStack.pop();
    cout << queueStack << endl;

    cout << "\nВведіть одне слово для додавання у стек: ";
    cin >> queueStack;
    cout << queueStack << endl;

    cout << "\nПеревірка ітератора вручну для другого стеку: ";
    for (MyStack<string, MyQueue<string>>::iterator it = queueStack.begin(); it != queueStack.end(); ++it) {
        cout << *it << " -> ";
    }
    cout << "КІНЕЦЬ\n";

    return 0;
}