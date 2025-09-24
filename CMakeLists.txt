# Минимальная требуемая версия CMake
cmake_minimum_required(VERSION 3.14)

# Название проекта
project(NewtonMethodPure)

# Стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Подключаем Catch2 и Google Test ---
# CMake сам скачает их при первой сборке
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG    release-1.12.1
)
FetchContent_MakeAvailable(googletest)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.4.0
)
FetchContent_MakeAvailable(Catch2)

# --- Настройка нашей "библиотеки" ---
# Все наши .hpp файлы будут доступны через эту условную библиотеку
add_library(SolverLib INTERFACE)
target_include_directories(SolverLib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# --- Настройка тестов ---
enable_testing()

# Создаем исполняемый файл для тестов на Google Test
add_executable(run_gtests tests/test_gtest.cpp)
target_link_libraries(run_gtests PRIVATE gtest_main SolverLib)
add_test(NAME GTestRunner COMMAND run_gtests)

# Создаем исполняемый файл для тестов на Catch2
add_executable(run_catch2_tests tests/test_catch2.cpp)
target_link_libraries(run_catch2_tests PRIVATE Catch2::Catch2WithMain SolverLib)
add_test(NAME Catch2Runner COMMAND run_catch2_tests)
