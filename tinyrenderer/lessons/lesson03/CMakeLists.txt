function(add_lesson03_program target)
  add_executable(${target} ${ARGN} "${PROJECT_SOURCE_DIR}/tgaimage.cpp")
  target_include_directories(${target} PRIVATE
    "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
  target_compile_definitions(${target} PRIVATE
    LESSON03_OUTPUT_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}/output"
    LESSON03_PROJECT_DIR=u8"${PROJECT_SOURCE_DIR}"
    LESSON02_OUTPUT_DIR=u8"${PROJECT_SOURCE_DIR}/lessons/lesson02/output")
  if(MSVC)
    target_compile_options(${target} PRIVATE /utf-8)
  endif()
endfunction()

set(previous_rasterizer "${CMAKE_CURRENT_SOURCE_DIR}/../lesson02/exercise.cpp")
add_lesson03_program(lesson03_math_example examples/math_example.cpp)
add_lesson03_program(lesson03 runner.cpp exercise.cpp ${previous_rasterizer})
add_lesson03_program(lesson03_model model_runner.cpp model_exercise.cpp
  exercise.cpp ${previous_rasterizer} "${PROJECT_SOURCE_DIR}/model.cpp")
add_lesson03_program(lesson03_depth_view model_runner.cpp model_exercise.cpp
  exercise.cpp handwritten.cpp ${previous_rasterizer} "${PROJECT_SOURCE_DIR}/model.cpp")
target_compile_definitions(lesson03_depth_view PRIVATE LESSON03_DEPTH_VIEW)
