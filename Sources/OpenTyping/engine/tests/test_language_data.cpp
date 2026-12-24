#include "EngineHarness.h"
#include "../LanguageData.h"
#include <cstring>

static int scoreOf(const char* word) {
    for (int n = 0; n < kLanguageScoreCount; n++)
        if (strcmp(kLanguageScores[n].word, word) == 0) return kLanguageScores[n].score;
    return -1000; // not in the table
}

int main() {
    CHECK(kLanguageScoreCount >= 1300 && kLanguageScoreCount <= 1800);
    for (int n = 0; n < kLanguageScoreCount; n++) {
        const char* word = kLanguageScores[n].word;
        CHECK(*word && strspn(word, "abcdefghijklmnopqrstuvwxyz") == strlen(word));
        if (n > 0) CHECK(strcmp(kLanguageScores[n - 1].word, word) < 0);
    }
    for (const char* word : {"for", "this", "test"}) CHECK(scoreOf(word) > 40);
    for (const char* word : {"did", "car", "sex"}) CHECK(scoreOf(word) < 0 && scoreOf(word) > -1000);
    for (const char* word : {"hello", "user"}) CHECK_EQ((long long)scoreOf(word), (long long)-1000);
    return finishTests();
}
