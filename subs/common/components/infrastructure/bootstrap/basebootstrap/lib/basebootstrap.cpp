#include "basebootstrap.h"

#include <QApplication>

#include "basecomposition.h"
#include "themes.h"

BaseBootstrap::BaseBootstrap(QApplication &app,
                             const QString &subprojectName,
                             const QString &displayName,
                             const QString &organization)
    : m_app(app)
    , m_subprojectName(subprojectName)
    , m_displayName(displayName)
    , m_organization(organization)
{
}

int BaseBootstrap::run()
{
    // The names must be set before the composition asks for the data folder.
    QCoreApplication::setOrganizationName(m_organization);
    QCoreApplication::setApplicationName(m_subprojectName);

    presentation::themes::apply(m_app, m_subprojectName);

    BaseComposition composition(m_displayName, defaultPersonFilePath());
    composition.show();

    return m_app.exec();
}
