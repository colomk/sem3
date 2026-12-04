#pragma once
#include "Exercise.h"

namespace miit::algebra
{
    /** @brief Замена нечётных элементов каждой строки нулями. */
    class Task1 : public Exercise
    {
    public:
        Task1(const Matrix<int>& source, Generator& generator);
        Matrix<int> solve() const override;
    };
}
