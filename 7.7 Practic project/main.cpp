#include <iostream>
#include "IntegerArray.h"

void printArray(const IntegerArray& arr)
{
    std::cout << "length = " << arr.getLength() << ": ";
    for (int i = 0; i < arr.getLength(); ++i)
        std::cout << arr[i] << ' ';
    std::cout << '\n';
}

int main()
{
    std::cout << "=== Тест IntegerArray ===\n";

    // 1) Попытка создать с отрицательной длиной
    try
    {
        std::cout << "Создаём с -5...\n";
        IntegerArray a(-5);
    }
    catch (const IntegerArrayError& e)
    {
        std::cout << "Поймано исключение: " << e.what() << "\n";
    }

    // 2) Обычная работа: создание, доступ, вставка, удаление
    try
    {
        IntegerArray a(5);
        for (int i = 0; i < a.getLength(); ++i) a[i] = i + 1;
        printArray(a);

        a.insertBefore(20, 3);
        printArray(a);

        a.remove(1);
        printArray(a);

        a.insertAtBeginning(30);
        a.insertAtEnd(40);
        printArray(a);

        a.resize(3);
        printArray(a);

        a.resize(6);
        printArray(a);
    }
    catch (const IntegerArrayError& e)
    {
        std::cout << "Ошибка во время обычных операций: " << e.what() << '\n';
    }

    // 3) Доступ за границы
    try
    {
        IntegerArray a(3);
        a[0] = 10; a[1] = 20; a[2] = 30;
        std::cout << "Пытаемся читать a[3]...\n";
        int x = a[3]; // должно бросить
        (void)x;
    }
    catch (const IntegerArrayError& e)
    {
        std::cout << "Поймано исключение: " << e.what() << '\n';
    }

    // 4) Удаление/вставка с неверным индексом
    try
    {
        IntegerArray a(2);
        a.insertBefore(5, 5);
    }
    catch (const IntegerArrayError& e)
    {
        std::cout << "Поймано исключение при insert: " << e.what() << '\n';
    }

    try
    {
        IntegerArray a(0);
        a.remove(0);
    }
    catch (const IntegerArrayError& e)
    {
        std::cout << "Поймано исключение при remove: " << e.what() << '\n';
    }

    // 5) Копирование и присваивание
    try
    {
        IntegerArray a(4);
        for (int i = 0; i < a.getLength(); ++i) a[i] = i * 2;

        IntegerArray b = a; // копирующий
        std::cout << "После копирования b: "; printArray(b);

        IntegerArray c; c = a; // присваивание
        std::cout << "После присваивания c: "; printArray(c);

        IntegerArray d = std::move(a);
        std::cout << "После move a -> d, d: "; printArray(d);
        std::cout << "После move a length = " << a.getLength() << '\n';
    }
    catch (const IntegerArrayError& e)
    {
        std::cout << "Ошибка при копировании/присваивании: " << e.what() << '\n';
    }

    // 6) Resize с отрицательной длиной
    try
    {
        IntegerArray a(3);
        std::cout << "Попытка resize(-1)\n";
        a.resize(-1);
    }
    catch (const IntegerArrayError& e)
    {
        std::cout << "Поймано исключение при resize: " << e.what() << '\n';
    }

    std::cout << "=== Тест завершён ===\n";
    return 0;
}
