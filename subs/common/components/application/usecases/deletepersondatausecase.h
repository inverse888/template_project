#ifndef APPLICATION_DELETEPERSONDATAUSECASE_H
#define APPLICATION_DELETEPERSONDATAUSECASE_H

#include "ideletepersondatausecase.h"
#include "ipersonstorageport.h"

namespace application::usecases {

/*!
 * \brief Deletes a person record. Fails if there is nothing to delete.
 */
class DeletePersonDataUseCase : public interfaces::IDeletePersonDataUseCase
{
public:
    explicit DeletePersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::DeletePersonDataResult
    execute(const interfaces::DeletePersonDataParams &params) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // APPLICATION_DELETEPERSONDATAUSECASE_H
