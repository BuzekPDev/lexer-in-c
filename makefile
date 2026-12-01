CC = gcc
CFLAGS = -g -MMD -MP
#-Wall -Wextra
TARGET = program
BUILD_DIR = build

# Recursively find all .c files in current directory and subdirectories
SRCS := $(shell find . -name '*.c')

# Map ./path/file.c -> build/path/file.o and build/path/file.d
OBJS := $(SRCS:./%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Default rule: build the executable
all: clear $(TARGET)

clear:
	@clear

# Link all object files into the final binary
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

# Compile each .c file into build/ and create subdirectories automatically
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Include auto-generated header dependency files
-include $(DEPS)

# Clean up build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Build (if needed) and run the final executable
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run clear
