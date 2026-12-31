#pragma once

#include <IR/Function.hpp>

#include <format>
#include <iostream>
#include <unordered_map>
#include <vector>

namespace ir::analysis {
struct BasicBlockCtx {
    uint16_t id;
    std::string lable;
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
        for (uint16_t i = 0; i < successors_.size(); ++i) {
            std::string succ = std::format("{}", successors_[i]);
            std::string pred = std::format("{}", predecessors_[i]);
            std::string res = std::format("{} | {} | {} | {}",
                i, bb_lable_[i], succ, pred);
            std::cout << res << std::endl;
        }
    }

    std::vector<std::vector<uint16_t>> const& successors() const
    {
        return successors_;
    }

    std::vector<std::vector<uint16_t>> const& predecessors() const
    {
        return predecessors_;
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