cmake_minimum_required (VERSION 3.15)
project (saturate
  VERSION
    0.1.1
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

install(DIRECTORY include/libsaturate/ DESTINATION ${CMAKE_INSTALL_PREFIX}/include/libsaturate FILES_MATCHING PATTERN "*.h")
install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION ${CMAKE_INSTALL_PREFIX}/lib PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_PREFIX}/include)

add_custom_target(uninstall COMMAND rm -rf ${CMAKE_INSTALL_PREFIX}/include/libsaturate; rm -rf ${CMAKE_INSTALL_PREFIX}/lib/libsaturate*)
