#include "IntegerArray.h"
#include <algorithm> // std::swap
#include <utility>   // std::move 
#include <new>       // для std::bad_alloc 

IntegerArray::IntegerArray(int length)
    : m_length{ length }
{
    if (length < 0)
        throw bad_length("IntegerArray: length must be >= 0");

    if (length > 0)
        m_data = new int[length] {}; // инициализация нулями
}

IntegerArray::IntegerArray(const IntegerArray& other)
    : m_length{ other.m_length }
{
    if (m_length > 0)
    {
        m_data = new int[m_length];
        for (int i = 0; i < m_length; ++i)
            m_data[i] = other.m_data[i];
    }
}

IntegerArray::IntegerArray(IntegerArray&& other) noexcept
    : m_data{ other.m_data }, m_length{ other.m_length }
{
    other.m_data = nullptr;
    other.m_length = 0;
}

IntegerArray& IntegerArray::operator=(IntegerArray other)
{
    //безопасное присваивание
    swap(other);
    return *this;
}

IntegerArray::~IntegerArray()
{
    delete[] m_data;
}

void IntegerArray::swap(IntegerArray& other) noexcept
{
    std::swap(m_data, other.m_data);
    std::swap(m_length, other.m_length);
}

void IntegerArray::erase() noexcept
{
    delete[] m_data;
    m_data = nullptr;
    m_length = 0;
}

int& IntegerArray::operator[](int index)
{
    if (index < 0 || index >= m_length)
        throw bad_range("IntegerArray: operator[] index out of range");
    return m_data[index];
}

const int& IntegerArray::operator[](int index) const
{
    if (index < 0 || index >= m_length)
        throw bad_range("IntegerArray: operator[] index out of range (const)");
    return m_data[index];
}

void IntegerArray::reallocate(int newLength)
{
    // Быстрая смена размера: старые данные не сохраняются
    if (newLength < 0)
        throw bad_length("IntegerArray: reallocate length must be >= 0");

    erase();

    if (newLength > 0)
    {
        m_data = new int[newLength] {};
        m_length = newLength;
    }
}

void IntegerArray::resize(int newLength)
{
    if (newLength < 0)
        throw bad_length("IntegerArray: resize length must be >= 0");

    if (newLength == m_length)
        return;

    if (newLength == 0)
    {
        erase();
        return;
    }

    int* data = new int[newLength] {}; // может бросить std::bad_alloc

    if (m_length > 0)
    {
        int elementsToCopy = (newLength > m_length) ? m_length : newLength;
        for (int i = 0; i < elementsToCopy; ++i)
            data[i] = m_data[i];
    }

    delete[] m_data;
    m_data = data;
    m_length = newLength;
}

void IntegerArray::insertBefore(int value, int index)
{
    if (index < 0 || index > m_length)
        throw bad_range("IntegerArray: insert index out of range");

    int* data = new int[m_length + 1] {};

    for (int i = 0; i < index; ++i)
        data[i] = m_data[i];

    data[index] = value;

    for (int i = index; i < m_length; ++i)
        data[i + 1] = m_data[i];

    delete[] m_data;
    m_data = data;
    ++m_length;
}

void IntegerArray::remove(int index)
{
    if (index < 0 || index >= m_length)
        throw bad_range("IntegerArray: remove index out of range");

    if (m_length == 1)
    {
        erase();
        return;
    }

    int* data = new int[m_length - 1] {};

    for (int before = 0; before < index; ++before)
        data[before] = m_data[before];

    for (int after = index + 1; after < m_length; ++after)
        data[after - 1] = m_data[after];

    delete[] m_data;
    m_data = data;
    --m_length;
}

void IntegerArray::insertAtEnd(int value)
{
    insertBefore(value, m_length);
}

void IntegerArray::insertAtBeginning(int value)
{
    insertBefore(value, 0);
}
