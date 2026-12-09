#pragma once

#include "sakura/core/app_state.hpp"
#include "sakura/core/quote_service.hpp"

namespace sakura::ui {

void drawDashboard(AppState& state);
void drawQuotes(AppState& state, const QuoteService& quotes);
void drawSettings(AppState& state);
void drawAbout();

} // namespace sakura::ui
