//
//  LanguageDetector.h
//  OpenTyping
//
//  Decides whether the keys of a finished word were meant as English or Vietnamese.
//

#ifndef LanguageDetector_h
#define LanguageDetector_h

#include <string>
#include <vector>
#include "DataType.h"

enum class WordLanguage { Unknown, Vietnamese, English };

/**
 * Forget the language of the previous words
 */
void ldResetContext();

/**
 * Tell the language of the word just finished; Unknown keeps the context
 */
void ldObserve(WordLanguage language);

/**
 * rawWord: typed keys in lower case, only for words Telex has changed
 */
bool ldShouldKeepEnglish(const std::string& rawWord);

/**
 * The user's own choice for a word, always wins
 */
void ldSetOverride(const std::string& rawWord, WordLanguage language);
void ldLoadOverrides(const Byte* data, int size);
void ldSaveOverrides(std::vector<Byte>& outData);

#endif /* LanguageDetector_h */
