CXX = g++
CXXFLAGS = -std=c++20 -g -MMD -MP
#-Wall -Wextra
TARGET = program
BUILD_DIR = build

# Recursively find all .cpp files in current directory and subdirectories
SRCS := $(shell find . -name '*.cpp')

# Map ./path/file.cpp -> build/path/file.o and build/path/file.d
OBJS := $(SRCS:./%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Default rule: build the executable
all: clear $(TARGET)

clear:
	@clear

# Link all object files into the final binary
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@

# Compile each .cpp file into build/ and create subdirectories automatically
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Include auto-generated header dependency files
-include $(DEPS)

# Clean up build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Build (if needed) and run the final executable
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run clear
