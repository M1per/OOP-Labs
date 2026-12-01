// Основной шаблонный класс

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

// Метод Гаусса
template <typename T, std::size_t N>
std::array<T, N> LinearSystem<T, N>::solve() const {
    auto matrix = A;
    auto vector = B;

    std::array<T, N> result{};

    // Прямой ход метода Гаусса
    for (std::size_t i = 0; i < N; ++i) {
        std::size_t maxRow = i;

        // Поиск максимального элемента в столбце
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

    // Увеличение счётчика успешно решённых систем
    ++totalSystemsSolved;

    return result;
}


// Полная специализация LinearSystem<double, 3>

inline LinearSystem<double, 3>::LinearSystem(
    const std::array<std::array<double, 3>, 3>& matrix,
    const std::array<double, 3>& vector
) : A(matrix), B(vector) {
}

inline const std::array<std::array<double, 3>, 3>&
LinearSystem<double, 3>::getMatrix() const {
    return A;
}

inline const std::array<double, 3>&
LinearSystem<double, 3>::getVector() const {
    return B;
}

// Вычисление определителя матрицы 3x3
inline double LinearSystem<double, 3>::determinant(
    const std::array<std::array<double, 3>, 3>& matrix
) {
    return
        matrix[0][0] * (
            matrix[1][1] * matrix[2][2] -
            matrix[1][2] * matrix[2][1]
        )
        -
        matrix[0][1] * (
            matrix[1][0] * matrix[2][2] -
            matrix[1][2] * matrix[2][0]
        )
        +
        matrix[0][2] * (
            matrix[1][0] * matrix[2][1] -
            matrix[1][1] * matrix[2][0]
        );
}

// Метод Крамера
inline std::array<double, 3>
LinearSystem<double, 3>::solve() const {
    auto matrix = A;
    auto vector = B;

    // Нормализация строк
    for (std::size_t i = 0; i < 3; ++i) {
        double scale = 0.0;

        for (std::size_t j = 0; j < 3; ++j) {
            if (std::abs(matrix[i][j]) > scale) {
                scale = std::abs(matrix[i][j]);
            }
        }

        if (scale == 0.0) {
            throw std::runtime_error(
                "Система не имеет единственного решения"
            );
        }

        for (std::size_t j = 0; j < 3; ++j) {
            matrix[i][j] /= scale;
        }

        vector[i] /= scale;
    }

    // Определитель исходной матрицы
    double detA = determinant(matrix);

    if (std::abs(detA) <=
        std::numeric_limits<double>::epsilon()) {
        throw std::runtime_error(
            "Система вырождена или численно близка к вырожденной"
        );
    }

    std::array<double, 3> result{};

    // Вычисление неизвестных
    for (std::size_t i = 0; i < 3; ++i) {
        auto modifiedMatrix = matrix;

        // Замена столбца вектором свободных членов
        for (std::size_t j = 0; j < 3; ++j) {
            modifiedMatrix[j][i] = vector[j];
        }

        result[i] = determinant(modifiedMatrix) / detA;
    }

    // Увеличение счётчика успешно решённых систем
    ++totalSystemsSolved;

    return result;
}