cmake_minimum_required(VERSION 3.12...3.26)

get_property(is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT is_multi_config AND NOT (CMAKE_BUILD_TYPE OR DEFINED ENV{CMAKE_BUILD_TYPE}))
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Release default")
endif()

project(tinyrenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

option(iwyu "Run include-what-you-use")
if(iwyu)
  find_program(IWYU_EXE NAMES include-what-you-use REQUIRED)
  set(CMAKE_CXX_INCLUDE_WHAT_YOU_USE ${IWYU_EXE})
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU|Intel")
  add_compile_options(-Wall)
endif()

find_package(OpenMP COMPONENTS CXX)

set(SOURCES main.cpp our_gl.cpp model.cpp tgaimage.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE $<$<BOOL:${OpenMP_CXX_FOUND}>:OpenMP::OpenMP_CXX>)

file(GENERATE OUTPUT .gitignore CONTENT "*")

add_executable(lesson00
    lessons/lesson00.cpp
    tgaimage.cpp
)

target_include_directories(lesson00 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(lesson00 PRIVATE
    LESSON_SOURCE_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}"
)
if(MSVC)
  target_compile_options(lesson00 PRIVATE /utf-8)
endif()

add_subdirectory(lessons/lesson01)
add_subdirectory(lessons/lesson02)
add_subdirectory(lessons/lesson03)
add_subdirectory(lessons/lesson04)
add_subdirectory(lessons/lesson05)

add_subdirectory(lessons/lesson06)

add_subdirectory(lessons/lesson07)
add_subdirectory(lessons/lesson08)
add_subdirectory(lessons/lesson09)
add_subdirectory(lessons/lesson10)
add_subdirectory(lessons/lesson11)
add_subdirectory(lessons/lesson12)
add_subdirectory(lessons/lesson13)
add_subdirectory(lessons/lesson14)
add_subdirectory(lessons/lesson13A)
add_subdirectory(lessons/lesson13B)
add_subdirectory(lessons/lesson13C)

# 工程版也支持单独打开 renderer 目录构建。
enable_testing()
add_subdirectory(renderer)
