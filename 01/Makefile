CXX      ?= g++
CXXFLAGS ?= -std=c++26 -Wall -Wextra -Wpedantic -O2

all: solution

solution: solution.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

.PHONY: clean
clean:
	rm -f solution
