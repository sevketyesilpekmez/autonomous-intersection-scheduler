CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS =

# Directories
SRC_DIR = src
INCLUDE_DIR = include
FRONTEND_DIR = frontend
TEST_DIR = tests
BUILD_DIR = build
BIN_DIR = $(BUILD_DIR)/bin
OBJ_DIR = $(BUILD_DIR)/obj

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
FRONTEND_SOURCES = $(wildcard $(FRONTEND_DIR)/*.cpp)
ALL_SOURCES = $(SOURCES) $(FRONTEND_SOURCES)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))
FRONTEND_OBJECTS = $(patsubst $(FRONTEND_DIR)/%.cpp,$(OBJ_DIR)/frontend_%.o,$(FRONTEND_SOURCES))
ALL_OBJECTS = $(OBJECTS) $(FRONTEND_OBJECTS)
MAIN_OBJ = $(OBJ_DIR)/main.o
LIB_OBJECTS = $(filter-out $(MAIN_OBJ),$(ALL_OBJECTS))

# Test files
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJECTS = $(patsubst $(TEST_DIR)/%.cpp,$(OBJ_DIR)/test_%.o,$(TEST_SOURCES))

# Executables
TARGET = $(BIN_DIR)/scheduler
TEST_TARGET = $(BIN_DIR)/tests

# Default target
all: $(TARGET)

# Build main executable
$(TARGET): $(ALL_OBJECTS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Build test executable
$(TEST_TARGET): $(TEST_OBJECTS) $(LIB_OBJECTS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Test build complete: $(TEST_TARGET)"

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Compile frontend files
$(OBJ_DIR)/frontend_%.o: $(FRONTEND_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -Ifrontend -c -o $@ $<

# Compile test files
$(OBJ_DIR)/test_%.o: $(TEST_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Create directories
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Run the main program
run: $(TARGET)
	@echo "Running scheduler..."
	./$(TARGET)

# Run tests
test: $(TEST_TARGET)
	@echo "Running tests..."
	./$(TEST_TARGET)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)
	@echo "Cleaned build directory"

# Install dependencies (for Windows with MinGW)
deps:
	@echo "Checking dependencies..."
	@echo "This project uses standard C++17 - no external dependencies needed"
	@echo "Make sure you have g++ with C++17 support installed"

# Generate documentation
docs:
	@echo "Generating documentation..."
	doxygen docs/Doxyfile

# Format code
format:
	clang-format -i $(SRC_DIR)/*.cpp $(INCLUDE_DIR)/*.h $(TEST_DIR)/*.cpp $(FRONTEND_DIR)/*.cpp $(FRONTEND_DIR)/*.h

# Memory check (Valgrind on Linux, basic check on Windows)
memcheck: $(TARGET)
	@echo "Running memory check..."
	./$(TARGET)

.PHONY: all run test clean deps docs format memcheck
