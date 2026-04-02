CXX       = g++
CXXFLAGS  = -Wall -Wextra -Wpedantic -std=c++17 -O2
LDFLAGS   = -pthread
DEPFLAGS  = -MMD -MP

SRC_DIR   = src
TEST_DIR  = Tests
BUILD_DIR = build
TEST_BUILD_DIR = build_tests
BIN_DIR   = bin
TARGET    = static_analyzer
TEST_TARGET = unit_tests

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)
APP_SRCS := $(filter-out $(SRC_DIR)/main.cpp,$(SRCS))
TEST_SRCS := $(shell find $(TEST_DIR) -name '*.cpp' 2>/dev/null)
TEST_OBJS := $(APP_SRCS:$(SRC_DIR)/%.cpp=$(TEST_BUILD_DIR)/src/%.o) \
             $(TEST_SRCS:$(TEST_DIR)/%.cpp=$(TEST_BUILD_DIR)/Tests/%.o)
TEST_DEPS := $(TEST_OBJS:.o=.d)

all: $(BIN_DIR)/$(TARGET)

$(BIN_DIR)/$(TARGET): $(OBJS)
	mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(BIN_DIR)/$(TEST_TARGET): $(TEST_OBJS)
	mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(TEST_OBJS) $(LDFLAGS)

$(TEST_BUILD_DIR)/src/%.o: $(SRC_DIR)/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(TEST_BUILD_DIR)/Tests/%.o: $(TEST_DIR)/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(TEST_DIR) -c $< -o $@

-include $(DEPS)
-include $(TEST_DEPS)

clean:
	rm -rf $(BUILD_DIR) $(TEST_BUILD_DIR) $(BIN_DIR)

test: all
	./$(BIN_DIR)/$(TARGET) $(SRC_DIR) --threads=4

test-single: all
	./$(BIN_DIR)/$(TARGET) $(SRC_DIR) --single-thread

test-parallel: all
	./$(BIN_DIR)/$(TARGET) $(SRC_DIR) --threads=8

test-unit: $(BIN_DIR)/$(TEST_TARGET)
	./$(BIN_DIR)/$(TEST_TARGET)

.PHONY: all clean test test-single test-parallel test-unit
