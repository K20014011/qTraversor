#ifndef INPUTMANAGER_H
#define INPUTMANAGER_H

#include <QObject>
#include <QSet>
#include <QKeyEvent>

class InputManager : public QObject {
    Q_OBJECT

public:
    static InputManager& instance();

    bool isKeyPressed(int key) const;
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    InputManager();
    QSet<int> pressedKeys;
};

#endif // INPUTMANAGER_H
