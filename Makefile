CXX      := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -g -MMD -MP -Iinclude
BUILD    := build
LIB      := $(BUILD)/libmathengine.a

LIB_SRCS  := $(shell find src -name '*.cpp')
TEST_SRCS := $(shell find tests -name '*_tests.cpp')

LIB_OBJS  := $(LIB_SRCS:%.cpp=$(BUILD)/%.o)
TEST_OBJS := $(TEST_SRCS:%.cpp=$(BUILD)/%.o)
TEST_BINS := $(TEST_SRCS:%.cpp=$(BUILD)/%)

.PHONY: all lib test clean
all: lib $(TEST_BINS)
lib: $(LIB)

$(LIB): $(LIB_OBJS)
	@mkdir -p $(dir $@)
	ar rcs $@ $^

$(TEST_BINS): $(BUILD)/%: $(BUILD)/%.o $(LIB)
	$(CXX) $< $(LIB) -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: all
	@for t in $(TEST_BINS); do echo "== $$t"; ./$$t || exit 1; done

clean:
	rm -rf $(BUILD)

-include $(LIB_OBJS:.o=.d) $(TEST_OBJS:.o=.d)