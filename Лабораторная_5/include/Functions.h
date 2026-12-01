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

// Явная специализация функции
template <>
inline std::array<double, 3> solve<double, 3>(
    const LinearSystem<double, 3>& system
) {
    std::cout << "Используется метод Крамера\n";

    return system.solve();
}

// Вывод системы уравнений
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

// Дружественная шаблонная функция
template <typename T, std::size_t N>
void scaleEquation(
    LinearSystem<T, N>& system,
    std::size_t eqIndex,
    T factor
) {
    if (eqIndex >= N) {
        throw std::out_of_range(
            "Некорректный номер уравнения"
        );
    }

    if (factor == T{0} || !std::isfinite(factor)) {
        throw std::invalid_argument(
            "Недопустимый множитель"
        );
    }

    for (std::size_t j = 0; j < N; ++j) {
        system.A[eqIndex][j] *= factor;
    }

    system.B[eqIndex] *= factor;
}

#endif