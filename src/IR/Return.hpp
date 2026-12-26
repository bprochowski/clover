#pragma once

#include "Value.hpp"
#include <optional>

namespace ir {
class Return {
public:
    Return(std::optional<Value> const& value)
        : value_(value)
    {
    }

    bool has_value() const
    {
        return value_.has_value();
    }

    std::optional<Value> value() const
    {
        return value_;
    }

private:
    std::optional<Value> value_;
};
}