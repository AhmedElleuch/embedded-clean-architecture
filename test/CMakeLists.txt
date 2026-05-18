cmake_minimum_required(VERSION 3.16)
project(esp32_base_tests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ── GTest ──────────────────────────────────────────────────────────────────
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ── Unity ──────────────────────────────────────────────────────────────────
FetchContent_Declare(unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG        v2.5.2
)
FetchContent_MakeAvailable(unity)

enable_testing()
include(GoogleTest)

set(DOMAIN_INCLUDES
    ../components/domain
    ../components/indicator
)

# ── GTest: indicator ───────────────────────────────────────────────────────
add_executable(test_indicator
    ../components/indicator/Indicator.cpp
    test_indicator.cpp
)
target_include_directories(test_indicator PRIVATE ${DOMAIN_INCLUDES})
target_link_libraries(test_indicator GTest::gtest_main)
gtest_discover_tests(test_indicator)

# ── Unity: indicator ───────────────────────────────────────────────────────
add_executable(test_indicator_unity
    ../components/indicator/Indicator.cpp
    test_indicator_unity.cpp
)
target_include_directories(test_indicator_unity PRIVATE ${DOMAIN_INCLUDES})
target_link_libraries(test_indicator_unity unity)
add_test(NAME unity_indicator COMMAND test_indicator_unity)
