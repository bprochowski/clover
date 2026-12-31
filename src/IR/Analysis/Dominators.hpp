#pragma once

#include <IR/Analysis/Rpo.hpp>

#include <compare>
#include <ranges>

namespace ir::analysis {
class Dominators {
public:
    Dominators(ir::analysis::Rpo const& rpo, std::vector<std::vector<uint16_t>> const& predecessors)
        : rpo_(rpo.get())
        , pred_(predecessors)
        , immediate_dominator_(pred_.size(), -1)
    {
        immediate_dominator_[0] = 0;
        rpo_numbers_();
        calculate_();
    }

    std::vector<int16_t> get() const
    {
        return immediate_dominator_;
    }

private:
    void rpo_numbers_()
    {
        std::vector<int16_t> tmp_rpo_num_(pred_.size(), -1);

        for (uint16_t i = 0; i < rpo_.size(); ++i) {
            tmp_rpo_num_[rpo_[i]] = i;
        }

        rpo_num_ = tmp_rpo_num_;
    }

    int16_t intersect_(int16_t a, int16_t b) const
    {
        while (a != b) {
            auto result = rpo_num_[a] <=> rpo_num_[b];
            if (result > 0) {
                a = immediate_dominator_[a];
            } else if (result < 0) {
                b = immediate_dominator_[b];
            }
        }

        return a;
    }

    void calculate_()
    {
        bool changed = true;
        while (changed) {
            changed = false;
            for (auto const block : rpo_ | std::views::drop(1)) {
                std::optional<int16_t> candidate = std::nullopt;

                for (auto const predecessor_of_block : pred_[block]) {
                    if (immediate_dominator_[predecessor_of_block] == -1) {
                        continue;
                    }

                    if (!candidate.has_value()) {
                        candidate = predecessor_of_block;
                    } else {
                        candidate = intersect_(predecessor_of_block, candidate.value());
                    }
                }

                if (immediate_dominator_[block] != candidate.value()) {
                    changed = true;
                }

                immediate_dominator_[block] = candidate.value();
            }
        }
    }

    std::vector<uint16_t> rpo_;
    std::vector<std::vector<uint16_t>> pred_;

    std::vector<int16_t> rpo_num_;
    std::vector<int16_t> immediate_dominator_;
};
}