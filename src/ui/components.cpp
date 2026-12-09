#include "sakura/ui/components.hpp"

#include "raylib.h"

#include <cmath>

namespace sakura::ui {
namespace {
constexpr Color Background{255, 246, 250, 255};
constexpr Color Pink{232, 121, 168, 255};
constexpr Color Dark{91, 58, 76, 255};
constexpr Color SoftPink{255, 226, 238, 255};
}

ButtonResult drawButton(
    const std::string& label,
    float x, float y, float width, float height,
    bool active
) {
    const Rectangle bounds{x, y, width, height};
    const bool hovered = CheckCollisionPointRec(GetMousePosition(), bounds);
    const bool clicked = hovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);

    Color fill = active ? Pink : (hovered ? SoftPink : WHITE);
    DrawRectangleRounded(bounds, 0.28F, 12, fill);
    DrawRectangleRoundedLines(bounds, 0.28F, 12, active ? Pink : Color{242, 207, 222, 255});

    const int fontSize = 18;
    const int textWidth = MeasureText(label.c_str(), fontSize);
    DrawText(
        label.c_str(),
        static_cast<int>(x + (width - static_cast<float>(textWidth)) / 2.0F),
        static_cast<int>(y + (height - fontSize) / 2.0F),
        fontSize,
        active ? WHITE : Dark
    );

    return {hovered, clicked};
}

void drawPanel(float x, float y, float width, float height) {
    DrawRectangleRounded(
        Rectangle{x, y, width, height},
        0.06F, 12, WHITE
    );
    DrawRectangleRoundedLines(
        Rectangle{x, y, width, height},
        0.06F, 12, Color{248, 222, 234, 255}
    );
}

void drawCherryBlossoms(int count, float time) {
    constexpr Color Petal{245, 164, 194, 190};
    constexpr Color Center{255, 211, 119, 220};

    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    for (int i = 0; i < count; ++i) {
        const float baseX = static_cast<float>((i * 137) % screenWidth);
        const float baseY = static_cast<float>((i * 83) % screenHeight);
        const float drift = std::sin(time * 0.7F + static_cast<float>(i)) * 13.0F;
        const float fall = std::fmod(time * (16.0F + static_cast<float>(i % 5))
                                     + baseY, static_cast<float>(screenHeight));
        const Vector2 center{baseX + drift, fall};

        for (int petal = 0; petal < 5; ++petal) {
            const float angle = static_cast<float>(petal) * 1.256637F;
            const Vector2 p{
                center.x + std::cos(angle) * 5.0F,
                center.y + std::sin(angle) * 5.0F
            };
            DrawCircleV(p, 3.2F, Petal);
        }
        DrawCircleV(center, 2.0F, Center);
    }
}

} // namespace sakura::ui
