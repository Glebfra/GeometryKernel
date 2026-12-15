#pragma once
#include <ostream>
#include <array>
#include <ranges>
#include <type_traits>
#include "vector.h"

namespace geometrykernel::mathematics {
    template<typename T, std::size_t Rows, std::size_t Cols>
    class matrix {
        static_assert(Rows > 0, "Matrix must have at least one row.");
        static_assert(Cols > 0, "Matrix must have at least one column.");
        static_assert(std::is_arithmetic_v<T>, "Matrix elements must be arithmetic types.");

    public:
        using value_type = T;
        using size_type = std::size_t;
        using storage_type = std::array<T, Rows * Cols>;

        static constexpr size_type rows = Rows;
        static constexpr size_type cols = Cols;
        static constexpr size_type element_count = Rows * Cols;

    public:
        constexpr matrix() noexcept = default;

        constexpr explicit matrix(const T &value) noexcept {
            values_.fill(value);
        }

        constexpr matrix(std::initializer_list<T> values) noexcept {
            if (values.size() != element_count) {
                throw std::invalid_argument("Initializer list size does not match matrix dimensions");
            }

            size_type index = 0;
            for (const auto &value: values) {
                values_[index++] = value;
            }
        }

        constexpr explicit matrix(const storage_type &values) noexcept : values_(values) {
        }

    public:
        [[nodiscard]]
        static constexpr matrix zeros() noexcept {
            return matrix{};
        }

        [[nodiscard]]
        static constexpr matrix ones() noexcept {
            return matrix{T{1}};
        }

        [[nodiscard]]
        static constexpr matrix identity() noexcept requires(Rows == Cols) {
            matrix result{};
            constexpr std::size_t diagonal_size = Rows < Cols ? Rows : Cols;

            for (std::size_t i = 0; i < diagonal_size; ++i) {
                result(i, i) = 1;
            }

            return result;
        }

        [[nodiscard]]
        static constexpr matrix diagonal(const std::array<T, (Rows < Cols ? Rows : Cols)> &values) noexcept {
            matrix result{};
            constexpr std::size_t diagonal_size = Rows < Cols ? Rows : Cols;

            for (std::size_t i = 0; i < diagonal_size; ++i) {
                result(i, i) = values[i];
            }

            return result;
        }

        [[nodiscard]]
        static constexpr matrix diagonal(const T &value) noexcept {
            matrix result{};
            constexpr std::size_t diagonal_size = Rows < Cols ? Rows : Cols;

            for (std::size_t i = 0; i < diagonal_size; ++i) {
                result(i, i) = value;
            }

            return result;
        }

        [[nodiscard]]
        static constexpr matrix full(const T &value) noexcept {
            return matrix{value};
        }

    public:
        [[nodiscard]]
        constexpr size_type row_count() const noexcept {
            return Rows;
        }

        [[nodiscard]]
        constexpr size_type column_count() const noexcept {
            return Cols;
        }

        [[nodiscard]]
        constexpr size_type size() const noexcept {
            return element_count;
        }

        [[nodiscard]]
        constexpr bool empty() const noexcept {
            return false;
        }

    public:
        [[nodiscard]]
        constexpr T *data() noexcept {
            return values_.data();
        }

        [[nodiscard]]
        constexpr const T *data() const noexcept {
            return values_.data();
        }

        [[nodiscard]]
        constexpr T &operator[](const size_type index) noexcept {
            return values_[index];
        }

        [[nodiscard]]
        constexpr const T &operator[](const size_type index) const noexcept {
            return values_[index];
        }

        [[nodiscard]]
        constexpr T &operator()(const size_type row, const size_type col) noexcept {
            return values_[row * Cols + col];
        }

        [[nodiscard]]
        constexpr const T &operator()(const size_type row, const size_type col) const noexcept {
            return values_[row * Cols + col];
        }

        [[nodiscard]]
        constexpr T &at(const size_type row, const size_type col) {
            if (row >= Rows || col >= Cols) {
                throw std::out_of_range("Matrix index out of range.");
            }

            return values_[row * Cols + col];
        }

        [[nodiscard]]
        constexpr const T &at(const size_type row, const size_type col) const {
            if (row >= Rows || col >= Cols) {
                throw std::out_of_range("Matrix index out of range.");
            }

            return values_[row * Cols + col];
        }

        [[nodiscard]]
        constexpr auto begin() noexcept {
            return values_.begin();
        }

        [[nodiscard]]
        constexpr auto end() noexcept {
            return values_.end();
        }

        [[nodiscard]]
        constexpr auto begin() const noexcept {
            return values_.begin();
        }

        [[nodiscard]]
        constexpr auto end() const noexcept {
            return values_.end();
        }

        [[nodiscard]]
        constexpr const storage_type &values() const noexcept {
            return values_;
        }


    public:
        [[nodiscard]]
        constexpr vector<T, Cols> get_row(const std::size_t row) const noexcept {
            vector<T, Cols> result{};
            for (std::size_t col = 0; col < Cols; ++col) {
                result[col] = (*this)(row, col);
            }

            return result;
        }

