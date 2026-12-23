# C++ Starter App

A small desktop application for learning how a stand-alone C++ program fits
together. It has a window, a text box, an output area and four buttons that each
call a feature.

The GUI uses [FLTK](https://www.fltk.org), a small C++ library that gets built
into the executable. CMake downloads it for you.

## What you need

- **CMake 3.24 or newer**, and an internet connection the first time you build
- **A C++ compiler**
  - Windows: Visual Studio with the *Desktop development with C++* workload
    (this includes CMake)
  - macOS: run `xcode-select --install`
  - Ubuntu/Debian:
    `sudo apt install build-essential cmake libx11-dev libxft-dev libxinerama-dev libxcursor-dev libxfixes-dev libxrender-dev`

## Build and run

From this folder (on Windows, use the *Developer PowerShell for VS*):

```bash
cmake -S . -B build
cmake --build build --config Release --parallel
```

The first build is slow because it compiles FLTK too. Later builds only
recompile what you changed.

| Platform | Run it |
| --- | --- |
| Windows | `.\build\Release\StarterApp.exe` |
| Linux, macOS | `./build/StarterApp` |

Run the tests with `ctest --test-dir build -C Release --output-on-failure`.

On Windows the `.exe` can be copied to another PC and run by itself. On Linux it
still uses the system's X11 and C++ libraries, which most desktops have.

## How it fits together

| File | Job |
| --- | --- |
| `src/main.cpp` | Starts the program, shows the window, runs the event loop |
| `src/MainWindow.h/.cpp` | Lays out the widgets and connects buttons to handlers |
| `src/Features.h/.cpp` | The actual logic, with no GUI code |
| `tests/features_test.cpp` | Checks the logic without opening a window |
| `CMakeLists.txt` | Describes how to build it all |

When you click **Greet**: `Fl::run()` sees the click, calls the button's callback,
which calls `MainWindow::onGreet()`, which calls `features::greet()` and logs the
result.

## Try it: add a "Reverse" button

1. Declare the feature in `src/Features.h`:

   ```cpp
   std::string reverse(const std::string& text);
   ```

2. Define it in `src/Features.cpp`, inside `namespace features`:

   ```cpp
   std::string reverse(const std::string& text) {
       return std::string(text.rbegin(), text.rend());
   }
   ```

3. Declare a handler in `src/MainWindow.h`, next to the others:

   ```cpp
   void onReverse();
   ```

4. Define it in `src/MainWindow.cpp`:

   ```cpp
   void MainWindow::onReverse() {
       log(features::reverse(input_->value()));
   }
   ```

5. Add the button in the `MainWindow` constructor, after "Clear". Also change
   `kWindowWidth` to `620` so a fifth button fits:

   ```cpp
   addButton("Reverse", [](Fl_Widget*, void* self) {
       static_cast<MainWindow*>(self)->onReverse();
   });
   ```

6. Build and run again. Then try adding a check to `tests/features_test.cpp`.
