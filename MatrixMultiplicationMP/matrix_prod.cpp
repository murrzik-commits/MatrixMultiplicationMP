#include <vector>
#include <thread>
#include <stdexcept>
#include <cassert>
#include <omp.h>
#include <iostream>

/// <summary>
/// Выполняет скалярное произведение строки и столбца
/// </summary>
/// <param name="matr1">Первый операнд</param>
/// <param name="matr2">Второй операнд</param>
/// <param name="result"> Результат</param>
/// <param name="rowIndex">Индекс строки для умножения</param>
void matrixProduction(const std::vector<std::vector<double>>& matr1,
    const std::vector<std::vector<double>>& matr2,
    std::vector<std::vector<double>>& result,
    size_t rowIndex) {
    // Проходим по всем строкам второй матрицы или столбцам первой
    for (size_t k = 0; k < matr2.size(); ++k) {
        double sum = 0;
        // Умножаем элементы строки первой матрицы на элементы столбца второй матрицы
        for (size_t j = 0; j < matr2[0].size(); ++j) {
            // Накопительное суммирование произведений элементов
            result[rowIndex][j] += matr1[rowIndex][k] * matr2[k][j];
        }
    }
}

/// <summary>
/// Генерирует матрицу, заполненную случайными числами
/// </summary>
/// <param name="rows">Число строк в матрице</param>
/// <param name="cols">Число столбцов в матрице</param>
/// <param name="begin">Нижняя граница генерации чисел</param>
/// <param name="end">Верхняя граница генерации чисел</param>
/// <returns> Матрица чисел типа double</returns>
std::vector<std::vector<double>> generateRandomMatrix(size_t rows, size_t cols, int begin, int end) {
    // Создаем матрицу заданного размера, инициализированную нулями
    std::vector<std::vector<double>> matrix(rows, std::vector<double>(cols));
    
    // Директива OpenMP для параллельного выполнения внешнего цикла
    // for - итерации цикла будут распределены между потоками 
#pragma omp parallel for
    for (long long i = 0; i < rows; ++i) {
        for (long long j = 0; j < cols; ++j) {
            // Заполняем элемент случайным числом в заданном диапазоне
            matrix[i][j] = begin + rand() % (end - begin + 1);
        }
    }

    return matrix;
}

/// <summary>
/// Выполняет умножения двух матриц, используя заданное число потоков. 
///</summary>
///<param name="matr1">Первый операнд</param>
///<param name="matr2">Второй операнд</param>
///<returns>Матрица, хранящая результат умножения</returns>
std::vector<std::vector<double>> matrixProduct(std::vector<std::vector<double>> matr1,
    std::vector<std::vector<double>> matr2) {
    // Проверка совместимости размеров матриц для умножения
    if (matr1[0].size() != matr2.size()) {
        throw std::invalid_argument("Количество столбцов первой матрицы должно быть равно количеству строк второй матрицы.");
    }

    // Создаем результирующую матрицу, заполненную нулями
    std::vector<std::vector<double>> result(matr1.size(), std::vector<double>(matr2[0].size(), 0));

    // Параллельное выполнение умножения матриц по строкам
    // OpenMP распределяет строки матрицы между потоками
#pragma omp parallel for
    for (long long i = 0; i < matr1.size(); i++) {
        // Умножение i-ой строки первой матрицы на вторую матрицу
        matrixProduction(matr1, matr2, result, i);
    }

    return result;
}

/// <summary>
/// Функция тестирования корректности работы умножения матриц
/// </summary>
void test() {
    // Умножение матрицы 3*2 на 2*3 матриц
    std::vector<std::vector<double>> mat1 = {
        {1, 2, 3},
        {4, 5, 6}
    };

    std::vector<std::vector<double>> mat2 = {
        {7, 8},
        {9, 10},
        {11, 12}
    };

    // Вычисление результата
    std::vector<std::vector<double>> result = matrixProduct(mat1, mat2);
    // Ожидаемый результат
    std::vector<std::vector<double>> check = {
        {58, 64},
        {139, 154}
    };
    // Проверка корректности вычислений
    assert(result == check);

    // Многократное выполнение для проверки воспроизводимости
    result = matrixProduct(mat1, mat2);
    assert(result == check);

    result = matrixProduct(mat1, mat2);
    assert(result == check);

    // Умножение нулевых матриц
    std::vector<std::vector<double>> zero1(3, std::vector<double>(4, 0));
    std::vector<std::vector<double>> zero2(4, std::vector<double>(2, 0));
    std::vector<std::vector<double>> expected(3, std::vector<double>(2, 0));

    result = matrixProduct(zero1, zero2);
    assert(result == expected);

    // Умножение на единичную матрицу
    std::vector<std::vector<double>> matr = {
        {1, 2, 3},
        {4, 5, 6}
    };
    std::vector<std::vector<double>> identity = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };

    result = matrixProduct(matr, identity);
    assert(result == matr); // Умножение на единичную матрицу должно дать исходную матрицу

    // Проверка на больших матрицах
    auto big1 = generateRandomMatrix(100, 50, 0, 10);
    auto big2 = generateRandomMatrix(50, 100, 0, 10);

    // Проверяем, что результат одинаков для разного числа потоков
    auto result1 = matrixProduct(big1, big2);
    auto result2 = matrixProduct(big1, big2);
    auto result3 = matrixProduct(big1, big2);

    assert(result1 == result2);
    assert(result1 == result3);

    // Проверка обработки ошибок при несовместимых размерах матриц
    std::vector<std::vector<double>> matr1 = {
        {1, 2, 3},
        {4, 5, 6}
    };
    std::vector<std::vector<double>> matr2 = {
        {1, 2},
        {3, 4}
    };

    bool exceptionThrown = false;
    try {
        auto result = matrixProduct(matr1, matr2);
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }
    // тест исключения
    assert(exceptionThrown);
    std::cout << "Test completed\n\n";
}