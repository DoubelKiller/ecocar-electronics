CXX ?= c++
CXXFLAGS ?= -O2 -Wall -Wextra -Werror -pedantic

.PHONY: check clean
check:
	mkdir -p build
	$(CXX) $(CXXFLAGS) -std=c++17 verify.cpp -o build/ecocar-check
	./build/ecocar-check

clean:
	rm -f build/ecocar-check
