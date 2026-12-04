#include <iostream>
#include <memory>
#include <limits>
#include <stdexcept>
#include "Matrix.h"
#include "RandomGenerator.h"
#include "ConstGenerator.h"
#include "IStreamGenerator.h"
#include "Task1.h"
#include "Task2.h"

using namespace miit::algebra;

/** @brief Считать целое число с проверкой ввода. */
int readInt(const char* message)
{
    std::cout << message;
    int value;
    if (!(std::cin >> value)) throw std::runtime_error("Введите целое число");
    return value;
}

/** @brief Выбрать способ заполнения матрицы. */
std::unique_ptr<Generator> chooseGenerator()
{
    std::cout << "1 - случайные числа\n2 - константа\n3 - с клавиатуры\n4 - нули\n";
    switch (readInt("Выберите способ заполнения: "))
    {
        case 1:
        {
            int min = readInt("Минимум: ");
            int max = readInt("Максимум: ");
            return std::make_unique<RandomGenerator>(min, max);
        }
        case 2: return std::make_unique<ConstGenerator>(readInt("Константа: "));
        case 3:
            std::cout << "Введите элементы по строкам:\n";
            return std::make_unique<IStreamGenerator>(std::cin);
        case 4: return std::make_unique<ConstGenerator>(0);
        default: throw std::runtime_error("Неизвестный способ заполнения");
    }
}

/** @brief Демонстрация работы с матрицей и заданиями варианта 14. */
int main()
{
    try
    {
        std::cout << "Задание 3 (4.3). Вариант 14\n";
        int rows = readInt("Количество строк: ");
        int columns = readInt("Количество столбцов: ");
        if (rows <= 0 || columns <= 0)
            throw std::runtime_error("Размеры должны быть положительными");
        Matrix<int> matrix(rows, columns);
        auto generator = chooseGenerator();
        matrix.fill(*generator);
        std::cout << "Исходная матрица:\n" << matrix.toString() << '\n';
        std::cout << "1 - заменить нечётные элементы нулями\n"
                  << "2 - вставить первый столбец после столбцов с нулём\n";
        std::unique_ptr<Exercise> task;
        switch (readInt("Выберите задание: "))
        {
            case 1: task = std::make_unique<Task1>(matrix, *generator); break;
            case 2: task = std::make_unique<Task2>(matrix, *generator); break;
            default: throw std::runtime_error("Неизвестное задание");
        }
        Matrix<int> result = task->solve();
        std::cout << "Результат:\n" << result.toString() << '\n';
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
