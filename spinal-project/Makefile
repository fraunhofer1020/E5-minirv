# 最常修改的一个
SPINAL_TOPNAME ?= Top

# verilator相关
TOPNAME = $(SPINAL_TOPNAME)

INC_PATH += $(abspath include)

BUILD_DIR = ./build
OBJ_DIR = $(BUILD_DIR)/obj_dir
BIN = $(BUILD_DIR)/V$(TOPNAME)
SIM_WAVE = $(BUILD_DIR)/waveform.fst

# spinal生成verilog相关
SPINAL_PRJ = playground
SPINAL_VFILE = $(abspath $(BUILD_DIR)/$(TOPNAME).v)
SPINAL_SIM_DIR = $(BUILD_DIR)/simulations

ifneq ($(words $(CURDIR)),1)
  $(error Unsupported: GNU Make cannot build in directories containing spaces, build elsewhere: '$(CURDIR)')
endif

ifeq ($(VERILATOR_ROOT),)
  VERILATOR = verilator
else
  export VERILATOR_ROOT
  VERILATOR = $(VERILATOR_ROOT)/bin/verilator
endif
VERILATOR_CFLAGS += -MMD --build -cc  \
				-O3 --x-assign fast --x-initial fast --noassert \
				--trace-fst --relative-includes	\
				--no-timing --timescale "1ns/1ns"	\
				--autoflush

default: $(BIN)

$(shell mkdir -p $(BUILD_DIR))

# verilator相关
VSRCS += $(SPINAL_VFILE)
VSRCS += $(shell find $(abspath vsrc) -type f \( -name "*.v" -o -name "*.sv" \))
CSRCS = $(shell find $(abspath csrc) -name "*.c" -or -name "*.cc" -or -name "*.cpp")
INCFLAGS = $(addprefix -I, $(INC_PATH))
CXXFLAGS += $(INCFLAGS) -I$(HOME)/.local/include -DTOP_NAME="\"V$(TOPNAME)\""
LDFLAGS += -L$(HOME)/.local/lib -Wl,-rpath,$(HOME)/.local/lib
ARGS ?=

# 只操作spinal的两条命令:verilog与test
SPINAL_GEN_ENV := SPINAL_TOPNAME=$(SPINAL_PRJ).$(SPINAL_TOPNAME) BUILD_DIR=$(BUILD_DIR)
SPINAL_SIM_ENV := SPINAL_SIM_DIR=$(BUILD_DIR)/simulations

verilog:
	@mkdir -p $(BUILD_DIR)
	@$(SPINAL_GEN_ENV) sh ./mill -i $(SPINAL_PRJ).runMain $(SPINAL_PRJ).SpinalToVerilog 

test:
	@$(SPINAL_SIM_ENV) sh ./mill -i $(SPINAL_PRJ).runMain $(SPINAL_PRJ).SpinalSim 
	@gtkwave $(SPINAL_SIM_DIR)/$(SPINAL_TOPNAME)/test/wave.fst

# 应该每次都重新生成一次verilog文件
$(SPINAL_VFILE): verilog

# 此函数用于verilator编译，生成波形和直接仿真通过 __GET_WAVE__ 宏定义来决定，例如：
# 		$(call build_target, $^, -D__GET_WAVE__),第一个变量为所需的文件，第二个变量为加入的宏定义
# MAKEFLAGS=-s 将verilator内部的makefile静默
define build_target
	@echo [verilator] compiling...; \
	_t=$$(date +%s.%N); \
	rm -rf $(OBJ_DIR); \
	MAKEFLAGS=-s $(VERILATOR) $(VERILATOR_CFLAGS) \
		$(addprefix -CFLAGS , $(CXXFLAGS) $2) $(addprefix -LDFLAGS , $(LDFLAGS)) \
		--top-module $(TOPNAME) $1 \
		--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN)); \
	echo "[verilator] done ($$(printf "%.1f" $$(echo "$$(date +%s.%N) - $$_t" | bc))s)"
	@echo [sim] running...; \
	_t=$$(date +%s.%N); \
	$(BIN) $(ARGS); \
	echo "[sim] done ($$(printf "%.1f" $$(echo "$$(date +%s.%N) - $$_t" | bc))s)"
endef

# 用于直接执行
sim: $(CSRCS) $(VSRCS)
	@$(call build_target, $^, )

# 运行并记录波形
wave: $(CSRCS) $(VSRCS)
	@$(call build_target, $^, -D__GET_WAVE__)
	@gtkwave $(SIM_WAVE)

clean:
	-rm -rf $(BUILD_DIR) ./simulations ./*.v

clean-all: clean
	-rm -rf ./out

.PHONY: $(SPINAL_VFILE) test verilog sim wave help reformat checkformat clean clean-all

.PHONY: test-npc
test-npc: verilog
	$(VERILATOR) --binary --timing -Wno-fatal --top-module npc_load_tb \
		--Mdir $(abspath $(BUILD_DIR)/npc_load_test) $(SPINAL_VFILE) vsrc/dpi_c.sv \
		tests/npc_load_tb.sv $(abspath tests/npc_test_memory.c)
	$(BUILD_DIR)/npc_load_test/Vnpc_load_tb
