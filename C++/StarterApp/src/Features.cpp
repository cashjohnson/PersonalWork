// Features.cpp - defines HOW each feature works.
#include "Features.h"

#include <random>
#include <sstream>
#include <stdexcept>

namespace features {

std::string greet(const std::string& name) {
    if (name.empty()) {
        return "Hello, World!";
    }
    return "Hello, " + name + "!";
}

int rollDice(int sides) {
    if (sides < 1) {
        throw std::invalid_argument("A dice needs at least 1 side");
    }
    // `static` means the generator is created once and then remembered between
    // calls, so each roll continues the random sequence.
    static std::mt19937 generator{std::random_device{}()};
    std::uniform_int_distribution<int> distribution(1, sides);
    return distribution(generator);
}

int countWords(const std::string& text) {
    std::istringstream stream(text);
    std::string word;
    int count = 0;
    while (stream >> word) {  // >> skips whitespace and reads one word
        ++count;
    }
    return count;
}

}  // namespace features
