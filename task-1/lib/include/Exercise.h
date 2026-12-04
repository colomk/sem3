#pragma once
#include "Matrix.h"

namespace miit::algebra
{
    /** @brief Общий интерфейс заданий; хранит ссылки на матрицу и генератор. */
    class Exercise
    {
    protected:
        const Matrix<int>& source;
        Generator& generator;
    public:
        Exercise(const Matrix<int>& source, Generator& generator);
        virtual ~Exercise();
        /** @brief Решить задание, не изменяя исходную матрицу. */
        virtual Matrix<int> solve() const = 0;
    };
}
