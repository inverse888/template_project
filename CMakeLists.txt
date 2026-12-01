cmake_minimum_required(VERSION 3.20)

get_filename_component(_project_folder "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
string(MAKE_C_IDENTIFIER "${_project_folder}" _project_name)
project(${_project_name} VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

option(BUILD_TESTING "Build tests" ON)
option(BUILD_DOCS "Build documentation (Doxygen + Sphinx)" OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core Test)

if(BUILD_TESTING)
    include(CTest)
    enable_testing()
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")
include(CMakeExtensions)
include(CleanArchitecture)
include(Documentation)
include(Packaging)

add_subdirectory(subs)

if(BUILD_DOCS)
    docs_add_target()
    packaging_add_documentation()
endif()
packaging_setup()

help_add_target()
if(BUILD_TESTING)
    add_test(NAME help_project
        COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target help_project)
    add_subdirectory(cmake/tests)
endif()
