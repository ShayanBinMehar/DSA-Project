#include "Benchmark.h"

#include <deque>
#include <algorithm>
#include <fstream>
#include <future>
#include <iomanip>
#include <iostream>
#include <list>
#include <sstream>

#include "DoublyLinkedList.h"
#include "DynamicArray.h"
#include "Visualizer.h"

namespace dsa_lab {

namespace {

SortMetrics averageMetrics(const std::vector<SortMetrics>& metrics_list) {
    SortMetrics average{};
    if (metrics_list.empty()) {
        return average;
    }
    for (const auto& metrics : metrics_list) {
        average.comparisons += metrics.comparisons;
        average.swaps += metrics.swaps;
        average.recursion_calls += metrics.recursion_calls;
        average.max_recursion_depth += metrics.max_recursion_depth;
        average.elapsed_microseconds += metrics.elapsed_microseconds;
        average.memory_bytes_estimate += metrics.memory_bytes_estimate;
    }
    const std::uint64_t count = static_cast<std::uint64_t>(metrics_list.size());
    average.comparisons /= count;
    average.swaps /= count;
    average.recursion_calls /= count;
    average.max_recursion_depth /= count;
    average.elapsed_microseconds /= count;
    average.memory_bytes_estimate /= count;
    return average;
}

template <typename Container>
void fillRandomAccessContainer(Container& container, const std::vector<int>& source) {
    for (const int value : source) {
        container.push_back(value);
    }
}

}  // namespace

BenchmarkEngine::BenchmarkEngine(std::size_t trials) : trials_(std::max<std::size_t>(1, trials)) {}

BenchmarkRecord BenchmarkEngine::runSingle(
    AlgorithmType algorithm,
    DatasetType dataset,
    ContainerType container,
    std::size_t size,
    bool visualize,
    Visualizer* visualizer) const {
    BenchmarkRecord record{};
    record.algorithm = algorithm;
    record.dataset = dataset;
    record.container = container;
    record.size = size;

    std::vector<SortMetrics> trial_metrics;
    trial_metrics.reserve(trials_);

    for (std::size_t t = 0; t < trials_; ++t) {
        const auto base_data = DatasetGenerator::generate(size, dataset);
        SortMetrics metrics{};

        SortObserver observer = nullptr;
        if (visualize && visualizer) {
            observer = [visualizer](const std::vector<int>& snapshot, const std::string& stage, std::size_t a,
                                    std::size_t b, int depth, const SortMetrics& live_metrics) {
                visualizer->renderSortingState(snapshot, stage, a, b, depth, live_metrics);
            };
        }

        try {
            switch (container) {
                case ContainerType::CustomDynamicArray: {
                    DynamicArray<int> data;
                    data.reserve(base_data.size());
                    fillRandomAccessContainer(data, base_data);
                    SortingAlgorithms::runRandomAccess(data, algorithm, metrics, observer, visualize);
                    break;
                }
                case ContainerType::StdVector: {
                    std::vector<int> data = base_data;
                    SortingAlgorithms::runRandomAccess(data, algorithm, metrics, observer, visualize);
                    break;
                }
                case ContainerType::StdDeque: {
                    std::deque<int> data(base_data.begin(), base_data.end());
                    SortingAlgorithms::runRandomAccess(data, algorithm, metrics, observer, visualize);
                    break;
                }
                case ContainerType::StdList: {
                    if (algorithm != AlgorithmType::Insertion) {
                        record.success = false;
                        record.note = "std::list path supports Insertion only (non-random-access).";
                        return record;
                    }
                    std::list<int> data(base_data.begin(), base_data.end());
                    SortingAlgorithms::runLinkedInsertion(data, metrics, observer, visualize);
                    break;
                }
                case ContainerType::CustomDoublyLinkedList: {
                    if (algorithm != AlgorithmType::Insertion) {
                        record.success = false;
                        record.note =
                            "Custom DoublyLinkedList path supports Insertion only (non-random-access).";
                        return record;
                    }
                    DoublyLinkedList<int> data;
                    for (const int value : base_data) {
                        data.push_back(value);
                    }
                    SortingAlgorithms::runLinkedInsertion(data, metrics, observer, visualize);
                    break;
                }
                default:
                    throw std::invalid_argument("Unknown container type");
            }
        } catch (const std::exception& ex) {
            record.success = false;
            record.note = ex.what();
            return record;
        }

        trial_metrics.push_back(metrics);
    }

    record.metrics = averageMetrics(trial_metrics);
    return record;
}

std::vector<BenchmarkRecord> BenchmarkEngine::runMatrix(
    const std::vector<AlgorithmType>& algorithms,
    const std::vector<DatasetType>& datasets,
    const std::vector<ContainerType>& containers,
    const std::vector<std::size_t>& sizes,
    bool parallel) const {
    std::vector<BenchmarkRecord> results;

    if (!parallel) {
        for (const auto algorithm : algorithms) {
            for (const auto dataset : datasets) {
                for (const auto container : containers) {
                    for (const auto size : sizes) {
                        results.push_back(runSingle(algorithm, dataset, container, size, false, nullptr));
                    }
                }
            }
        }
        return results;
    }

    std::vector<std::future<BenchmarkRecord>> futures;
    for (const auto algorithm : algorithms) {
        for (const auto dataset : datasets) {
            for (const auto container : containers) {
                for (const auto size : sizes) {
                    futures.push_back(std::async(std::launch::async, [=]() {
                        return runSingle(algorithm, dataset, container, size, false, nullptr);
                    }));
                }
            }
        }
    }
    results.reserve(futures.size());
    for (auto& future : futures) {
        results.push_back(future.get());
    }
    return results;
}

void BenchmarkEngine::printTable(const std::vector<BenchmarkRecord>& records) {
    if (records.empty()) {
        std::cout << "No benchmark records available.\n";
        return;
    }
    std::cout << "\n"
              << std::left << std::setw(10) << "Algo" << std::setw(14) << "Dataset" << std::setw(16) << "Container"
              << std::setw(10) << "Size" << std::setw(14) << "Time(us)" << std::setw(14) << "Compare"
              << std::setw(12) << "Swaps" << std::setw(10) << "Depth" << '\n';
    std::cout << std::string(100, '-') << '\n';

    for (const auto& row : records) {
        if (!row.success) {
            std::cout << std::left << std::setw(10) << SortingAlgorithms::toString(row.algorithm) << std::setw(14)
                      << DatasetGenerator::toString(row.dataset) << std::setw(16) << containerToString(row.container)
                      << std::setw(10) << row.size << "FAILED: " << row.note << '\n';
            continue;
        }
        std::cout << std::left << std::setw(10) << SortingAlgorithms::toString(row.algorithm) << std::setw(14)
                  << DatasetGenerator::toString(row.dataset) << std::setw(16) << containerToString(row.container)
                  << std::setw(10) << row.size << std::setw(14) << row.metrics.elapsed_microseconds << std::setw(14)
                  << row.metrics.comparisons << std::setw(12) << row.metrics.swaps << std::setw(10)
                  << row.metrics.max_recursion_depth << '\n';
    }
}

bool BenchmarkEngine::exportCsv(const std::vector<BenchmarkRecord>& records, const std::string& file_path) {
    std::ofstream out(file_path);
    if (!out) {
        return false;
    }
    out << "algorithm,dataset,container,size,success,time_us,comparisons,swaps,recursion_calls,max_depth,memory_bytes,"
           "note\n";
    for (const auto& row : records) {
        out << SortingAlgorithms::toString(row.algorithm) << ',' << DatasetGenerator::toString(row.dataset) << ','
            << containerToString(row.container) << ',' << row.size << ',' << (row.success ? "true" : "false") << ','
            << row.metrics.elapsed_microseconds << ',' << row.metrics.comparisons << ',' << row.metrics.swaps << ','
            << row.metrics.recursion_calls << ',' << row.metrics.max_recursion_depth << ','
            << row.metrics.memory_bytes_estimate << ',' << '"' << row.note << '"' << '\n';
    }
    return true;
}

bool BenchmarkEngine::exportTxt(const std::vector<BenchmarkRecord>& records, const std::string& file_path) {
    std::ofstream out(file_path);
    if (!out) {
        return false;
    }
    std::ostringstream buffer;
    std::streambuf* old_cout = std::cout.rdbuf(buffer.rdbuf());
    printTable(records);
    std::cout.rdbuf(old_cout);
    out << "Sorting Algorithm Visualizer & Benchmarking Suite\n";
    out << "================================================\n";
    out << buffer.str();
    return true;
}

bool BenchmarkEngine::exportJson(const std::vector<BenchmarkRecord>& records, const std::string& file_path) {
    std::ofstream out(file_path);
    if (!out) {
        return false;
    }
    out << "[\n";
    for (std::size_t i = 0; i < records.size(); ++i) {
        const auto& row = records[i];
        out << "  {\n";
        out << "    \"algorithm\": \"" << SortingAlgorithms::toString(row.algorithm) << "\",\n";
        out << "    \"dataset\": \"" << DatasetGenerator::toString(row.dataset) << "\",\n";
        out << "    \"container\": \"" << containerToString(row.container) << "\",\n";
        out << "    \"size\": " << row.size << ",\n";
        out << "    \"success\": " << (row.success ? "true" : "false") << ",\n";
        out << "    \"time_us\": " << row.metrics.elapsed_microseconds << ",\n";
        out << "    \"comparisons\": " << row.metrics.comparisons << ",\n";
        out << "    \"swaps\": " << row.metrics.swaps << ",\n";
        out << "    \"recursion_calls\": " << row.metrics.recursion_calls << ",\n";
        out << "    \"max_depth\": " << row.metrics.max_recursion_depth << ",\n";
        out << "    \"memory_bytes\": " << row.metrics.memory_bytes_estimate << ",\n";
        out << "    \"note\": \"" << row.note << "\"\n";
        out << "  }" << (i + 1 == records.size() ? "\n" : ",\n");
    }
    out << "]\n";
    return true;
}

std::string BenchmarkEngine::containerToString(ContainerType type) {
    switch (type) {
        case ContainerType::CustomDynamicArray:
            return "CustomArray";
        case ContainerType::CustomDoublyLinkedList:
            return "CustomDList";
        case ContainerType::StdVector:
            return "std::vector";
        case ContainerType::StdList:
            return "std::list";
        case ContainerType::StdDeque:
            return "std::deque";
        default:
            return "Unknown";
    }
}

}  // namespace dsa_lab
