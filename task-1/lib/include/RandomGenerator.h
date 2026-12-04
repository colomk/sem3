#pragma once
#include "Generator.h"
#include <random>

namespace miit::algebra
{
    /** @brief Генератор случайных чисел в заданном диапазоне. */
    class RandomGenerator : public Generator
    {
    private:
        std::mt19937 engine;
        std::uniform_int_distribution<int> distribution;
    public:
        /** @param min Нижняя граница. @param max Верхняя граница. */
        RandomGenerator(int min, int max);
        int generate() override;
    };
}
