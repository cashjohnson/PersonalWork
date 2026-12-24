cmake_minimum_required(VERSION 3.15)
project(RunePriceChecker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Link the C++ runtime into the .exe so it runs on a PC with nothing else installed.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
if(MINGW)
    add_link_options(-static)
endif()

add_library(runes STATIC src/rune.cpp)
target_include_directories(runes PUBLIC src)
target_include_directories(runes SYSTEM PRIVATE third_party)

add_executable(rune_price_checker src/main.cpp src/http.cpp)
target_link_libraries(rune_price_checker PRIVATE runes)
if(WIN32)
    target_link_libraries(rune_price_checker PRIVATE winhttp)
else()
    find_package(CURL REQUIRED)
    target_link_libraries(rune_price_checker PRIVATE CURL::libcurl)
endif()

enable_testing()
add_executable(rune_tests tests/rune_tests.cpp)
target_link_libraries(rune_tests PRIVATE runes)
add_test(NAME rune_tests COMMAND rune_tests)

foreach(target runes rune_price_checker rune_tests)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra)
    endif()
endforeach()
