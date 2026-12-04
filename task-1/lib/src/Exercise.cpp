#include "Exercise.h"

using namespace miit::algebra;

Exercise::Exercise(const Matrix<int>& source, Generator& generator)
    : source(source), generator(generator) {}

Exercise::~Exercise() = default;
