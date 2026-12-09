function(add_lesson02_program target)
  add_executable(${target} ${ARGN} "${PROJECT_SOURCE_DIR}/tgaimage.cpp")
  target_include_directories(${target} PRIVATE
    "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
  target_compile_definitions(${target} PRIVATE
    LESSON02_OUTPUT_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}/output"
    LESSON02_PROJECT_DIR=u8"${PROJECT_SOURCE_DIR}")
  if(MSVC)
    target_compile_options(${target} PRIVATE /utf-8)
  endif()
endfunction()

add_lesson02_program(lesson02 runner.cpp exercise.cpp)
add_lesson02_program(lesson02_handwritten runner.cpp handwritten.cpp)
target_compile_definitions(lesson02_handwritten PRIVATE LESSON02_HANDWRITTEN)
add_lesson02_program(lesson02_math_example examples/math_example.cpp)
add_lesson02_program(lesson02_model model_exercise.cpp exercise.cpp
  "${PROJECT_SOURCE_DIR}/model.cpp")
