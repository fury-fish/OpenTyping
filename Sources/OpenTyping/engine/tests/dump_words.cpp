// Used by tools/gen_language_data.py: prints "<keys>\t<text after pressing Space>" for each input line
#include "EngineHarness.h"
#include <iostream>

int main() {
    std::string word;
    while (std::getline(std::cin, word)) {
        std::string text = typeKeys(word + " ");
        text.pop_back();
        std::cout << word << "\t" << text << "\n";
    }
}
