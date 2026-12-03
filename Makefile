CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -pedantic
BIN_DIR ?= bin

days := $(basename $(wildcard day*.cpp))

.PHONY: all $(days)
all: $(days)

$(days): %: $(BIN_DIR)/%

$(BIN_DIR)/%: %.cpp | $(BIN_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LDFLAGS) -o $@ $(LDLIBS)

$(BIN_DIR):
	mkdir -p $@
