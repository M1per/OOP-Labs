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