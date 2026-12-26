cmake_minimum_required(VERSION 3.16)
project(SoftwareRasterizer LANGUAGES CXX)

# 只依赖仓库共用的数学、TGA 和 OBJ。所有渲染算法都由本目录编译。
set(base "${CMAKE_CURRENT_SOURCE_DIR}/..")
add_library(raster STATIC
    "${base}/tgaimage.cpp"
    src/transform.cpp
    src/clip.cpp
    src/rasterizer.cpp
    src/texture.cpp
    src/lighting.cpp
    src/occlusion.cpp
    src/sampling.cpp
    src/renderer.cpp
    src/sdf.cpp
    src/bezier.cpp
    src/mesh.cpp)
target_include_directories(raster PUBLIC include "${base}")
target_compile_features(raster PUBLIC cxx_std_20)
if(MSVC)
    target_compile_options(raster PUBLIC /utf-8)
endif()

add_executable(raster_demo app/main.cpp "${base}/model.cpp")
target_link_libraries(raster_demo PRIVATE raster)
target_compile_definitions(raster_demo PRIVATE RASTER_ROOT=u8"${CMAKE_CURRENT_SOURCE_DIR}")

option(BUILD_TESTING "Build rasterizer tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_executable(raster_tests tests/tests.cpp)
    target_link_libraries(raster_tests PRIVATE raster)
    foreach(group transform rasterizer shading texture sampling geometry pipeline)
        add_test(NAME raster_${group} COMMAND raster_tests ${group})
    endforeach()
    add_test(NAME raster_model COMMAND raster_demo --check)
endif()
