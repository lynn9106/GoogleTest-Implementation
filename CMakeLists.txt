cmake_minimum_required(VERSION 3.14)
project(calc_lab CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE) # Windows 建議
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(calc_tests
  src/calculator.h src/calculator.cpp
  tests/calc_fixture_test.cpp
  tests/calc_param_test.cpp
  tests/calc_mock_test.cpp
  tests/calc_death_test.cpp
)

target_include_directories(calc_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

if (MSVC)
  target_compile_options(calc_tests PRIVATE /utf-8)
endif()

target_link_libraries(calc_tests PRIVATE GTest::gtest_main GTest::gmock)

include(GoogleTest)
gtest_discover_tests(calc_tests)
