#include <filesystem>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "Benchmark.h"
#include "DatasetGenerator.h"
#include "SortingAlgorithms.h"
#include "Visualizer.h"

namespace fs = std::filesystem;
using namespace dsa_lab;

namespace {

int readInt(const std::string& prompt, int min_value, int max_value) {
    while (true) {
        std::cout << prompt << std::flush;
        int value = 0;
        if (std::cin >> value && value >= min_value && value <= max_value) {
            return value;
        }
        std::cout << "Invalid input. Expected value in range [" << min_value << ", " << max_value << "].\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::size_t readSize(const std::string& prompt, std::size_t min_value, std::size_t max_value) {
    while (true) {
        std::cout << prompt << std::flush;
        std::size_t value = 0;
        if (std::cin >> value && value >= min_value && value <= max_value) {
            return value;
        }
        std::cout << "Invalid input. Expected value in range [" << min_value << ", " << max_value << "].\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

AlgorithmType chooseAlgorithm() {
    std::cout << "\nAlgorithms:\n";
    for (const auto algo : SortingAlgorithms::allAlgorithms()) {
        std::cout << static_cast<int>(algo) << ". " << SortingAlgorithms::toString(algo) << '\n';
    }
    const int choice = readInt("Select algorithm: ", 1, static_cast<int>(SortingAlgorithms::allAlgorithms().size()));
    return static_cast<AlgorithmType>(choice);
}

DatasetType chooseDataset() {
    std::cout << "\nDataset Types:\n";
    std::cout << "1. Random\n2. Nearly Sorted\n3. Reverse Sorted\n4. Duplicate Heavy\n5. Sorted\n";
    return static_cast<DatasetType>(readInt("Select dataset type: ", 1, 5));
}

ContainerType chooseContainer() {
    std::cout << "\nContainer Types:\n";
    std::cout << "1. Custom DynamicArray\n";
    std::cout << "2. Custom DoublyLinkedList\n";
    std::cout << "3. std::vector\n";
    std::cout << "4. std::list\n";
    std::cout << "5. std::deque\n";
    return static_cast<ContainerType>(readInt("Select container: ", 1, 5));
}

void printComplexityReference() {
    std::cout << "\nAlgorithm Analysis Reference\n";
    std::cout << "============================================================\n";
    for (const auto algo : SortingAlgorithms::allAlgorithms()) {
        const auto info = SortingAlgorithms::metadata(algo);
        std::cout << "- " << info.name << ": Best " << info.best_case << ", Avg " << info.average_case << ", Worst "
                  << info.worst_case << ", Space " << info.space_complexity << ", Stable "
                  << (info.stable ? "Yes" : "No") << ", In-Place " << (info.in_place ? "Yes" : "No") << '\n';
        std::cout << "  Note: " << info.note << '\n';
    }
}

void runVisualizationMode() {
    const auto algorithm = chooseAlgorithm();
    const auto dataset = chooseDataset();
    const std::size_t size = readSize("Dataset size for visualization (5-120): ", 5, 120);
    const int delay = readInt("Frame delay in ms (5-200): ", 5, 200);

    Visualizer visualizer({true, true, delay, 60, 35});
    auto data = DatasetGenerator::generate(size, dataset);
    SortMetrics metrics{};

    SortObserver observer = [&visualizer](const std::vector<int>& snapshot, const std::string& stage, std::size_t a,
                                          std::size_t b, int depth, const SortMetrics& live_metrics) {
        visualizer.renderSortingState(snapshot, stage, a, b, depth, live_metrics);
    };

    SortingAlgorithms::runRandomAccess(data, algorithm, metrics, observer, true);
    visualizer.clearScreen();
    visualizer.printBanner();
    std::cout << "\nVisualization complete.\n";
    visualizer.renderMetrics(metrics);
}

BenchmarkEngine createBenchmarkEngine() {
    const std::size_t trials = readSize("Number of benchmark trials (1-10): ", 1, 10);
    return BenchmarkEngine(trials);
}

std::vector<BenchmarkRecord> runSingleBenchmarkMode() {
    const auto algorithm = chooseAlgorithm();
    const auto dataset = chooseDataset();
    const auto container = chooseContainer();
    const std::size_t size = readSize("Dataset size (10-1000000): ", 10, 1000000);
    BenchmarkEngine engine = createBenchmarkEngine();

    std::vector<BenchmarkRecord> records;
    records.push_back(engine.runSingle(algorithm, dataset, container, size, false, nullptr));
    BenchmarkEngine::printTable(records);
    return records;
}

std::vector<BenchmarkRecord> runComparisonDashboardMode() {
    const int mode = readInt(
        "\nComparison Profiles\n1. Full sweep (may be slow)\n2. Efficient-only large sweep\nChoose profile: ", 1, 2);

    BenchmarkEngine engine = createBenchmarkEngine();
    std::vector<AlgorithmType> algorithms;
    std::vector<std::size_t> sizes;
    if (mode == 1) {
        algorithms = SortingAlgorithms::allAlgorithms();
        sizes = {100, 1000, 10000};
    } else {
        algorithms = {AlgorithmType::Merge, AlgorithmType::Quick, AlgorithmType::Heap, AlgorithmType::Shell};
        sizes = {1000, 10000, 100000, 200000};
    }

    const auto dataset = chooseDataset();
    std::vector<DatasetType> datasets = {dataset};
    std::vector<ContainerType> containers = {ContainerType::CustomDynamicArray, ContainerType::StdVector,
                                             ContainerType::StdDeque, ContainerType::CustomDoublyLinkedList,
                                             ContainerType::StdList};

    const bool parallel = readInt("Parallel benchmark execution? (1=No, 2=Yes): ", 1, 2) == 2;
    auto records = engine.runMatrix(algorithms, datasets, containers, sizes, parallel);
    BenchmarkEngine::printTable(records);
    return records;
}

void exportReports(const std::vector<BenchmarkRecord>& records) {
    if (records.empty()) {
        std::cout << "No benchmark records to export.\n";
        return;
    }

    fs::create_directories("data/datasets");
    const bool csv_ok = BenchmarkEngine::exportCsv(records, "data/datasets/benchmark_report.csv");
    const bool txt_ok = BenchmarkEngine::exportTxt(records, "data/datasets/benchmark_report.txt");
    const bool json_ok = BenchmarkEngine::exportJson(records, "data/datasets/benchmark_report.json");

    std::cout << "\nExport status:\n";
    std::cout << "- CSV : " << (csv_ok ? "OK" : "FAILED") << '\n';
    std::cout << "- TXT : " << (txt_ok ? "OK" : "FAILED") << '\n';
    std::cout << "- JSON: " << (json_ok ? "OK" : "FAILED") << '\n';
}

void generateSampleDatasets() {
    fs::create_directories("data/datasets");
    const auto random_small = DatasetGenerator::generate(100, DatasetType::Random, 0, 500);
    const auto near_small = DatasetGenerator::generate(100, DatasetType::NearlySorted, 0, 500);
    const auto reverse_small = DatasetGenerator::generate(100, DatasetType::ReverseSorted, 0, 500);
    DatasetGenerator::saveToFile(random_small, "data/datasets/random_100.csv");
    DatasetGenerator::saveToFile(near_small, "data/datasets/nearly_sorted_100.csv");
    DatasetGenerator::saveToFile(reverse_small, "data/datasets/reverse_100.csv");
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(true);
    std::cin.tie(&std::cout);

    generateSampleDatasets();
    std::vector<BenchmarkRecord> last_records;

    while (true) {
        std::cout << "\n============================================================\n";
        std::cout << " Sorting Algorithm Visualizer & Benchmarking Suite (CLI)\n";
        std::cout << "============================================================\n";
        std::cout << "1. Visualization Mode\n";
        std::cout << "2. Single Benchmark\n";
        std::cout << "3. Comparison Dashboard\n";
        std::cout << "4. Complexity Analysis Reference\n";
        std::cout << "5. Export Last Benchmark Reports\n";
        std::cout << "0. Exit\n";

        const int choice = readInt("Select an option: ", 0, 5);
        try {
            switch (choice) {
                case 1:
                    runVisualizationMode();
                    break;
                case 2:
                    last_records = runSingleBenchmarkMode();
                    break;
                case 3:
                    last_records = runComparisonDashboardMode();
                    break;
                case 4:
                    printComplexityReference();
                    break;
                case 5:
                    exportReports(last_records);
                    break;
                case 0:
                    std::cout << "Exiting. Happy benchmarking.\n";
                    return 0;
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}
