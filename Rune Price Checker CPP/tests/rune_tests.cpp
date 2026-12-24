#include <exception>
#include <iostream>
#include <string>

#include "rune.h"

namespace {

int failures = 0;

void check(bool passed, const std::string& what) {
    if (passed) return;
    std::cerr << "FAILED: " << what << '\n';
    ++failures;
}

template <typename Function>
bool throws(Function function) {
    try {
        function();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

}  // namespace

int main() {
    check(parsePrice("17") == 17, "plain price");
    check(parsePrice("1,234") == 1234, "price with comma");
    check(parsePrice("12.5k") == 12500, "thousands");
    check(parsePrice("1.2m") == 1200000, "millions");
    check(parsePrice("2.1b") == 2100000000LL, "billions");
    for (const char* bad : {"", "k", ".", "1.2.3", "-5", "abc"}) {
        check(throws([&] { parsePrice(bad); }), std::string("rejects \"") + bad + "\"");
    }

    const std::string catalogue = R"({"total":2,"items":[
        {"name":"Air rune","current":{"trend":"neutral","price":18}},
        {"name":"Astral rune","current":{"trend":"neutral","price":"1,050"}}]})";
    check(findRune(catalogue, "Air rune")->currentPrice == 18, "numeric price");
    const Rune astral = findRune(catalogue, "Astral rune").value();
    check(astral.currentPrice == 1050, "text price");
    check(astral.apiIndex == 1, "index");
    check(!findRune(catalogue, "Soul rune"), "missing rune");
    check(!isPastLastPage(catalogue), "page with items");
    check(isPastLastPage(R"({"total":2,"items":[]})"), "page past the end");
    check(throws([] { findRune("<html>", "Air rune"); }), "response that is not JSON");

    if (failures == 0) std::cout << "All tests passed\n";
    return failures == 0 ? 0 : 1;
}
