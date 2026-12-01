/**
 * @file LinearSystem.h
 * @brief Шаблонный класс для решения СЛАУ.
 */

#ifndef LINEAR_SYSTEM_H
#define LINEAR_SYSTEM_H

#include <array>
#include <cstddef>
#include <type_traits>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <limits>

template <typename T, std::size_t N>
class LinearSystem;

template <typename T, std::size_t N>
void scaleEquation(
    LinearSystem<T, N>& system,
    std::size_t eqIndex,
    T factor
);

/**
 * @brief Система линейных алгебраических уравнений.
 *
 * Решение выполняется методом Гаусса.
 *
 * @tparam T Тип данных с плавающей точкой.
 * @tparam N Количество уравнений и неизвестных.
 */
template <typename T, std::size_t N>
class LinearSystem {
    static_assert(std::is_floating_point_v<T>,
                  "Only floating point types are allowed for LinearSystem");

    static_assert(N > 0,
                  "System size must be greater than zero");

private:
    /// Матрица коэффициентов.
    std::array<std::array<T, N>, N> A{};

    /// Вектор свободных членов.
    std::array<T, N> B{};

    /// Количество успешных решений систем данного типа.
    inline static std::size_t totalSystemsSolved = 0;

public:
    /// Конструктор по умолчанию.
    LinearSystem() = default;

    /**
     * @brief Создаёт систему уравнений.
     * @param matrix Матрица коэффициентов.
     * @param vector Вектор свободных членов.
     */
    LinearSystem(
        const std::array<std::array<T, N>, N>& matrix,
        const std::array<T, N>& vector
    );

    /**
     * @brief Возвращает матрицу коэффициентов.
     * @return Константная ссылка на матрицу A.
     */
    const std::array<std::array<T, N>, N>& getMatrix() const;

    /**
     * @brief Возвращает вектор свободных членов.
     * @return Константная ссылка на вектор B.
     */
    const std::array<T, N>& getVector() const;

    /**
     * @brief Решает систему методом Гаусса.
     * @return Массив найденных неизвестных.
     * @throws std::runtime_error При вырожденной
     * или численно близкой к вырожденной системе.
     */
    std::array<T, N> solve() const;

    /**
     * @brief Возвращает количество успешных решений.
     * @return Значение статического счётчика.
     */
    static std::size_t getTotalSystemsSolved() {
        return totalSystemsSolved;
    }

    /// Дружественная функция масштабирования уравнения.
    friend void scaleEquation<T, N>(
        LinearSystem<T, N>& system,
        std::size_t eqIndex,
        T factor
    );
};

/**
 * @brief Полная специализация класса для double и N = 3.
 *
 * Решает систему из трёх уравнений методом Крамера.
 */
template <>
class LinearSystem<double, 3> {
private:
    /// Матрица коэффициентов размером 3x3.
    std::array<std::array<double, 3>, 3> A{};

    /// Вектор свободных членов.
    std::array<double, 3> B{};

    /// Количество успешных решений специализированных систем.
    inline static std::size_t totalSystemsSolved = 0;

    /**
     * @brief Вычисляет определитель матрицы 3x3.
     * @param matrix Исходная матрица.
     * @return Значение определителя.
     */
    static double determinant(
        const std::array<std::array<double, 3>, 3>& matrix
    );

public:
    /// Конструктор по умолчанию.
    LinearSystem() = default;

    /**
     * @brief Создаёт систему из трёх уравнений.
     * @param matrix Матрица коэффициентов.
     * @param vector Вектор свободных членов.
     */
    LinearSystem(
        const std::array<std::array<double, 3>, 3>& matrix,
        const std::array<double, 3>& vector
    );

    /**
     * @brief Возвращает матрицу коэффициентов.
     * @return Константная ссылка на матрицу A.
     */
    const std::array<std::array<double, 3>, 3>& getMatrix() const;

    /**
     * @brief Возвращает вектор свободных членов.
     * @return Константная ссылка на вектор B.
     */
    const std::array<double, 3>& getVector() const;

    /**
     * @brief Решает систему методом Крамера.
     * @return Массив из трёх найденных неизвестных.
     * @throws std::runtime_error Если система не имеет
     * единственного решения или близка к вырожденной.
     */
    std::array<double, 3> solve() const;

    /**
     * @brief Возвращает количество успешных решений.
     * @return Значение статического счётчика.
     */
    static std::size_t getTotalSystemsSolved() {
        return totalSystemsSolved;
    }

    /// Дружественная функция масштабирования уравнения.
    friend void scaleEquation<double, 3>(
        LinearSystem<double, 3>& system,
        std::size_t eqIndex,
        double factor
    );
};

#include "LinearSystem.tpp"

#endif