cmake_minimum_required(VERSION 3.23)

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" PROJECT_VERSION)
string(STRIP "${PROJECT_VERSION}" PROJECT_VERSION)

project(aw-tpl VERSION ${PROJECT_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(AW_TPL_BUILD_TESTS "Build tpl tests" ON)
option(AW_TPL_BUILD_EXAMPLES "Build tpl examples" OFF)
option(AW_TPL_INSTALL "Install tpl" ON)

find_package(Threads REQUIRED)

# Collect headers for installation
file(GLOB_RECURSE TPL_HEADERS "include/aw/tpl/*.hpp")

# Library: aw::tpl
add_library(aw_tpl STATIC
    src/operation_canceled_exception.cpp
    src/timeout_exception.cpp
    src/threading/cancellation_token.cpp
    src/threading/cancellation_token_source.cpp
    src/threading/thread_pool.cpp
    src/threading/detail/cancellation_state.cpp
    src/threading/detail/delay_awaiter.cpp
    src/threading/tasks/async_sleep.cpp
    src/threading/tasks/task_already_moved_exception.cpp
    src/threading/tasks/task_group.cpp
    src/threading/tasks/task_void.cpp
    src/threading/tasks/detail/cancelable_sleep_awaiter.cpp
    src/threading/tasks/detail/completion_awaiter.cpp
    src/threading/tasks/detail/final_awaiter.cpp
    src/threading/tasks/detail/initial_schedule_awaiter.cpp
    src/threading/tasks/detail/promise_void.cpp
    src/threading/tasks/detail/task_state_base.cpp
    src/threading/tasks/detail/when_any_awaiter.cpp
    src/threading/tasks/detail/when_any_state.cpp
    src/threading/tasks/detail/when_any_watcher.cpp
)

add_library(aw::tpl ALIAS aw_tpl)

target_include_directories(aw_tpl
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(aw_tpl PUBLIC Threads::Threads)

# Tests
include(CTest)
if(AW_TPL_BUILD_TESTS AND BUILD_TESTING)
    if(NOT Catch2_FOUND)
        find_package(Catch2 QUIET)
    endif()
    
    if(Catch2_FOUND)
        add_executable(tpl_tests
            tests/test_thread_pool.cpp
            tests/test_task.cpp
            tests/test_when_all.cpp
            tests/test_when_any.cpp
            tests/test_when_any_callbacks.cpp
            tests/test_cancellation.cpp
            tests/test_task_group.cpp
            tests/test_spawn.cpp
        )
        target_link_libraries(tpl_tests PRIVATE aw::tpl Catch2::Catch2WithMain)
        
        if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 22)
            target_compile_options(tpl_tests PRIVATE -Wno-c2y-extensions)
        endif()
        
        add_test(NAME tpl COMMAND tpl_tests)
    else()
        message(STATUS "Catch2 not found; skipping tpl_tests")
    endif()
endif()

# Install
if(AW_TPL_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)
    
    # Install library
    install(TARGETS aw_tpl EXPORT aw_tpl-targets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
    
    # Install headers
    install(DIRECTORY include/aw DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
    
    # Install CMake config
    install(EXPORT aw_tpl-targets
        FILE aw_tplTargets.cmake
        NAMESPACE aw::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aw_tpl
    )
    
    configure_package_config_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/aw_tplConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/aw_tplConfig.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aw_tpl
    )
    
    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/aw_tplConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMinorVersion
    )
    
    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/aw_tplConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/aw_tplConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aw_tpl
    )
endif()
