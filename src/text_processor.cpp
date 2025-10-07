#include "text_processor.h"
#include <cctype>

TextProcessor::TextProcessor()
	: sentenceStartNonAlnum(std::regex(R"(^[^A-Za-z0-9])")),
	  pathLike(std::regex(R"(/)")),
	  underscore(std::regex(R"(_)")),
	  nonAlnumPunct(std::regex(R"([^A-Za-z0-9]+)")) // split on any non-alnum
{}

bool TextProcessor::shouldIgnore(const std::string &title) const {
	if (std::regex_search(title, sentenceStartNonAlnum)) return true;
	if (std::regex_search(title, pathLike)) return true;
	return false;
}

std::size_t TextProcessor::forEachToken(const std::string &title, const std::function<void(const std::string&)> &callback) const {
	if (shouldIgnore(title)) return 0;
	std::size_t produced = 0;
	std::sregex_token_iterator it(title.begin(), title.end(), nonAlnumPunct, -1);
	std::sregex_token_iterator end;
	for (; it != end; ++it) {
		std::string token = *it;
		if (token.empty()) continue;
		for (char &c : token) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
		if (std::regex_search(token, underscore)) continue;
		callback(token);
		++produced;
	}
	return produced;
}
