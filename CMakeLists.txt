cmake_minimum_required(VERSION 3.10)
project(FigureLab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(GTest REQUIRED)

# Список исходных файлов
set(SOURCE_FILES
    src/figure.cpp
    src/square.cpp
    src/rectangle.cpp
    src/trapezoid.cpp
)

# Основной исполняемый файл
add_executable(main
    main.cpp
    ${SOURCE_FILES}
)

# Тестовый исполняемый файл
add_executable(tests
    tests/tests.cpp
    ${SOURCE_FILES}
)

# Линковка с Google Test
target_link_libraries(tests PRIVATE GTest::gtest GTest::gtest_main)

# Указываем папку с заголовками
target_include_directories(main PRIVATE include)
target_include_directories(tests PRIVATE include)