#ifndef APPLICATION_READPERSONDATAUSECASE_H
#define APPLICATION_READPERSONDATAUSECASE_H

#include "ipersonstorageport.h"
#include "ireadpersondatausecase.h"

namespace application::usecases {

/*!
 * \brief Loads last name, first name, middle name and email through the
 *        port and checks that the loaded data satisfies the domain rules.
 */
class ReadPersonDataUseCase : public interfaces::IReadPersonDataUseCase
{
public:
    explicit ReadPersonDataUseCase(ports::IPersonStoragePort &storage);

    interfaces::ReadPersonDataResult execute(const interfaces::ReadPersonDataParams &params) override;

private:
    ports::IPersonStoragePort &m_storage;
};

} // namespace application::usecases

#endif // APPLICATION_READPERSONDATAUSECASE_H
