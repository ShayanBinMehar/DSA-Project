#include "DatasetGenerator.h"

#include <algorithm>
#include <fstream>
#include <random>
#include <sstream>
#include <stdexcept>

namespace dsa_lab {

std::vector<int> DatasetGenerator::generate(
    std::size_t size,
    DatasetType type,
    int min_value,
    int max_value,
    double partial_sorted_ratio,
    std::size_t duplicate_pool_size) {
    if (min_value > max_value) {
        throw std::invalid_argument("min_value must be <= max_value");
    }
    if (size == 0) {
        return {};
    }

    std::vector<int> data(size);
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> distribution(min_value, max_value);

    switch (type) {
        case DatasetType::Random: {
            for (auto& value : data) {
                value = distribution(rng);
            }
            break;
        }
        case DatasetType::Sorted: {
            int current = min_value;
            const int step = std::max(1, (max_value - min_value) / static_cast<int>(size));
            for (auto& value : data) {
                value = current;
                current = std::min(max_value, current + step);
            }
            break;
        }
        case DatasetType::ReverseSorted: {
            data = generate(size, DatasetType::Sorted, min_value, max_value);
            std::reverse(data.begin(), data.end());
            break;
        }
        case DatasetType::NearlySorted: {
            data = generate(size, DatasetType::Sorted, min_value, max_value);
            const std::size_t perturbations =
                static_cast<std::size_t>(std::max(1.0, (1.0 - partial_sorted_ratio) * static_cast<double>(size)));
            std::uniform_int_distribution<std::size_t> index_dist(0, size - 1);
            for (std::size_t i = 0; i < perturbations; ++i) {
                const std::size_t a = index_dist(rng);
                const std::size_t b = index_dist(rng);
                std::swap(data[a], data[b]);
            }
            break;
        }
        case DatasetType::DuplicateHeavy: {
            const std::size_t pool_size = std::max<std::size_t>(2, duplicate_pool_size);
            std::vector<int> pool(pool_size);
            for (auto& value : pool) {
                value = distribution(rng);
            }
            std::uniform_int_distribution<std::size_t> pool_dist(0, pool_size - 1);
            for (auto& value : data) {
                value = pool[pool_dist(rng)];
            }
            break;
        }
    }

    return data;
}

std::string DatasetGenerator::toString(DatasetType type) {
    switch (type) {
        case DatasetType::Random:
            return "Random";
        case DatasetType::NearlySorted:
            return "NearlySorted";
        case DatasetType::ReverseSorted:
            return "ReverseSorted";
        case DatasetType::DuplicateHeavy:
            return "DuplicateHeavy";
        case DatasetType::Sorted:
            return "Sorted";
        default:
            return "Unknown";
    }
}

bool DatasetGenerator::saveToFile(const std::vector<int>& data, const std::string& file_path) {
    std::ofstream out(file_path);
    if (!out) {
        return false;
    }
    for (std::size_t i = 0; i < data.size(); ++i) {
        out << data[i];
        if (i + 1 != data.size()) {
            out << ",";
        }
    }
    out << '\n';
    return true;
}

std::vector<int> DatasetGenerator::loadFromFile(const std::string& file_path) {
    std::ifstream in(file_path);
    if (!in) {
        throw std::runtime_error("unable to open dataset file: " + file_path);
    }

    std::vector<int> data;
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string token;
        while (std::getline(ss, token, ',')) {
            if (!token.empty()) {
                data.push_back(std::stoi(token));
            }
        }
    }
    return data;
}

}  // namespace dsa_lab
