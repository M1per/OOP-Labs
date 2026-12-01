#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <cmath>
#include <stdexcept>

#include "LinearSystem.h"
#include "Functions.h"

// Проверка условия
void check(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

// Проверка правильности решения обратной подстановкой
template <typename T, std::size_t N>
void checkSolution(
    const LinearSystem<T, N>& system,
    const std::array<T, N>& result
) {
    const auto& A = system.getMatrix();
    const auto& B = system.getVector();

    for (std::size_t i = 0; i < N; ++i) {
        T sum = 0;

        for (std::size_t j = 0; j < N; ++j) {
            sum += A[i][j] * result[j];
        }

        check(
            std::isfinite(sum) &&
            std::abs(sum - B[i]) < 0.0001,
            "Неверное решение системы"
        );
    }

    std::cout << "Проверка решения: успешно\n";
}

// Чтение и решение системы из файла
template <typename T, std::size_t N>
void readAndSolve(std::ifstream& file) {
    std::array<std::array<T, N>, N> A{};
    std::array<T, N> B{};

    for (std::size_t i = 0; i < N; ++i) {
        for (std::size_t j = 0; j < N; ++j) {
            if (!(file >> A[i][j])) {
                throw std::runtime_error(
                    "Ошибка чтения матрицы"
                );
            }
        }

        if (!(file >> B[i])) {
            throw std::runtime_error(
                "Ошибка чтения вектора"
            );
        }
    }

    LinearSystem<T, N> system(A, B);

    printSystem(system);

    auto result = solve(system);

    for (std::size_t i = 0; i < N; ++i) {
        std::cout << "x" << i + 1
                  << " = " << result[i] << "\n";
    }

    checkSolution(system, result);
}

// Проверка файлового ввода
void testFileInput() {
    std::ifstream file("data/systems.txt");

    if (!file.is_open()) {
        throw std::runtime_error(
            "Не удалось открыть data/systems.txt"
        );
    }

    std::size_t count;

    if (!(file >> count) || count != 10) {
        throw std::runtime_error(
            "В файле должно быть 10 систем"
        );
    }

    std::cout << "================================\n";
    std::cout << "1. Решение СЛАУ из файла\n";
    std::cout << "================================\n";

    for (std::size_t i = 0; i < count; ++i) {
        std::string type;
        std::size_t size;

        if (!(file >> type >> size)) {
            throw std::runtime_error(
                "Ошибка чтения типа системы"
            );
        }

        std::cout << "\nСистема №" << i + 1
                  << " (" << type
                  << ", " << size << ")\n";

        if (type == "double" && size == 2) {
            readAndSolve<double, 2>(file);
        }
        else if (type == "double" && size == 3) {
            readAndSolve<double, 3>(file);
        }
        else if (type == "float" && size == 3) {
            readAndSolve<float, 3>(file);
        }
        else {
            throw std::runtime_error(
                "Неподдерживаемый тип системы"
            );
        }
    }

    check(
        LinearSystem<double, 2>::getTotalSystemsSolved() == 3 &&
        LinearSystem<double, 3>::getTotalSystemsSolved() == 4 &&
        LinearSystem<float, 3>::getTotalSystemsSolved() == 3,
        "Ошибка счётчиков после чтения файла"
    );

    std::cout << "\nВсе 10 систем успешно решены\n";
}

// Проверка дружественной функции
void testFriendFunction() {
    std::cout << "\n================================\n";
    std::cout << "2. Дружественная функция\n";
    std::cout << "================================\n";

    LinearSystem<double, 2> system(
        {{{2, 1}, {1, 3}}},
        {5, 6}
    );

    std::cout << "Исходная система:\n";
    printSystem(system);

    auto before = solve(system);

    scaleEquation(system, 0, 2.0);

    std::cout << "\nПосле умножения первой строки на 2:\n";
    printSystem(system);

    check(
        system.getMatrix()[0][0] == 4 &&
        system.getMatrix()[0][1] == 2 &&
        system.getVector()[0] == 10,
        "Ошибка масштабирования уравнения"
    );

    auto after = solve(system);

    for (std::size_t i = 0; i < before.size(); ++i) {
        check(
            std::abs(before[i] - after[i]) < 0.0001,
            "Решение изменилось после масштабирования"
        );

        std::cout << "x" << i + 1
                  << " = " << after[i] << "\n";
    }

    checkSolution(system, after);

    // Проверка для специализированного класса
    LinearSystem<double, 3> specialized(
        {{{2, 1, -1},
          {-3, -1, 2},
          {-2, 1, 2}}},
        {8, -11, -3}
    );

    scaleEquation(specialized, 0, 3.0);

    check(
        specialized.getMatrix()[0][0] == 6 &&
        specialized.getMatrix()[0][1] == 3 &&
        specialized.getMatrix()[0][2] == -3 &&
        specialized.getVector()[0] == 24,
        "Ошибка масштабирования специализированной системы"
    );

    auto result = solve(specialized);

    checkSolution(specialized, result);

    std::cout << "Дружественная функция работает правильно\n";
}

// Проверка ожидаемого исключения
template <typename Exception, typename Function>
void expectException(
    Function action,
    const std::string& message
) {
    try {
        action();
    }
    catch (const Exception& error) {
        std::cout << message
                  << ": " << error.what() << "\n";
        return;
    }

    throw std::runtime_error(
        "Ожидаемое исключение не возникло"
    );
}

// Проверка обработки исключений
void testExceptions() {
    std::cout << "\n================================\n";
    std::cout << "3. Проверка исключений\n";
    std::cout << "================================\n";

    LinearSystem<double, 2> singular(
        {{{1, 2}, {2, 4}}},
        {3, 6}
    );

    expectException<std::runtime_error>(
        [&]() {
            solve(singular);
        },
        "Вырожденная система (Гаусс)"
    );

    LinearSystem<double, 3> singular3(
        {{{1, 2, 3},
          {2, 4, 6},
          {3, 6, 9}}},
        {6, 12, 18}
    );

    expectException<std::runtime_error>(
        [&]() {
            solve(singular3);
        },
        "Вырожденная система (Крамер)"
    );

    expectException<std::out_of_range>(
        [&]() {
            scaleEquation(singular, 10, 2.0);
        },
        "Некорректный номер уравнения"
    );

    expectException<std::invalid_argument>(
        [&]() {
            scaleEquation(singular, 0, 0.0);
        },
        "Умножение уравнения на ноль"
    );

    std::cout << "Все исключения обработаны правильно\n";
}

// Проверка статических счётчиков
void testStatistics() {
    std::cout << "\n================================\n";
    std::cout << "4. Статистика решённых систем\n";
    std::cout << "================================\n";

    auto count1 =
        LinearSystem<double, 2>::getTotalSystemsSolved();

    auto count2 =
        LinearSystem<double, 3>::getTotalSystemsSolved();

    auto count3 =
        LinearSystem<float, 3>::getTotalSystemsSolved();

    std::cout << "double, 2: " << count1 << "\n";
    std::cout << "double, 3: " << count2 << "\n";
    std::cout << "float, 3: " << count3 << "\n";

    std::cout << "Всего успешных решений: "
              << count1 + count2 + count3 << "\n";

    check(
        count1 == 5 && count2 == 5 && count3 == 3,
        "Ошибка статических счётчиков"
    );

    std::cout << "Статические счётчики работают правильно\n";
}

// Главная функция
int main() {
    try {
        testFileInput();
        testFriendFunction();
        testExceptions();
        testStatistics();

        std::cout << "\n================================\n";
        std::cout << "ВСЕ ТЕСТЫ УСПЕШНО ПРОЙДЕНЫ\n";
        std::cout << "================================\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }

    return 0;
}