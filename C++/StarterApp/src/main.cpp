// main.cpp - every C++ program starts in main().
#include "MainWindow.h"

#include <FL/Fl.H>

int main(int argc, char** argv) {
    Fl::scheme("gtk+");  // A softer look than the default. Try "gleam" too.

    MainWindow window;
    window.show(argc, argv);

    // The event loop: waits for clicks and key presses, runs the matching
    // callbacks, and returns once the window is closed.
    return Fl::run();
}
