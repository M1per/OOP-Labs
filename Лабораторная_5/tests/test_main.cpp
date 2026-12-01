#include <iostream>
#include <fstream>
#include <string>

#include "LinearSystem.h"
#include "Functions.h"

// Загрузка и решение системы из файла
template <typename T, std::size_t N>
void readAndSolve(std::ifstream& file) {
    std::array<std::array<T, N>, N> A{};
    std::array<T, N> B{};

    // Чтение матрицы и вектора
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

    // Создание объекта
    LinearSystem<T, N> system(A, B);

    // Вывод системы
    printSystem(system);

    // Решение системы
    auto result = solve(system);

    // Вывод результата
    for (std::size_t i = 0; i < N; ++i) {
        std::cout << "x" << i + 1
                  << " = " << result[i] << "\n";
    }
}

int main() {
    try {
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
        std::cout << "Решение СЛАУ из файла\n";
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

        file.close();

        std::cout << "\n================================\n";
        std::cout << "Статистика решённых систем\n";
        std::cout << "================================\n";

        std::cout << "double, 2: "
                  << LinearSystem<double, 2>::getTotalSystemsSolved()
                  << "\n";

        std::cout << "double, 3: "
                  << LinearSystem<double, 3>::getTotalSystemsSolved()
                  << "\n";

        std::cout << "float, 3: "
                  << LinearSystem<float, 3>::getTotalSystemsSolved()
                  << "\n";

        std::cout << "Всего успешных решений: "
                  << LinearSystem<double, 2>::getTotalSystemsSolved()
                   + LinearSystem<double, 3>::getTotalSystemsSolved()
                   + LinearSystem<float, 3>::getTotalSystemsSolved()
                  << "\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }

    return 0;
}