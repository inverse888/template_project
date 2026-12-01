ca_add_library(storage_adapters
    SOURCES
        iofileadapter.cpp
    HEADERS
        iofileadapter.h
    DEPS
        application_ports
    PRIVATE_DEPS
        QtLib
)

scan_current_dir()
