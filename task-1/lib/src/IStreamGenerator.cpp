#include "IStreamGenerator.h"
#include <istream>
#include <stdexcept>

using namespace miit::algebra;

IStreamGenerator::IStreamGenerator(std::istream& input) : input(input) {}

int IStreamGenerator::generate()
{
    int value;
    if (!(input >> value))
        throw std::runtime_error("Некорректный элемент матрицы");
    return value;
}
