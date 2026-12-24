#include "EngineHarness.h"

int main() {
    CHECK_EQ(typeKeys("moiws "), "mới ");
    CHECK_EQ(typeKeys("nguwowif "), "người ");
    CHECK_EQ(typeKeys("tieengs vieetj "), "tiếng việt ");
    CHECK_EQ(typeKeys("Tieengs, "), "Tiếng, ");
    CHECK_EQ((long long)typeKeys("were").find('\0'), (long long)std::string::npos);
    CHECK_EQ(typeKeys("were"), "uể"); // same as "tuweer" => "tuể"
    CHECK_EQ(typeKeys("tuweer"), "tuể");
    CHECK_EQ(typeKeys("aafa"), "àa"); // undo ^ on a vowel that already has a tone
    CHECK_EQ(typeKeys("uwfw"), "ùw");
    // typeKeys clicks the mouse first: a half-typed invalid word must not leak into the next one
    typeKeys("ufww");
    CHECK_EQ(typeKeys("moiws"), "mới");
    // going back to an earlier word: its keys are gone, so it must not be "restored" from the new ones
    CHECK_EQ(typeKeys("tets x<<g "), "tétg ");
    CHECK_EQ(typeKeys("moiws<s "), "mơs ");
    return finishTests();
}
