#pragma once
#include "Generator.h"
#include <iosfwd>

namespace miit::algebra
{
    /** @brief Генератор, читающий значения из переданного потока. */
    class IStreamGenerator : public Generator
    {
    private:
        std::istream& input;
    public:
        explicit IStreamGenerator(std::istream& input);
        int generate() override;
    };
}
