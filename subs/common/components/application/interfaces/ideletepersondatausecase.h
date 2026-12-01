#ifndef APPLICATION_IDELETEPERSONDATAUSECASE_H
#define APPLICATION_IDELETEPERSONDATAUSECASE_H

#include <string>

namespace application::interfaces {

/*!
 * \brief Input of the delete use case: which record to delete.
 */
struct DeletePersonDataParams
{
    std::string location;
};

/*!
 * \brief Output of the delete use case.
 */
struct DeletePersonDataResult
{
    bool success = false;
    std::string error;
};

/*!
 * \brief Input port (contract): delete a person record.
 */
class IDeletePersonDataUseCase
{
public:
    virtual ~IDeletePersonDataUseCase() = default;

    virtual DeletePersonDataResult execute(const DeletePersonDataParams &params) = 0;
};

} // namespace application::interfaces

#endif // APPLICATION_IDELETEPERSONDATAUSECASE_H
