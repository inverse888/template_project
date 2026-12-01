#[=======================================================================[.rst:
CleanArchitecture
-----------------

Helper functions that create the targets of the project in one call: sources,
headers, Qt forms and resources, include directories, dependencies and the
automatic Qt tools. A ``CMakeLists.txt`` of a component shrinks to one call.

Example::

  ca_add_library(table_view
      SOURCES
          table_view.cpp
      HEADERS
          table_view.h
      UI
          table_view.ui
      DEPS
          QtLib
          itable_view
  )

Rules shared by all functions:

* file names are relative to the folder of the calling ``CMakeLists.txt``;
* that folder is added to the include directories (``PUBLIC`` for libraries,
  ``INTERFACE`` for interface libraries, ``PRIVATE`` for executables);
* ``cxx_std_17`` is required;
* ``AUTOMOC`` is switched on when the target has ``UI`` files or links a Qt
  target (a name that starts with ``Qt``: ``QtLib``, ``QtLibTest``,
  ``Qt6::Widgets``); ``AUTOUIC`` when there are ``.ui`` files and ``AUTORCC``
  when there are ``.qrc`` files (listed in ``UI``, ``RESOURCES`` or ``SOURCES``);
* an unknown keyword, a missing name or an existing target name stops
  the configuration with an error.

.. cmake:command:: ca_add_library

  ::

    ca_add_library(<name> [STATIC|SHARED|OBJECT]
        [SOURCES <files>...] [HEADERS <files>...]
        [UI <files>...] [RESOURCES <files>...]
        [DEPS <targets>...] [PRIVATE_DEPS <targets>...]
        [INCLUDE_DIRS <dirs>...] [DEFINITIONS <defs>...])

  Creates a library (``STATIC`` by default). ``DEPS`` are linked ``PUBLIC``,
  ``PRIVATE_DEPS`` ``PRIVATE``, ``DEFINITIONS`` are ``PRIVATE``.
  ``INCLUDE_DIRS`` are added ``PUBLIC`` beside the current folder.

.. cmake:command:: ca_add_interface

  ::

    ca_add_interface(<name>
        [HEADERS <files>...] [DEPS <targets>...] [INCLUDE_DIRS <dirs>...])

  Creates an ``INTERFACE`` library for a component that has only headers:
  ports, interfaces, DTO. ``HEADERS`` only show the files in the IDE.

.. cmake:command:: ca_add_executable

  ::

    ca_add_executable(<name> [WIN32]
        [SOURCES <files>...] [HEADERS <files>...]
        [UI <files>...] [RESOURCES <files>...]
        [DEPS <targets>...] [INCLUDE_DIRS <dirs>...] [DEFINITIONS <defs>...])

  Creates an executable. Everything is linked and included ``PRIVATE``.

.. cmake:command:: ca_add_test

  ::

    ca_add_test(<name>
        SOURCES <files>... [HEADERS <files>...]
        [DEPS <targets>...] [INCLUDE_DIRS <dirs>...] [DEFINITIONS <defs>...])

  Creates a test executable, links ``QtLibTest`` and the ``DEPS`` to it,
  switches ``AUTOMOC`` on and registers it for ``ctest`` under the same name.
#]=======================================================================]

include_guard(GLOBAL)

function(_ca_check caller name)
    if(NOT name)
        message(FATAL_ERROR "${caller}: the target name is missing")
    endif()
    if(TARGET "${name}")
        message(FATAL_ERROR "${caller}: target '${name}' already exists")
    endif()
    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR
            "${caller}(${name}): unknown arguments: ${ARG_UNPARSED_ARGUMENTS}")
    endif()
endfunction()

function(_ca_apply_qt_tools name)
    set(_qt OFF)
    foreach(_dep IN LISTS ARG_DEPS ARG_PRIVATE_DEPS)
        if(_dep MATCHES "^Qt")
            set(_qt ON)
        endif()
    endforeach()
    set(_ui OFF)
    set(_qrc OFF)
    foreach(_file IN LISTS ARG_SOURCES ARG_UI ARG_RESOURCES)
        if(_file MATCHES "\\.ui$")
            set(_ui ON)
        elseif(_file MATCHES "\\.qrc$")
            set(_qrc ON)
        endif()
    endforeach()
    if(_qt OR _ui)
        set_property(TARGET ${name} PROPERTY AUTOMOC ON)
    endif()
    if(_ui)
        set_property(TARGET ${name} PROPERTY AUTOUIC ON)
    endif()
    if(_qrc)
        set_property(TARGET ${name} PROPERTY AUTORCC ON)
    endif()
