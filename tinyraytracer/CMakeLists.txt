cmake_minimum_required(VERSION 3.16)
project(TinyRayTracer LANGUAGES CXX)

# 与光栅化工程共享向量运算和 TGA 读写。无需预先构建 TinyRenderer。
set(common "${CMAKE_CURRENT_SOURCE_DIR}/../tinyrenderer")
add_library(ray_support STATIC "${common}/tgaimage.cpp")
target_include_directories(ray_support PUBLIC "${common}")
target_compile_features(ray_support PUBLIC cxx_std_20)
if(MSVC)
    target_compile_options(ray_support PUBLIC /utf-8)
endif()

enable_testing()
add_subdirectory(lessons/lesson14)
