#pragma once

#include <string>
#include <vector>

namespace sakura {

class QuoteService {
public:
    QuoteService();

    [[nodiscard]] const std::vector<std::string>& all() const noexcept;
    [[nodiscard]] const std::string& at(int index) const noexcept;
    [[nodiscard]] int size() const noexcept;

private:
    std::vector<std::string> quotes_;
};

} // namespace sakura
