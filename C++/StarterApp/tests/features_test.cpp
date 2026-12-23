// Checks the features without opening a window.
// Returns 0 when everything passes, which is how ctest knows it worked.
#include "Features.h"

#include <iostream>
#include <stdexcept>

static int failures = 0;

static void check(bool passed, const char* description) {
    std::cout << (passed ? "PASS  " : "FAIL  ") << description << '\n';
    if (!passed) {
        ++failures;
    }
}

int main() {
    check(features::greet("Ada") == "Hello, Ada!", "greet uses the name");
    check(features::greet("") == "Hello, World!", "greet handles no name");

    check(features::countWords("") == 0, "empty text has no words");
    check(features::countWords("  one two\tthree ") == 3,
          "countWords ignores extra whitespace");

    bool inRange = true;
    for (int i = 0; i < 1000; ++i) {
        const int roll = features::rollDice(6);
        inRange = inRange && roll >= 1 && roll <= 6;
    }
    check(inRange, "rollDice stays between 1 and 6");

    bool threw = false;
    try {
        features::rollDice(0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    check(threw, "rollDice rejects 0 sides");

    return failures == 0 ? 0 : 1;
}
