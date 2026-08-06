# Basic make file.
CXX = g++

all: smoke

huffman: main.cpp huffman.cpp huffman.hpp
	$(CXX) -g -Wall -Wextra -std=c++20 -o huffman main.cpp huffman.cpp

smoke: huffman
	cd smoke_test && ./smoke_test.sh ../huffman

clean:
	rm -f huffman