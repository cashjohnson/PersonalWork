#pragma once

#include <cstddef>
#include <optional>
#include <string>

struct Rune {
    std::string name;
    std::size_t apiIndex = 0;  // position on its page of the API's item list
    long long currentPrice = 0;
};

// Converts a price as the API writes it ("1,234", "12.5k", "1.2m") to gp.
// Throws std::runtime_error if the text is not a price.
long long parsePrice(std::string text);

// Finds the rune called `name` on one page of the catalogue; empty if it is not there.
// Throws std::exception if the page is malformed.
std::optional<Rune> findRune(const std::string& catalogueJson, const std::string& name);

// True if the page lists no items, meaning it is past the end of the catalogue.
bool isPastLastPage(const std::string& catalogueJson);
