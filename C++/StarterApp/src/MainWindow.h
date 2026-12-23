// MainWindow.h - the application's window and the widgets inside it.
#pragma once

#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Text_Display.H>

#include <string>

// "public Fl_Double_Window" means MainWindow IS a window, plus our additions.
class MainWindow : public Fl_Double_Window {
public:
    MainWindow();
    ~MainWindow() override;

private:
    // One handler per button.
    void onGreet();
    void onRollDice();
    void onCountWords();
    void onClear();

    // Adds one line to the output area.
    void log(const std::string& message);

    // Declared before output_, which displays this buffer's text.
    Fl_Text_Buffer outputText_;

    // The window owns its child widgets and deletes them when it is destroyed,
    // so these raw pointers must not be deleted by us.
    Fl_Input* input_ = nullptr;
    Fl_Text_Display* output_ = nullptr;
};
