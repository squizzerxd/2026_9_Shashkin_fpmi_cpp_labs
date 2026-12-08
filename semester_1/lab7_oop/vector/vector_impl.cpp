
#include "vector_impl.h"

// Создаём пустой вектор
Vector::Vector() {
    data = nullptr;
    size = 0;
    capacity = 0;
}

// Создаём вектор заданного размера, заполненный нулями
Vector::Vector(size_t n) {
    size = n;
    capacity = n;

    if (n > 0) {
        data = new int[n]();
    } else {
        data = nullptr;
    }
}

// Создаём вектор из списка чисел
Vector::Vector(std::initializer_list<int> list) {
    size = list.size();
    capacity = size;

    if (capacity > 0) {
        data = new int[capacity];
    } else {
        data = nullptr;
    }

    int i = 0;

    for (int x : list) {
        data[i] = x;
        i++;
    }
}

// Копируем все элементы другого вектора
Vector::Vector(const Vector& other) {
    size = other.size;
    capacity = other.capacity;

    if (capacity > 0) {
        data = new int[capacity];
    } else {
        data = nullptr;
    }

    for (size_t i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
}

// Присваиваем значения другого вектора
Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        int* newData = nullptr;

        if (other.capacity > 0) {
            newData = new int[other.capacity];

            for (size_t i = 0; i < other.size; i++) {
                newData[i] = other.data[i];
            }
        }

        delete[] data;

        data = newData;
        size = other.size;
        capacity = other.capacity;
    }

    return *this;
}

// Освобождаем память
Vector::~Vector() {
    delete[] data;
}

// Меняем содержимое двух векторов местами
void Vector::Swap(Vector& other) {
    int* temp = data;
    data = other.data;
    other.data = temp;

    size_t tempSize = size;
    size = other.size;
    other.size = tempSize;

    size_t tempCapacity = capacity;
    capacity = other.capacity;
    other.capacity = tempCapacity;
}

// Возвращаем элемент по индексу
int& Vector::operator[](size_t index) {
    return data[index];
}

const int& Vector::operator[](size_t index) const {
    return data[index];
}

// Проверяем индекс и возвращаем элемент
int& Vector::At(size_t index) {
    if (index >= size) {
        throw std::out_of_range("Index out of range");
    }

    return data[index];
}

const int& Vector::At(size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Index out of range");
    }

    return data[index];
}

// Возвращаем количество элементов
size_t Vector::Size() const {
    return size;
}

// Возвращаем количество выделенных ячеек
size_t Vector::Capacity() const {
    return capacity;
}

// Добавляем новый элемент в конец
void Vector::PushBack(int value) {
    if (size == capacity) {
        size_t newCapacity = capacity * 2;

        if (newCapacity == 0) {
            newCapacity = 1;
        }

        Reserve(newCapacity);
    }

    data[size] = value;
    size++;
}

// Удаляем последний элемент
void Vector::PopBack() {
    if (size > 0) {
        size--;
    }
}

// Делаем вектор пустым
void Vector::Clear() {
    size = 0;
}

// Увеличиваем выделенную память
void Vector::Reserve(size_t n) {
    if (n <= capacity) {
        return;
    }

    int* newData = new int[n];

    // Переносим старые элементы в новый массив
    for (size_t i = 0; i < size; i++) {
        newData[i] = data[i];
    }

    delete[] data;

    data = newData;
    capacity = n;
}

// Выводим все элементы вектора
std::ostream& operator<<(std::ostream& out, const Vector& v) {
    out << "[";

    for (size_t i = 0; i < v.size; i++) {
        if (i > 0) {
            out << ", ";
        }

        out << v.data[i];
    }

    out << "]";

    return out;
}
