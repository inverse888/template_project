#ifndef APPLICATION_IUPDATEPERSONDATAUSECASE_H
#define APPLICATION_IUPDATEPERSONDATAUSECASE_H

#include <string>

#include "createpersondto.h"

namespace application::interfaces {

/*!
 * \brief Input of the update use case: new values and the existing record.
 */
struct UpdatePersonDataParams
{
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string email;
    std::string location;
};

/*!
 * \brief Output of the update use case.
 */
struct UpdatePersonDataResult
{
    bool success = false;
    std::string error;
    dto::CreatePersonDTO person;
};

/*!
 * \brief Input port (contract): update an existing person record.
 */
class IUpdatePersonDataUseCase
{
public:
    virtual ~IUpdatePersonDataUseCase() = default;

    virtual UpdatePersonDataResult execute(const UpdatePersonDataParams &params) = 0;
};

} // namespace application::interfaces

#endif // APPLICATION_IUPDATEPERSONDATAUSECASE_H
