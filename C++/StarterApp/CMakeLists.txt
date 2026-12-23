# CMake reads this file and generates the real build files for your platform
# (Visual Studio project, Makefile, Xcode project, ...).
cmake_minimum_required(VERSION 3.24)
project(StarterApp VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build optimised by default (Visual Studio picks this at build time instead).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# "Stand-alone" on Windows: put the C++ runtime inside the .exe, so it runs on
# PCs that do not have a compiler or the Visual C++ redistributable installed.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(FLTK_MSVC_RUNTIME_DLL OFF CACHE BOOL "" FORCE)

# --- GUI library: FLTK, downloaded the first time you configure -------------
set(FLTK_BUILD_TEST       OFF CACHE BOOL "" FORCE)
set(FLTK_BUILD_FLUID      OFF CACHE BOOL "" FORCE)
set(FLTK_BUILD_FLTK_OPTIONS OFF CACHE BOOL "" FORCE)
set(FLTK_BUILD_GL         OFF CACHE BOOL "" FORCE)
set(FLTK_BACKEND_WAYLAND  OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(fltk
  URL https://github.com/fltk/fltk/releases/download/release-1.4.4/fltk-1.4.4-source.tar.gz
  URL_HASH SHA256=94b464cce634182c8407adac1be5fc49678986ca93285699b444352af89b4efe
  DOWNLOAD_EXTRACT_TIMESTAMP ON
)
FetchContent_MakeAvailable(fltk)

# --- Our code ---------------------------------------------------------------
# The features are a library with no GUI in it, shared by the app and the tests.
add_library(features STATIC src/Features.cpp)
target_include_directories(features PUBLIC src)

# WIN32 stops Windows opening a console window behind the GUI.
add_executable(StarterApp WIN32 src/main.cpp src/MainWindow.cpp)
target_link_libraries(StarterApp PRIVATE features fltk::fltk)

# Turn on compiler warnings for our code only: they catch a lot of mistakes.
foreach(target features StarterApp)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra)
  endif()
endforeach()

# Same stand-alone idea when building with MinGW (g++ on Windows).
if(MINGW)
  target_link_options(StarterApp PRIVATE -static)
endif()

# --- Tests: run with "ctest" ------------------------------------------------
enable_testing()
add_executable(features_test tests/features_test.cpp)
target_link_libraries(features_test PRIVATE features)
if(MINGW)
  target_link_options(features_test PRIVATE -static)
endif()
add_test(NAME features_test COMMAND features_test)
