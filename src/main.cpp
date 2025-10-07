#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <conio.h> // Windows getch for non-blocking key press

#include "cms.h"
#include "text_processor.h"

static void usage() {
	std::cout << "Usage: cms <titles.txt> [width<=100] [depth]" << std::endl;
}

int main(int argc, char** argv) {
	if (argc < 2) {
		usage();
		return 1;
	}
	std::string inputPath = argv[1];
	std::size_t width = 100; // max 100 by requirement
	std::size_t depth = 5;   // configurable
	if (argc >= 3) {
		width = static_cast<std::size_t>(std::stoul(argv[2]));
		if (width > 100) width = 100; // enforce requirement
	}
	if (argc >= 4) {
		depth = static_cast<std::size_t>(std::stoul(argv[3]));
	}

	CountMinSketch cms(width, depth);
	TextProcessor processor;

	std::ifstream fin(inputPath, std::ios::in | std::ios::binary);
	if (!fin) {
		std::cerr << "Cannot open file: " << inputPath << std::endl;
		return 1;
	}

	std::string line;
	line.reserve(1024);
	char buffer[6]; // 5-char buffer plus null
	std::size_t totalTokens = 0;

	std::cout << "Reading file with 5-char buffer. Press any key to interrupt..." << std::endl;

	while (fin) {
		fin.read(buffer, 5);
		std::streamsize got = fin.gcount();
		if (got <= 0) break;
		buffer[got] = '\0';
		for (std::streamsize i = 0; i < got; ++i) {
			char ch = buffer[i];
			if (ch == '\n' || ch == '\r') {
				if (!line.empty()) {
					totalTokens += processor.forEachToken(line, [&](const std::string& t){ cms.add(t, 1); });
					line.clear();
				}
			} else {
				line.push_back(ch);
			}
		}
		if (_kbhit()) { // user interruption
			_getch();
			break;
		}
	}
	// process remaining
	if (!line.empty()) {
		totalTokens += processor.forEachToken(line, [&](const std::string& t){ cms.add(t, 1); });
	}

	std::cout << "Loaded tokens: " << totalTokens << std::endl;

	// interactive query loop
	std::string query;
	while (true) {
		std::cout << "Enter comma-separated words (or empty to exit): ";
		std::getline(std::cin, query);
		if (query.empty()) break;
		// split by comma manually to avoid STL containers
		std::string word;
		for (char c : query) {
			if (c == ',') {
				if (!word.empty()) {
					std::uint64_t est = cms.estimate(word);
					double percent = totalTokens == 0 ? 0.0 : (static_cast<double>(est) * 100.0 / static_cast<double>(totalTokens));
					std::cout << word << ": count=" << est << ", percent=" << percent << "% ";
				}
				word.clear();
			} else if (!std::isspace(static_cast<unsigned char>(c))) {
				word.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
			}
		}
		if (!word.empty()) {
			std::uint64_t est = cms.estimate(word);
			double percent = totalTokens == 0 ? 0.0 : (static_cast<double>(est) * 100.0 / static_cast<double>(totalTokens));
			std::cout << word << ": count=" << est << ", percent=" << percent << "%";
		}
		std::cout << '\n';
	}
	return 0;
}
