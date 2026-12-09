add_library(lesson05_previous STATIC
  "${PROJECT_SOURCE_DIR}/lessons/lesson02/exercise.cpp"
  "${PROJECT_SOURCE_DIR}/lessons/lesson03/exercise.cpp"
  "${PROJECT_SOURCE_DIR}/lessons/lesson03/model_exercise.cpp"
  "${PROJECT_SOURCE_DIR}/lessons/lesson04/exercise.cpp"
  "${PROJECT_SOURCE_DIR}/model.cpp"
  "${PROJECT_SOURCE_DIR}/tgaimage.cpp")
target_include_directories(lesson05_previous PUBLIC
  "${PROJECT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(lesson05_previous PUBLIC
  LESSON05_OUTPUT_DIR=u8"${CMAKE_CURRENT_SOURCE_DIR}/output"
  LESSON04_OUTPUT_DIR=u8"${PROJECT_SOURCE_DIR}/lessons/lesson04/output"
  LESSON03_OUTPUT_DIR=u8"${PROJECT_SOURCE_DIR}/lessons/lesson03/output"
  LESSON03_PROJECT_DIR=u8"${PROJECT_SOURCE_DIR}"
  LESSON02_OUTPUT_DIR=u8"${PROJECT_SOURCE_DIR}/lessons/lesson02/output")
if(MSVC)
  target_compile_options(lesson05_previous PUBLIC /utf-8)
endif()

add_library(lesson05_code STATIC exercise.cpp)
target_link_libraries(lesson05_code PUBLIC lesson05_previous)

add_executable(lesson05_homogeneous_example examples/homogeneous_example.cpp)
target_link_libraries(lesson05_homogeneous_example PRIVATE lesson05_previous)
add_executable(lesson05 runner.cpp)
target_link_libraries(lesson05 PRIVATE lesson05_code)
add_executable(lesson05_model model_runner.cpp)
target_link_libraries(lesson05_model PRIVATE lesson05_code)
add_executable(lesson05_ortho orthographic_runner.cpp handwritten.cpp)
target_link_libraries(lesson05_ortho PRIVATE lesson05_code)
