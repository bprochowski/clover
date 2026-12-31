#pragma once

#include <cstdint>
#include <ranges>
#include <unordered_set>
#include <vector>

namespace ir::analysis {
class Rpo {
public:
    Rpo(std::vector<std::vector<uint16_t>> const& sucessors)
        : sucessors_(sucessors)
    {
        calculate_(0);
        result_ = result_ | std::ranges::views::reverse | std::ranges::to<std::vector>();
    }

    std::vector<uint16_t> get() const
    {
        return result_;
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
}
