//
//  LanguageDetector.cpp
//  OpenTyping
//

#include "LanguageDetector.h"
#include "LanguageData.h"
#include <algorithm>
#include <cstring>
#include <map>

// added to the word score, same unit: 10 * ln(odds)
static const int VIETNAMESE_CONTEXT = -40;
static const int NEUTRAL_CONTEXT = -12; // people turn this keyboard on to type Vietnamese
static const int ENGLISH_CONTEXT = 22;

static int _context = NEUTRAL_CONTEXT;
static std::map<std::string, WordLanguage> _overrides;

void ldResetContext() {
    _context = NEUTRAL_CONTEXT;
}

void ldObserve(WordLanguage language) {
    if (language == WordLanguage::Vietnamese)
        _context = VIETNAMESE_CONTEXT;
    else if (language == WordLanguage::English)
        _context = ENGLISH_CONTEXT;
}

bool ldShouldKeepEnglish(const std::string& rawWord) {
    const auto choice = _overrides.find(rawWord);
    if (choice != _overrides.end())
        return choice->second == WordLanguage::English;
    
    const LanguageScore* end = kLanguageScores + kLanguageScoreCount;
    const LanguageScore* found = std::lower_bound(kLanguageScores, end, rawWord.c_str(),
        [](const LanguageScore& item, const char* word) { return strcmp(item.word, word) < 0; });
    return found != end && rawWord == found->word && found->score + _context > 0;
}

void ldSetOverride(const std::string& rawWord, WordLanguage language) {
    _overrides[rawWord] = language;
}

// each item: word length, word, language
void ldLoadOverrides(const Byte* data, int size) {
    _overrides.clear();
    int cursor = 0;
    while (cursor < size) {
        const int length = data[cursor++];
        if (cursor + length + 1 > size)
            return;
        const std::string word((const char*)data + cursor, length);
        cursor += length;
        const WordLanguage language = (WordLanguage)data[cursor++];
        if (language == WordLanguage::Vietnamese || language == WordLanguage::English)
            _overrides[word] = language;
    }
}

void ldSaveOverrides(std::vector<Byte>& outData) {
    outData.clear();
    for (const auto& item : _overrides) {
        outData.push_back((Byte)item.first.size()); // a word has at most MAX_BUFF keys
        outData.insert(outData.end(), item.first.begin(), item.first.end());
        outData.push_back((Byte)item.second);
    }
}
