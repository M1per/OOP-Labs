#include <iostream>
#include "LinearSystem.h"

int main() {
    try {
        // Проверка основного шаблона
        LinearSystem<double, 2> system1(
            {{{2, 1}, {1, 3}}},
            {5, 6}
        );

        auto result1 = system1.solve();

        std::cout << "1. Метод Гаусса (double, 2)\n";

        for (std::size_t i = 0; i < result1.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result1[i] << "\n";
        }

        // Проверка полной специализации
        LinearSystem<double, 3> system2(
            {{{2, 1, -1},
              {-3, -1, 2},
              {-2, 1, 2}}},
            {8, -11, -3}
        );

        auto result2 = system2.solve();

        std::cout << "\n2. Метод Крамера (double, 3)\n";

        for (std::size_t i = 0; i < result2.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result2[i] << "\n";
        }

        // Проверка другого типа данных
        LinearSystem<float, 3> system3(
            {{{2, 1, -1},
              {-3, -1, 2},
              {-2, 1, 2}}},
            {8, -11, -3}
        );

        auto result3 = system3.solve();

        std::cout << "\n3. Метод Гаусса (float, 3)\n";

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