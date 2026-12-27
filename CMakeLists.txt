cmake_minimum_required(VERSION 3.16)
project(mp2_lab3_translator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(test_translator
        test/test_vector.cpp
        test/test_stack.cpp
        test/test_queue.cpp
        test/test_translator.cpp
)
target_include_directories(test_translator PRIVATE include)
target_link_libraries(test_translator PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_translator)