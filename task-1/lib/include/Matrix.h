#pragma once
#include "Generator.h"
#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

namespace miit::algebra
{
    /** @brief Шаблонный класс двумерного массива. */
    template<class T>
    class Matrix
    {
    private:
        std::size_t rows = 0;
        std::size_t columns = 0;
        std::vector<T> data;

    public:
        Matrix() = default;
        /** @brief Создать матрицу заданного размера, заполненную нулями. */
        Matrix(std::size_t rows, std::size_t columns);
        Matrix(const Matrix& other) = default;
        Matrix(Matrix&& other) noexcept;
        ~Matrix() = default;
        Matrix& operator=(const Matrix& other);
        Matrix& operator=(Matrix&& other) noexcept;

        std::size_t getRows() const noexcept;
        std::size_t getColumns() const noexcept;
        /** @brief Доступ к строке матрицы по индексу. */
        T* operator[](std::size_t index);
        const T* operator[](std::size_t index) const;
        bool operator==(const Matrix& other) const;
        bool operator!=(const Matrix& other) const;
        /** @brief Заполнить матрицу с помощью выбранного генератора. */
        void fill(Generator& generator);
        /** @brief Представить элементы матрицы в виде строки. */
        std::string toString() const;
    };

    template<class T>
    std::ostream& operator<<(std::ostream& out, const Matrix<T>& matrix);
    template<class T>
    std::istream& operator>>(std::istream& in, Matrix<T>& matrix);
}

// Реализация шаблона подключается из заголовка.
#include "Matrix.tpp"
