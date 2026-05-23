#pragma once

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace dsa_lab {

enum class AlgorithmType {
    Bubble = 1,
    Selection,
    Insertion,
    Merge,
    Quick,
    Heap,
    Shell
};

struct SortMetrics {
    std::uint64_t comparisons = 0;
    std::uint64_t swaps = 0;
    std::uint64_t recursion_calls = 0;
    std::uint64_t max_recursion_depth = 0;
    std::uint64_t elapsed_microseconds = 0;
    std::uint64_t memory_bytes_estimate = 0;

    void reset() {
        comparisons = 0;
        swaps = 0;
        recursion_calls = 0;
        max_recursion_depth = 0;
        elapsed_microseconds = 0;
        memory_bytes_estimate = 0;
    }
};

struct AlgorithmMetadata {
    std::string name;
    std::string best_case;
    std::string average_case;
    std::string worst_case;
    std::string space_complexity;
    bool stable = false;
    bool in_place = true;
    std::string note;
};

using SortObserver = std::function<void(
    const std::vector<int>& snapshot,
    const std::string& stage,
    std::size_t index_a,
    std::size_t index_b,
    int recursion_depth,
    const SortMetrics& metrics)>;

class SortingAlgorithms {
public:
    static constexpr std::size_t kNoIndex = std::numeric_limits<std::size_t>::max();

    static std::vector<AlgorithmType> allAlgorithms();
    static std::string toString(AlgorithmType type);
    static AlgorithmMetadata metadata(AlgorithmType type);

    template <typename RandomAccessContainer>
    static void runRandomAccess(
        RandomAccessContainer& data,
        AlgorithmType algorithm,
        SortMetrics& metrics,
        const SortObserver& observer = nullptr,
        bool enable_observer = false) {
        static_assert(std::is_same<typename RandomAccessContainer::value_type, int>::value,
                      "runRandomAccess currently expects int value_type");

        metrics.reset();
        metrics.memory_bytes_estimate = static_cast<std::uint64_t>(data.size() * sizeof(int));

        const auto start = std::chrono::high_resolution_clock::now();
        switch (algorithm) {
            case AlgorithmType::Bubble:
                bubbleSort(data, metrics, observer, enable_observer);
                break;
            case AlgorithmType::Selection:
                selectionSort(data, metrics, observer, enable_observer);
                break;
            case AlgorithmType::Insertion:
                insertionSort(data, metrics, observer, enable_observer);
                break;
            case AlgorithmType::Merge:
                mergeSort(data, metrics, observer, enable_observer);
                break;
            case AlgorithmType::Quick:
                quickSortHybrid(data, metrics, observer, enable_observer);
                break;
            case AlgorithmType::Heap:
                heapSort(data, metrics, observer, enable_observer);
                break;
            case AlgorithmType::Shell:
                shellSort(data, metrics, observer, enable_observer);
                break;
            default:
                throw std::invalid_argument("Unsupported algorithm");
        }
        const auto end = std::chrono::high_resolution_clock::now();
        metrics.elapsed_microseconds =
            static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count());
    }

    template <typename LinkedListContainer>
    static void runLinkedInsertion(
        LinkedListContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer = nullptr,
        bool enable_observer = false) {
        metrics.reset();
        metrics.memory_bytes_estimate = static_cast<std::uint64_t>(data.size() * sizeof(int) * 3);
        const auto start = std::chrono::high_resolution_clock::now();

        if (data.size() > 1) {
            auto it = std::next(data.begin());
            while (it != data.end()) {
                const int key = *it;
                auto j = it;
                while (j != data.begin()) {
                    auto prev = std::prev(j);
                    ++metrics.comparisons;
                    if (*prev <= key) {
                        break;
                    }
                    *j = *prev;
                    ++metrics.swaps;
                    j = prev;
                }
                *j = key;
                ++metrics.swaps;

                emitLinkedSnapshot(data, observer, enable_observer, "LinkedInsertion", metrics);
                ++it;
            }
        }

        const auto end = std::chrono::high_resolution_clock::now();
        metrics.elapsed_microseconds =
            static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count());
    }

