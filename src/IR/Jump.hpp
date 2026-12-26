#pragma once

#include <string>
#include <string_view>

namespace ir {
class Jump {
public:
    Jump(uint16_t const id, std::string_view const lable)
        : id_(id)
        , lable_(lable)
    {
    }

    std::string lable() const
    {
        return lable_;
    }

    uint16_t id() const
    {
        return id_;
    }

private:
    uint16_t id_;
    std::string lable_;
};
}