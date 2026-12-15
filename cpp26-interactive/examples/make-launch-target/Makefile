CXXFLAGS += -std=c++98 -Wall -Wextra -pedantic

.PHONY: start
start: launcher
	./launcher

launcher: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o launcher
