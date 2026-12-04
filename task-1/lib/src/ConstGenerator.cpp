#include "ConstGenerator.h"

using namespace miit::algebra;

ConstGenerator::ConstGenerator(int value) : value(value) {}

int ConstGenerator::generate()
{
    return value;
}
