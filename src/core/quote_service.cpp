#include "sakura/core/quote_service.hpp"

namespace sakura {

QuoteService::QuoteService()
    : quotes_{
        "Every flower has its own season to bloom.",
        "A little kindness can brighten an ordinary day.",
        "Even the smallest promise can hold a lot of meaning.",
        "Let today be as gentle as falling cherry blossoms.",
        "Keep your curiosity, and keep your heart kind."
    } {}

const std::vector<std::string>& QuoteService::all() const noexcept {
    return quotes_;
}

const std::string& QuoteService::at(int index) const noexcept {
    if (quotes_.empty()) {
        static const std::string fallback{"No quote available."};
        return fallback;
    }

    const auto safeIndex = (index % size() + size()) % size();
    return quotes_[static_cast<std::size_t>(safeIndex)];
}

int QuoteService::size() const noexcept {
    return static_cast<int>(quotes_.size());
}

} // namespace sakura
