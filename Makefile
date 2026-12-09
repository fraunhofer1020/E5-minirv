.DEFAULT_GOAL := all

CXX = g++
CXXFLAGS = -std=c++11 -O2 -g -Wall -Wextra -Werror
SRCS := $(wildcard csrc/*.cpp)
HEADERS := $(wildcard csrc/*.h csrc/*.hpp)

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /c
EXE := .exe
RUN := build\minirvEMU.exe
TEST_RUN := build\minirvEMU_test.exe
else
RUN := ./build/minirvEMU
TEST_RUN := ./build/minirvEMU_test
endif

BIN := build/minirvEMU$(EXE)
TEST_BIN := build/minirvEMU_test$(EXE)

.PHONY: all run test clean
all: $(BIN)

$(BIN): $(SRCS) $(HEADERS) Makefile | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SRCS) $(LDFLAGS) $(LDLIBS) -o $@

run: $(BIN)
	$(RUN)

$(TEST_BIN): tests/minirvEMU_test.cpp $(SRCS) $(HEADERS) Makefile | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

test: $(TEST_BIN)
	$(TEST_RUN)

build:
ifeq ($(OS),Windows_NT)
	if not exist build mkdir build
else
	mkdir -p build
endif

clean:
ifeq ($(OS),Windows_NT)
	if exist build rmdir /s /q build
else
	rm -rf build
endif

SPINAL_DIR ?= spinal-project
SPINAL_TOPNAME ?= Top

.PHONY: verilog
verilog:
	@cd "$(SPINAL_DIR)" && mkdir -p build && \
		SPINAL_TOPNAME=playground.$(SPINAL_TOPNAME) BUILD_DIR=./build \
		sh ./mill -i playground.runMain playground.SpinalToVerilog
