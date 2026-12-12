ca_add_library(presentation_themes
    SOURCES
        themes.cpp
    HEADERS
        themes.h
    RESOURCES
        themes.qrc
    DEPS
        QtLib
)

scan_current_dir()
