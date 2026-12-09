function(add_lesson04_program target)
  add_executable(${target} ${ARGN} "${PROJECT_SOURCE_DIR}/tgaimage.cpp")
  target_include_directories(${target} PRIVATE
    "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
  target_compile_definitions(${target} PRIVATE
    LESSON04_OUTPUT_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}/output"
    LESSON03_OUTPUT_DIR=u8"${PROJECT_SOURCE_DIR}/lessons/lesson03/output"
    LESSON03_PROJECT_DIR=u8"${PROJECT_SOURCE_DIR}"
    LESSON02_OUTPUT_DIR=u8"${PROJECT_SOURCE_DIR}/lessons/lesson02/output")
  if(MSVC)
    target_compile_options(${target} PRIVATE /utf-8)
  endif()
endfunction()

set(previous_code
  "${CMAKE_CURRENT_SOURCE_DIR}/../lesson02/exercise.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/../lesson03/exercise.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/../lesson03/model_exercise.cpp"
  "${PROJECT_SOURCE_DIR}/model.cpp")
add_lesson04_program(lesson04_texture_example examples/texture_example.cpp)
add_lesson04_program(lesson04 runner.cpp exercise.cpp ${previous_code})
add_lesson04_program(lesson04_model model_runner.cpp exercise.cpp ${previous_code})
add_lesson04_program(lesson04_bilinear runner.cpp exercise.cpp handwritten.cpp ${previous_code})
target_compile_definitions(lesson04_bilinear PRIVATE LESSON04_BILINEAR)
