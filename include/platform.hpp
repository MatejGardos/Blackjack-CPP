#pragma once

#include <string>

namespace platform {

std::string findAsset(const char* name);

void configureWindow();

using FrameCallback = void (*)(void* userData);
void runMainLoop(FrameCallback frame, void* userData);

std::string loadSettings();


void saveSettings(const std::string& text);

}  // namespace platform
