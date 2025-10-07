#pragma once
#include <string>
#include <cstdint>

class CountMinSketch {
public:
	// width: number of columns per row (<=100 by requirement)
	// depth: number of hash functions/rows
	CountMinSketch(std::size_t width, std::size_t depth);
	~CountMinSketch();

	// non-copyable to keep ownership simple
	CountMinSketch(const CountMinSketch&) = delete;
	CountMinSketch& operator=(const CountMinSketch&) = delete;

	void add(const std::string &token, std::uint64_t count = 1);
	std::uint64_t estimate(const std::string &token) const;

	std::size_t getWidth() const { return width; }
	std::size_t getDepth() const { return depth; }

private:
	std::size_t width;
	std::size_t depth;
	std::uint64_t* table; // flattened depth x width

	std::size_t index(std::size_t row, std::size_t col) const { return row * width + col; }
	std::size_t hashToken(const std::string &token, std::size_t seed) const;
};
