#include "sakura/infrastructure/settings_repository.hpp"

#include <fstream>
#include <string>

namespace sakura {

SettingsRepository::SettingsRepository(std::filesystem::path file)
    : file_(std::move(file)) {}

void SettingsRepository::load(AppState& state) const {
    std::ifstream input(file_);
    if (!input) {
        return;
    }

    std::string key;
    while (std::getline(input, key, '=')) {
        std::string value;
        if (!std::getline(input, value)) {
            break;
        }

        try {
            if (key == "love_count") {
                state.loveCount = std::stoull(value);
            } else if (key == "launch_count") {
                state.launchCount = std::stoull(value);
            } else if (key == "music_volume") {
                state.musicVolume = std::stof(value);
            } else if (key == "animations") {
                state.animationsEnabled = (value == "1");
            }
        } catch (...) {
            // Ignore malformed values and keep safe defaults.
        }
    }
}

void SettingsRepository::save(const AppState& state) const {
    std::error_code error;
    std::filesystem::create_directories(file_.parent_path(), error);

    std::ofstream output(file_, std::ios::trunc);
    if (!output) {
        return;
    }

    output << "love_count=" << state.loveCount << '\n'
           << "launch_count=" << state.launchCount << '\n'
           << "music_volume=" << state.musicVolume << '\n'
           << "animations=" << (state.animationsEnabled ? 1 : 0) << '\n';
}

} // namespace sakura
