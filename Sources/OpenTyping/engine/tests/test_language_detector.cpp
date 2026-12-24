#include "EngineHarness.h"
#include "../LanguageDetector.h"

static void testContext() {
    ldResetContext();
    CHECK(ldShouldKeepEnglish("test"));
    CHECK(!ldShouldKeepEnglish("car"));
    CHECK(!ldShouldKeepEnglish("been")); // close call without context: bên
    CHECK(!ldShouldKeepEnglish("moiws")); // not an English word
    ldObserve(WordLanguage::Vietnamese);
    CHECK(!ldShouldKeepEnglish("too"));
    CHECK(ldShouldKeepEnglish("for"));
    ldObserve(WordLanguage::Unknown); // keeps the context
    CHECK(!ldShouldKeepEnglish("too"));
    ldObserve(WordLanguage::English);
    CHECK(ldShouldKeepEnglish("car"));
    CHECK(!ldShouldKeepEnglish("sex"));
    ldResetContext();
    CHECK(!ldShouldKeepEnglish("car"));
}

static void testOverrides() {
    ldResetContext();
    ldSetOverride("test", WordLanguage::Vietnamese);
    ldSetOverride("moiws", WordLanguage::English);
    CHECK(!ldShouldKeepEnglish("test"));
    CHECK(ldShouldKeepEnglish("moiws"));

    std::vector<Byte> saved;
    ldSaveOverrides(saved);
    ldLoadOverrides(NULL, 0);
    CHECK(ldShouldKeepEnglish("test"));
    CHECK(!ldShouldKeepEnglish("moiws"));
    ldLoadOverrides(saved.data(), (int)saved.size());
    CHECK(!ldShouldKeepEnglish("test"));
    CHECK(ldShouldKeepEnglish("moiws"));
}

static void testDamagedOverridesAreIgnored() {
    std::vector<Byte> saved;
    ldSaveOverrides(saved);
    for (int size = 0; size < (int)saved.size(); size++) {
        std::vector<Byte> cut(saved.begin(), saved.begin() + size); // exact allocation: the sanitizer sees any overread
        ldLoadOverrides(cut.data(), size);
    }
    const Byte badLanguage[] = {4, 't', 'e', 's', 't', 99};
    ldLoadOverrides(badLanguage, sizeof(badLanguage));
    CHECK(ldShouldKeepEnglish("test"));
}

int main() {
    testContext();
    testOverrides();
    testDamagedOverridesAreIgnored();
    return finishTests();
}
