# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -I./include
LDFLAGS = -static -static-libgcc -static-libstdc++ -lstdc++fs -lpthread

# Directories
SRC_DIR = src
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin

# Source files
DOMAIN_SRCS = $(SRC_DIR)/domain/Duration.cpp $(SRC_DIR)/domain/AbcSong.cpp
SERVICE_SRCS = $(SRC_DIR)/services/AbcParser.cpp $(SRC_DIR)/services/DurationCalculator.cpp $(SRC_DIR)/services/ShowTimeCalculator.cpp
INFRA_SRCS = $(SRC_DIR)/infrastructure/FileAbcRepository.cpp
UI_SRCS = $(SRC_DIR)/ui/ConsoleUI.cpp
MAIN_SRC = $(SRC_DIR)/main.cpp

ALL_SRCS = $(DOMAIN_SRCS) $(SERVICE_SRCS) $(INFRA_SRCS) $(UI_SRCS) $(MAIN_SRC)

# Object files
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(ALL_SRCS))

# Target executable
TARGET = $(BIN_DIR)/show-time-calculator

# Default target
all: $(TARGET)

# Create directories
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $(OBJ_DIR)/domain $(OBJ_DIR)/services $(OBJ_DIR)/infrastructure $(OBJ_DIR)/ui
	mkdir -p $(BIN_DIR)

# Link
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Install
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Run
run: $(TARGET)
	$(TARGET)

# Help
help:
	@echo "Available targets:"
	@echo "  all (default) - Build the application"
	@echo "  clean         - Remove build artifacts"
	@echo "  install       - Install to /usr/local/bin"
	@echo "  run           - Build and run the application"
	@echo "  help          - Show this help message"

.PHONY: all clean install run help
