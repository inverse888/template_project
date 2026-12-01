#include "basecoordinator.h"

#include "basewindow.h"
#include "personcontroller.h"

using adapters::controllers::PersonController;

BaseCoordinator::BaseCoordinator(BaseWindow &window, PersonController &controller,
                                 QObject *parent)
    : QObject(parent)
{
    connect(&window, &BaseWindow::saveRequested, &controller, &PersonController::createPerson);
    connect(&window, &BaseWindow::loadRequested, &controller, &PersonController::readPerson);
    connect(&window, &BaseWindow::updateRequested, &controller, &PersonController::updatePerson);
    connect(&window, &BaseWindow::deleteRequested, &controller, &PersonController::deletePerson);

    connect(&controller, &PersonController::personSaved, &window, &BaseWindow::showSaved);
    connect(&controller, &PersonController::personLoaded, &window, &BaseWindow::showPerson);
    connect(&controller, &PersonController::personUpdated, &window, &BaseWindow::showUpdated);
    connect(&controller, &PersonController::personDeleted, &window, &BaseWindow::showDeleted);
    connect(&controller, &PersonController::failed, &window, &BaseWindow::showError);
}
