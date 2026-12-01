ca_add_library(basebootstrap_lib
    SOURCES
        basebootstrap.cpp
    HEADERS
        basebootstrap.h
    DEPS
        basecomposition_lib
        presentation_themes
        QtLib
)

scan_current_dir()
