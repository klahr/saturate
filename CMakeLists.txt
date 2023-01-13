cmake_minimum_required (VERSION 2.6)
project (da C)

add_library(${PROJECT_NAME} STATIC
  src/constants.c
  src/dive.c
  src/formulas.c
  src/tissue_model.c
)

set_target_properties(${PROJECT_NAME} PROPERTIES
  ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

include_directories(
  include
)
