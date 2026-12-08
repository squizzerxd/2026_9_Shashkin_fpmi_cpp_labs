
#pragma once

#include <iostream>
#include <initializer_list>
#include <stdexcept>

class Vector {
private:
    int* data;
    size_t size;
    size_t capacity;

public:
    // Создаём пустой вектор
    Vector();

    // Создаём вектор заданного размера
    Vector(size_t n);

    // Создаём вектор из списка чисел
    Vector(std::initializer_list<int> list);

    // Копируем другой вектор
    Vector(const Vector& other);

    // Присваиваем один вектор другому
    Vector& operator=(const Vector& other);

    // Удаляем выделенную память
    ~Vector();

    // Меняем два вектора местами
    void Swap(Vector& other);

    // Получаем элемент по индексу
    int& operator[](size_t index);
    const int& operator[](size_t index) const;

    // Получаем элемент с проверкой индекса
    int& At(size_t index);
    const int& At(size_t index) const;

    // Возвращаем размер и вместимость
    size_t Size() const;
    size_t Capacity() const;

    // Добавляем и удаляем элементы
    void PushBack(int value);
    void PopBack();

    // Очищаем вектор
    void Clear();

    // Выделяем дополнительную память
    void Reserve(size_t n);

    // Выводим вектор на экран
    friend std::ostream& operator<<(std::ostream& out, const Vector& v);
};
