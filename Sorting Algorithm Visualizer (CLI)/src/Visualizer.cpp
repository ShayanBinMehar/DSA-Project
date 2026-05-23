#include "Visualizer.h"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>

namespace dsa_lab {

Visualizer::Visualizer() : config_{} {}

Visualizer::Visualizer(const Config& config) : config_(config) {}

void Visualizer::clearScreen() const {
    std::cout << "\x1B[2J\x1B[H";
}

void Visualizer::printBanner() const {
    std::cout << color("1;36", "==============================================\n");
    std::cout << color("1;36", "   Sorting Algorithm Visualizer & Benchmarker \n");
    std::cout << color("1;36", "==============================================\n");
}

void Visualizer::renderSortingState(
    const std::vector<int>& data,
    const std::string& stage,
    std::size_t index_a,
    std::size_t index_b,
    int recursion_depth,
    const SortMetrics& metrics) const {
    clearScreen();
    printBanner();

    std::cout << color("1;33", "Stage: ") << stage << '\n';
    std::cout << color("1;33", "Recursion Depth: ") << recursion_depth << '\n';
    renderMetrics(metrics);

    if (data.empty()) {
        std::cout << "No data to display.\n";
        return;
    }

    const std::size_t shown = std::min(config_.max_display_values, data.size());
    const int max_value = *std::max_element(data.begin(), data.end());
    std::cout << "\nData view (" << shown << "/" << data.size() << " values):\n";
    for (std::size_t i = 0; i < shown; ++i) {
        std::ostringstream line;
        line << std::setw(4) << i << " | " << std::setw(8) << data[i] << " ";
        if (config_.show_bars) {
            line << barForValue(data[i], std::max(1, max_value));
        }

        std::string output = line.str();
        if (i == index_a || i == index_b) {
            output = color("1;31", output + "  <active>");
        }
        std::cout << output << '\n';
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(config_.frame_delay_ms));
}

void Visualizer::renderProgress(double ratio, const std::string& label) const {
    const std::size_t width = 32;
    const std::size_t filled = static_cast<std::size_t>(ratio * static_cast<double>(width));
    std::cout << label << " [";
    for (std::size_t i = 0; i < width; ++i) {
        std::cout << (i < filled ? "#" : "-");
    }
    std::cout << "] " << std::fixed << std::setprecision(1) << (ratio * 100.0) << "%\n";
}

void Visualizer::renderMetrics(const SortMetrics& metrics) const {
    std::cout << color("1;32", "\nLive Metrics\n");
    std::cout << "Comparisons    : " << metrics.comparisons << '\n';
    std::cout << "Swaps/Shifts   : " << metrics.swaps << '\n';
    std::cout << "Recursion Calls: " << metrics.recursion_calls << '\n';
    std::cout << "Max Depth      : " << metrics.max_recursion_depth << '\n';
    std::cout << "Elapsed (us)   : " << metrics.elapsed_microseconds << '\n';
    std::cout << "Memory (bytes) : " << metrics.memory_bytes_estimate << '\n';
}

std::string Visualizer::color(const std::string& code, const std::string& text) const {
    if (!config_.use_color) {
        return text;
    }
    return "\x1B[" + code + "m" + text + "\x1B[0m";
}

std::string Visualizer::barForValue(int value, int max_value) const {
    const double ratio = static_cast<double>(std::max(0, value)) / static_cast<double>(std::max(1, max_value));
    const std::size_t count = static_cast<std::size_t>(ratio * static_cast<double>(config_.bar_width));
    return std::string(count, '#');
}

}  // namespace dsa_lab
