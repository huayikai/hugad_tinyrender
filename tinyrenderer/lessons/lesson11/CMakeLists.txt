add_library(lesson11_scene STATIC scene.cpp ../lesson07/handwritten.cpp
    ../lesson09/exercise.cpp ../lesson09/handwritten.cpp
    ../lesson10/exercise.cpp ../lesson10/handwritten.cpp)
target_link_libraries(lesson11_scene PUBLIC lesson09_scene)
target_compile_definitions(lesson11_scene PRIVATE LESSON11_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}/output")
add_executable(lesson11_example example.cpp)
add_executable(lesson11 runner.cpp exercise.cpp)
add_executable(lesson11_bonus runner.cpp exercise.cpp handwritten.cpp)
target_compile_definitions(lesson11_bonus PRIVATE WITH_BONUS)
foreach(target lesson11_example lesson11 lesson11_bonus)
    target_link_libraries(${target} PRIVATE lesson11_scene)
endforeach()
