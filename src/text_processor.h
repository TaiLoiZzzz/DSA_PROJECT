#pragma once
#include <string>
#include <regex>
#include <functional>

class TextProcessor {
public:
	TextProcessor();
	// Yield tokens to callback; returns number of tokens produced
	std::size_t forEachToken(const std::string &title, const std::function<void(const std::string&)> &callback) const;

	// Check whether a title should be ignored based on rules
	bool shouldIgnore(const std::string &title) const;

private:
	// Precompiled regex patterns per requirements
	std::regex sentenceStartNonAlnum;   // first char is punctuation (not letter or digit)
	std::regex pathLike;                // contains '/'
	std::regex underscore;              // contains '_'
	std::regex nonAlnumPunct;           // split by any non-alnum
};
