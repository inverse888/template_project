ca_add_library(person_controller
    SOURCES
        person_controller.cpp
    HEADERS
        person_controller.h
    DEPS
        application_interfaces
        QtLib
)

scan_current_dir()
