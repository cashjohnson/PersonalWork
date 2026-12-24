#include "rune.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <stdexcept>

#include <nlohmann/json.hpp>

long long parsePrice(std::string text) {
    const std::string original = text;
    text.erase(std::remove_if(text.begin(), text.end(),
                              [](unsigned char c) { return c == ',' || std::isspace(c); }),
               text.end());

    double multiplier = 1;
    if (!text.empty()) {
        switch (std::tolower(static_cast<unsigned char>(text.back()))) {
            case 'k': multiplier = 1e3; break;
            case 'm': multiplier = 1e6; break;
            case 'b': multiplier = 1e9; break;
        }
        if (multiplier != 1) text.pop_back();
    }

    if (text.empty() || text.find_first_not_of("0123456789.") != std::string::npos ||
        std::count(text.begin(), text.end(), '.') > 1 || text == "." || text.size() > 15) {
        throw std::runtime_error("Unrecognised price \"" + original + "\"");
    }
    return std::llround(std::stod(text) * multiplier);
}

std::optional<Rune> findRune(const std::string& catalogueJson, const std::string& name) {
    const auto data = nlohmann::json::parse(catalogueJson);
    const auto& items = data.at("items");
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (items.at(i).at("name") != name) continue;
        // The API sends small prices as numbers and larger ones as text.
        const auto& price = items.at(i).at("current").at("price");
        return Rune{
            name, i,
            price.is_string() ? parsePrice(price.get<std::string>()) : price.get<long long>()};
    }
    return std::nullopt;
}

bool isPastLastPage(const std::string& catalogueJson) {
    return nlohmann::json::parse(catalogueJson).at("items").empty();
}
