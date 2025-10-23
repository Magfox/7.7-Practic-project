#ifndef INTEGERARRAY_H
#define INTEGERARRAY_H

#include <exception>
#include <string>

// Базовый класс ошибок контейнера
class IntegerArrayError : public std::exception
{
public:
    explicit IntegerArrayError(const std::string& msg) noexcept : m_msg(msg) {}
    const char* what() const noexcept override { return m_msg.c_str(); }
private:
    std::string m_msg;
};

// Исключение: неверная длина при создании/resize
class bad_length : public IntegerArrayError
{
public:
    bad_length() noexcept : IntegerArrayError("IntegerArray: bad length") {}
    explicit bad_length(const std::string& s) noexcept : IntegerArrayError(s) {}
};

// Исключение: выход за пределы массива
class bad_range : public IntegerArrayError
{
public:
    bad_range() noexcept : IntegerArrayError("IntegerArray: index out of range") {}
    explicit bad_range(const std::string& s) noexcept : IntegerArrayError(s) {}
};

class IntegerArray
{
private:
    int* m_data{};
    int m_length{};

public:
    // Конструкторы / деструктор
    IntegerArray() = default;
    explicit IntegerArray(int length);
    IntegerArray(const IntegerArray& other);             // копирующий
    IntegerArray(IntegerArray&& other) noexcept;         // перемещающий
    IntegerArray& operator=(IntegerArray other);         // copy-and-swap
    ~IntegerArray();

    // Вспомогательные
    void swap(IntegerArray& other) noexcept;

    // Основные операции
    void erase() noexcept;
    int& operator[](int index);
    const int& operator[](int index) const;
    int getLength() const noexcept { return m_length; }

    void reallocate(int newLength); // быстрый realloc без сохранения
    void resize(int newLength);     // resize с сохранением данных

    void insertBefore(int value, int index);
    void remove(int index);

    void insertAtEnd(int value);
    void insertAtBeginning(int value);
};

#endif // INTEGERARRAY_H
