#include <iostream>
#include "LinearSystem.h"
#include "Functions.h"

int main() {
    try {
        LinearSystem<double, 2> system1(
            {{{2, 1}, {1, 3}}},
            {5, 6}
        );

        LinearSystem<double, 3> system2(
            {{{2, 1, -1},
              {-3, -1, 2},
              {-2, 1, 2}}},
            {8, -11, -3}
        );

        LinearSystem<float, 3> system3(
            {{{2, 1, -1},
              {-3, -1, 2},
              {-2, 1, 2}}},
            {8, -11, -3}
        );

        std::cout << "1. Система double, 2\n";
        printSystem(system1);

        auto result1 = solve(system1);

        for (std::size_t i = 0; i < result1.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result1[i] << "\n";
        }

        std::cout << "\n2. Система double, 3\n";
        printSystem(system2);

        auto result2 = solve(system2);

        for (std::size_t i = 0; i < result2.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result2[i] << "\n";
        }

        std::cout << "\n3. Система float, 3\n";
        printSystem(system3);

        auto result3 = solve(system3);

        for (std::size_t i = 0; i < result3.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result3[i] << "\n";
        }

        std::cout << "\n4. Дружественная функция\n";

        std::cout << "До умножения:\n";
        printSystem(system1);

        scaleEquation(system1, 0, 2.0);

        std::cout << "\nПосле умножения первой строки на 2:\n";
        printSystem(system1);

        auto result4 = solve(system1);

        for (std::size_t i = 0; i < result4.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result4[i] << "\n";
        }

        std::cout << "\n5. Умножение строки системы double, 3\n";

        scaleEquation(system2, 0, 3.0);
        printSystem(system2);

        auto result5 = solve(system2);

        for (std::size_t i = 0; i < result5.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result5[i] << "\n";
        }

        // Проверка статических счётчиков
        std::cout << "\n6. Статистика решённых систем\n";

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