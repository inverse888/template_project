#ifndef APPLICATION_UPDATEPERSONDATAUSECASE_H
#define APPLICATION_UPDATEPERSONDATAUSECASE_H

#include "ipersonstorageport.h"
#include "iupdatepersondatausecase.h"

namespace application::usecases {

/*!
 * \brief Replaces an existing person record with new validated values.
 *        Fails if there is nothing to update at the given location.
 */
class UpdatePersonDataUseCase : public interfaces::IUpdatePersonDataUseCase
{
public:
    explicit UpdatePersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::UpdatePersonDataResult
    execute(const interfaces::UpdatePersonDataParams &params) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // APPLICATION_UPDATEPERSONDATAUSECASE_H
