#pragma once

#include <string>

namespace sakura::ui {

struct ButtonResult {
    bool hovered{false};
    bool clicked{false};
};

ButtonResult drawButton(
    const std::string& label,
    float x, float y, float width, float height,
    bool active = false
);

void drawPanel(float x, float y, float width, float height);
void drawCherryBlossoms(int count, float time);

} // namespace sakura::ui
