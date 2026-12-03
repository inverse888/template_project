get_filename_component(SUBPROJECT_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
string(MAKE_C_IDENTIFIER "${SUBPROJECT_NAME}" SUBPROJECT_TARGET)

set(SUBPROJECT_DISPLAY_NAME "${SUBPROJECT_NAME}")

configure_file(subproject_config.h.in
    "${CMAKE_CURRENT_BINARY_DIR}/subproject_config.h" @ONLY)

ca_add_executable(${SUBPROJECT_TARGET}
    SOURCES
        ${BOOTSTRAP_APP_MAIN}
    INCLUDE_DIRS
        ${CMAKE_CURRENT_BINARY_DIR}
    DEPS
        basebootstrap_lib
)

packaging_add_application(TARGET ${SUBPROJECT_TARGET} DISPLAY_NAME "${SUBPROJECT_DISPLAY_NAME}")

docs_add_subproject(TARGET ${SUBPROJECT_TARGET} DISPLAY_NAME "${SUBPROJECT_DISPLAY_NAME}")

scan_current_dir()
