#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "SortingAlgorithms.h"

namespace dsa_lab {

class Visualizer {
public:
    struct Config {
        bool use_color = true;
        bool show_bars = true;
        int frame_delay_ms = 30;
        std::size_t max_display_values = 60;
        std::size_t bar_width = 40;
    };

    Visualizer();
    explicit Visualizer(const Config& config);

    void clearScreen() const;
    void printBanner() const;
    void renderSortingState(
        const std::vector<int>& data,
        const std::string& stage,
        std::size_t index_a,
        std::size_t index_b,
        int recursion_depth,
        const SortMetrics& metrics) const;

    void renderProgress(double ratio, const std::string& label) const;
    void renderMetrics(const SortMetrics& metrics) const;

private:
    std::string color(const std::string& code, const std::string& text) const;
    std::string barForValue(int value, int max_value) const;

    Config config_;
};

}  // namespace dsa_lab
