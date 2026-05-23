#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "DatasetGenerator.h"
#include "SortingAlgorithms.h"

namespace dsa_lab {

class Visualizer;

enum class ContainerType {
    CustomDynamicArray = 1,
    CustomDoublyLinkedList,
    StdVector,
    StdList,
    StdDeque
};

struct BenchmarkRecord {
    AlgorithmType algorithm = AlgorithmType::Bubble;
    DatasetType dataset = DatasetType::Random;
    ContainerType container = ContainerType::StdVector;
    std::size_t size = 0;
    SortMetrics metrics{};
    bool success = true;
    std::string note;
};

class BenchmarkEngine {
public:
    explicit BenchmarkEngine(std::size_t trials = 3);

    BenchmarkRecord runSingle(
        AlgorithmType algorithm,
        DatasetType dataset,
        ContainerType container,
        std::size_t size,
        bool visualize = false,
        Visualizer* visualizer = nullptr) const;

    std::vector<BenchmarkRecord> runMatrix(
        const std::vector<AlgorithmType>& algorithms,
        const std::vector<DatasetType>& datasets,
        const std::vector<ContainerType>& containers,
        const std::vector<std::size_t>& sizes,
        bool parallel = false) const;

    static void printTable(const std::vector<BenchmarkRecord>& records);

    static bool exportCsv(const std::vector<BenchmarkRecord>& records, const std::string& file_path);
    static bool exportTxt(const std::vector<BenchmarkRecord>& records, const std::string& file_path);
    static bool exportJson(const std::vector<BenchmarkRecord>& records, const std::string& file_path);

    static std::string containerToString(ContainerType type);

private:
    std::size_t trials_;
};

}  // namespace dsa_lab
