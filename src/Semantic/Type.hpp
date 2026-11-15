#pragma once

#include <string_view>
#include <utility>

enum class Type {
    unit,
    integer,
    boolean,
    recursive_error
};

constexpr std::string_view to_string(Type const type)
{
    switch (type) {
    case Type::unit:
        return "unit";
    case Type::integer:
        return "integer";
    case Type::boolean:
        return "boolean";
    case Type::recursive_error:
        return "<error>";
    }
    std::unreachable();
}
