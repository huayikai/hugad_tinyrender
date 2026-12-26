add_library(ray_scene STATIC scene.cpp)
target_link_libraries(ray_scene PUBLIC ray_support)
target_compile_definitions(ray_scene PRIVATE LESSON14_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}/output")

add_executable(lesson14_example example.cpp)
add_executable(lesson14 runner.cpp exercise.cpp)
add_executable(lesson14_bonus runner.cpp exercise.cpp handwritten.cpp)
target_compile_definitions(lesson14_bonus PRIVATE WITH_BONUS)
foreach(target lesson14_example lesson14 lesson14_bonus)
    target_link_libraries(${target} PRIVATE ray_scene)
endforeach()

# 练习按 A～D 逐步解锁，未填写的题目不作为构建失败条件。
add_test(NAME ortho_example COMMAND lesson14_example)
