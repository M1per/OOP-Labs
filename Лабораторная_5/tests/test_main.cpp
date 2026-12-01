#include <iostream>
#include "LinearSystem.h"

int main() {
    LinearSystem<double, 2> system(
        {{{2, 1}, {1, 3}}},
        {5, 6}
    );

    const auto& A = system.getMatrix();
    const auto& B = system.getVector();

    std::cout << "Система уравнений:\n";

    for (std::size_t i = 0; i < 2; ++i) {
        for (std::size_t j = 0; j < 2; ++j) {
            std::cout << A[i][j] << " ";
        }

        std::cout << "| " << B[i] << "\n";
    }

    try {
        auto result = system.solve();

        std::cout << "\nРешение методом Гаусса:\n";

        for (std::size_t i = 0; i < result.size(); ++i) {
            std::cout << "x" << i + 1
                      << " = " << result[i] << "\n";
        }
    }
    catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }

    return 0;
}