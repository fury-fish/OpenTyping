//
//  LanguageData.h
//  OpenTyping
//
//  English words that Telex would change, scored against the Vietnamese word they turn into.
//

#ifndef LanguageData_h
#define LanguageData_h

struct LanguageScore {
    const char* word;
    signed char score; // 10 * ln(P(English word) / P(Vietnamese word)); above 0: more likely English
};

extern const LanguageScore kLanguageScores[]; // sorted by strcmp
extern const int kLanguageScoreCount;

#endif /* LanguageData_h */
