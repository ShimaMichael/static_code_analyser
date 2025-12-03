CXX       = g++
CXXFLAGS  = -Wall -Wextra -Wpedantic -std=c++17 -O2
LDFLAGS   = -pthread
DEPFLAGS  = -MMD -MP

SRC_DIR   = src
BUILD_DIR = build
BIN_DIR   = bin
TARGET    = static_analyzer

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

all: $(BIN_DIR)/$(TARGET)

$(BIN_DIR)/$(TARGET): $(OBJS)
	mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

test: all
	./$(BIN_DIR)/$(TARGET) $(SRC_DIR) --threads=4

test-single: all
	./$(BIN_DIR)/$(TARGET) $(SRC_DIR) --single-thread

test-parallel: all
	./$(BIN_DIR)/$(TARGET) $(SRC_DIR) --threads=8

.PHONY: all clean test test-single test-parallel
