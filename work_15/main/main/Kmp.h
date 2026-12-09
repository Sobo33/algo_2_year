#pragma once
#include <string>
#include <vector>

struct Matches {
    std::vector<int> positions;
    int longest = 0;
    int atEnd = 0;
};

std::vector<int> prefixFunction(const std::string& pattern);
Matches kmp(const std::string& text, const std::string& pattern);
std::string longestPatternSuffix(const std::string& text, const std::string& pattern);