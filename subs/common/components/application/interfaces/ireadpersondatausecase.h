#ifndef APPLICATION_IREADPERSONDATAUSECASE_H
#define APPLICATION_IREADPERSONDATAUSECASE_H

#include <string>

#include "createpersondto.h"

namespace application::interfaces {

/*!
 * \brief Input of the read use case: where to read the person from.
 */
struct ReadPersonDataParams
{
    std::string source;
};

/*!
 * \brief Output of the read use case.
 */
struct ReadPersonDataResult
{
    bool success = false;
    std::string error;
    dto::CreatePersonDTO person;
};

/*!
 * \brief Input port (contract): read a person record.
 */
class IReadPersonDataUseCase
{
public:
    virtual ~IReadPersonDataUseCase() = default;

    virtual ReadPersonDataResult execute(const ReadPersonDataParams &params) = 0;
};

} // namespace application::interfaces

#endif // APPLICATION_IREADPERSONDATAUSECASE_H
