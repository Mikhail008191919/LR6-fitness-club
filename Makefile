CXX = g++
PG_CONFIG ?= pg_config
CPPFLAGS += -I$(shell $(PG_CONFIG) --includedir)
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
LDFLAGS += -L$(shell $(PG_CONFIG) --libdir)
LDLIBS = -lpq
SOURCES = $(wildcard src/*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)

all: main
main: $(OBJECTS)
	$(CXX) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@
src/%.o: src/%.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@
test: main
	./main --self-test
clean:
	rm -f main src/*.o src/*.d
-include $(OBJECTS:.o=.d)
.PHONY: all test clean
