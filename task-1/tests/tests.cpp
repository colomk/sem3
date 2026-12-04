#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "Matrix.h"
#include "ConstGenerator.h"
#include "RandomGenerator.h"
#include "IStreamGenerator.h"
#include "Task1.h"
#include "Task2.h"

using namespace miit::algebra;

void check(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}

Matrix<int> makeMatrix(const char* text)
{
    std::istringstream input(text);
    Matrix<int> matrix;
    if (!(input >> matrix)) throw std::runtime_error("Invalid test data");
    return matrix;
}

void matrixTests()
{
    Matrix<int> empty;
    check(empty.getRows() == 0 && empty.getColumns() == 0, "Default constructor");
    Matrix<int> original(2, 3);
    check(original.toString() == "0 0 0\n0 0 0", "Zero initialization");
    original[1][2] = 7;
    Matrix<int> copy(original);
    copy[1][2] = 8;
    check(original[1][2] == 7 && copy != original, "Deep copy");
    copy = original;
    check(copy == original, "Copy assignment");
    Matrix<int> moved(std::move(copy));
    check(copy.getRows() == 0 && moved == original, "Move constructor");
    copy = std::move(moved);
    check(copy == original && moved.getColumns() == 0, "Move assignment");
    const Matrix<int>& view = copy;
    check(view[1][2] == 7, "Const indexing");
    std::ostringstream out;
    out << original;
    check(out.str() == "2 3\n0 0 0\n0 0 7", "Stream output");
    std::istringstream bad("2 2 1 x");
    bad >> copy;
    check(!bad && copy == original, "Invalid input preserves original");
    std::istringstream negative("-1 2");
    negative >> copy;
    check(!negative && copy == original, "Negative dimension rejected");
    Matrix<double> fractional(1, 1);
    fractional[0][0] = 1.5;
    check(fractional[0][0] == 1.5, "Template with double");
}

void generatorTests()
{
    Matrix<int> matrix(2, 2);
    ConstGenerator constant(4), zero(0);
    matrix.fill(constant);
    check(matrix.toString() == "4 4\n4 4", "Constant generator");
    matrix.fill(zero);
    check(matrix.toString() == "0 0\n0 0", "Zero generator");
    RandomGenerator random(5, -5);
    for (int i = 0; i < 100; ++i)
    {
        int value = random.generate();
        check(value >= -5 && value <= 5, "Random range");
    }
    std::istringstream input("1 -2 0 7");
    IStreamGenerator keyboard(input);
    matrix.fill(keyboard);
    check(matrix.toString() == "1 -2\n0 7", "Stream generator");
    bool thrown = false;
    try { keyboard.generate(); }
    catch (const std::runtime_error&) { thrown = true; }
    check(thrown, "Invalid generator input");
}

void task1Tests()
{
    ConstGenerator zero(0);
    Matrix<int> matrix = makeMatrix("2 4 1 2 -3 0 5 -6 -7 8");
    Task1 task(matrix, zero);
    check(task.solve() == makeMatrix("2 4 0 2 0 0 0 -6 0 8"), "Task1 mixed values");
    check(matrix[0][0] == 1 && matrix[1][2] == -7, "Task1 preserves original");
    Matrix<int> even = makeMatrix("1 3 -2 0 4");
    check(Task1(even, zero).solve() == even, "Task1 even only");
    Matrix<int> empty;
    check(Task1(empty, zero).solve() == empty, "Task1 empty matrix");
}

void task2Tests()
{
    ConstGenerator zero(0);
    Matrix<int> matrix = makeMatrix("2 3 1 0 3 4 5 0");
    check(Task2(matrix, zero).solve() == makeMatrix("2 5 1 0 1 3 1 4 5 4 0 4"), "Task2 two columns");
    check(matrix.getColumns() == 3 && matrix[0][1] == 0, "Task2 preserves original");
    Matrix<int> noZero = makeMatrix("2 2 1 2 3 4");
    check(Task2(noZero, zero).solve() == noZero, "Task2 no zero");
    Matrix<int> firstZero = makeMatrix("2 2 0 7 2 8");
    check(Task2(firstZero, zero).solve() == makeMatrix("2 3 0 0 7 2 2 8"), "Task2 first column");
    Matrix<int> allZero = makeMatrix("2 2 0 0 0 0");
    check(Task2(allZero, zero).solve() == Matrix<int>(2, 4), "Task2 all zeros");
    Matrix<int> single = makeMatrix("2 1 0 2");
    check(Task2(single, zero).solve() == makeMatrix("2 2 0 0 2 2"), "Task2 single column");
    Matrix<int> empty;
    check(Task2(empty, zero).solve() == empty, "Task2 empty matrix");
}

int main(int argc, char** argv)
{
    try
    {
        std::string group = argc > 1 ? argv[1] : "all";
        if (group == "matrix" || group == "all") matrixTests();
        if (group == "generators" || group == "all") generatorTests();
        if (group == "task1" || group == "all") task1Tests();
        if (group == "task2" || group == "all") task2Tests();
        std::cout << "OK: " << group << '\n';
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
