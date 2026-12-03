#include "platform.hpp"

#include "raylib.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

namespace platform {

namespace {

#ifdef __EMSCRIPTEN__
constexpr const char* SETTINGS_KEY = "blackjack.keybindings";
#else
constexpr const char* SETTINGS_FILE = "keybindings.cfg";
#endif

}  // namespace

std::string findAsset(const char* name) {
#ifndef __EMSCRIPTEN__
    const std::string besideExecutable = std::string(GetApplicationDirectory()) + "assets/" + name;

    if (FileExists(besideExecutable.c_str()))
        return besideExecutable;
#endif

    return std::string("assets/") + name;
}

void configureWindow() {
#ifndef __EMSCRIPTEN__
    SetWindowMinSize(640, 360);
    MaximizeWindow();
    SetTargetFPS(60);
#endif
}

void runMainLoop(FrameCallback frame, void* userData) {
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop_arg(frame, userData, 0, 1);
#else
    while (!WindowShouldClose())
        frame(userData);
#endif
}

std::string loadSettings() {
#ifdef __EMSCRIPTEN__
    const std::string script = std::string("localStorage.getItem('") + SETTINGS_KEY + "') || ''";
    const char* value = emscripten_run_script_string(script.c_str());

    return value ? std::string(value) : std::string();
#else
    if (!FileExists(SETTINGS_FILE))
        return {};

    char* text = LoadFileText(SETTINGS_FILE);
    if (!text)
        return {};

    std::string result(text);
    UnloadFileText(text);

    return result;
#endif
}

void saveSettings(const std::string& text) {
#ifdef __EMSCRIPTEN__
    std::string escaped;
    for (char c : text) {
        if (c == '\n')
            escaped += "\\n";
        else if (c != '\'' && c != '\\')
            escaped += c;
    }

    const std::string script = std::string("localStorage.setItem('") + SETTINGS_KEY + "', '" + escaped + "')";
    emscripten_run_script(script.c_str());
#else
    SaveFileText(SETTINGS_FILE, const_cast<char*>(text.c_str()));
#endif
}

}  // namespace platform
