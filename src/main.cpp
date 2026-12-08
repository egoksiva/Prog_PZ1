#include "../include/DynamicArray.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    DynamicArray a(2);
    a.set(0, -100);
    a.set(1, 100);
    std::cout << "Массив a = ";
    a.print();

    int value = 0;
    if (a.get(1, value)) {
        std::cout << "Элемент с индексом 1 = " << value << '\n';
    }
    if (!a.get(-1, value)) {
        std::cout << "Прочитать элемент с индексом -1 нельзя\n";
    }
    if (!a.set(2, 5)) {
        std::cout << "Записать элемент с индексом 2 нельзя\n";
    }
    if (!a.set(0, 101)) {
        std::cout << "Значение 101 выходит за границы диапазона\n";
    }

    DynamicArray copy(a);
    copy.set(0, 10);
    std::cout << "После изменения копии a = ";
    a.print();
    std::cout << "Копия = ";
    copy.print();

    a.push_back(30);
    if (!a.push_back(-101)) {
        std::cout << "Добавить -101 нельзя\n";
    }
    std::cout << "После добавления 30 размер = " << a.size() << ", a = ";
    a.print();

    DynamicArray b(2);
    b.set(0, 5);
    b.set(1, -5);
    std::cout << "Массив b = ";
    b.print();
    a.add(b);
    std::cout << "После прибавления b массив a = ";
    a.print();
    a.sub(b);
    std::cout << "После вычитания b массив a = ";
    a.print();
    return 0;
}
