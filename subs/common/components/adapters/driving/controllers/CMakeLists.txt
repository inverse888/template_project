ca_add_library(person_controller
    SOURCES
        personcontroller.cpp
    HEADERS
        personcontroller.h
    DEPS
        application_interfaces
        QtLib
)

scan_current_dir()
