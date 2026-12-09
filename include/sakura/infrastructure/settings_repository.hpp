#pragma once

#include "sakura/core/app_state.hpp"

#include <filesystem>

namespace sakura {

class SettingsRepository {
public:
    explicit SettingsRepository(
        std::filesystem::path file = "data/settings.ini"
    );

    void load(AppState& state) const;
    void save(const AppState& state) const;

private:
    std::filesystem::path file_;
};

} // namespace sakura
