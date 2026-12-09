cmake_minimum_required(VERSION 3.20)

project(CloudSecurityAccessManager
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(security_core
    src/access_control.cpp
    src/audit_logger.cpp
)

target_include_directories(security_core
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(security_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
)

add_executable(access_manager
    src/main.cpp
)

target_link_libraries(access_manager
    PRIVATE security_core
)

enable_testing()

add_executable(access_control_tests
    tests/access_control_tests.cpp
)

target_link_libraries(access_control_tests
    PRIVATE security_core
)

add_test(
    NAME AccessControlTests
    COMMAND access_control_tests
)