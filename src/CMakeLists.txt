set(AW_TPL_SOURCES
    operation_canceled_exception.cpp
    timeout_exception.cpp
    threading/cancellation_token.cpp
    threading/cancellation_token_source.cpp
    threading/thread_pool.cpp
    threading/detail/cancellation_state.cpp
    threading/detail/delay_awaiter.cpp
    threading/tasks/async_sleep.cpp
    threading/tasks/task_already_moved_exception.cpp
    threading/tasks/task_group.cpp
    threading/tasks/task_void.cpp
    threading/tasks/detail/cancelable_sleep_awaiter.cpp
    threading/tasks/detail/completion_awaiter.cpp
    threading/tasks/detail/final_awaiter.cpp
    threading/tasks/detail/initial_schedule_awaiter.cpp
    threading/tasks/detail/promise_void.cpp
    threading/tasks/detail/task_state_base.cpp
    threading/tasks/detail/when_any_awaiter.cpp
    threading/tasks/detail/when_any_state.cpp
    threading/tasks/detail/when_any_watcher.cpp)

aw_add_library(TARGET aw_tpl TYPE STATIC ALIAS aw::tpl
    SOURCES ${AW_TPL_SOURCES}
    HEADERS ${AW_TPL_HEADERS_ABS}
    PUBLIC_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/../include
    PUBLIC_LINKS Threads::Threads)

if(AW_TPL_WARNINGS_AS_ERRORS)
    aw_configure_compiler(TARGET aw_tpl STRICT_WARNINGS)
endif()

if(AW_ENABLE_COVERAGE)
    target_compile_options(aw_tpl PRIVATE --coverage)
    target_link_options(aw_tpl PRIVATE --coverage)
endif()

if(AW_TPL_INSTALL)
    aw_install_library(TARGET aw_tpl NAME tpl NS aw::tpl DEPENDENCIES Threads)
endif()
