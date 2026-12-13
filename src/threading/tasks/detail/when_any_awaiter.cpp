#include <aw/tpl/threading/tasks/detail/when_any_awaiter.hpp>

namespace aw::tpl::threading::tasks::detail {

bool WhenAnyAwaiter::await_ready() const noexcept {
    /* Through the mutex, like TaskStateBase::is_ready, not a bare acquire load: await_resume reads winner_index
       right after a true answer here, and the mutex is the one happens-before edge ThreadSanitizer reliably sees.
       libstdc++'s out-of-line std::atomic<bool>::load is uninstrumented code — a bare `mov` to TSan — so the
       load read as relaxed, and a task that completed before this coroutine reached the awaiter (the common case)
       had its winner index reported as a race against try_complete's write, on a correct program. The uncontended
       lock is one compare-and-swap. */
    std::scoped_lock lock(state->mtx);
    return state->completed.load(std::memory_order_acquire);
}

std::coroutine_handle<> WhenAnyAwaiter::await_suspend(std::coroutine_handle<> h) const {
    std::scoped_lock lock(state->mtx);
    // Reading winner_index later is race free: it is written before completed is set (see try_complete).
    if (state->completed.load(std::memory_order_acquire)) {
        return h;
    }
    state->waiter = h;
    return std::noop_coroutine();
}

std::size_t WhenAnyAwaiter::await_resume() const noexcept {
    return state->winner_index;
}

} // namespace aw::tpl::threading::tasks::detail
