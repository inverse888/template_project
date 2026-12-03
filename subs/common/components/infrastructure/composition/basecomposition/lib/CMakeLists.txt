ca_add_library(basecomposition_lib
    SOURCES
        base_composition.cpp
    HEADERS
        base_composition.h
    DEPS
        base_coordinator
        storage_adapters
        application_usecases
)

scan_current_dir()
