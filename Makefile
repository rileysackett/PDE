CXX      = g++
CXXFLAGS = -std=c++17 -O3 -MMD -MP

CORE_OBJS   = src/pde_solver/CrankNicolson1D.o src/linalg/ThomasSolver.o
CLI_OBJS    = src/pde_solver/main_cli.o $(CORE_OBJS)
TEST_OBJS   = src/linalg/test_main.o src/linalg/ThomasSolver.o
VERIFY_OBJS = src/pde_solver/verify.o $(CORE_OBJS)

WEB_SRCS = src/pde_solver/web_main.cpp \
           src/pde_solver/CrankNicolson1D.cpp \
           src/linalg/ThomasSolver.cpp

ifeq ($(OS),Windows_NT)
    CXXFLAGS += -Wa,-mbig-obj
    EXE  = .exe
    RUN  =
    EMXX = em++.bat
    CLEAN_CMD = del /Q /F pde_solver.exe test_runner.exe verify_runner.exe *.csv src\pde_solver\*.o src\pde_solver\*.d src\linalg\*.o src\linalg\*.d
else
    EXE  =
    RUN  = ./
    EMXX = em++
    CLEAN_CMD = rm -f pde_solver test_runner verify_runner *.csv src/pde_solver/*.o src/pde_solver/*.d src/linalg/*.o src/linalg/*.d
endif

CLI_TARGET    = pde_solver$(EXE)
TEST_TARGET   = test_runner$(EXE)
VERIFY_TARGET = verify_runner$(EXE)

.PHONY: all test verify web clean

all: $(CLI_TARGET)

$(CLI_TARGET): $(CLI_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_TARGET)
	$(RUN)$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

verify: $(VERIFY_TARGET)
	$(RUN)$(VERIFY_TARGET)

$(VERIFY_TARGET): $(VERIFY_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

web: $(WEB_SRCS)
	$(EMXX) -std=c++17 -O3 $^ -o pde_solver.js -sEXPORTED_RUNTIME_METHODS=ccall,FS -sFORCE_FILESYSTEM=1

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(CLEAN_CMD)

-include $(CLI_OBJS:.o=.d) $(TEST_OBJS:.o=.d) $(VERIFY_OBJS:.o=.d)