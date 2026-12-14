#pragma once
#include "object_id.h"

namespace geometrykernel::core {
    class object {
    public:
        using id_type = object_id;

        virtual ~object() = default;

        [[nodiscard]]
        id_type id() const noexcept {
            return id_;
        }

        object(const object&) = delete;
        object& operator=(const object&) = delete;

        object(object&&) = delete;
        object& operator=(object&&) = delete;

    protected:
        explicit object(const id_type id)
            : id_(id)
        {
        }

    private:
        const id_type id_;
    };
}
