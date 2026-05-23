CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
INCLUDES = -Iinclude

SOURCES = \
	src/main.cpp \
	src/SortingAlgorithms.cpp \
	src/Benchmark.cpp \
	src/Visualizer.cpp \
	src/DynamicArray.cpp \
	src/DoublyLinkedList.cpp \
	src/DatasetGenerator.cpp

TARGET = dsa_lab

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
