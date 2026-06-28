CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude
SRC = src/main.cpp src/cpu.cpp
BUILD_DIR = build
TARGET = $(BUILD_DIR)/simulator

all: $(TARGET)

$(TARGET): $(SRC) include/cpu.h
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
