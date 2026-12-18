CXXCOMPILER := clang++
CXXFLAGS :=  -std=c++20 -Wall -Wextra -Wshadow -MMD -MP
SRCS := $(wildcard src/*.cpp)
OBJS := $(patsubst src/%.cpp,build/%.o,$(SRCS))
DECS := $(OBJS:.o=.d)

.PHONY: clean all

all: dungeon

clean:
	rm -rf build dungeon

dungeon: $(OBJS)
	$(CXXCOMPILER) $^ -o $@

build/%.o: src/%.cpp
	mkdir -p build
	$(CXXCOMPILER) $(CXXFLAGS) -c $< -o $@

-include $(DECS)