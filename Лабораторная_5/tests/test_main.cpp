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

        // Первая система
        std::cout << "1. Система double, 2\n";

        printSystem(system1);

        auto result1 = solve(system1);

        for (std::size_t i = 0; i < result1.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result1[i] << "\n";
        }

        // Вторая система
        std::cout << "\n2. Система double, 3\n";

        printSystem(system2);

        auto result2 = solve(system2);

        for (std::size_t i = 0; i < result2.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result2[i] << "\n";
        }

        // Третья система
        std::cout << "\n3. Система float, 3\n";

        printSystem(system3);

        auto result3 = solve(system3);

        for (std::size_t i = 0; i < result3.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result3[i] << "\n";
        }
    }
    catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }

    return 0;
}