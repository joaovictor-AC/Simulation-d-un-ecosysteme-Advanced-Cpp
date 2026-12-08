CXX ?= g++
CPPFLAGS += -Iinclude -Iexternal
CXXFLAGS ?= -O2 -Wall -std=c++11
LDLIBS += -lX11 -lpthread

TARGET := build/main
SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(patsubst src/%.cpp,build/%.o,$(SOURCES))
DEPS := $(OBJECTS:.o=.d)

.PHONY: all main run clean

all: $(TARGET)

main: $(TARGET)

$(TARGET): $(OBJECTS) Makefile
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

build/%.o: src/%.cpp Makefile | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

clean_results:
	rm -rf results

-include $(DEPS)
