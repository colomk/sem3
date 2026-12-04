#include "RandomGenerator.h"
#include <algorithm>

using namespace miit::algebra;

RandomGenerator::RandomGenerator(int min, int max)
    : engine(std::random_device{}()),
      distribution(std::min(min, max), std::max(min, max)) {}

int RandomGenerator::generate()
{
    return distribution(engine);
}
