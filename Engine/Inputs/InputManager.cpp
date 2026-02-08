#include "InputManager.h"
#include <QCoreApplication>
#include <QDebug>

InputManager& InputManager::instance() {
    static InputManager instance;
    return instance;
}

InputManager::InputManager() {
    QCoreApplication::instance()->installEventFilter(this);
}

bool InputManager::eventFilter(QObject* obj, QEvent* event) {
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent* keyEvent = static_cast<QKeyEvent*>(event);
        if (!keyEvent->isAutoRepeat()) {
            pressedKeys.insert(keyEvent->key());
        }
    } else if (event->type() == QEvent::KeyRelease) {
        QKeyEvent* keyEvent = static_cast<QKeyEvent*>(event);
        if (!keyEvent->isAutoRepeat()) {
            pressedKeys.remove(keyEvent->key());
        }
    }
    return QObject::eventFilter(obj, event);
}

bool InputManager::isKeyPressed(int key) const {
    return pressedKeys.contains(key);
}
