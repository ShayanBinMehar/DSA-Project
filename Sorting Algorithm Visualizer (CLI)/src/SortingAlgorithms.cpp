#include "SortingAlgorithms.h"

namespace dsa_lab {

std::vector<AlgorithmType> SortingAlgorithms::allAlgorithms() {
    return {AlgorithmType::Bubble, AlgorithmType::Selection, AlgorithmType::Insertion, AlgorithmType::Merge,
            AlgorithmType::Quick, AlgorithmType::Heap, AlgorithmType::Shell};
}

std::string SortingAlgorithms::toString(AlgorithmType type) {
    switch (type) {
        case AlgorithmType::Bubble:
            return "Bubble";
        case AlgorithmType::Selection:
            return "Selection";
        case AlgorithmType::Insertion:
            return "Insertion";
        case AlgorithmType::Merge:
            return "Merge";
        case AlgorithmType::Quick:
            return "Quick";
        case AlgorithmType::Heap:
            return "Heap";
        case AlgorithmType::Shell:
            return "Shell";
        default:
            return "Unknown";
    }
}

AlgorithmMetadata SortingAlgorithms::metadata(AlgorithmType type) {
    switch (type) {
        case AlgorithmType::Bubble:
            return {"Bubble", "O(n)", "O(n^2)", "O(n^2)", "O(1)", true, true,
                    "Simple educational baseline; useful for swap visualization."};
        case AlgorithmType::Selection:
            return {"Selection", "O(n^2)", "O(n^2)", "O(n^2)", "O(1)", false, true,
                    "Low swap count but heavy comparison count."};
        case AlgorithmType::Insertion:
            return {"Insertion", "O(n)", "O(n^2)", "O(n^2)", "O(1)", true, true,
                    "Excellent for small or nearly-sorted partitions."};
        case AlgorithmType::Merge:
            return {"Merge", "O(n log n)", "O(n log n)", "O(n log n)", "O(n)", true, false,
                    "Stable divide-and-conquer algorithm with predictable complexity."};
        case AlgorithmType::Quick:
            return {"Quick", "O(n log n)", "O(n log n)", "O(n^2)", "O(log n)", false, true,
                    "Hybrid implementation uses median-of-three and insertion cutoff."};
        case AlgorithmType::Heap:
            return {"Heap", "O(n log n)", "O(n log n)", "O(n log n)", "O(1)", false, true,
                    "Robust worst-case behavior with cache-unfriendly access pattern."};
        case AlgorithmType::Shell:
            return {"Shell", "O(n log n)", "O(n^(3/2))", "O(n^2)", "O(1)", false, true,
                    "Gap-based enhancement over insertion sort."};
        default:
            return {"Unknown", "-", "-", "-", "-", false, false, ""};
    }
}

}  // namespace dsa_lab
