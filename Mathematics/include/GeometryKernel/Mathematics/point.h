#pragma once
#include <array>
#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <type_traits>

#include "vector.h"

namespace geometrykernel::mathematics {
    template<typename T, std::size_t N>
    class point {
        static_assert(N > 0, "Point dimension must be greater than zero.");
        static_assert(std::is_arithmetic_v<T>, "Point elements must be arithmetic types.");

    public:
        using value_type = T;
        using size_type = std::size_t;
        using storage_type = std::array<T, N>;
        using vector_type = vector<T, N>;

        static constexpr size_type dimension = N;

    public:
        constexpr point() noexcept = default;

        constexpr explicit point(const T &value) noexcept {
            values_.fill(value);
        }

        constexpr point(std::initializer_list<T> values) {
            if (values.size() != N) {
                throw std::invalid_argument("Initializer list size does not match point dimension.");
            }
            std::copy(values.begin(), values.end(), values_.begin());
        }

        constexpr explicit point(const storage_type &values) noexcept : values_(values) {
        }

    public:
        [[nodiscard]]
        constexpr size_type size() const noexcept {
            return N;
        }

        [[nodiscard]]
        constexpr T *data() noexcept {
            return values_.data();
        }

        [[nodiscard]]
        constexpr const T *data() const noexcept {
            return values_.data();
        }

        [[nodiscard]]
        constexpr T &operator[](size_type index) noexcept {
            return values_[index];
        }

        [[nodiscard]]
        constexpr const T &operator[](size_type index) const noexcept {
            return values_[index];
        }

        [[nodiscard]]
        constexpr T &at(size_type index) {
            return values_.at(index);
        }

        [[nodiscard]]
        constexpr const T &at(size_type index) const {
            return values_.at(index);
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
        constexpr point &operator+=(const vector_type &displacement) noexcept {
            for (size_type i = 0; i < N; ++i) {
                values_[i] += displacement[i];
            }

            return *this;
        }

        constexpr point &operator-=(const vector_type &displacement) noexcept {
            for (size_type i = 0; i < N; ++i) {
                values_[i] -= displacement[i];
            }

            return *this;
        }

    public:
        [[nodiscard]]
        friend constexpr point operator+(point position, const vector_type &displacement) noexcept {
            return position += displacement;
        }

        [[nodiscard]]
        friend constexpr point operator+(const vector_type &displacement, point position) noexcept {
            return position += displacement;
        }

        [[nodiscard]]
        friend constexpr point operator-(point position, const vector_type &displacement) noexcept {
            return position -= displacement;
        }

        [[nodiscard]]
        friend constexpr vector_type operator-(const point &lhs, const point &rhs) noexcept {
            vector_type result;

            for (size_type i = 0; i < N; ++i) {
                result[i] = lhs.values_[i] - rhs.values_[i];
            }

            return result;
        }

        [[nodiscard]]
        friend constexpr bool operator==(const point &, const point &) noexcept = default;

    private:
        storage_type values_;
    };

    template<typename T, std::size_t N>
    std::ostream &operator<<(std::ostream &stream, const point<T, N> &value) {
        stream << '(';

        for (std::size_t i = 0; i < N; ++i) {
            if (i != 0) {
                stream << ", ";
            }

            stream << value[i];
        }

        return stream << ')';
    }
}
