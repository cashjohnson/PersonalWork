// Stand-alone C++ version of "Rune Price Checker/runePriceChecker.py".
// Downloads current Grand Exchange prices, then says which runes are worth
// buying from vendors and how to reach each shop.

#include <cctype>
#include <chrono>
#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "http.h"
#include "rune.h"

namespace {

const std::vector<std::string> kRuneNames = {
    "Air rune",    "Body rune",  "Earth rune",  "Fire rune", "Water rune",
    "Mind rune",   "Cosmic rune", "Chaos rune", "Nature rune", "Law rune",
    "Death rune",  "Astral rune", "Blood rune", "Soul rune",
};

struct BuyRule {
    std::string rune;
    long long buyAbove;  // worth buying when the Grand Exchange price is above this
    std::string message;
    bool wildernessOnly;
};

const std::vector<BuyRule> kBuyRules = {
    {"Fire rune", 17, "Buy Fire Runes", false},
    {"Water rune", 17, "Buy Water Runes", false},
    {"Air rune", 17, "Buy Air Runes", false},
    {"Earth rune", 17, "Buy Earth Runes", false},
    {"Mind rune", 17, "Buy Mind Runes", false},
    {"Body rune", 16, "Buy Body Runes", false},
    {"Nature rune", 372, "Buy Nature Rune", true},
    {"Chaos rune", 140, "Buy Chaos Rune", false},
    {"Law rune", 378, "Buy Law Rune", true},
    {"Cosmic rune", 232, "Buy Cosmic Rune", true},
    {"Death rune", 310, "Buy Death Rune", false},
};

using RuneMap = std::map<std::string, Rune>;

// Downloads one page of the runes, spells and teleports whose names start with `letter`.
std::string downloadPage(char letter, int page) {
    const std::string path =
        std::string("/m=itemdb_rs/api/catalogue/items.json?category=32&alpha=") + letter +
        "&page=" + std::to_string(page);
    // When it is asked too often, the API answers with an empty page.
    constexpr int kAttempts = 3;
    for (int attempt = 1; attempt <= kAttempts; ++attempt) {
        if (attempt > 1) std::this_thread::sleep_for(std::chrono::seconds(3));
        std::string body = httpsGet("services.runescape.com", path);
        if (!body.empty()) return body;
    }
    throw std::runtime_error("The API sent an empty response; try again in a minute");
}

// Several runes share a page, so downloaded pages are kept here.
using PageCache = std::map<std::pair<char, int>, std::string>;

Rune downloadRune(const std::string& name, PageCache& pages) {
    const char letter = static_cast<char>(std::tolower(static_cast<unsigned char>(name.front())));
    constexpr int kMaxPages = 20;
    for (int number = 1; number <= kMaxPages; ++number) {
        auto page = pages.find({letter, number});
        if (page == pages.end()) {
            page = pages.emplace(std::make_pair(letter, number), downloadPage(letter, number)).first;
        }
        if (const auto rune = findRune(page->second, name)) return *rune;
        if (isPastLastPage(page->second)) break;
    }
    throw std::runtime_error("The API does not list it");
}

RuneMap downloadRunes() {
    RuneMap runes;
    PageCache pages;

    std::cout << "Downloading values from Runescape API!\n";
    std::cout << "0/" << kRuneNames.size() << std::endl;
    for (std::size_t i = 0; i < kRuneNames.size(); ++i) {
        const std::string& name = kRuneNames[i];
        try {
            runes[name] = downloadRune(name, pages);
        } catch (const std::exception& error) {
            std::cerr << "Could not get the price of " << name << ": " << error.what() << std::endl;
        }
        std::cout << i + 1 << '/' << kRuneNames.size() << std::endl;
    }
    return runes;
}

void showValues(const Rune& rune) {
    std::cout << "This is " << rune.name << '\n'
              << "The apiIndex = " << rune.apiIndex << '\n'
              << "The current price = " << rune.currentPrice << "\n\n";
}

void priceCheck(const RuneMap& runes, bool wilderness) {
    std::cout << '\n';
    for (const BuyRule& rule : kBuyRules) {
        if (rule.wildernessOnly && !wilderness) continue;
        const auto rune = runes.find(rule.rune);
        if (rune == runes.end()) {
            std::cout << "(" << rule.rune << " not checked: no price)\n";
        } else if (rune->second.currentPrice > rule.buyAbove) {
            std::cout << rule.message << '\n';
        }
    }
    std::cout << '\n';
}

void showShops() {
    std::cout <<
        // 1 Carwen Essencebinder Magical Runes Shop
        "Teleport to the Burthrope lodestone, run east to Carwen Essencebinder Magical Runes Shop\n\n"
        // 2 Aubury's Rune Shop
        "Teleport to the Varrock lodestone, run north-east to Aubury's Rune Shop\n\n"
        // 3 Ali's Discount Wares
        "Teleport to the Al Kharid lodestone, run north to Ali's Discount Wares\n"
        "Opening Ali's rune shop requires talking to him and selecting the appropriate dialogue "
        "options (\"I would like to have a look at your selection of runes.\" and \"Buy elemental "
        "runes.\")\n\n"
        // 4 Betty's Magic Emporium
        "Teleport to the Port Sarim lodestone, run north to Betty's Magic Emporium (located in the "
        "northernmost house in Port Sarim)\n\n"
        // 5 Void Knight Magic Store
        "From Betty's shop, run south to the second-southernmost pier at the Port Sarim docks, and "
        "click on the Squire to travel to the Void Knights' Outpost. From your arrival spot in the "
        "outpost run south-west to the Void Knight Magic Store\n\n"
        // 6 Magic Guild Store - Runes and Staves
        "Teleport to the Yanille lodestone, run east to the Magic Guild, go up the stairs to the "
        "second floor where Magic Guild Store - Runes and Staves is located\n\n"
        // 7 Baba Yaga's Magic Shop
        "Teleport to the Lunar Isle lodestone, click the walking house to the north to enter it and "
        "reach Baba Yaga who runs the Baba Yaga's Magic Shop\n\n"
        // 8 Ape Atoll
        "Travel to Ape Atoll either by casting the Teleport to Ape Atoll spell or by other means, "
        "equip a greegree, and run to Tutab's Magical Market, located in the southern part of the "
        "marketplace\n\n"
        // 9 Edgeville
        "Teleport to the Edgeville lodestone, bank all your items, and run north to the Mage of "
        "Zamorak's shop Battle Runes, located in level 5 Wilderness\n\n";
}

void showWildernessShop() {
    std::cout <<
        // 10 Wilderness! D=
        "Return to Edgeville and bank all your items. Make sure you have a knife in your tool belt "
        "or are carrying a slashing weapon. Head south to the ruined building in Edgeville and "
        "travel to level 51 Wilderness by pulling the Edgeville teleport lever. Exit the Deserted "
        "Keep you find yourself in by cutting through the cobweb blocking the way north, and head "
        "west to a small ruined building north of the Mage Arena. Cut through the two cobwebs "
        "blocking the way and pull the lever to be transported to the small cave where Lundail runs "
        "his Arena-side Rune Shop. This is a safe area that isn't considered Wilderness and also "
        "contains a bank, so you may purchase the runes from the shop in peace.\n\n";
}

// Keeps the window open when the program was started by double-clicking it.
void waitForEnter() {
    std::cout << std::flush;
    std::string line;
    std::getline(std::cin, line);
}

}  // namespace

int main() {
    const RuneMap runes = downloadRunes();
    if (runes.empty()) {
        std::cerr << "\nNo prices could be downloaded. Press Enter to close." << std::endl;
        waitForEnter();
        return 1;
    }

    const auto airRune = runes.find("Air rune");
    if (airRune != runes.end()) showValues(airRune->second);

    priceCheck(runes, false);
    showShops();
    priceCheck(runes, true);
    showWildernessShop();
    std::cout << "Go make some bank!\n";
    waitForEnter();
    return 0;
}
