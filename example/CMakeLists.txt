cmake_minimum_required (VERSION 2.6)
project (da_example C)

add_executable(${PROJECT_NAME}
  main.c
)

target_link_libraries(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/../lib/libda.a
  -lm
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

set(EXECUTABLE_OUTPUT_PATH
  ${CMAKE_CURRENT_SOURCE_DIR}/../bin
)
