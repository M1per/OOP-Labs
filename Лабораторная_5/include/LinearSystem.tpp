template <typename T, std::size_t N>
LinearSystem<T, N>::LinearSystem(
    const std::array<std::array<T, N>, N>& matrix,
    const std::array<T, N>& vector
) : A(matrix), B(vector) {
}

template <typename T, std::size_t N>
const std::array<std::array<T, N>, N>&
LinearSystem<T, N>::getMatrix() const {
    return A;
}

template <typename T, std::size_t N>
const std::array<T, N>&
LinearSystem<T, N>::getVector() const {
    return B;
}

template <typename T, std::size_t N>
std::array<T, N> LinearSystem<T, N>::solve() const {
    auto matrix = A;
    auto vector = B;

    std::array<T, N> result{};

    // Прямой ход метода Гаусса
    for (std::size_t i = 0; i < N; ++i) {

        // Поиск максимального элемента в столбце
        std::size_t maxRow = i;

        for (std::size_t j = i + 1; j < N; ++j) {
            if (std::abs(matrix[j][i]) >
                std::abs(matrix[maxRow][i])) {
                maxRow = j;
                }
        }

        // Проверка ведущего элемента
        if (std::abs(matrix[maxRow][i]) <=
            std::numeric_limits<T>::epsilon()) {
            throw std::runtime_error(
                "Система вырождена или численно близка к вырожденной"
            );
            }

        // Перестановка строк
        std::swap(matrix[i], matrix[maxRow]);
        std::swap(vector[i], vector[maxRow]);

        // Исключение неизвестных
        for (std::size_t j = i + 1; j < N; ++j) {
            T factor = matrix[j][i] / matrix[i][i];

            for (std::size_t k = i; k < N; ++k) {
                matrix[j][k] -= factor * matrix[i][k];
            }

            vector[j] -= factor * vector[i];
        }
    }

    // Обратный ход метода Гаусса
    for (std::size_t i = N; i > 0; --i) {
        std::size_t row = i - 1;

        T sum = vector[row];

        for (std::size_t j = row + 1; j < N; ++j) {
            sum -= matrix[row][j] * result[j];
        }

        result[row] = sum / matrix[row][row];
    }

    return result;
}