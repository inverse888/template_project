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
* headers are added with ``target_sources(... FILE_SET HEADERS BASE_DIRS <that folder>)``:
  the folder becomes an include directory of the target and of everything
  that links it (``PUBLIC`` for libraries, ``INTERFACE`` for interface
  libraries). ``INCLUDE_DIRS`` is only for generated headers;
* ``cxx_std_17`` is required;
* ``AUTOMOC`` is switched on when the target has ``UI`` files or links a Qt
  target (a name that starts with ``Qt``: ``QtLib``, ``QtLibTest``,
  ``Qt6::Widgets``); ``AUTOUIC`` when there are ``.ui`` files and ``AUTORCC``
  when there are ``.qrc`` files (listed in ``UI``, ``RESOURCES`` or ``SOURCES``);
* an unknown keyword, a missing name or an existing target name stops
  the configuration with an error.

The functions live in separate modules, one per function:
``CAAddLibrary``, ``CAAddInterface``, ``CAAddExecutable``, ``CAAddTest``
and ``CACommon`` with the shared helpers. ``include(CleanArchitecture)``
loads all of them.
#]=======================================================================]

include_guard(GLOBAL)

include(CACommon)
include(CAAddLibrary)
include(CAAddInterface)
include(CAAddExecutable)
include(CAAddTest)
