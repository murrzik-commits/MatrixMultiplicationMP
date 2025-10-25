#pragma once
#include <vector>


/// <summary>
/// Выполняет умножение матриц 
/// </summary>
/// <param name="matr1">Первый операнд</param>
/// <param name="matr2">Второй операнд</param>
/// <param name="result"> Результат</param>
/// <param name="start">Номер строки с которой начинается умножение</param>
/// <param name="end">Номер строки которой заканчивается умножение</param>
void matrixProduction(const std::vector<std::vector<double>>& matr1, const std::vector<std::vector<double>>& matr2, std::vector<std::vector<double>>& result, size_t rowIndex);
/// <summary>
/// Генерирует матрицу, заполненную случайными числами
/// </summary>
/// <param name="rows">Число строк в матрице</param>
/// <param name="cols">Число столбцов в матрице</param>
/// <param name="begin">Нижняя граница генерации чисел</param>
/// <param name="end">Верхняя граница генерации чисел</param>
/// <returns> Матрица чисел типа double</returns>
std::vector<std::vector<double>> generateRandomMatrix(size_t rows, size_t cols, int begin, int end);

/// <summary>
/// Выполняет умножения двух матриц, используя заданное число потоков. 
///</summary>
///<param name="matr1">Первый операнд</param>
///<param name="matr2">Второй операнд</param>
///<param name="numThreads">Число потоков, используемое при вычислении</param>
///<returns>Матрица, хранящая результат умножения</returns>
std::vector<std::vector<double>> matrixProduct(std::vector<std::vector<double>> matr1, std::vector<std::vector<double>> matr2);

void test();