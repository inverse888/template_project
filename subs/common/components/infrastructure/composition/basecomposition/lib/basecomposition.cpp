#include "basecomposition.h"

#include <QDir>
#include <QStandardPaths>

BaseComposition::BaseComposition(const QString &title, const QString &defaultFilePath)
    : m_createUseCase(m_storage)
    , m_readUseCase(m_storage)
    , m_updateUseCase(m_storage)
    , m_deleteUseCase(m_storage)
    , m_controller(m_createUseCase, m_readUseCase, m_updateUseCase, m_deleteUseCase)
    , m_coordinator(m_window, m_controller)
{
    m_window.setWindowTitle(title);
    m_window.setFilePath(defaultFilePath);
}

BaseWindow &BaseComposition::window()
{
    return m_window;
}

void BaseComposition::show()
{
    m_window.show();
}

QString defaultPersonFilePath()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(dir).filePath("person.json");
}
