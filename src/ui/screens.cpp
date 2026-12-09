#include "sakura/ui/screens.hpp"

#include "sakura/ui/components.hpp"
#include "raylib.h"

#include <algorithm>
#include <string>

namespace sakura::ui {
namespace {
constexpr Color Ink{91, 58, 76, 255};
constexpr Color Muted{151, 116, 133, 255};
constexpr Color Pink{232, 121, 168, 255};

void heading(const char* title, const char* subtitle) {
    DrawText(title, 270, 48, 34, Ink);
    DrawText(subtitle, 272, 91, 16, Muted);
}
}

void drawDashboard(AppState& state) {
    heading("Welcome, Louie!", "A little corner dedicated to cherry blossoms.");
    drawPanel(270, 137, 490, 190);
    DrawText("YOUR SAKURA MOMENT", 296, 164, 15, Muted);
    DrawText("I LOVE SAKURA", 296, 198, 34, Pink);

    const std::string count = "Love declarations: " + std::to_string(state.loveCount);
    DrawText(count.c_str(), 298, 252, 18, Ink);

    if (drawButton("Declare my love  +1", 296, 365, 210, 48, true).clicked) {
        ++state.loveCount;
        state.statusMessage = "Another declaration added. <3";
    }

    drawPanel(530, 365, 230, 112);
    DrawText("APP LAUNCHES", 552, 386, 14, Muted);
    const std::string launches = std::to_string(state.launchCount);
    DrawText(launches.c_str(), 552, 414, 30, Ink);

    DrawText("A fan-made project, made with care.", 272, 520, 16, Muted);
}

void drawQuotes(AppState& state, const QuoteService& quotes) {
    heading("Little notes", "Original quotes for a softer day.");
    drawPanel(270, 150, 490, 230);

    DrawText("TODAY'S QUOTE", 300, 180, 15, Muted);
    const auto& quote = quotes.at(state.selectedQuote);
    DrawText(quote.c_str(), 300, 225, 22, Ink);

    if (drawButton("Previous", 300, 310, 130, 42).clicked) {
        state.selectedQuote = (state.selectedQuote - 1 + quotes.size()) % quotes.size();
    }
    if (drawButton("Next quote", 445, 310, 130, 42, true).clicked) {
        state.selectedQuote = (state.selectedQuote + 1) % quotes.size();
    }
}

void drawSettings(AppState& state) {
    heading("Settings", "Small preferences for your desktop experience.");
    drawPanel(270, 150, 490, 245);

    DrawText("Falling petals animation", 300, 190, 20, Ink);
    if (drawButton(state.animationsEnabled ? "Enabled" : "Disabled",
                   575, 180, 140, 42, state.animationsEnabled).clicked) {
        state.animationsEnabled = !state.animationsEnabled;
    }

    DrawText("Music volume (reserved for a future audio module)", 300, 260, 16, Muted);
    DrawText("No audio is played in this starter build.", 300, 290, 15, Muted);
    DrawText("Settings are saved when the application closes.", 300, 350, 15, Muted);
}

void drawAbout() {
    heading("About this project", "Sakura Love Engine 2.0 — C++20 desktop starter.");
    drawPanel(270, 150, 490, 245);

    DrawText("Built with C++20 and Raylib.", 300, 190, 20, Ink);
    DrawText("Layered architecture: Core / UI / Infrastructure.", 300, 230, 16, Muted);
    DrawText("Independent fan-made project.", 300, 265, 16, Muted);
    DrawText("Not affiliated with Cardcaptor Sakura rights holders.", 300, 295, 15, Muted);
    DrawText("License: GNU AGPLv3", 300, 345, 17, Pink);
}

} // namespace sakura::ui
