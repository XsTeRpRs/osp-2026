cmake_minimum_required(VERSION 3.20)
project(osp_2026 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Увімкнені попередження компілятора
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

# Модуль 1
add_executable(module1_1 module1/module1_1.cpp)
add_executable(module1_2 module1/module1_2.cpp)
add_executable(module1_3 module1/module1_3.cpp)
add_executable(module1_4 module1/module1_4.cpp)
add_executable(module1_5 module1/module1_5.cpp)

# Модуль 2
add_executable(module2_1 module2/module2_1/module2_1.cpp)
add_executable(module2_2 module2/module2_2.cpp)
add_executable(module2_3 module2/module2_3.cpp)

# Іспит, білет 19
add_executable(exam_ticket19 exam/ticket19/main.cpp)
