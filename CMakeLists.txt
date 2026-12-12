cmake_minimum_required(VERSION 3.23)

cmake_path(GET CMAKE_CURRENT_SOURCE_DIR FILENAME PROJECT_FOLDER)
project(${PROJECT_FOLDER} VERSION 1.0.0 LANGUAGES CXX)

include("${CMAKE_CURRENT_LIST_DIR}/cmake/modules/ProjectSettings.cmake")

add_subdirectory(subs)
add_subdirectory(cmake)

docs_add_target()
packaging_setup()
help_add_target()