endfunction()

function(ca_add_library name)
    cmake_parse_arguments(ARG "STATIC;SHARED;OBJECT" ""
        "SOURCES;HEADERS;UI;RESOURCES;DEPS;PRIVATE_DEPS;INCLUDE_DIRS;DEFINITIONS" ${ARGN})
    _ca_check(ca_add_library "${name}")

    set(_type STATIC)
    if(ARG_SHARED)
        set(_type SHARED)
    elseif(ARG_OBJECT)
        set(_type OBJECT)
    endif()
    if(ARG_STATIC AND (ARG_SHARED OR ARG_OBJECT) OR (ARG_SHARED AND ARG_OBJECT))
        message(FATAL_ERROR "ca_add_library(${name}): choose one of STATIC, SHARED, OBJECT")
    endif()

    set(_files ${ARG_HEADERS} ${ARG_SOURCES} ${ARG_UI} ${ARG_RESOURCES})
    if(NOT _files)
        message(FATAL_ERROR
            "ca_add_library(${name}): no files, use ca_add_interface for header-only components")
    endif()

    add_library(${name} ${_type} ${_files})
    target_include_directories(${name} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" ${ARG_INCLUDE_DIRS})
    target_compile_features(${name} PUBLIC cxx_std_17)
    if(ARG_DEPS)
        target_link_libraries(${name} PUBLIC ${ARG_DEPS})
    endif()
    if(ARG_PRIVATE_DEPS)
        target_link_libraries(${name} PRIVATE ${ARG_PRIVATE_DEPS})
    endif()
    if(ARG_DEFINITIONS)
        target_compile_definitions(${name} PRIVATE ${ARG_DEFINITIONS})
    endif()
    _ca_apply_qt_tools(${name})
endfunction()

function(ca_add_interface name)
    cmake_parse_arguments(ARG "" "" "HEADERS;DEPS;INCLUDE_DIRS" ${ARGN})
    _ca_check(ca_add_interface "${name}")

    add_library(${name} INTERFACE)
    if(ARG_HEADERS)
        target_sources(${name} PRIVATE ${ARG_HEADERS})
    endif()
    target_include_directories(${name} INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}" ${ARG_INCLUDE_DIRS})
    target_compile_features(${name} INTERFACE cxx_std_17)
    if(ARG_DEPS)
        target_link_libraries(${name} INTERFACE ${ARG_DEPS})
    endif()
endfunction()

function(ca_add_executable name)
    cmake_parse_arguments(ARG "WIN32" ""
        "SOURCES;HEADERS;UI;RESOURCES;DEPS;INCLUDE_DIRS;DEFINITIONS" ${ARGN})
    _ca_check(ca_add_executable "${name}")

    set(_files ${ARG_HEADERS} ${ARG_SOURCES} ${ARG_UI} ${ARG_RESOURCES})
    if(NOT _files)
        message(FATAL_ERROR "ca_add_executable(${name}): no files")
    endif()

    if(ARG_WIN32)
        add_executable(${name} WIN32 ${_files})
    else()
        add_executable(${name} ${_files})
    endif()
    target_include_directories(${name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" ${ARG_INCLUDE_DIRS})
    target_compile_features(${name} PRIVATE cxx_std_17)
    if(ARG_DEPS)
        target_link_libraries(${name} PRIVATE ${ARG_DEPS})
    endif()
    if(ARG_DEFINITIONS)
        target_compile_definitions(${name} PRIVATE ${ARG_DEFINITIONS})
    endif()
    _ca_apply_qt_tools(${name})
endfunction()

function(ca_add_test name)
    cmake_parse_arguments(ARG "" ""
        "SOURCES;HEADERS;DEPS;INCLUDE_DIRS;DEFINITIONS" ${ARGN})
    _ca_check(ca_add_test "${name}")
    if(NOT ARG_SOURCES)
        message(FATAL_ERROR "ca_add_test(${name}): SOURCES is required")
    endif()

    add_executable(${name} ${ARG_HEADERS} ${ARG_SOURCES})
    target_include_directories(${name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" ${ARG_INCLUDE_DIRS})
    target_compile_features(${name} PRIVATE cxx_std_17)
    target_link_libraries(${name} PRIVATE ${ARG_DEPS} QtLibTest)
    if(ARG_DEFINITIONS)
        target_compile_definitions(${name} PRIVATE ${ARG_DEFINITIONS})
    endif()
    set_property(TARGET ${name} PROPERTY AUTOMOC ON)
    add_test(NAME ${name} COMMAND ${name})
endfunction()
