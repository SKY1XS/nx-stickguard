CXX ?= c++
test:
	$(CXX) -std=c++17 -O2 -Wall -Iinclude tests/replay.cpp -o tests/replay
	./tests/replay
clean:
	rm -f tests/replay
.PHONY: test clean
