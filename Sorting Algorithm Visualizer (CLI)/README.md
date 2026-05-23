# Sorting Algorithm Visualizer & Benchmarking Suite (CLI)

A professional-grade C++17 Data Structures & Algorithms project that combines:

- **algorithm visualization** (step-by-step CLI animation),
- **performance benchmarking** (time + operation metrics),
- **complexity analysis** (theoretical vs practical),
- **container-level comparisons** (custom data structures vs STL).

This project is designed for:

- university DSA coursework,
- GitHub portfolio demonstration,
- internship and resume projects.

---

## Key Features

- **Sorting algorithms from scratch**
  - Bubble Sort
  - Selection Sort
  - Insertion Sort
  - Merge Sort
  - Quick Sort (median-of-three + insertion sort cutoff hybrid)
  - Heap Sort
  - Shell Sort
- **Custom data structures**
  - `DynamicArray<T>` (vector-like dynamic container)
  - `DoublyLinkedList<T>` (manual node-based bidirectional list)
- **STL comparisons**
  - `std::vector`
  - `std::list`
  - `std::deque`
- **Dataset generation**
  - random
  - nearly sorted
  - reverse sorted
  - duplicate-heavy
  - fully sorted
- **Live visualization**
  - colorized CLI states
  - active index highlights
  - bar-style value display
  - live metric updates
- **Benchmarking framework**
  - high-resolution timing (`std::chrono`)
  - comparisons / swaps / recursion calls
  - recursion depth stats
  - memory estimate tracking
  - averaged multi-trial runs
- **Export reports**
  - CSV
  - TXT
  - JSON
- **Optional parallel benchmark matrix**
  - `std::async` multi-job execution

---

## Project Architecture

```text
DSA Project/
├── include/
│   ├── SortingAlgorithms.h
│   ├── Benchmark.h
│   ├── Visualizer.h
│   ├── DynamicArray.h
│   ├── DoublyLinkedList.h
│   └── DatasetGenerator.h
├── src/
│   ├── SortingAlgorithms.cpp
│   ├── Benchmark.cpp
│   ├── Visualizer.cpp
│   ├── DynamicArray.cpp
│   ├── DoublyLinkedList.cpp
│   ├── DatasetGenerator.cpp
│   └── main.cpp
├── data/
│   └── datasets/
├── CMakeLists.txt
└── Makefile
```

---

## Complexity + Engineering Notes

- **Educational baseline algorithms** (Bubble/Selection/Insertion) are intentionally included for asymptotic contrast.
- **Efficient algorithms** (Merge/Quick/Heap/Shell) are used for larger-scale benchmarks.
- **Hybrid optimization**:
  - Quick Sort uses **median-of-three pivoting**.
  - Quick Sort switches to **Insertion Sort** for small partitions.
- **Memory profile awareness**:
  - Merge Sort tracks extra temporary buffer usage.
  - Recursive algorithms track depth and recursion-call counts.
- **Container constraints**:
  - Random-access algorithms run on dynamic array / vector / deque.
  - Linked-list containers run insertion sort path (non-random-access).

---

## Build Instructions

### CMake (Recommended)

```bash
cmake -S . -B build
cmake --build build --config Release
./build/dsa_lab
```

### Makefile (Linux/macOS/MinGW)

```bash
make
./dsa_lab
```

---

## Using the CLI

When you run the app, you get an interactive dashboard:

1. Visualization Mode  
2. Single Benchmark  
3. Comparison Dashboard  
4. Complexity Analysis Reference  
5. Export Last Benchmark Reports  
0. Exit

### Typical Coursework Demo

1. Run **Visualization Mode** with size `50-100` to observe swaps and comparisons.
2. Run **Single Benchmark** for one algorithm and one container.
3. Run **Comparison Dashboard** with dataset sizes:
   - `100`
   - `1,000`
   - `10,000`
   - `100,000+` (efficient profile)
4. Export reports and include plots/tables in your write-up.

---

## Example Benchmark Interpretation

- **Insertion Sort** may outperform `O(n log n)` algorithms on nearly sorted small datasets.
- **Merge Sort** shows stable runtime behavior with higher memory overhead.
- **Quick Sort (hybrid)** typically performs best overall in random workloads.
- **Heap Sort** offers strong worst-case guarantees at the cost of cache locality.
- Container choice impacts constants even when asymptotics are similar.

---

## DSA Concepts Demonstrated

- asymptotic analysis (best/avg/worst)
- stability and in-place tradeoffs
- recursion trees and depth tracking
- adaptive/hybrid sorting
- manual memory and dynamic growth strategies
- container abstraction vs algorithm constraints
- empirical benchmarking and report generation

---

## Resume Bullet Suggestion

> Built a modular C++17 sorting analysis toolkit with 7 custom sorting implementations, CLI animation engine, multi-container benchmarks (custom + STL), and exportable CSV/JSON performance reports for datasets up to 100K+ elements.

---

## Future Improvements

- add radix/counting/tim sort implementations
- integrate `ncurses` keyboard-driven dashboard
- add CPU/memory sampling via OS-specific probes
- add graph plotting script for exported CSV
- add unit tests + CI pipeline

