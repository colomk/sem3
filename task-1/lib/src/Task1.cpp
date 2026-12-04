#include "Task1.h"

using namespace miit::algebra;

Task1::Task1(const Matrix<int>& source, Generator& generator)
    : Exercise(source, generator) {}

Matrix<int> Task1::solve() const
{
    Matrix<int> result(source);
    if (result.getColumns() == 0) return result;
    for (std::size_t i = 0; i < result.getRows(); ++i)
        for (std::size_t j = 0; j < result.getColumns(); ++j)
            if (result[i][j] % 2 != 0)
                result[i][j] = 0;
    return result;
}
