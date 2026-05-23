#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace dsa_lab {

enum class DatasetType {
    Random = 1,
    NearlySorted,
    ReverseSorted,
    DuplicateHeavy,
    Sorted
};

class DatasetGenerator {
public:
    static std::vector<int> generate(
        std::size_t size,
        DatasetType type,
        int min_value = 0,
        int max_value = 100000,
        double partial_sorted_ratio = 0.85,
        std::size_t duplicate_pool_size = 16);

    static std::string toString(DatasetType type);

    static bool saveToFile(const std::vector<int>& data, const std::string& file_path);
    static std::vector<int> loadFromFile(const std::string& file_path);
};

}  // namespace dsa_lab