private:
    template <typename RandomAccessContainer>
    static std::vector<int> snapshot(const RandomAccessContainer& data) {
        std::vector<int> out;
        out.reserve(data.size());
        for (std::size_t i = 0; i < data.size(); ++i) {
            out.push_back(data[i]);
        }
        return out;
    }

    template <typename LinkedListContainer>
    static void emitLinkedSnapshot(
        const LinkedListContainer& data,
        const SortObserver& observer,
        bool enable_observer,
        const std::string& stage,
        const SortMetrics& metrics) {
        if (!enable_observer || !observer || data.size() > 150) {
            return;
        }
        std::vector<int> out;
        out.reserve(data.size());
        for (const auto& value : data) {
            out.push_back(value);
        }
        observer(out, stage, kNoIndex, kNoIndex, 0, metrics);
    }

    template <typename RandomAccessContainer>
    static void emitSnapshot(
        const RandomAccessContainer& data,
        const SortObserver& observer,
        bool enable_observer,
        const std::string& stage,
        std::size_t a,
        std::size_t b,
        int depth,
        const SortMetrics& metrics) {
        if (!enable_observer || !observer || data.size() > 150) {
            return;
        }
        observer(snapshot(data), stage, a, b, depth, metrics);
    }

    template <typename RandomAccessContainer>
    static void bubbleSort(
        RandomAccessContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        const std::size_t n = data.size();
        for (std::size_t i = 0; i < n; ++i) {
            bool swapped = false;
            for (std::size_t j = 0; j + 1 < n - i; ++j) {
                ++metrics.comparisons;
                emitSnapshot(data, observer, enable_observer, "Bubble:Compare", j, j + 1, 0, metrics);
                if (data[j] > data[j + 1]) {
                    std::swap(data[j], data[j + 1]);
                    ++metrics.swaps;
                    swapped = true;
                    emitSnapshot(data, observer, enable_observer, "Bubble:Swap", j, j + 1, 0, metrics);
                }
            }
            if (!swapped) {
                break;
            }
        }
    }

    template <typename RandomAccessContainer>
    static void selectionSort(
        RandomAccessContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        const std::size_t n = data.size();
        for (std::size_t i = 0; i < n; ++i) {
            std::size_t min_index = i;
            for (std::size_t j = i + 1; j < n; ++j) {
                ++metrics.comparisons;
                emitSnapshot(data, observer, enable_observer, "Selection:Scan", min_index, j, 0, metrics);
                if (data[j] < data[min_index]) {
                    min_index = j;
                }
            }
            if (min_index != i) {
                std::swap(data[i], data[min_index]);
                ++metrics.swaps;
                emitSnapshot(data, observer, enable_observer, "Selection:Swap", i, min_index, 0, metrics);
            }
        }
    }

    template <typename RandomAccessContainer>
    static void insertionSort(
        RandomAccessContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        insertionSortRange(data, 0, static_cast<int>(data.size()), metrics, observer, enable_observer, 0);
    }

    template <typename RandomAccessContainer>
    static void insertionSortRange(
        RandomAccessContainer& data,
        int left,
        int right_exclusive,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer,
        int depth) {
        for (int i = left + 1; i < right_exclusive; ++i) {
            const int key = data[i];
            int j = i - 1;
            while (j >= left) {
                ++metrics.comparisons;
                if (data[j] <= key) {
                    break;
                }
                data[j + 1] = data[j];
                ++metrics.swaps;
                emitSnapshot(data, observer, enable_observer, "Insertion:Shift", static_cast<std::size_t>(j),
                             static_cast<std::size_t>(j + 1), depth, metrics);
                --j;
            }
            data[j + 1] = key;
            ++metrics.swaps;
            emitSnapshot(data, observer, enable_observer, "Insertion:Place", static_cast<std::size_t>(j + 1), kNoIndex,
                         depth, metrics);
        }
    }

    template <typename RandomAccessContainer>
    static void mergeSort(
        RandomAccessContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        if (data.size() < 2) {
            return;
        }
        std::vector<int> temp(data.size());
        metrics.memory_bytes_estimate += static_cast<std::uint64_t>(temp.size() * sizeof(int));
        mergeSortRecursive(data, 0, static_cast<int>(data.size()) - 1, 1, temp, metrics, observer, enable_observer);
    }

    template <typename RandomAccessContainer>
    static void mergeSortRecursive(
        RandomAccessContainer& data,
        int left,
        int right,
        int depth,
        std::vector<int>& temp,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        ++metrics.recursion_calls;
        metrics.max_recursion_depth = std::max<std::uint64_t>(metrics.max_recursion_depth, depth);
        if (left >= right) {
            return;
        }

        const int mid = left + (right - left) / 2;
        mergeSortRecursive(data, left, mid, depth + 1, temp, metrics, observer, enable_observer);
        mergeSortRecursive(data, mid + 1, right, depth + 1, temp, metrics, observer, enable_observer);

        int i = left;
        int j = mid + 1;
        int k = left;
        while (i <= mid && j <= right) {
            ++metrics.comparisons;
            if (data[i] <= data[j]) {
                temp[k++] = data[i++];
            } else {
                temp[k++] = data[j++];
            }
            ++metrics.swaps;
        }
        while (i <= mid) {
            temp[k++] = data[i++];
            ++metrics.swaps;
        }
        while (j <= right) {
            temp[k++] = data[j++];
            ++metrics.swaps;
        }
        for (int idx = left; idx <= right; ++idx) {
            data[idx] = temp[idx];
        }
        emitSnapshot(data, observer, enable_observer, "Merge:Merge", static_cast<std::size_t>(left),
                     static_cast<std::size_t>(right), depth, metrics);
    }

    template <typename RandomAccessContainer>
    static std::size_t medianOfThree(
        RandomAccessContainer& data,
        std::size_t a,
        std::size_t b,
        std::size_t c,
        SortMetrics& metrics) {
        ++metrics.comparisons;
        if (data[a] > data[b]) {
            std::swap(a, b);
        }
        ++metrics.comparisons;
        if (data[b] > data[c]) {
            std::swap(b, c);
        }
        ++metrics.comparisons;
        if (data[a] > data[b]) {
            std::swap(a, b);
        }
        return b;
    }

    template <typename RandomAccessContainer>
    static int partition(
        RandomAccessContainer& data,
        int low,
        int high,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer,
        int depth) {
        const std::size_t mid = static_cast<std::size_t>(low + (high - low) / 2);
        const std::size_t pivot_idx = medianOfThree(data, static_cast<std::size_t>(low), mid,
                                                    static_cast<std::size_t>(high), metrics);
        std::swap(data[pivot_idx], data[high]);
        ++metrics.swaps;
        const int pivot = data[high];
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            ++metrics.comparisons;
            emitSnapshot(data, observer, enable_observer, "Quick:Partition",
                         static_cast<std::size_t>(j), static_cast<std::size_t>(high), depth, metrics);
            if (data[j] <= pivot) {
                ++i;
                std::swap(data[i], data[j]);
                ++metrics.swaps;
            }
        }
        std::swap(data[i + 1], data[high]);
        ++metrics.swaps;
        return i + 1;
    }

    template <typename RandomAccessContainer>
    static void quickSortHybrid(
        RandomAccessContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        if (data.empty()) {
            return;
        }
        quickSortRecursive(data, 0, static_cast<int>(data.size()) - 1, 1, metrics, observer, enable_observer);
        metrics.memory_bytes_estimate += metrics.max_recursion_depth * sizeof(int);
    }

    template <typename RandomAccessContainer>
    static void quickSortRecursive(
        RandomAccessContainer& data,
        int low,
        int high,
        int depth,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        ++metrics.recursion_calls;
        metrics.max_recursion_depth = std::max<std::uint64_t>(metrics.max_recursion_depth, depth);
        if (low >= high) {
            return;
        }
        constexpr int insertion_cutoff = 24;
        if ((high - low) <= insertion_cutoff) {
            insertionSortRange(data, low, high + 1, metrics, observer, enable_observer, depth);
            return;
        }

        const int pivot = partition(data, low, high, metrics, observer, enable_observer, depth);
        quickSortRecursive(data, low, pivot - 1, depth + 1, metrics, observer, enable_observer);
        quickSortRecursive(data, pivot + 1, high, depth + 1, metrics, observer, enable_observer);
    }

    template <typename RandomAccessContainer>
    static void heapify(
        RandomAccessContainer& data,
        int n,
        int root,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        int largest = root;
        const int left = 2 * root + 1;
        const int right = 2 * root + 2;

        if (left < n) {
            ++metrics.comparisons;
            if (data[left] > data[largest]) {
                largest = left;
            }
        }
        if (right < n) {
            ++metrics.comparisons;
            if (data[right] > data[largest]) {
                largest = right;
            }
        }
        if (largest != root) {
            std::swap(data[root], data[largest]);
            ++metrics.swaps;
            emitSnapshot(data, observer, enable_observer, "Heap:Heapify", static_cast<std::size_t>(root),
                         static_cast<std::size_t>(largest), 0, metrics);
            heapify(data, n, largest, metrics, observer, enable_observer);
        }
    }

    template <typename RandomAccessContainer>
    static void heapSort(
        RandomAccessContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        const int n = static_cast<int>(data.size());
        for (int i = n / 2 - 1; i >= 0; --i) {
            heapify(data, n, i, metrics, observer, enable_observer);
        }
        for (int i = n - 1; i > 0; --i) {
            std::swap(data[0], data[i]);
            ++metrics.swaps;
            emitSnapshot(data, observer, enable_observer, "Heap:Extract", 0, static_cast<std::size_t>(i), 0, metrics);
            heapify(data, i, 0, metrics, observer, enable_observer);
        }
    }

    template <typename RandomAccessContainer>
    static void shellSort(
        RandomAccessContainer& data,
        SortMetrics& metrics,
        const SortObserver& observer,
        bool enable_observer) {
        const std::size_t n = data.size();
        for (std::size_t gap = n / 2; gap > 0; gap /= 2) {
            for (std::size_t i = gap; i < n; ++i) {
                const int temp = data[i];
                std::size_t j = i;
                while (j >= gap) {
                    ++metrics.comparisons;
                    if (data[j - gap] <= temp) {
                        break;
                    }
                    data[j] = data[j - gap];
                    ++metrics.swaps;
                    emitSnapshot(data, observer, enable_observer, "Shell:Shift", j - gap, j, 0, metrics);
                    j -= gap;
                }
                data[j] = temp;
            }
            if (gap == 1) {
                break;
            }
        }
    }
};

}  // namespace dsa_lab
