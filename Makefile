CXX = g++
CXXFLAGS = -std=c++17 -O3
SRCS = src/pde_solver/main.cpp \
       src/pde_solver/CrankNicolson1D.cpp \
       src/linalg/ThomasSolver.cpp

ifeq ($(OS),Windows_NT)
    CXXFLAGS += -Wa,-mbig-obj
    TARGET = pde_solver.exe
    CLEAN_CMD = del /Q /F pde_solver.exe interactive_results.csv test_*.csv
else
    TARGET = pde_solver
    CLEAN_CMD = rm -f pde_solver interactive_results.csv test_*.csv
endif

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)
	@echo "Build successful! Run with ./"$(TARGET)

clean:
	$(CLEAN_CMD)
	@echo "Cleaned up old build files."