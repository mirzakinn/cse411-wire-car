# =============================================================================
#  Makefile - CSE 411 Project #1 (Animated Wire Car)
#
#  macOS: links against the system OpenGL and GLUT frameworks (already on the OS).
#
#  Usage:
#     make        # build  ->  ./wirecar
#     make run    # build and run (opens both windows)
#     make clean  # remove build artifacts
# =============================================================================

CXX      := clang++
CXXFLAGS := -std=c++11 -Wall -Wno-deprecated-declarations
SRC      := src/main.cpp
BIN      := wirecar
LDFLAGS  := -framework OpenGL -framework GLUT

all: $(BIN)

$(BIN): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BIN) $(LDFLAGS)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN)
	rm -rf $(BIN).dSYM

.PHONY: all run clean
