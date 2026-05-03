# =========================
# Project Settings
# =========================

SRC_DIR   := src
BUILD_DIR := build
TARGET    := $(BUILD_DIR)/ExperimentSim


# =========================
# Compilers
# =========================

CXX := clang++
CC  := clang


# =========================
# Homebrew Detection (M1 + Intel)
# =========================

BREW_PREFIX := $(shell brew --prefix 2>/dev/null)


# =========================
# Include Paths
# =========================

INCLUDES := -Iinclude \
            -I$(BREW_PREFIX)/include


# =========================
# Compiler Flags
# =========================

CXXFLAGS := -std=c++17 -Wall -Wextra -g $(INCLUDES)
CFLAGS   := -Wall -Wextra -g $(INCLUDES)


# =========================
# Linker Flags (macOS OpenGL)
# =========================

LDFLAGS := -L$(BREW_PREFIX)/lib \
           -lglfw \
           -framework OpenGL \
           -framework Cocoa \
           -framework IOKit \
           -framework CoreVideo


# =========================
# Source Files
# =========================

SRCS_CPP := $(shell find $(SRC_DIR) -name "*.cpp")
SRCS_C   := $(shell find $(SRC_DIR) -name "*.c")

OBJS_CPP := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS_CPP))
OBJS_C   := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS_C))

OBJS := $(OBJS_CPP) $(OBJS_C)


# =========================
# Default Target
# =========================

all: $(TARGET)


# =========================
# Link
# =========================

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)


# =========================
# Compile C++
# =========================

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@


# =========================
# Compile C (GLAD)
# =========================

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@


# =========================
# Build Directory
# =========================

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)


# =========================
# Run
# =========================

run:
	./$(TARGET) $(DURATION)

# =========================
# Clean
# =========================

clear:
	rm -rf $(BUILD_DIR)
