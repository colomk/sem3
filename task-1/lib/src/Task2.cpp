#include "Task2.h"
#include <vector>
#include <limits>
#include <stdexcept>

using namespace miit::algebra;

Task2::Task2(const Matrix<int>& source, Generator& generator)
    : Exercise(source, generator) {}

Matrix<int> Task2::solve() const
{
    const std::size_t rows = source.getRows();
    const std::size_t columns = source.getColumns();
    if (rows == 0 || columns == 0) return source;

    // Определяем столбцы для вставки только по исходной матрице.
    std::vector<bool> hasZero(columns, false);
    std::size_t extra = 0;
    for (std::size_t j = 0; j < columns; ++j)
        for (std::size_t i = 0; i < rows; ++i)
            if (source[i][j] == 0)
            {
                hasZero[j] = true;
                ++extra;
                break;
            }

    if (extra > std::numeric_limits<std::size_t>::max() - columns)
        throw std::length_error("Слишком много столбцов");
    Matrix<int> result(rows, columns + extra);
    std::size_t target = 0;
    for (std::size_t j = 0; j < columns; ++j)
    {
        for (std::size_t i = 0; i < rows; ++i)
            result[i][target] = source[i][j];
        ++target;
        if (hasZero[j])
        {
            for (std::size_t i = 0; i < rows; ++i)
                result[i][target] = source[i][0];
            ++target;
        }
    }
    return result;
}
