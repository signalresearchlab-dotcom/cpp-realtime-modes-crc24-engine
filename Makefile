CXX = g++
CXXFLAGS = -O3 -std=c++17 -Wall -Wextra -march=native

all: modes_crc24_engine

modes_crc24_engine: src/modes_crc24_engine.cpp
	$(CXX) $(CXXFLAGS) src/modes_crc24_engine.cpp -o modes_crc24_engine

clean:
	rm -f modes_crc24_engine
