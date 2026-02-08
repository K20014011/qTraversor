#include "Menu.h"

#include "../../widget.h"

Menu::Menu(int spacing) : spacing(spacing)
{
    setHandlesChildEvents(false);
}

Menu::~Menu() {
    clear();

    qDebug() << "Destroy";
}

void Menu::clear() {
    for (QGraphicsItem *item : childItems()) {
        Widget::sceneData.scene->removeItem(item);
        delete item;
    }
}

void Menu::update() {

}

void Menu::applyLayout(int totalWidth, int totalHeight) {
    if (items.isEmpty()) return;

    int numCols = 0;
    int numRows = 0;

    for (const auto& layoutItem : items) {
        numCols = std::max(numCols, layoutItem.col + 1);
        numRows = std::max(numRows, layoutItem.row + 1);
    }

    int baseButtonWidth = totalWidth / (numCols * 4);
    int baseButtonHeight = baseButtonWidth * 0.4;

    int viewX = -Widget::sceneData.view->viewportTransform().dx();
    int viewY = -Widget::sceneData.view->viewportTransform().dy();

    int totalButtonsHeight = (baseButtonHeight * numRows) + (spacing * (numRows - 1));
    int totalButtonsWidth = (baseButtonWidth * numCols) + (spacing * (numCols - 1));

    int yOffset = (totalHeight - totalButtonsHeight) / 2;
    int xOffset = (totalWidth - totalButtonsWidth) / 2;

    for (const auto& layoutItem : items) {
        int buttonWidth = baseButtonWidth * layoutItem.widthFactor;
        int buttonHeight = baseButtonHeight * layoutItem.heightFactor;

        if (layoutItem.forceRatio) {
            buttonHeight = buttonWidth;
        }

        int x = viewX + xOffset + layoutItem.col * (baseButtonWidth + spacing);
        int y = viewY + yOffset + layoutItem.row * (baseButtonHeight + spacing);

        layoutItem.item->setItemPosition(x, y);
        layoutItem.item->setItemSize(buttonWidth, buttonHeight);
    }
}

