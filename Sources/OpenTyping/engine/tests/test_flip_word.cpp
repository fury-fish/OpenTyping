#include "EngineHarness.h"
#include "../LanguageDetector.h"

static std::string typeFresh(const std::string& keys) {
    ldLoadOverrides(NULL, 0); // forget what earlier checks taught
    return typeKeys(keys);
}

int main() {
    vAutoDetectLanguage = 1;
    CHECK_EQ(typeFresh("test ~"), "tét ");
    CHECK_EQ(typeFresh("test ~~"), "test ");
    CHECK_EQ(typeFresh("Test ~"), "Tét ");
    CHECK_EQ(typeFresh("car ~"), "car ");
    CHECK_EQ(typeFresh("car.~"), "car.");
    CHECK_EQ(typeFresh("car?~"), "car?");
    CHECK_EQ(typeFresh("sorry ~"), "sory ");
    CHECK_EQ(typeFresh("anh car ~"), "anh car ");

    // learned, in both directions
    CHECK_EQ(typeFresh("test ~test "), "tét tét ");
    CHECK_EQ(typeFresh("car ~car "), "car car ");

    // the caret is no longer right behind that word, or there is nothing to flip
    CHECK_EQ(typeFresh("car, ~"), "cả, ");
    CHECK_EQ(typeFresh("test a~"), "test a");
    CHECK_EQ(typeFresh("test  ~"), "test  ");
    CHECK_EQ(typeFresh("test <~"), "test");
    CHECK_EQ(typeFresh("toi ~"), "toi ");
    CHECK_EQ(typeFresh("~"), "");
    typeFresh("test ");
    clickMouse();
    CHECK(!vFlipLastWord());
    typeFresh("test");
    vKeyHandleEvent(vKeyEvent::Keyboard, vKeyEventState::KeyDown, KEY_RETURN);
    CHECK(!vFlipLastWord());

    // the flipped word can still be edited
    CHECK_EQ(typeFresh("test ~<<nf "), "tèn ");
    CHECK_EQ(typeFresh("car ~<ds "), "cards ");
    CHECK_EQ(typeFresh("test.~<<nf "), "tèn ");

    vAutoDetectLanguage = 0;
    CHECK_EQ(typeFresh("test ~"), "tét ");
    vAutoDetectLanguage = 1;
    vInputType = vVNI;
    CHECK_EQ(typeFresh("te1t ~"), "tét ");
    return finishTests();
}
