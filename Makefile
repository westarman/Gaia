# ---------------------------------------------------------------------------
#  Gaia Simulator - Makefile
#
#  make              build the optimised program  -> ./gaia
#  make run          build (if needed) and start it
#  make DEBUG=1      build a debug version         -> ./gaia_debug
#                    (no optimisation, debugger info, crashes on out-of-bounds
#                     / undefined behaviour with a report of where it happened)
#  make clean        delete everything the build produced
# ---------------------------------------------------------------------------

# ---- settings -------------------------------------------------------------
CXX      := g++
CXXSTD   := c++20
CXXFLAGS := -std=$(CXXSTD) -Wall -Wno-sign-compare -Iheaders -MMD -MP
LDFLAGS  :=

SRC_DIR  := src

ifdef DEBUG
    CXXFLAGS  += -O0 -g -fsanitize=address,undefined
    LDFLAGS   += -fsanitize=address,undefined
    BUILD_DIR := build/debug
    TARGET    := gaia_debug
else
    CXXFLAGS  += -O2
    BUILD_DIR := build/release
    TARGET    := gaia
endif

# ---- file lists (computed automatically) ----------------------------------
SRCS := $(wildcard $(SRC_DIR)/*.cpp)                 # src/board.cpp src/tiles.cpp ...
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)    # build/release/board.o ...
DEPS := $(OBJS:.o=.d)                                # build/release/board.d ...

# ---- rules ----------------------------------------------------------------
# first rule = what plain `make` does
all: $(TARGET)

# link: glue all .o files into the program
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

# compile: one .cpp -> one .o (only re-run when that .cpp or a header it uses changed)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build gaia gaia_debug

# header dependency lists written by the compiler (-MMD -MP)
-include $(DEPS)

.PHONY: all run clean
