#pragma once

#include <variant>
#include <vector>

#include "BinaryOperation.hpp"
#include "Branch.hpp"
#include "Define.hpp"
#include "Jump.hpp"
#include "Load.hpp"
#include "Return.hpp"
#include "Store.hpp"

namespace ir {
using Instruction = std::variant<BinaryOperation, Load, Return, Store, Define, Branch, Jump>;
class BasicBlock {
public:
    BasicBlock(uint16_t const id, std::string_view const lable)
        : id_(id)
        , lable_(lable)
    {
    }

    std::string get_lable() const
    {
        return lable_;
    }

    uint16_t get_id() const
    {
        return id_;
    }

    std::vector<Instruction> const& get_instructions() const
    {
        return instructions_;
    };

    void add_instruction(Instruction const& instruction)
    {
        instructions_.push_back(instruction);
    }

    bool is_terminated() const
    {
        return !instructions_.empty()
            && (std::holds_alternative<Return>(instructions_.back())
                || std::holds_alternative<Branch>(instructions_.back())
                || std::holds_alternative<Jump>(instructions_.back()));
    }

private:
    uint16_t id_;
    std::string lable_;
    std::vector<Instruction> instructions_;
};
}