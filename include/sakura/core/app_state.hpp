#pragma once

#include <cstdint>
#include <string>

namespace sakura {

enum class Screen {
    Dashboard,
    Quotes,
    Settings,
    About
};

struct AppState {
    Screen currentScreen{Screen::Dashboard};
    std::uint64_t loveCount{0};
    std::uint64_t launchCount{0};
    int selectedQuote{0};
    float musicVolume{0.5F};
    bool animationsEnabled{true};
    std::string statusMessage{"Welcome to Sakura Love Engine!"};
};

} // namespace sakura
