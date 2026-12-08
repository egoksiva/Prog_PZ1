#include "../include/DynamicArray.h"
#include <iostream>
#include <cstdint>
#include <new>
#include <stdexcept>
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
    std::cout << "Элемент с индексом 1 = " << a.get(1) << '\n';

    try {
        a.get(-1);
    } catch (const std::out_of_range& error) {
        std::cout << "get(-1), std::out_of_range — " << error.what() << '\n';
    }
    try {
        a.set(0, 101);
    } catch (const std::invalid_argument& error) {
        std::cout << "set(0, 101), std::invalid_argument — " << error.what() << '\n';
    }
    try {
        const std::size_t count = static_cast<std::size_t>(INT64_MAX / 2 / sizeof(int));
        DynamicArray huge(count);
    } catch (const std::bad_alloc& error) {
        std::cout << "Выделение памяти, std::bad_alloc — " << error.what() << '\n';
    }

    DynamicArray copy(a);
    copy.set(0, 10);
    std::cout << "После изменения копии a = ";
    a.print();
    std::cout << "Копия = ";
    copy.print();

    a.push_back(30);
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
