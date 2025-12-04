cmake_minimum_required(VERSION 3.16)
project(BalagurFate3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${CMAKE_SOURCE_DIR}/inc)


file(GLOB SRC_FILES ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM SRC_FILES ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_executable(BalagurFate3 ${SRC_FILES} ${CMAKE_SOURCE_DIR}/src/main.cpp)

file(GLOB TEST_SRC ${CMAKE_SOURCE_DIR}/tests/*.cpp)

add_executable(UnitTests ${TEST_SRC} ${SRC_FILES})

find_package(GTest REQUIRED)
if(GTest_FOUND)
    target_include_directories(UnitTests PRIVATE ${GTEST_INCLUDE_DIRS})
    target_link_libraries(UnitTests PRIVATE ${GTEST_BOTH_LIBRARIES} pthread)
endif()

enable_testing()
include(GoogleTest)
gtest_discover_tests(UnitTests)
