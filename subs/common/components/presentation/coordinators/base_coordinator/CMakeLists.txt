ca_add_library(base_coordinator
    SOURCES
        base_coordinator.cpp
    HEADERS
        base_coordinator.h
    DEPS
        basewindow_lib
        person_controller
        QtLib
)

scan_current_dir()
