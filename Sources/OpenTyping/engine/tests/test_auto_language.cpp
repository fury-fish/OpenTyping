#include "EngineHarness.h"
#include "../LanguageData.h"
#include "../LanguageDetector.h"
#include <fstream>
#include <sstream>

static std::string typeWith(int autoDetect, const std::string& keys) {
    vAutoDetectLanguage = autoDetect;
    return typeKeys(keys);
}

static void testKeepsEnglish() {
    vAutoDetectLanguage = 1;
    CHECK_EQ(typeKeys("test "), "test ");
    CHECK_EQ(typeKeys("Test, "), "Test, ");
    CHECK_EQ(typeKeys("TEST "), "TEST ");
    CHECK_EQ(typeKeys("test! "), "test! ");
    CHECK_EQ(typeKeys("sorry "), "sorry ");
    CHECK_EQ(typeKeys("this is for us "), "this is for us ");
}

static void testKeepsVietnamese() {
    vAutoDetectLanguage = 1;
    CHECK_EQ(typeKeys("toi ddang hocj "), "toi đang học ");
    CHECK_EQ(typeKeys("minhf thichs too phowr "), "mình thích tô phở ");
    CHECK_EQ(typeKeys("nhaf been nayf "), "nhà bên này ");
    CHECK_EQ(typeKeys("guwir file test cho anh "), "gửi file test cho anh ");
    CHECK_EQ(typeKeys("tesst "), "test "); // the usual way to escape a tone still works
}

static void testContextIsForgottenAfterClick() {
    vAutoDetectLanguage = 1;
    CHECK_EQ(typeKeys("this car "), "this car ");
    CHECK_EQ(typeKeys("car "), "cả "); // typeKeys clicks first
}

static void testEditedWords() {
    CHECK_EQ(typeWith(1, "moiws<s "), typeWith(0, "moiws<s "));
    CHECK_EQ(typeWith(1, "test<<st "), typeWith(0, "test<<st "));
    CHECK_EQ(typeWith(1, "tep<st "), "test "); // nothing was changed yet, the keys are still known
    CHECK_EQ(typeWith(1, "test hello<<<<<<s "), "tests ");
}

static void testUpperCaseFirstCharacter() {
    vUpperCaseFirstChar = 1;
    CHECK_EQ(typeWith(1, "ok. test "), "ok. Test ");
    vUpperCaseFirstChar = 0;
    clickMouse();
}

// the platform calls vKeyInit again after the computer wakes up
static void testInitForgetsHalfTypedWord() {
    typeWith(1, "test a");
    vKeyInit();
    screen.clear();
    for (char c : std::string("test ")) pressKey(c);
    CHECK_EQ(wideStringToUtf8(screen), "test ");
}

// these end a word without starting a new session
static void testWordAfterBracketOrMacro() {
    vInputType = vSimpleTelex1;
    CHECK_EQ(typeWith(1, "[test "), "[test ");
    CHECK_EQ(typeWith(1, "moiws[test "), "mới[test ");
    vInputType = vTelex;
    vUseMacro = 1;
    addMacro("btw", "by the way");
    CHECK_EQ(typeWith(1, "btw,test "), "by the way,test ");
    deleteMacro("btw");
    vUseMacro = 0;
}

// a restored word is sent together with the key that ended it, and that would lose Command or Control
static void testShortcutsAreLeftAlone() {
    for (const char* word : {"test", "ufwt"}) {
        typeWith(1, word);
        vKeyHandleEvent(vKeyEvent::Keyboard, vKeyEventState::KeyDown, KEY_RETURN, 0, true);
        CHECK_EQ((long long)hook->code, (long long)vDoNothing);
    }
}

static void testMacroWins() {
    vUseMacro = 1;
    addMacro("tét", "kiem tra"); // macros are matched against the text on screen
    CHECK_EQ(typeWith(1, "test "), "kiem tra ");
    CHECK_EQ(typeWith(1, "test,"), "kiem tra,");
    deleteMacro("tét");
    vUseMacro = 0;
}

static void testOffAndVniAreUnchanged() {
    for (int n = 0; n < kLanguageScoreCount; n++) {
        const std::string keys = std::string(kLanguageScores[n].word) + " ";
        CHECK(typeWith(0, keys) != keys); // the table only has words the engine changes
        vInputType = vVNI;
        CHECK_EQ(typeWith(1, keys), typeWith(0, keys));
        vInputType = vTelex;
    }
}

// "mới" => "moiws"
static std::string toTelex(const std::string& text) {
    static const struct { const wchar_t* letters; const char* keys; } vowels[] = {
        {L"aáàảãạ", "a"}, {L"ăắằẳẵặ", "aw"}, {L"âấầẩẫậ", "aa"}, {L"eéèẻẽẹ", "e"}, {L"êếềểễệ", "ee"}, {L"iíìỉĩị", "i"},
        {L"oóòỏõọ", "o"}, {L"ôốồổỗộ", "oo"}, {L"ơớờởỡợ", "ow"}, {L"uúùủũụ", "u"}, {L"ưứừửữự", "uw"}, {L"yýỳỷỹỵ", "y"}};
    std::string keys;
    int tone = 0;
    for (wchar_t c : utf8ToWideString(text)) {
        if (c == L'đ') { keys += "dd"; continue; }
        bool isVowel = false;
        for (const auto& vowel : vowels) {
            const wchar_t* found = c ? wcschr(vowel.letters, c) : NULL;
            if (!found) continue;
            keys += vowel.keys;
            if (found != vowel.letters) tone = (int)(found - vowel.letters);
            isVowel = true;
        }
        if (isVowel) continue;
        if (c > 127) { failures++; printf("fixture: letter %x is not supported\n", (int)c); }
        keys += (char)c;
    }
    return tone ? keys + " sfrxj"[tone] : keys;
}

// each sentence is typed on its own, without help from the sentences before it
static double accuracy(const char* path) {
    std::ifstream file(path);
    std::string line;
    int total = 0, correct = 0, sentences = 0;
    while (std::getline(file, line)) {
        std::istringstream words(line);
        std::string word, keys;
        while (words >> word) {
            const std::string mark = strchr(",.?!", word.back()) ? word.substr(word.size() - 1) : "";
            keys += toTelex(word.substr(0, word.size() - mark.size())) + mark + " ";
        }
        std::istringstream typed(typeWith(1, keys)), wanted(line);
        std::string got, want;
        while (wanted >> want) {
            typed >> got;
            total++;
            if (got == want) correct++;
            else printf("    %s: '%s' became '%s' in: %s\n", path, want.c_str(), got.c_str(), line.c_str());
        }
        sentences++;
    }
    CHECK_EQ((long long)sentences, 100LL);
    printf("%s: %d/%d words correct, %.2f%%\n", path, correct, total, 100.0 * correct / total);
    return 100.0 * correct / total;
}

int main() {
    testKeepsEnglish();
    testKeepsVietnamese();
    testContextIsForgottenAfterClick();
    testEditedWords();
    testUpperCaseFirstCharacter();
    testInitForgetsHalfTypedWord();
    testWordAfterBracketOrMacro();
    testShortcutsAreLeftAlone();
    testMacroWins();
    testOffAndVniAreUnchanged();
    CHECK(accuracy("fixtures/vi.txt") >= 99.5);
    CHECK(accuracy("fixtures/en.txt") >= 97.0);
    return finishTests();
}
