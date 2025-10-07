#include "cms.h"
#include <algorithm>
#include <new>
#include <limits>

// Jenkins/FNV-like hash with seed; reduce to width
std::size_t CountMinSketch::hashToken(const std::string &token, std::size_t seed) const {
	std::uint64_t hash = 1469598103934665603ull + static_cast<std::uint64_t>(seed) * 1099511628211ull;
	for (unsigned char c : token) {
		hash ^= static_cast<std::uint64_t>(c);
		hash *= 1099511628211ull;
	}
	return static_cast<std::size_t>(hash % static_cast<std::uint64_t>(width));
}

CountMinSketch::CountMinSketch(std::size_t width, std::size_t depth)
	: width(width), depth(depth), table(nullptr) {
	std::size_t total = width * depth;
	table = new std::uint64_t[total];
	for (std::size_t i = 0; i < total; ++i) table[i] = 0;
}

CountMinSketch::~CountMinSketch() {
	delete[] table;
}

void CountMinSketch::add(const std::string &token, std::uint64_t count) {
	for (std::size_t row = 0; row < depth; ++row) {
		std::size_t col = hashToken(token, row + 1);
		table[index(row, col)] += count;
	}
}

std::uint64_t CountMinSketch::estimate(const std::string &token) const {
	std::uint64_t minValue = std::numeric_limits<std::uint64_t>::max();
	for (std::size_t row = 0; row < depth; ++row) {
		std::size_t col = hashToken(token, row + 1);
		std::uint64_t v = table[index(row, col)];
		if (v < minValue) minValue = v;
	}
	return minValue == std::numeric_limits<std::uint64_t>::max() ? 0 : minValue;
}
