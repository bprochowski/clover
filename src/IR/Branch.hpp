#pragma once

#include "Value.hpp"

namespace ir {
struct Branch {
    Value condition;
    uint16_t then_id;
    std::string then_;
    uint16_t else_id;
    std::string else_;
};
}