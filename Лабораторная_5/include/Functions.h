/**
 * @file Functions.h
 * @brief Глобальные шаблонные функции для работы с СЛАУ.
 */

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include "LinearSystem.h"

/**
 * @brief Решает систему методом Гаусса.
 * @tparam T Тип данных.
 * @tparam N Размер системы.
 * @param system Решаемая система уравнений.
 * @return Массив найденных неизвестных.
 */
template <typename T, std::size_t N>
std::array<T, N> solve(const LinearSystem<T, N>& system) {
    std::cout << "Используется метод Гаусса\n";

    return system.solve();
}

/**
 * @brief Явная специализация функции решения.
 *
 * Использует метод Крамера для LinearSystem<double, 3>.
 *
 * @param system Решаемая система уравнений.
 * @return Массив из трёх неизвестных.
 */
template <>
inline std::array<double, 3> solve<double, 3>(
    const LinearSystem<double, 3>& system
) {
    std::cout << "Используется метод Крамера\n";

    return system.solve();
}

/**
 * @brief Выводит систему уравнений в консоль.
 * @tparam T Тип данных.
 * @tparam N Размер системы.
 * @param system Выводимая система уравнений.
 */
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

/**
 * @brief Умножает выбранное уравнение на число.
 *
 * Изменяет коэффициенты матрицы и свободный член.
 * При ненулевом множителе математическое решение
 * системы сохраняется.
 *
 * @tparam T Тип данных.
 * @tparam N Размер системы.
 * @param system Изменяемая система.
 * @param eqIndex Индекс уравнения, начиная с нуля.
 * @param factor Множитель.
 * @throws std::out_of_range При неправильном индексе.
 * @throws std::invalid_argument При недопустимом множителе.
 */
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