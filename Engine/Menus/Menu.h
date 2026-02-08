#ifndef MENU_H
#define MENU_H

#include <QGraphicsItemGroup>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QVector>

#include "Engine/Widgets/Item.h"

class MenuManager;

class Menu : public QGraphicsItemGroup {
public:
    explicit Menu(int spacing = 10);
    virtual ~Menu();

    template <typename T>
    void addItem(T *item, int row, int col, float widthFactor = 1, float heightFactor = 1, bool forceRatio = false) {
        static_assert(std::is_base_of<Item, T>::value, "T doit hériter de Item");
        static_assert(std::is_base_of<QGraphicsItem, T>::value, "T doit hériter de QGraphicsItem");

        addToGroup(static_cast<QGraphicsItem*>(item));
        items.append({static_cast<Item*>(item), row, col, widthFactor, heightFactor, forceRatio});
    }


    void applyLayout(int totalWidth, int totalHeight);

    virtual void setup() = 0;
    virtual void resize() = 0;
    virtual void update();
    virtual void changeLanguage() = 0;
    void clear();

private:
    struct LayoutItem {
        Item* item;
        int row;
        int col;
        float widthFactor;
        float heightFactor;
        bool forceRatio;
    };

    QVector<LayoutItem> items;
    int columns;
    int spacing;
};

#endif // MENU_H
