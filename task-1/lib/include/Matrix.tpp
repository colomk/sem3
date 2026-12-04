#pragma once
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <limits>

namespace miit::algebra
{
    template<class T>
    Matrix<T>::Matrix(std::size_t rows, std::size_t columns)
        : rows(rows), columns(columns)
    {
        if (columns != 0 && rows > data.max_size() / columns)
            throw std::length_error("Слишком большая матрица");
        data.resize(rows * columns);
    }

    template<class T>
    Matrix<T>::Matrix(Matrix&& other) noexcept
        : rows(std::exchange(other.rows, 0)),
          columns(std::exchange(other.columns, 0)),
          data(std::move(other.data))
    {
        other.data.clear();
    }

    template<class T>
    Matrix<T>& Matrix<T>::operator=(const Matrix& other)
    {
        if (this != &other)
        {
            Matrix copy(other);
            *this = std::move(copy);
        }
        return *this;
    }

    template<class T>
    Matrix<T>& Matrix<T>::operator=(Matrix&& other) noexcept
    {
        if (this != &other)
        {
            data = std::move(other.data);
            rows = std::exchange(other.rows, 0);
            columns = std::exchange(other.columns, 0);
            other.data.clear();
        }
        return *this;
    }

    template<class T>
    std::size_t Matrix<T>::getRows() const noexcept { return rows; }
    template<class T>
    std::size_t Matrix<T>::getColumns() const noexcept { return columns; }

    template<class T>
    T* Matrix<T>::operator[](std::size_t index)
    {
        if (index >= rows) throw std::out_of_range("Номер строки вне диапазона");
        return columns == 0 ? nullptr : data.data() + index * columns;
    }

    template<class T>
    const T* Matrix<T>::operator[](std::size_t index) const
    {
        if (index >= rows) throw std::out_of_range("Номер строки вне диапазона");
        return columns == 0 ? nullptr : data.data() + index * columns;
    }

    template<class T>
    bool Matrix<T>::operator==(const Matrix& other) const
    {
        return rows == other.rows && columns == other.columns && data == other.data;
    }

    template<class T>
    bool Matrix<T>::operator!=(const Matrix& other) const { return !(*this == other); }

    template<class T>
    void Matrix<T>::fill(Generator& generator)
    {
        for (auto& value : data)
            value = static_cast<T>(generator.generate());
    }

    template<class T>
    std::string Matrix<T>::toString() const
    {
        std::ostringstream out;
        if (columns == 0) return out.str();
        for (std::size_t i = 0; i < rows; ++i)
        {
            if (i != 0) out << '\n';
            for (std::size_t j = 0; j < columns; ++j)
            {
                if (j != 0) out << ' ';
                out << (*this)[i][j];
            }
        }
        return out.str();
    }

    template<class T>
    std::ostream& operator<<(std::ostream& out, const Matrix<T>& matrix)
    {
        return out << matrix.getRows() << ' ' << matrix.getColumns()
                   << '\n' << matrix.toString();
    }

    template<class T>
    std::istream& operator>>(std::istream& in, Matrix<T>& matrix)
    {
        long long rows, columns;
        if (!(in >> rows >> columns)) return in;
        if (rows < 0 || columns < 0 ||
            static_cast<unsigned long long>(rows) > std::numeric_limits<std::size_t>::max() ||
            static_cast<unsigned long long>(columns) > std::numeric_limits<std::size_t>::max())
        {
            in.setstate(std::ios::failbit);
            return in;
        }
        Matrix<T> temp(static_cast<std::size_t>(rows), static_cast<std::size_t>(columns));
        if (columns != 0)
            for (std::size_t i = 0; i < temp.getRows(); ++i)
                for (std::size_t j = 0; j < temp.getColumns(); ++j)
                    if (!(in >> temp[i][j])) return in;
        matrix = std::move(temp);
        return in;
    }
}
