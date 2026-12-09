CXX ?= g++
CPPFLAGS += -Iinclude -Iexternal
CXXFLAGS ?= -O2 -Wall -std=c++11
LDLIBS += -lX11 -lpthread

TARGET := build/main
SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(patsubst src/%.cpp,build/%.o,$(SOURCES))
DEPS := $(OBJECTS:.o=.d)
# Les tests utilisent le moteur sans lancer la fenetre graphique.
TEST_OBJECTS := $(filter-out build/main.o build/Aquarium.o,$(OBJECTS))

.PHONY: all main run clean test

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

TESTS := $(patsubst tests/%.cpp,build/%,$(wildcard tests/test_*.cpp))

# Isole les CSV produits par les tests des resultats des simulations manuelles.
test: $(TESTS)
	@mkdir -p build/test-runs
	@set -e; for t in $(abspath $(TESTS)); do (cd build/test-runs && "$$t"); done

build/test_%: tests/test_%.cpp $(TEST_OBJECTS) Makefile | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -UNDEBUG -MMD -MP -MF $@.d $(LDFLAGS) -o $@ $< $(TEST_OBJECTS) $(LDLIBS)

clean:
	rm -rf build

clean_results:
	rm -rf results

# Dependances generees par le compilateur pour suivre les changements d'en-tetes.
-include $(DEPS)
-include $(addsuffix .d,$(TESTS))
