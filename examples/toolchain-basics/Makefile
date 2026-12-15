CXXFLAGS += -std=c++23 -Wall -Wextra -Wpedantic -g -O0
CPPFLAGS += -Iinclude
out := build/make
objects := $(out)/main.o $(out)/math.o

$(out)/hello: $(objects)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(out)/%.o: src/%.cpp | $(out)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(out):
	mkdir -p $@

-include $(objects:.o=.d)

.PHONY: run clean
run: $(out)/hello
	./$(out)/hello

clean:
	$(RM) $(out)/hello $(objects) $(objects:.o=.d)
