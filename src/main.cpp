#include "../include/DynamicArray.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <typeinfo>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    DynamicArray<int> a(2);
    DynamicArray<int> b(a);
    b.set(0, 3);
    b.set(1, 4);
    std::cout << "a = " << a << ", b = " << b << '\n';
    std::cout << "Расстояние = " << a.distance(b) << '\n';

    a.add(b);
    std::cout << "После сложения: ";
    a.print();
    a.sub(b);
    std::cout << "После вычитания: ";
    a.print();

    a.push_back(7);
    std::cout << "Размер = " << a.size() << ", последний элемент = " << a.get(2) << '\n';
    try {
        a.set(0, 101);
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
    try {
        a.distance(b);
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }

    DynamicArray<std::string> words(1);
    words.set(0, "cat");
    words.push_back("dog");
    std::cout << "Слова: " << words << '\n';
    try {
        words.distance(words);
    } catch (const std::bad_typeid&) {
        std::cout << "Для строк расстояние не определено\n";
    }

    return 0;
}
