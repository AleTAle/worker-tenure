CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
worker: main.cpp worker.cpp worker.hpp
	$(CXX) $(CXXFLAGS) main.cpp worker.cpp -o $@
tests: tests.cpp worker.cpp worker.hpp
	$(CXX) $(CXXFLAGS) tests.cpp worker.cpp -o $@
.PHONY: test clean
test: tests worker
	./tests
	sh cli-test.sh
clean:
	rm -f tests worker
