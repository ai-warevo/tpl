set(AW_TPL_HEADERS
    aw/tpl/operation_canceled_exception.hpp
    aw/tpl/timeout_exception.hpp
    aw/tpl/tpl.hpp
    aw/tpl/threading/cancellation_token.hpp
    aw/tpl/threading/cancellation_token_source.hpp
    aw/tpl/threading/thread_pool.hpp
    aw/tpl/threading/detail/callback_function.hpp
    aw/tpl/threading/detail/cancellation_state.hpp
    aw/tpl/threading/detail/delay_awaiter.hpp
    aw/tpl/threading/detail/detached.hpp
    aw/tpl/threading/detail/pool_scheduling.hpp
    aw/tpl/threading/detail/timer_entry.hpp
    aw/tpl/threading/tasks/async_sleep.hpp
    aw/tpl/threading/tasks/spawn.hpp
    aw/tpl/threading/tasks/task.hpp
    aw/tpl/threading/tasks/task_already_moved_exception.hpp
    aw/tpl/threading/tasks/task_fwd.hpp
    aw/tpl/threading/tasks/task_group.hpp
    aw/tpl/threading/tasks/task_void.hpp
    aw/tpl/threading/tasks/when_all.hpp
    aw/tpl/threading/tasks/when_any.hpp
    aw/tpl/threading/tasks/detail/cancelable_sleep_awaiter.hpp
    aw/tpl/threading/tasks/detail/completion_awaiter.hpp
    aw/tpl/threading/tasks/detail/final_awaiter.hpp
    aw/tpl/threading/tasks/detail/initial_schedule_awaiter.hpp
    aw/tpl/threading/tasks/detail/is_truly_copyable.hpp
    aw/tpl/threading/tasks/detail/promise.hpp
    aw/tpl/threading/tasks/detail/promise_base.hpp
    aw/tpl/threading/tasks/detail/promise_void.hpp
    aw/tpl/threading/tasks/detail/run_async.hpp
    aw/tpl/threading/tasks/detail/spawn_guard.hpp
    aw/tpl/threading/tasks/detail/task_state.hpp
    aw/tpl/threading/tasks/detail/task_group_awaiter.hpp
    aw/tpl/threading/tasks/detail/task_state_base.hpp
    aw/tpl/threading/tasks/detail/when_all_element.hpp
    aw/tpl/threading/tasks/detail/when_all_settled.hpp
    aw/tpl/threading/tasks/detail/when_any_awaiter.hpp
    aw/tpl/threading/tasks/detail/when_any_state.hpp
    aw/tpl/threading/tasks/detail/when_any_watcher.hpp)

# Prefix each header with the include dir for aw_add_library consumption
foreach(_h IN LISTS AW_TPL_HEADERS)
    list(APPEND AW_TPL_HEADERS_ABS "${CMAKE_CURRENT_SOURCE_DIR}/${_h}")
endforeach()
set(AW_TPL_HEADERS_ABS ${AW_TPL_HEADERS_ABS} PARENT_SCOPE)
