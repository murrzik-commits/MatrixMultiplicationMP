#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

#include "matrix_prod.h"
#include <omp.h>

using namespace std::chrono;
using namespace std;

int main()
{
    // Запускаем тесты 
    test();

    // Устанавливаем русский
    setlocale(0, "RUS");

    // Инициализируем генератор случайных чисел текущим временем
    srand(time(0));

    int choice;

    // Основной цикл программы
    while (true) {
        cout << "Введите:\n    0 - выйти\n    1 - запустить вычисления\n";
        cin >> choice;

        switch (choice) {
        case 0:
            return 0;  // Выход из программы

        case 1:
            int n1, m1, n2, m2;

            // Запрашиваем размеры первой матрицы
            cout << "Введите количество строк и столбцов первой матрицы через пробел: ";
            cin >> n1 >> m1;

            // Запрашиваем размеры второй матрицы
            cout << "Введите количество строк и столбцов второй матрицы через пробел: ";
            cin >> n2 >> m2;

            // Генерируем первую матрицу со случайными значениями от -10000 до 10000
            vector<vector<double>> matr1 = generateRandomMatrix(n1, m1, -10000, 10000);

            // Генерируем вторую матрицу со случайными значениями от -10000 до 10000
            vector<vector<double>> matr2 = generateRandomMatrix(n2, m2, -10000, 10000);

            int numThreads;

            // Запрашиваем количество потоков для вычислений
            cout << "Введите число потоков (введите 0, чтобы использовать все доступные потоки): ";
            cin >> numThreads;

            // Если пользователь ввел не 0, устанавливаем указанное количество потоков
            if (numThreads != 0) {
                omp_set_num_threads(numThreads);
            }
            // Если введен 0, OpenMP автоматически использует все доступные потоки

            milliseconds delta;  // Переменная для хранения времени выполнения

            try {
                // Засекаем время начала вычислений
                auto t0 = steady_clock::now();

                // Выполняем умножение матриц
                vector<vector<double>> result = matrixProduct(matr1, matr2);

                // Засекаем время окончания вычислений
                auto t1 = steady_clock::now();

                // Вычисляем разницу во времени в миллисекундах
                delta = duration_cast<milliseconds>(t1 - t0);
            }
            catch (const invalid_argument err) {
                //  если размеры матриц несовместимы
                std::cout << err.what();
            }

            // Выводим время выполнения в секундах
            cout << "\nВремя выполнения программы с числом потоков равным " << numThreads
                << " : " << delta.count() / 1000.0 << " сек" << endl;
            break;
        }
    }
    return 0;
}