#include <aw/tpl/threading/tasks/detail/task_state_base.hpp>
#include <aw/tpl/threading/tasks/detail/task_stateless_exception.hpp>

#include <aw/tpl/threading/detail/pool_scheduling.hpp>

#include <algorithm>
#include <ranges>

namespace aw::tpl::threading::tasks::detail {

void throw_task_has_no_state() {
    throw task_stateless_exception{};
}

TaskStateBase::~TaskStateBase() {
    if (frame) {
        frame.destroy();
    }
}

bool TaskStateBase::is_ready() const {
    /* Through the mutex, not an acquire load: finish() stores `ready` and the value under it, and a mutex is the
       one happens-before edge ThreadSanitizer reliably sees. libstdc++'s out-of-line std::atomic::load is in the
       uninstrumented runtime — a bare `mov` to TSan — so an acquire load here read as relaxed and every result
       taken on the ready path (await_ready's fast path, when_any, completion callbacks) was reported as a race
       against the completing thread's store, on a correct program. The uncontended lock is one compare-and-swap. */
    std::scoped_lock lock{mtx};
    return ready.load(std::memory_order_acquire);
}

bool TaskStateBase::try_attach_continuation(std::coroutine_handle<> awaiting) {
    std::scoped_lock lock(mtx);
    if (ready.load(std::memory_order_relaxed)) {
        return false;
    }
    continuations.push_back(awaiting);
    return true;
}

bool TaskStateBase::try_attach_completion_callback(aw::tpl::threading::detail::CallbackFunction<void()> callback) {
    std::scoped_lock lock(mtx);
    if (ready.load(std::memory_order_relaxed)) {
        return false;
    }
    completion_callbacks.push_back(std::move(callback));
    return true;
}

std::coroutine_handle<> TaskStateBase::suspend_or_resume(std::coroutine_handle<> awaiting) {
    if (!try_attach_continuation(awaiting)) {
        return awaiting;
    }
    return std::noop_coroutine();
}

std::coroutine_handle<> TaskStateBase::finish() {
    std::vector<std::coroutine_handle<>> to_resume;
    std::vector<aw::tpl::threading::detail::CallbackFunction<void()>> callbacks_to_run;
    {
        std::scoped_lock lock(mtx);
        ready.store(true, std::memory_order_release);
        to_resume = std::move(continuations);
        continuations.clear();
        callbacks_to_run = std::move(completion_callbacks);
        completion_callbacks.clear();
    }
    done_sem.release();

    // Invoke all completion callbacks outside the lock; they must not throw.
    for (auto& cb : callbacks_to_run) {
        cb();
    }

    if (to_resume.empty()) {
        return std::noop_coroutine();
    }

    // The first continuation is resumed by symmetric transfer, the rest are scheduled on the pool.
    std::coroutine_handle<> first = to_resume.front();
    std::ranges::for_each(to_resume.begin() + 1, to_resume.end(),
                          [](auto h) { threading::detail::schedule_on_pool(h); });
    return first;
}

void TaskStateBase::complete() {
    std::coroutine_handle<> first = finish();
    first.resume();
}

void TaskStateBase::wait_blocking() {
    if (!is_ready()) {
        // A pool worker blocking here can starve the pool (guaranteed deadlock on a single worker).
        if (threading::detail::current_pool() != nullptr) {
            throw std::logic_error("Blocking wait on a thread-pool worker would deadlock; use co_await instead.");
        }
        done_sem.acquire();
        done_sem.release();
        /* And the mutex, for the same reason is_ready() takes it: the semaphore is a futex on libstdc++, and
           ThreadSanitizer does not model its wake as a happens-before edge. Without this lock a caller that
           blocked here returned unordered against the completing thread — and the coroutine it was waiting for
           could still be running a later step (a retry, a push into a worker the caller is already destroying).
           finish() stored `ready` and the value under this mutex, so one acquire orders the waiter after them.
           The fast path above needs nothing: is_ready() already holds the edge. */
        std::scoped_lock lock{mtx};
    }
}

} // namespace aw::tpl::threading::tasks::detail
