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

# --- limits whiteboard ---
LIMITS_SRCS := whiteboard/limits/limits.cpp $(shell find src -name '*.cpp')
LIMITS_HDRS := $(shell find include -name '*.h' -o -name '*.hpp')
LIMITS_BIN  := build/limits

.PHONY: limits run-limits clean-limits

limits: $(LIMITS_BIN)

$(LIMITS_BIN): $(LIMITS_SRCS) $(LIMITS_HDRS)
	@mkdir -p build
	c++ -std=c++20 -Wall -Wextra -pedantic -g -Iinclude $(LIMITS_SRCS) -o $@

run-limits: $(LIMITS_BIN)
	./$(LIMITS_BIN)

clean-limits:
	rm -f $(LIMITS_BIN)

DERIV_SRCS := include/mathengine/calculus/derivatives.cpp $(shell find src -name '*.cpp')
DERIV_HDRS := $(shell find include -name '*.hpp')
DERIV_BIN  := build/derivatives

.PHONY: run-derivatives

$(DERIV_BIN): $(DERIV_SRCS) $(DERIV_HDRS)
	@mkdir -p build
	c++ -std=c++20 -Wall -Wextra -pedantic -g -Iinclude $(DERIV_SRCS) -o $@

run-derivatives: $(DERIV_BIN)
	./$(DERIV_BIN)
