#pragma once

#include <optional>
#include <type_traits>
#include <utility>
#include <variant>

#include "error.h"

namespace geometrykernel::core {
    template<typename T>
    class result {
    public:
        using value_type = T;
        using error_type = error;

        result(const T &value) : data_(value) {
        }

        result(T &&value) noexcept(std::is_nothrow_move_constructible_v<T>) : data_(std::move(value)) {
        }

        result(const error &err) : data_(err) {
        }

        result(error &&err) noexcept : data_(std::move(err)) {
        }

        [[nodiscard]]
        bool has_value() const noexcept {
            return std::holds_alternative<T>(data_);
        }

        [[nodiscard]]
        bool has_error() const noexcept {
            return std::holds_alternative<error>(data_);
        }

        explicit operator bool() const noexcept {
            return has_value();
        }

        T &value() & {
            return std::get<T>(data_);
        }

        const T &value() const & {
            return std::get<T>(data_);
        }

        T &&value() && {
            return std::move(std::get<T>(data_));
        }

        error &error_value() & {
            return std::get<error>(data_);
        }

        const error &error_value() const & {
            return std::get<error>(data_);
        }

    private:
        std::variant<T, error> data_;
    };

    template<>
    class result<void> {
    public:
        using value_type = void;
        using error_type = error;

        result() noexcept = default;

        explicit result(const error &err) : error_(err) {
        }

        explicit result(error &&err) noexcept : error_(std::move(err)) {
        }

        [[nodiscard]]
        bool has_value() const noexcept {
            return !error_.has_value();
        }

        [[nodiscard]]
        bool has_error() const noexcept {
            return error_.has_value();
        }

        explicit operator bool() const noexcept {
            return has_value();
        }

        void value() const {
            if (error_) {
                throw std::bad_optional_access{};
            }
        }

        error &error_value() & {
            return error_.value();
        }

        const error &error_value() const & {
            return error_.value();
        }

    private:
        std::optional<error> error_;
    };
}
