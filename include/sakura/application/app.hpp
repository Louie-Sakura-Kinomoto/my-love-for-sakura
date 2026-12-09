#pragma once

#include "sakura/core/app_state.hpp"
#include "sakura/core/quote_service.hpp"
#include "sakura/infrastructure/settings_repository.hpp"

namespace sakura {

class App {
public:
    App();
    void run();

private:
    void handleNavigation();
    void drawSidebar();
    void drawCurrentScreen();

    AppState state_;
    QuoteService quotes_;
    SettingsRepository settings_;
};

} // namespace sakura
