/* Design: docs/design/code-structure.md */
#include "ink_cpp_example.hpp"

namespace ink {

ExampleError Example::init(uint32_t limit) noexcept {
    if (limit == 0) { return ExampleError::InvalidArgument; }
    count_ = 0;
    limit_ = limit;
    return ExampleError::Ok;
}

std::expected<ExampleAction, ExampleError> Example::handle(const ExampleEvent &event) noexcept {
    switch (event.type) {
        case ExampleEventType::Tick:
            if (limit_ == 0) { return std::unexpected(ExampleError::InvalidArgument); }
            count_++;
            if (count_ >= limit_) {
                count_ = 0;
                return ExampleAction::Notify;
            }
            return ExampleAction::None;
        case ExampleEventType::Reset:
            count_ = 0;
            return ExampleAction::None;
    }
    return std::unexpected(ExampleError::InvalidArgument);
}

std::expected<ExampleAction, ExampleError> Example::handle_batch(std::span<const ExampleEvent> events) noexcept {
    ExampleAction last = ExampleAction::None;
    for (const auto &ev : events) {
        const auto action = handle(ev);
        if (!action.has_value()) { return std::unexpected(action.error()); }
        if (*action == ExampleAction::Notify) { last = ExampleAction::Notify; }
    }
    return last;
}

} // namespace ink
