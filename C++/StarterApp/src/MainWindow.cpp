// MainWindow.cpp - lays out the widgets and connects buttons to features.
#include "MainWindow.h"

#include "Features.h"

namespace {
// Sizes in pixels.
constexpr int kWindowWidth = 500;
constexpr int kWindowHeight = 360;
constexpr int kMargin = 15;
constexpr int kRowHeight = 32;
constexpr int kButtonWidth = 110;
constexpr int kButtonGap = 10;
constexpr int kDiceSides = 6;
}  // namespace

MainWindow::MainWindow()
    : Fl_Double_Window(kWindowWidth, kWindowHeight, "C++ Starter App") {
    // Widgets created from here until end() are placed inside this window.
    // Every widget takes: x, y, width, height, label.
    const int contentWidth = kWindowWidth - 2 * kMargin;
    const int labelWidth = 45;
    int y = kMargin;

    input_ = new Fl_Input(kMargin + labelWidth, y, contentWidth - labelWidth,
                          kRowHeight, "Text:");
    y += kRowHeight + kMargin;

    // FLTK callbacks are plain functions, so they cannot be member functions
    // directly. We pass `this` as the user data, and each small lambda turns it
    // back into a MainWindow and calls the real handler.
    int x = kMargin;
    auto addButton = [&](const char* label, Fl_Callback* callback) {
        auto* button = new Fl_Button(x, y, kButtonWidth, kRowHeight, label);
        button->callback(callback, this);
        x += kButtonWidth + kButtonGap;
    };

    addButton("Greet", [](Fl_Widget*, void* self) {
        static_cast<MainWindow*>(self)->onGreet();
    });
    addButton("Roll Dice", [](Fl_Widget*, void* self) {
        static_cast<MainWindow*>(self)->onRollDice();
    });
    addButton("Count Words", [](Fl_Widget*, void* self) {
        static_cast<MainWindow*>(self)->onCountWords();
    });
    addButton("Clear", [](Fl_Widget*, void* self) {
        static_cast<MainWindow*>(self)->onClear();
    });
    y += kRowHeight + kMargin;

    output_ = new Fl_Text_Display(kMargin, y, contentWidth,
                                  kWindowHeight - y - kMargin);
    output_->buffer(&outputText_);

    end();

    // When the window is resized, the output area takes up the extra space.
    resizable(output_);
    size_range(kWindowWidth, kWindowHeight);
}

MainWindow::~MainWindow() {
    // Detach the buffer first: outputText_ is destroyed before the base class
    // deletes the output_ widget that points at it.
    output_->buffer(nullptr);
}

void MainWindow::onGreet() {
    log(features::greet(input_->value()));
}

void MainWindow::onRollDice() {
    log("You rolled a " + std::to_string(features::rollDice(kDiceSides)));
}

void MainWindow::onCountWords() {
    log("Word count: " + std::to_string(features::countWords(input_->value())));
}

void MainWindow::onClear() {
    input_->value("");
    outputText_.text("");
}

void MainWindow::log(const std::string& message) {
    outputText_.append((message + "\n").c_str());
    // Scroll down so the newest line is visible.
    output_->scroll(outputText_.count_lines(0, outputText_.length()), 0);
}
