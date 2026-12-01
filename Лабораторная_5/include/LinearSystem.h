#ifndef LINEAR_SYSTEM_H
#define LINEAR_SYSTEM_H

#include <array>
#include <cstddef>
#include <type_traits>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <limits>

// Основной шаблонный класс
template <typename T, std::size_t N>
class LinearSystem {
    static_assert(std::is_floating_point_v<T>,
                  "Only floating point types are allowed for LinearSystem");

    static_assert(N > 0,
                  "System size must be greater than zero");

private:
    std::array<std::array<T, N>, N> A{};
    std::array<T, N> B{};

public:
    LinearSystem() = default;

    LinearSystem(
        const std::array<std::array<T, N>, N>& matrix,
        const std::array<T, N>& vector
    );

    const std::array<std::array<T, N>, N>& getMatrix() const;

    const std::array<T, N>& getVector() const;

    std::array<T, N> solve() const;
};

// Полная специализация для double и размера 3
template <>
class LinearSystem<double, 3> {
private:
    std::array<std::array<double, 3>, 3> A{};
    std::array<double, 3> B{};

    static double determinant(
        const std::array<std::array<double, 3>, 3>& matrix
    );

public:
    LinearSystem() = default;

    LinearSystem(
        const std::array<std::array<double, 3>, 3>& matrix,
        const std::array<double, 3>& vector
    );

    const std::array<std::array<double, 3>, 3>& getMatrix() const;

    const std::array<double, 3>& getVector() const;

    std::array<double, 3> solve() const;
};

#include "LinearSystem.tpp"

#endif