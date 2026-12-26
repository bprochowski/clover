#pragma once

#include <Ast/BinaryExpression.hpp>
#include <Ast/Function.hpp>
#include <Ast/Identifier.hpp>
#include <Ast/Return.hpp>

#include <IR/Define.hpp>
#include <IR/Function.hpp>
#include <IR/Store.hpp>

#include <IR/Support/BasicBlockFactory.h>

#include <iostream>

ir::BinaryOperation::Kind to_bin_op_kind(BinaryExpression::Operator op)
{
    switch (op) {
    case BinaryExpression::Operator::plus:
        return ir::BinaryOperation::Kind::add;
    case BinaryExpression::Operator::minus:
        return ir::BinaryOperation::Kind::sub;
    case BinaryExpression::Operator::slash:
        return ir::BinaryOperation::Kind::div;
    case BinaryExpression::Operator::asterisk:
        return ir::BinaryOperation::Kind::mul;
    default: { // other operators are handled in different par
        std::unreachable();
    }
    }
}

class IrGenerator {
public:
    void operator()(ast::Return const& node)
    {
        current_bb_().add_instruction(ir::Return(this->operator()(node.value())));
    }

    void operator()(ast::ExpressionStatement const& node)
    {
        this->operator()(node.expression());
    }

    void operator()(FunctionBody const& node)
    {
        for (auto const& stmt : node) {
            if (current_bb_().is_terminated()) {
                ++unreachable_id_;
                auto unreach_bb = basic_block_factory_.create(std::format("unreachable.{}", unreachable_id_));
                set_current_bb_(std::move(unreach_bb));
            }
            std::visit(*this, stmt);
        }
    }
    void operator()(ast::Variable const& node)
    {
        current_bb_().add_instruction(ir::Define { node.name() });
        if (node.has_initializer()) {
            auto value = this->operator()(node.initializer());
            current_bb_().add_instruction(ir::Store { node.name(), value });
        }
    }

    void operator()(ast::If const& node)
    {
        ++if_lable_id_;
        auto condition = this->operator()(node.condition());
        auto lable_id = std::to_string(if_lable_id_);
        auto then_lable = std::format("if.then.{}", lable_id);
        auto else_lable = std::format("if.else.{}", lable_id);
        auto end_lable = std::format("if.end.{}", lable_id);

        auto then_bb = basic_block_factory_.create(then_lable);
        auto else_bb = basic_block_factory_.create(else_lable);
        auto end_bb = basic_block_factory_.create(end_lable);

        auto branching_end_id = node.else_block().size() > 0 ? else_bb.get_id() : end_bb.get_id();
        auto branching_end_lable = node.else_block().size() > 0 ? else_lable : end_lable;
        current_bb_().add_instruction(ir::Branch { condition, then_bb.get_id(), then_lable, branching_end_id, branching_end_lable });

        set_current_bb_(std::move(then_bb));
        this->operator()(node.then_block());

        if (!current_bb_().is_terminated()) {
            current_bb_().add_instruction(ir::Jump(end_bb.get_id(), end_lable));
        }

        if (node.else_block().size() > 0) {
            set_current_bb_(std::move(else_bb));

            this->operator()(node.else_block());
            if (!current_bb_().is_terminated()) {
                current_bb_().add_instruction(ir::Jump(end_bb.get_id(), end_lable));
            }
        }

        set_current_bb_(std::move(end_bb));
    }

    void operator()(ast::While const& node)
    {
        ++while_lable_id_;
        auto lable_id = std::to_string(while_lable_id_);
        auto cond_lable = std::format("while.cond.{}", lable_id);
        auto body_lable = std::format("while.body.{}", lable_id);
        auto end_lable = std::format("while.end.{}", lable_id);
        auto cond_bb = basic_block_factory_.create(cond_lable);
        auto cond_bb_id = cond_bb.get_id();

        current_bb_().add_instruction(ir::Jump { cond_bb_id, cond_lable });

        auto body_bb = basic_block_factory_.create(body_lable);
        auto end_bb = basic_block_factory_.create(end_lable);

        set_current_bb_(std::move(cond_bb));

        auto condition = this->operator()(node.condition());
        current_bb_().add_instruction(ir::Branch { condition,
            body_bb.get_id(), body_lable,
            end_bb.get_id(), end_lable });

        set_current_bb_(std::move(body_bb));

        this->operator()(node.body());

        if (!current_bb_().is_terminated()) {
            current_bb_().add_instruction(ir::Jump(cond_bb_id, cond_lable));
        }

        set_current_bb_(std::move(end_bb));
    }

    ir::Function operator()(ast::Function const& node)
    {
        auto fn_entry_bb = basic_block_factory_.create("fn_entry");
        set_current_bb_(std::move(fn_entry_bb));

        this->operator()(node.body());
        if (!current_bb_().is_terminated()) {
            current_bb_().add_instruction(ir::Return(std::nullopt));
        }

        return ir::Function(node.name(), basic_blocks_);
    }

    ir::Value operator()(Expression const& node)
    {
        return std::visit(*this, node);
    }

    ir::Value operator()(Identifier const& node)
    {
        this->bump_();
        ir::VirtualVar dst { std::to_string(this->virtual_var_id_) };
        current_bb_().add_instruction(ir::Load { dst, node.name() });
        return dst;
    }

    ir::Value operator()(Integer const& node)
    {
        return ir::Constant { node.value() };
    }

    ir::Value operator()(BinaryExpression const& node)
    {
        if (node.op() == BinaryExpression::Operator::assign) {
            auto rhs = this->operator()(node.rhs());
            current_bb_().add_instruction(ir::Store { std::get<Identifier>(node.lhs()).name(), rhs });
            return rhs;
        }

        auto lhs = this->operator()(node.lhs());
        auto rhs = this->operator()(node.rhs());
        this->bump_();
        ir::VirtualVar dst { std::to_string(this->virtual_var_id_) };
        current_bb_().add_instruction(ir::BinaryOperation { to_bin_op_kind(node.op()), dst, lhs, rhs });
        return dst;
    }

private:
    void set_current_bb_(ir::BasicBlock&& bb)
    {
        basic_blocks_.push_back(std::move(bb));
        current_bb_id_ = basic_blocks_.size() - 1;
    }

    int current_bb_id_ = -1;
    int virtual_var_id_ = -1;
    int if_lable_id_ = -1;
    int while_lable_id_ = -1;
    int unreachable_id_ = -1;
    void bump_() { ++virtual_var_id_; }
    ir::BasicBlock& current_bb_() { return basic_blocks_[current_bb_id_]; }

    BasicBlockFactory basic_block_factory_;
    std::vector<ir::BasicBlock> basic_blocks_;
};