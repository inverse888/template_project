ca_add_library(base_coordinator
    SOURCES
        basecoordinator.cpp
    HEADERS
        basecoordinator.h
    DEPS
        basewindow_lib
        person_controller
        QtLib
)

scan_current_dir()
