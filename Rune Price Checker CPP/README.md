# Rune Price Checker (C++)

A stand-alone C++17 version of the Python tool in `../Rune Price Checker`. It downloads current
Grand Exchange prices from the RuneScape API, tells you which runes are worth buying from vendors,
and gives directions to each rune shop.

## Build

You need CMake 3.15+ and a C++17 compiler.

- **Windows** (Visual Studio or MinGW): nothing else to install. The `.exe` runs on its own.
- **Linux**: also install libcurl's development files, e.g. `sudo apt install libcurl4-openssl-dev`.
- **macOS**: libcurl comes with the Xcode command line tools.

```
cmake -S . -B build
cmake --build build --config Release
```

The program is `build/rune_price_checker` (with Visual Studio,
`build\Release\rune_price_checker.exe`). Press Enter to close it when you have read the results.

Run the tests with `ctest --test-dir build -C Release`.

## Changing the buy prices

The thresholds are in `kBuyRules` in `src/main.cpp`. They are the same as in the Python version.

## Differences from the Python version

- A page shared by several runes is downloaded once, and empty (rate-limited) responses are retried.
- If a price can't be downloaded, the program says so and carries on instead of crashing.
- Runes that aren't on the first page of results are found (the Python version silently treats
  their price as 0).
- Prices such as `12.5k` are understood.

`third_party/nlohmann/json.hpp` is [JSON for Modern C++](https://github.com/nlohmann/json) 3.11.3
(MIT licence).
