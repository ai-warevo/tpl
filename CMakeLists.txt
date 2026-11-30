cmake_minimum_required(VERSION 3.23)

include(FetchContent)
FetchContent_Declare(
    aw_cmake_modules
    GIT_REPOSITORY https://github.com/ai-warevo/template_cpp
    GIT_TAG main
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(aw_cmake_modules)
list(APPEND CMAKE_MODULE_PATH "${aw_cmake_modules_SOURCE_DIR}/cmake")

include(AWProject)
aw_project_prepare(NAME tpl NAMESPACE aw:: VERSION_FILE "${CMAKE_CURRENT_SOURCE_DIR}/VERSION")
project(${AW_PROJECT_NAME} VERSION ${AW_PROJECT_VERSION} LANGUAGES CXX)
aw_project_setup(PREFIX AW_TPL BUILD_TESTS BUILD_EXAMPLES INSTALL)

find_package(Threads REQUIRED)
aw_check_cxx23_runtime()

include(DependencyCache)

# Delegate library build to src/
add_subdirectory(src)

# Setup tests (includes CTest)
include(CTest)
if(AW_TPL_BUILD_TESTS AND BUILD_TESTING)
    add_subdirectory(tests)
endif()

# Setup examples
if(AW_TPL_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
