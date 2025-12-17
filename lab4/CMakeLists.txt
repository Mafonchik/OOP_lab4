cmake_minimum_required(VERSION 3.10)
project(lab4 CXX)

# Устанавливаем стандарт C++20 для поддержки concept'ов
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Для отладки - выводим информацию о компиляторе и настройках
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")

# Указываем, что заголовочные файлы находятся в директории include
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Создаем список исходных файлов
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/include/main.cpp
)

# Создаем список заголовочных файлов для лучшей организации в IDE
set(HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/array.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/figure.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/point.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/rectangle.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/square.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/trapezoid.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/utils.hpp
)

# Создаем исполняемый файл
add_executable(lab4 ${SOURCES} ${HEADERS})

# Настраиваем свойства для лучшего отображения в IDE
source_group("Source Files" FILES ${SOURCES})
source_group("Header Files" FILES ${HEADERS})

# Настраиваем свойства для IDE (Visual Studio, CLion и др.)
set_target_properties(lab4 PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Если используем Visual Studio, добавляем специфичные настройки
if(MSVC)
    # Включаем все предупреждения
    target_compile_options(lab4 PRIVATE /W4)
    # Отключаем некоторые специфичные предупреждения
    target_compile_options(lab4 PRIVATE /wd4251 /wd4275)
    # Используем последний lab4 C++
    target_compile_options(lab4 PRIVATE /std:c++latest)
    # Включаем поддержку модулей (если нужно)
    # target_compile_options(lab4 PRIVATE /experimental:module)
else()
    # Настройки для GCC/Clang
    target_compile_options(lab4 PRIVATE -Wall -Wextra -Wpedantic)
    # Включаем поддержку concept'ов
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
        target_compile_options(lab4 PRIVATE -fconcepts)
    endif()
endif()

# Для отладки можно добавить символы
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    if(MSVC)
        target_compile_options(lab4 PRIVATE /Zi)
    else()
        target_compile_options(lab4 PRIVATE -g)
    endif()
endif()

# Полезные цели для очистки
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMENT "Cleaning all build files"
)

# Выводим информацию о структуре проекта
message(STATUS "Project structure:")
message(STATUS "  Source directory: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "  Binary directory: ${CMAKE_BINARY_DIR}")
message(STATUS "  Include directory: ${CMAKE_CURRENT_SOURCE_DIR}/include")
message(STATUS "  Executable: lab4")

# Проверяем поддержку concept'ов компилятором
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-std=c++20" HAS_CXX20)
if(NOT HAS_CXX20)
    message(WARNING "Your compiler may not fully support C++20 features like concepts")
endif()