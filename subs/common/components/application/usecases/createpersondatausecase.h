#ifndef APPLICATION_CREATEPERSONDATAUSECASE_H
#define APPLICATION_CREATEPERSONDATAUSECASE_H

#include "icreatepersondatausecase.h"
#include "ipersonstorageport.h"

namespace application::usecases {

/*!
 * \brief Takes last name, first name, middle name and email,
 *        validates them by the domain rules and saves them through the port.
 */
class CreatePersonDataUseCase : public interfaces::ICreatePersonDataUseCase
{
public:
    explicit CreatePersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::CreatePersonDataResult
    execute(const interfaces::CreatePersonDataParams &params,
            const interfaces::CreatePersonDataOptions &options = {}) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // APPLICATION_CREATEPERSONDATAUSECASE_H
