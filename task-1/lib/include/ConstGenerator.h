#pragma once
#include "Generator.h"

namespace miit::algebra
{
    /** @brief Генератор постоянного значения (в том числе нуля). */
    class ConstGenerator : public Generator
    {
    private:
        int value;
    public:
        explicit ConstGenerator(int value);
        int generate() override;
    };
}
