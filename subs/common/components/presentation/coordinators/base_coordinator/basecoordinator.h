#ifndef PRESENTATION_BASECOORDINATOR_H
#define PRESENTATION_BASECOORDINATOR_H

#include <QObject>

class BaseWindow;

namespace adapters::controllers {
class PersonController;
}

/*!
 * \brief Connects BaseWindow with PersonController:
 *        button signal -> controller (use case) -> result shown in the window.
 */
class BaseCoordinator : public QObject
{
    Q_OBJECT

public:
    BaseCoordinator(BaseWindow &window, adapters::controllers::PersonController &controller,
                    QObject *parent = nullptr);
};

#endif // PRESENTATION_BASECOORDINATOR_H
