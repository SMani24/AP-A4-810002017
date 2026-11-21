CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -O2

sources := $(wildcard src/*.cpp)
objects := $(patsubst src/%.cpp,.build/%.o,$(sources))

UTCab: $(objects)
	$(CXX) $(LDFLAGS) $(objects) $(LDLIBS) -o $@

.build/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

.PHONY: clean
clean:
	rm -rf .build UTCab

-include $(objects:.o=.d)