        [[nodiscard]]
        constexpr vector<T, Rows> get_col(const std::size_t col) const noexcept {
            vector<T, Rows> result{};
            for (std::size_t row = 0; row < Rows; ++row) {
                result[row] = (*this)(row, col);
            }

            return result;
        }

        [[nodiscard]]
        constexpr vector<T, Cols> at_row(const std::size_t row) const {
            vector<T, Cols> result{};
            for (std::size_t col = 0; col < Cols; ++col) {
                result[col] = at(row, col);
            }
            return result;
        }

        [[nodiscard]]
        constexpr vector<T, Rows> at_col(const std::size_t col) const {
            vector<T, Rows> result{};
            for (std::size_t row = 0; row < Rows; ++row) {
                result[row] = at(row, col);
            }

            return result;
        }

    public:
        template<std::size_t OtherCols>
        [[nodiscard]]
        constexpr matrix<T, Rows, OtherCols> multiply(const matrix<T, Cols, OtherCols> &other) const noexcept {
            matrix<T, Rows, OtherCols> result{};

            for (size_type row = 0; row < Rows; ++row) {
                for (size_type col = 0; col < OtherCols; ++col) {
                    for (size_type k = 0; k < Cols; ++k) {
                        result(row, col) += (*this)(row, k) * other(k, col);
                    }
                }
            }

            return result;
        }

        constexpr matrix &operator+=(const matrix &other) noexcept {
            for (size_type i = 0; i < element_count; ++i) {
                values_[i] += other.values_[i];
            }

            return *this;
        }

        constexpr matrix &operator-=(const matrix &other) noexcept {
            for (size_type i = 0; i < element_count; ++i) {
                values_[i] -= other.values_[i];
            }

            return *this;
        }

        template<typename ScalarT>
        constexpr matrix &operator*=(const ScalarT &scalar) noexcept requires(std::is_arithmetic_v<ScalarT>) {
            for (auto &value: values_) {
                value *= scalar;
            }

            return *this;
        }

        template<typename ScalarT>
        constexpr matrix &operator/=(const ScalarT &scalar) requires(std::is_arithmetic_v<ScalarT>) {
            if (scalar == T{}) {
                throw std::domain_error("Division by zero.");
            }

            for (auto &value: values_) {
                value /= scalar;
            }

            return *this;
        }

    public:
        [[nodiscard]]
        friend constexpr matrix operator+(matrix lhs, const matrix &rhs) noexcept {
            return lhs += rhs;
        }

        [[nodiscard]]
        friend constexpr matrix operator-(matrix lhs, const matrix &rhs) noexcept {
            return lhs -= rhs;
        }

        template<typename ScalarT>
        [[nodiscard]]
        friend constexpr matrix operator*(matrix lhs, const ScalarT &scalar) noexcept requires(std::is_arithmetic_v<
            ScalarT>) {
            return lhs *= scalar;
        }

        template<typename ScalarT>
        [[nodiscard]]
        friend constexpr matrix operator*(const ScalarT &scalar, matrix rhs) noexcept requires(std::is_arithmetic_v<
            ScalarT>) {
            return rhs *= scalar;
        }

        [[nodiscard]]
        friend constexpr vector<T, Rows> operator*(const matrix &mat, const vector<T, Cols> &vec) noexcept {
            vector<T, Rows> result{};

            for (std::size_t i = 0; i < Rows; ++i) {
                for (size_type j = 0; j < Cols; ++j) {
                    result[i] += mat(i, j) * vec[j];
                }
            }

            return result;
        }

        template<std::size_t OtherCols>
        [[nodiscard]]
        friend constexpr matrix<T, Rows, OtherCols> operator*(
            const matrix &lhs,
            const matrix<T, Cols, OtherCols> &rhs
        ) noexcept {
            return lhs.multiply(rhs);
        }

        [[nodiscard]]
        friend constexpr matrix operator/(matrix lhs, const T &scalar) {
            return lhs /= scalar;
        }

        [[nodiscard]]
        friend constexpr bool operator==(const matrix &, const matrix &) noexcept = default;

    public:
        [[nodiscard]]
        constexpr matrix<T, Cols, Rows> transpose() const noexcept {
            matrix<T, Cols, Rows> result;

            for (size_type row = 0; row < Rows; ++row) {
                for (size_type col = 0; col < Cols; ++col) {
                    result(col, row) = (*this)(row, col);
                }
            }

            return result;
        }

