#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include "LinearSystem.h"

// Глобальная шаблонная функция решения системы
template <typename T, std::size_t N>
std::array<T, N> solve(const LinearSystem<T, N>& system) {
    std::cout << "Используется метод Гаусса\n";

    return system.solve();
}

// Явная специализация функции для double, 3
template <>
inline std::array<double, 3> solve<double, 3>(
    const LinearSystem<double, 3>& system
) {
    std::cout << "Используется метод Крамера\n";

    return system.solve();
}

// Глобальная шаблонная функция вывода системы
template <typename T, std::size_t N>
void printSystem(const LinearSystem<T, N>& system) {
    const auto& A = system.getMatrix();
    const auto& B = system.getVector();

    for (std::size_t i = 0; i < N; ++i) {
        for (std::size_t j = 0; j < N; ++j) {
            std::cout << A[i][j] << "\t";
        }

        std::cout << "| " << B[i] << "\n";
    }
}

#endif