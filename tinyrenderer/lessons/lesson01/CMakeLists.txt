function(add_lesson01_program target source)
  add_executable(${target} "${source}" "${PROJECT_SOURCE_DIR}/tgaimage.cpp")
  target_include_directories(${target} PRIVATE
    "${PROJECT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
  )
  target_compile_definitions(${target} PRIVATE
    LESSON_OUTPUT_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}/output"
    LESSON_PROJECT_DIR=u8"${PROJECT_SOURCE_DIR}"
  )
  if(MSVC)
    target_compile_options(${target} PRIVATE /utf-8)
  endif()
endfunction()

add_lesson01_program(lesson01 exercise.cpp)
add_lesson01_program(lesson01_handwritten handwritten.cpp)
add_lesson01_program(lesson01_example examples/projection_example.cpp)

add_lesson01_program(lesson01_model_example examples/model_inspect.cpp)
target_sources(lesson01_model_example PRIVATE "${PROJECT_SOURCE_DIR}/model.cpp")

add_lesson01_program(lesson01_wireframe wireframe_exercise.cpp)
target_sources(lesson01_wireframe PRIVATE "${PROJECT_SOURCE_DIR}/model.cpp")

add_lesson01_program(lesson01_wireframe_handwritten wireframe_handwritten.cpp)
target_sources(lesson01_wireframe_handwritten PRIVATE "${PROJECT_SOURCE_DIR}/model.cpp")
