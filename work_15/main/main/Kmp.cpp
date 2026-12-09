#include "Kmp.h"
#include <algorithm>
#include <numeric>

using namespace std;

vector<int> prefixFunction(const string& pattern) {
    vector<int> pi(pattern.size());
    for (int i = 1; i < static_cast<int>(pattern.size()); ++i) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) j = pi[j - 1];
        if (pattern[i] == pattern[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

Matches kmp(const string& text, const string& pattern) {
    Matches result;
    if (pattern.empty()) {
        result.positions.resize(text.size() + 1);
        iota(result.positions.begin(), result.positions.end(), 0);
        return result;
    }
    auto pi = prefixFunction(pattern);
    int j = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (j > 0 && text[i] != pattern[j]) j = pi[j - 1];
        if (text[i] == pattern[j]) ++j;
        result.atEnd = j;
        result.longest = max(result.longest, j);
        if (j == static_cast<int>(pattern.size())) {
            result.positions.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return result;
}

string longestPatternSuffix(const string& text, const string& pattern) {
    string reversedText(text.rbegin(), text.rend());
    string reversedPattern(pattern.rbegin(), pattern.rend());
    int length = kmp(reversedText, reversedPattern).longest;
    return pattern.substr(pattern.size() - length);
}