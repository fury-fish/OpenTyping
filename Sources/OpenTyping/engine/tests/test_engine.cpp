#include "EngineHarness.h"

int main() {
    CHECK_EQ(typeKeys("moiws "), "mới ");
    CHECK_EQ(typeKeys("nguwowif "), "người ");
    CHECK_EQ(typeKeys("tieengs vieetj "), "tiếng việt ");
    CHECK_EQ(typeKeys("Tieengs, "), "Tiếng, ");
    CHECK_EQ((long long)typeKeys("were").find('\0'), (long long)std::string::npos);
    CHECK_EQ(typeKeys("were"), "uể"); // same as "tuweer" => "tuể"
    CHECK_EQ(typeKeys("tuweer"), "tuể");
    return finishTests();
}
