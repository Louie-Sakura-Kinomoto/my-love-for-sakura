#include "sakura/application/app.hpp"

#include "sakura/ui/components.hpp"
#include "sakura/ui/screens.hpp"

#include "raylib.h"

namespace sakura {
namespace {
constexpr int WindowWidth = 900;
constexpr int WindowHeight = 620;
constexpr Color Background{255, 246, 250, 255};
constexpr Color Sidebar{255, 235, 243, 255};
constexpr Color Ink{91, 58, 76, 255};
constexpr Color Muted{151, 116, 133, 255};
}

App::App() {
    settings_.load(state_);
    ++state_.launchCount;
}

void App::run() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(WindowWidth, WindowHeight, "Sakura Love Engine 2.0");
    SetWindowMinSize(760, 540);
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Background);

        if (state_.animationsEnabled) {
            ui::drawCherryBlossoms(22, static_cast<float>(GetTime()));
        }

        drawSidebar();
        drawCurrentScreen();

        DrawText(
            state_.statusMessage.c_str(),
            270, GetScreenHeight() - 35, 14, Muted
        );

        EndDrawing();
        handleNavigation();
    }

    settings_.save(state_);
    CloseWindow();
}

void App::drawSidebar() {
    DrawRectangle(0, 0, 235, GetScreenHeight(), Sidebar);
    DrawText("SAKURA", 28, 34, 30, Ink);
    DrawText("LOVE ENGINE", 30, 68, 16, Muted);
    DrawLine(25, 105, 205, 105, Color{240, 202, 220, 255});

    const auto nav = [](const char* text, float y, bool active) {
        return ui::drawButton(text, 22, y, 190, 44, active).clicked;
    };

    if (nav("Home", 135, state_.currentScreen == Screen::Dashboard))
        state_.currentScreen = Screen::Dashboard;
    if (nav("Little notes", 190, state_.currentScreen == Screen::Quotes))
        state_.currentScreen = Screen::Quotes;
    if (nav("Settings", 245, state_.currentScreen == Screen::Settings))
        state_.currentScreen = Screen::Settings;
    if (nav("About", 300, state_.currentScreen == Screen::About))
        state_.currentScreen = Screen::About;

    DrawText("Made with <3 by Louie", 24, GetScreenHeight() - 54, 14, Muted);
}

void App::drawCurrentScreen() {
    switch (state_.currentScreen) {
        case Screen::Dashboard:
            ui::drawDashboard(state_);
            break;
        case Screen::Quotes:
            ui::drawQuotes(state_, quotes_);
            break;
        case Screen::Settings:
            ui::drawSettings(state_);
            break;
        case Screen::About:
            ui::drawAbout();
            break;
    }
}

void App::handleNavigation() {
    // Input is handled by the UI controls during drawing.
}

} // namespace sakura
