#pragma once

#include <IR/Function.hpp>

#include <format>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace ir::analysis {
struct BasicBlockCtx {
    uint16_t id;
    std::string lable;
};

class Rpo {
public:
    Rpo(std::vector<std::vector<uint16_t>> const& sucessors)
        : sucessors_(sucessors)
    {
    }

    std::vector<uint16_t> calculate()
    {
        calculate_(0);
        return result_ | std::ranges::views::reverse | std::ranges::to<std::vector>();
    }

private:
    void calculate_(uint16_t bb_index)
    {
        visited_.insert(bb_index);
        for (auto const bb_idx : sucessors_[bb_index]) {
            if (visited_.contains(bb_idx)) {
                continue;
            }

            calculate_(bb_idx);
        }

        result_.push_back(bb_index);
    }

    std::vector<std::vector<uint16_t>> sucessors_;
    std::unordered_set<uint16_t> visited_;
    std::vector<uint16_t> result_;
};

class Cfg {
public:
    Cfg(ir::Function const& fn)
    {
        successors_.resize(fn.body().size());
        predecessors_.resize(fn.body().size());
        build_ref_map_(fn);
        build_cfg_(fn);
    }

    void print()
    {
        for (uint16_t i = 0; i < bb_ref_.size(); ++i) {
            std::string succ = std::format("{}", successors_[i]);
            std::string pred = std::format("{}", predecessors_[i]);
            std::string res = std::format("{} | {} | {} | {} | {}",
                bb_ref_[i], i, bb_lable_[i], succ, pred);
            std::cout << res << std::endl;
        }
    }

    std::vector<uint16_t> rpo()
    {
        return Rpo { successors_ }.calculate();
    }

private:
    void build_ref_map_(ir::Function const& fn)
    {
        auto const& basic_blocks = fn.body();
        for (uint16_t i = 0; i < fn.body().size(); ++i) {
            auto id = basic_blocks[i].get_id();
            bb_ref_[id] = i;
            bb_lable_.push_back(basic_blocks[i].get_lable());
        }
    }

    void build_cfg_(ir::Function const& fn)
    {
        auto const& basic_blocks = fn.body();
        for (uint16_t i = 0; i < fn.body().size(); ++i) {
            auto const& terminator = basic_blocks[i].get_instructions().back();
            if (auto const* jump = std::get_if<ir::Jump>(&terminator)) {
                add_egde_(i, bb_ref_.at(jump->id()));
                continue;
            }

            if (auto const* branch = std::get_if<ir::Branch>(&terminator)) {
                add_egde_(i, bb_ref_.at(branch->then_id));
                add_egde_(i, bb_ref_.at(branch->else_id));
            }
        }
    }

    void add_egde_(uint16_t from, uint16_t to)
    {
        successors_[from].push_back(to);
        predecessors_[to].push_back(from);
    }

    std::unordered_map<uint16_t, uint16_t> bb_ref_;
    std::vector<std::string> bb_lable_;
    std::vector<std::vector<uint16_t>> successors_;
    std::vector<std::vector<uint16_t>> predecessors_;
};
}