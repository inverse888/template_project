#ifndef INFRASTRUCTURE_BASECOMPOSITION_H
#define INFRASTRUCTURE_BASECOMPOSITION_H

#include <QString>

#include "basecoordinator.h"
#include "basewindow.h"
#include "createpersondatausecase.h"
#include "deletepersondatausecase.h"
#include "iofileadapter.h"
#include "personcontroller.h"
#include "readpersondatausecase.h"
#include "updatepersondatausecase.h"

/*!
 * \brief Composition root: the only place that knows every concrete class.
 *
 * Creates the JSON adapter, the four CRUD use cases, the controller, the
 * window and the coordinator, and wires them together. Swapping the storage (e.g. a
 * database instead of JSON) means changing only this class.
 */
class BaseComposition
{
public:
    BaseComposition(const QString &title, const QString &defaultFilePath);

    BaseWindow &window();
    void show();

private:
    adapters::storage::IOFileAdapter m_storage;
    application::usecases::CreatePersonDataUseCase m_createUseCase;
    application::usecases::ReadPersonDataUseCase m_readUseCase;
    application::usecases::UpdatePersonDataUseCase m_updateUseCase;
    application::usecases::DeletePersonDataUseCase m_deleteUseCase;
    adapters::controllers::PersonController m_controller;
    BaseWindow m_window;
    BaseCoordinator m_coordinator;
};

/*!
 * \brief Default file: `QStandardPaths::AppDataLocation` + `/person.json`,
 *        e.g. `%APPDATA%/QtProject/<application>/person.json` on Windows.
 */
QString defaultPersonFilePath();

#endif // INFRASTRUCTURE_BASECOMPOSITION_H
