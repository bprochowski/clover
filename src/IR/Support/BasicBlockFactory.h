#pragma once

#include <IR/BasicBlock.hpp>

class BasicBlockFactory {
public:
    ir::BasicBlock create(std::string_view const lable)
    {
        auto tmp = ir::BasicBlock(id_, lable);
        ++id_;
        return std::move(tmp);
    }

private:
    uint16_t id_ { 0 };
};