        [[nodiscard]]
        constexpr T determinant() const requires (Rows == Cols && std::is_floating_point_v<T>) {
            matrix temp = *this;

            T det{1};

            for (size_type col = 0; col < Rows; ++col) {
                size_type pivot_row = col;
                T pivot_abs = temp(col, col) < T{}
                                  ? -temp(col, col)
                                  : temp(col, col);

                for (size_type row = col + 1; row < Rows; ++row) {
                    const T value = temp(row, col);
                    const T value_abs = value < T{} ? -value : value;

                    if (value_abs > pivot_abs) {
                        pivot_abs = value_abs;
                        pivot_row = row;
                    }
                }

                if (pivot_abs == T{}) {
                    return T{};
                }

                if (pivot_row != col) {
                    for (size_type j = 0; j < Cols; ++j) {
                        const T value = temp(col, j);
                        temp(col, j) = temp(pivot_row, j);
                        temp(pivot_row, j) = value;
                    }

                    det = -det;
                }

                const T pivot = temp(col, col);
                det *= pivot;

                for (size_type row = col + 1; row < Rows; ++row) {
                    const T factor = temp(row, col) / pivot;

                    temp(row, col) = T{};

                    for (size_type j = col + 1; j < Cols; ++j) {
                        temp(row, j) -= factor * temp(col, j);
                    }
                }
            }

            return det;
        }

        constexpr matrix& inverse() requires (Rows == Cols && std::is_floating_point_v<T>) {
            matrix result = identity();

            for (size_type col = 0; col < Rows; ++col) {
                size_type pivot_row = col;
                T pivot_abs = absolute((*this)(col, col));

                for (size_type row = col + 1; row < Rows; ++row) {
                    const T value_abs = absolute((*this)(row, col));

                    if (value_abs > pivot_abs) {
                        pivot_abs = value_abs;
                        pivot_row = row;
                    }
                }

                if (pivot_abs == T{}) {
                    throw std::domain_error("Matrix is singular.");
                }

                if (pivot_row != col) {
                    for (size_type j = 0; j < Rows; ++j) {
                        std::swap((*this)(col, j), (*this)(pivot_row, j));
                        std::swap(result(col, j), result(pivot_row, j));
                    }
                }

                const T pivot = (*this)(col, col);

                for (size_type j = 0; j < Rows; ++j) {
                    (*this)(col, j) /= pivot;
                    result(col, j) /= pivot;
                }

                for (size_type row = 0; row < Rows; ++row) {
                    if (row == col) {
                        continue;
                    }

                    const T factor = (*this)(row, col);

                    for (size_type j = 0; j < Rows; ++j) {
                        (*this)(row, j) -= factor * (*this)(col, j);
                        result(row, j) -= factor * result(col, j);
                    }
                }
            }

            *this = result;
            return *this;
        }

        [[nodiscard]]
        constexpr matrix inversed() const requires (Rows == Cols && std::is_floating_point_v<T>) {
            matrix result = *this;
            result.inverse();
            return result;
        }

    private:
        storage_type values_;

        [[nodiscard]]
        static constexpr T absolute(T value) noexcept requires(std::is_floating_point_v<T>) {
            return value < T{} ? -value : value;
        }
    };

    template<typename T, std::size_t Rows, std::size_t Cols>
    std::ostream &operator<<(std::ostream &stream, const matrix<T, Rows, Cols> &matrix) {
        stream << "(\n";
        for (std::size_t row = 0; row < Rows; ++row) {
            stream << "\t(";
            for (std::size_t col = 0; col < Cols; ++col) {
                if (col != 0) {
                    stream << ", ";
                }

                stream << matrix(row, col);
            }
            stream << ")\n";
        }
        stream << ')';
        return stream;
    }

    using matrix1x1 = matrix<float, 1, 1>;
    using matrix1x2 = matrix<float, 1, 2>;
    using matrix1x3 = matrix<float, 1, 3>;
    using matrix1x4 = matrix<float, 1, 4>;

    using matrix2x1 = matrix<float, 2, 1>;
    using matrix2x2 = matrix<float, 2, 2>;
    using matrix2x3 = matrix<float, 2, 3>;
    using matrix2x4 = matrix<float, 2, 4>;

    using matrix3x1 = matrix<float, 3, 1>;
    using matrix3x2 = matrix<float, 3, 2>;
    using matrix3x3 = matrix<float, 3, 3>;
    using matrix3x4 = matrix<float, 3, 4>;

    using matrix4x1 = matrix<float, 4, 1>;
    using matrix4x2 = matrix<float, 4, 2>;
    using matrix4x3 = matrix<float, 4, 3>;
    using matrix4x4 = matrix<float, 4, 4>;

    using matrix1x1d = matrix<double, 1, 1>;
    using matrix1x2d = matrix<double, 1, 2>;
    using matrix1x3d = matrix<double, 1, 3>;
    using matrix1x4d = matrix<double, 1, 4>;

    using matrix2x1d = matrix<double, 2, 1>;
    using matrix2x2d = matrix<double, 2, 2>;
    using matrix2x3d = matrix<double, 2, 3>;
    using matrix2x4d = matrix<double, 2, 4>;

    using matrix3x1d = matrix<double, 3, 1>;
    using matrix3x2d = matrix<double, 3, 2>;
    using matrix3x3d = matrix<double, 3, 3>;
    using matrix3x4d = matrix<double, 3, 4>;

    using matrix4x1d = matrix<double, 4, 1>;
    using matrix4x2d = matrix<double, 4, 2>;
    using matrix4x3d = matrix<double, 4, 3>;
    using matrix4x4d = matrix<double, 4, 4>;
}
