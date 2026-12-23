// Features.h - declares WHAT the app can do.
//
// Nothing here knows about windows or buttons. That keeps the logic easy to
// test and lets you change the GUI without touching it.
#pragma once

#include <string>

namespace features {

// Returns a greeting. An empty name greets the world.
std::string greet(const std::string& name);

// Returns a random whole number from 1 to `sides`.
// Throws std::invalid_argument if `sides` is less than 1.
int rollDice(int sides);

// Counts the words in `text`, where words are separated by whitespace.
int countWords(const std::string& text);

}  // namespace features
