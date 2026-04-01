cmake_minimum_required(VERSION 3.20)
project(StackProject)

set(CMAKE_CXX_STANDARD 17)

# Основні файли логіки
set(STACK_CORE stack_utils.cpp stack_utils.h)

# Головна програма
add_executable(StackProject main.cpp ${STACK_CORE})

# Тести (UnitTest.cpp не повинен містити main, gtest_main додасть його сам)
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(UnitTest UnitTest.cpp ${STACK_CORE})
target_link_libraries(UnitTest gtest_main)