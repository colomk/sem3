#pragma once
#include "Exercise.h"

namespace miit::algebra
{
    /** @brief Вставка первого столбца после каждого столбца с нулём. */
    class Task2 : public Exercise
    {
    public:
        Task2(const Matrix<int>& source, Generator& generator);
        Matrix<int> solve() const override;
    };
}
