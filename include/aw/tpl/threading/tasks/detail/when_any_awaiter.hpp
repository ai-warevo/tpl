#ifndef AW_TPL_THREADING_TASKS_DETAIL_WHEN_ANY_AWAITER_HPP
#define AW_TPL_THREADING_TASKS_DETAIL_WHEN_ANY_AWAITER_HPP

#include <aw/tpl/threading/tasks/detail/when_any_state.hpp>

#include <coroutine>
#include <cstddef>
#include <memory>

namespace aw::tpl::threading::tasks::detail {

/**
 * @struct WhenAnyAwaiter
 * @brief Suspends the @c when_any coroutine until one watcher has claimed the win; yields the winner's index.
 */
struct WhenAnyAwaiter {
    std::shared_ptr<WhenAnyState> state;

    [[nodiscard]] bool await_ready() const noexcept;
    [[nodiscard]] std::coroutine_handle<> await_suspend(std::coroutine_handle<> h) const;
    [[nodiscard]] std::size_t await_resume() const noexcept;
};

} // namespace aw::tpl::threading::tasks::detail

#endif // AW_TPL_THREADING_TASKS_DETAIL_WHEN_ANY_AWAITER_HPP
