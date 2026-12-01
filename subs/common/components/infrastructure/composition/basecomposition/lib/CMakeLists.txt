ca_add_library(basecomposition_lib
    SOURCES
        basecomposition.cpp
    HEADERS
        basecomposition.h
    DEPS
        base_coordinator
        storage_adapters
        application_usecases
)

scan_current_dir()
