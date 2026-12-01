ca_add_interface(application_interfaces
    HEADERS
        icreatepersondatausecase.h
        ideletepersondatausecase.h
        ireadpersondatausecase.h
        iupdatepersondatausecase.h
    DEPS
        application_dto
)

scan_current_dir()
