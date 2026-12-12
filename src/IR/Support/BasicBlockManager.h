#pragma once

#include <IR/BasicBlock.hpp>

class BasicBlockManager {
public:
    uint16_t create(std::string_view const lable)
    {
        basic_blocks_.emplace_back(id_, lable);
        ++id_;
        return id_ - 1;
    }

    ir::BasicBlock& get(uint16_t const id)
    {
        return basic_blocks_[id];
    }

    std::vector<ir::BasicBlock> get_blocks()
    {
        return basic_blocks_;
    }

private:
    uint16_t id_ { 0 };
    std::vector<ir::BasicBlock> basic_blocks_;
};