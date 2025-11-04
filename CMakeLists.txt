cmake_minimum_required(VERSION 3.10)
project(GeometricFigures)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(geometric_figures src/main.cpp)
target_include_directories(geometric_figures PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(figure_tests tests/test_figures.cpp)
target_include_directories(figure_tests PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(figure_tests gtest gtest_main)

enable_testing()
add_test(NAME FigureCollectionTests COMMAND figure_tests)