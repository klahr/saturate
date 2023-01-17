cmake_minimum_required (VERSION 3.15)
project (da
  VERSION
    0.1.0
  DESCRIPTION
    "Diving algorithm"
  LANGUAGES
    C
)

add_library(${PROJECT_NAME} STATIC
  src/constants.c
  src/formulas.c
  src/tissue_model.c
)

set_target_properties(${PROJECT_NAME} PROPERTIES
  ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

include_directories(
  include
)
