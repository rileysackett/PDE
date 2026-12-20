CXX      = g++
CXXFLAGS = -std=c++17 -O3

# Solver code shared by the command-line program, and the web build
CORE = src/pde_solver/CrankNicolson1D.cpp src/linalg/ThomasSolver.cpp

ifeq ($(OS),Windows_NT)
    CXXFLAGS += -Wa,-mbig-obj
    EXE = .exe
    CLEAN_CMD = del /Q /F pde_solver.exe test_runner.exe *.csv
else
    EXE =
    CLEAN_CMD = rm -f pde_solver test_runner *.csv
endif

CLI_TARGET  = pde_solver$(EXE)
TEST_TARGET = test_runner$(EXE)

.PHONY: all test web clean

all: $(CLI_TARGET)

$(CLI_TARGET): src/pde_solver/main_cli.cpp $(CORE)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): src/linalg/test_main.cpp src/linalg/ThomasSolver.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

web: src/pde_solver/web_main.cpp $(CORE)
	emcc -std=c++17 -O3 $^ -o pde_solver.js -sEXPORTED_RUNTIME_METHODS=ccall,FS -sFORCE_FILESYSTEM=1

clean:
	$(CLEAN_CMD)