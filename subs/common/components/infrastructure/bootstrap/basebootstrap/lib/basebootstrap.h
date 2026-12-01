#ifndef INFRASTRUCTURE_BASEBOOTSTRAP_H
#define INFRASTRUCTURE_BASEBOOTSTRAP_H

#include <QString>

class QApplication;

/*!
 * \brief Application start-up: everything that has to happen between
 *        creating QApplication and entering the event loop.
 *
 * Sets the organization and application names (the data folder depends on
 * them), applies the theme of the subproject, builds BaseComposition,
 * shows its window and runs the event loop. main() only creates
 * QApplication and calls run().
 */
class BaseBootstrap
{
public:
    /*!
     * \param app           the application object created in main()
     * \param subprojectName  short name ("sender", "receiver"), also selects the theme
     * \param displayName     title of the main window
     * \param organization    organization name for QStandardPaths
     */
    BaseBootstrap(QApplication &app,
                  const QString &subprojectName,
                  const QString &displayName,
                  const QString &organization = QStringLiteral("QtProject"));

    /*!
     * \brief Configures the application, shows the window and runs the event loop.
     * \return the exit code of QApplication::exec()
     */
    int run();

private:
    QApplication &m_app;
    QString m_subprojectName;
    QString m_displayName;
    QString m_organization;
};

#endif // INFRASTRUCTURE_BASEBOOTSTRAP_H
