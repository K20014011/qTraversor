#include "DungeonProceduralGenerator.h"

#include <QRandomGenerator>
#include <QDebug>

#include "WallByteTypes.h"
#include "ProceduralGenerationAlgorithms.h"

DungeonProceduralGenerator::DungeonProceduralGenerator() :
    m_startPosition(QPoint(0, 0)),
    m_minRoomSize(12),
    m_maxRoomSize(32),
    m_minDungeonSize(100),
    m_maxDungeonSize(100),
    m_offset(2),
    m_iterations(50),
    m_walkLength(50),
    m_randomWalkRooms(true),
    m_startRandomlyEachIteration(false),
    m_playerStartPosition(QPoint(0, 0)),
    m_bossPosition(QPoint(0, 0)) {
}

const QVector<QVector<int>>& DungeonProceduralGenerator::getTileData() {
    return m_tileData;
}

const QVector<QVector<int>>& DungeonProceduralGenerator::getCollisionData() {
    return m_collisionData;
}

const QVector<QPoint>& DungeonProceduralGenerator::getTreasureData() {
    return m_treasureData;
}

const QPoint& DungeonProceduralGenerator::getStartPosition() {
    return m_playerStartPosition;
}

const QPoint& DungeonProceduralGenerator::getBossPosition() {
    return m_bossPosition;
}

const QVector<TrapInfo>& DungeonProceduralGenerator::getTrapData() {
    return m_trapData;
}

const QVector<DecorInfo>& DungeonProceduralGenerator::getDecorData() {
    return m_decorData;
}

void DungeonProceduralGenerator::generateDungeon() {
    if (m_minRoomSize <= 0 || m_maxRoomSize <= 0 || m_minDungeonSize <= 0 || m_maxDungeonSize <= 0) {
        qWarning() << "Invalid parameters for generateLevel";
        return;
    }

    int size = (m_maxDungeonSize > m_minDungeonSize) ? QRandomGenerator::global()->bounded(m_minDungeonSize, m_maxDungeonSize + 1) : m_minDungeonSize;
    if (size < 3) {
        qWarning() << "Map size too small, aborting level generation";
        return;
    }

    m_tileData = QVector<QVector<int>>(size, QVector<int>(size, 1));
    m_collisionData = QVector<QVector<int>>(size, QVector<int>(size, 1));

    BSPNode* root = new BSPNode{ QRect(1, 1, size - 2, size - 2) };
    QVector<BSPNode*> leaves;
    splitBSP(root, m_minRoomSize * 2, leaves);

    QVector<QRect> rooms;
    QVector<QPoint> roomCenters;
    QSet<QPoint> floorPositions;

    for (BSPNode* leaf : leaves) {
        if (!leaf) continue;

        int w = qMax(m_minRoomSize, QRandomGenerator::global()->bounded(m_minRoomSize, qMin(leaf->room.width(), m_maxRoomSize + 1)));
        int h = qMax(m_minRoomSize, QRandomGenerator::global()->bounded(m_minRoomSize, qMin(leaf->room.height(), m_maxRoomSize + 1)));
        int x = QRandomGenerator::global()->bounded(leaf->room.x(), leaf->room.x() + leaf->room.width() - w + 1);
        int y = QRandomGenerator::global()->bounded(leaf->room.y(), leaf->room.y() + leaf->room.height() - h + 1);

        QRect room(x, y, w, h);
        rooms.append(room);
        roomCenters.append(room.center());
        leaf->room = room;
    }

    floorPositions.unite(createRoomsRandomly(rooms));
    floorPositions.unite(connectRooms(roomCenters));

    for (const QPoint& pos : floorPositions) {
        if (pos.y() >= 0 && pos.y() < size && pos.x() >= 0 && pos.x() < size) {
            m_tileData[pos.y()][pos.x()] = 2;
            m_collisionData[pos.y()][pos.x()] = 0;
        } else {
            qWarning() << "Floor position out of bounds:" << pos;
        }
    }

    m_trapData = generateTraps(floorPositions, 0.05);
    m_decorData = generateDecors(floorPositions, 0.05);

    QPair<QPair<QList<QPoint>, QList<QString>>, QPair<QList<QPoint>, QList<QString>>> wallInfos = generateWalls(floorPositions);

    QList<QPoint> wallPositions = wallInfos.first.first;
    QList<QString> wallBinaryTypes = wallInfos.first.second;

    if (wallPositions.size() != wallBinaryTypes.size()) {
        qWarning() << "Wall positions and binary types size mismatch";
        return;
    }

    for (int i = 0; i < wallPositions.size(); i++) {
        if (i >= wallBinaryTypes.size()) break;

        QString binaryStr = wallBinaryTypes[i];
        if (!binaryStr.startsWith("0b")) {
            qWarning() << "Invalid binary format:" << binaryStr;
            continue;
        }

        std::string binaryStdString = binaryStr.mid(2).toStdString();
        int typeAsInt = 0;
        try {
            typeAsInt = std::stoi(binaryStdString, nullptr, 2);
        } catch (const std::exception& e) {
            qWarning() << "Error parsing binary string:" << binaryStr << "Error:" << e.what();
            continue;
        }

        const QPoint& pos = wallPositions[i];
        if (pos.y() >= 0 && pos.y() < size && pos.x() >= 0 && pos.x() < size) {
            if (WallByteTypes::wallTop.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 3;
            } else if (WallByteTypes::wallSideRight.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 6;
            } else if (WallByteTypes::wallSideLeft.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 5;
            } else if (WallByteTypes::wallBottom.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 4;
            } else if (WallByteTypes::wallFull.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 0;
            }
        } else {
            qWarning() << "Wall position out of bounds:" << pos;
        }
    }

    QList<QPoint> cornerWallPositions = wallInfos.second.first;
    QList<QString> cornerBinaryTypes = wallInfos.second.second;

    if (cornerWallPositions.size() != cornerBinaryTypes.size()) {
        qWarning() << "Corner wall positions and corner binary types size mismatch";
        return;
    }

    for (int i = 0; i < cornerWallPositions.size(); i++) {
        if (i >= cornerBinaryTypes.size()) break;

        QString binaryStr = cornerBinaryTypes[i];
        if (!binaryStr.startsWith("0b")) {
            qWarning() << "Invalid binary format:" << binaryStr;
            continue;
        }

        std::string binaryStdString = binaryStr.mid(2).toStdString();
        int typeAsInt = 0;
        try {
            typeAsInt = std::stoi(binaryStdString, nullptr, 2);
        } catch (const std::exception& e) {
            qWarning() << "Error parsing binary string:" << binaryStr << "Error:" << e.what();
            continue;
        }

        const QPoint& pos = cornerWallPositions[i];
        if (pos.y() >= 0 && pos.y() < size && pos.x() >= 0 && pos.x() < size) {
            if (WallByteTypes::wallInnerCornerDownLeft.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 8;
            } else if (WallByteTypes::wallInnerCornerDownRight.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 7;
            } else if (WallByteTypes::wallDiagonalCornerDownLeft.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 9;
            } else if (WallByteTypes::wallDiagonalCornerDownRight.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 10;
            } else if (WallByteTypes::wallDiagonalCornerUpLeft.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 7;
            } else if (WallByteTypes::wallDiagonalCornerUpRight.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 8;
            } else if (WallByteTypes::wallFullEightDirections.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 0;
            } else if (WallByteTypes::wallBottomEightDirections.contains(typeAsInt)) {
                m_tileData[pos.y()][pos.x()] = 4;
            }
        } else {
            qWarning() << "Wall position out of bounds:" << pos;
        }
    }

    if (!rooms.isEmpty()) {
        m_playerStartPosition = rooms.first().center();
        m_bossPosition = rooms.last().center();

        QVector<QPoint> temp;

        for(int i = 0; i < 3; i++) {
            QPoint roomPosition = rooms[QRandomGenerator::global()->bounded(1, rooms.size() - 1)].center();
            if (!temp.contains(roomPosition)) {
                m_treasureData.append(roomPosition);
                temp.append(roomPosition);
            }
        }
    } else {
        qWarning() << "No rooms generated, aborting";
        return;
    }

    qDebug() << m_treasureData;

    delete root;
}

QVector<TrapInfo> DungeonProceduralGenerator::generateTraps(const QSet<QPoint>& floorPositions, qreal spawnProbability) {
   QVector<TrapInfo> trapPositions;

    if (spawnProbability <= 0.0 || spawnProbability > 1.0) {
        return trapPositions;
    }

    for (const QPoint& pos : floorPositions) {
        if (QRandomGenerator::global()->generateDouble() < spawnProbability) {
            TrapType type = getRandomTrapType();
            trapPositions.append({pos.x(), pos.y(), type});
        }
    }

    return trapPositions;
}

QVector<DecorInfo> DungeonProceduralGenerator::generateDecors(const QSet<QPoint>& floorPositions, qreal spawnProbability) {
    QVector<DecorInfo> decorPositions;

    if (spawnProbability <= 0.0 || spawnProbability > 1.0) {
        return decorPositions;
    }

    for (const QPoint& pos : floorPositions) {
        if (QRandomGenerator::global()->generateDouble() < spawnProbability) {
            DecorType type = getRandomDecorType();
            decorPositions.append({pos.x(), pos.y(), type});
        }
    }

    return decorPositions;
}

TrapType DungeonProceduralGenerator::getRandomTrapType() {
    int trapCount = TrapType::TRAP_COUNT;
    int randomIndex = QRandomGenerator::global()->bounded(trapCount);
    return static_cast<TrapType>(randomIndex);
}

DecorType DungeonProceduralGenerator::getRandomDecorType() {
    int decorCount = DecorType::DECOR_COUNT;
    int randomIndex = QRandomGenerator::global()->bounded(decorCount);
    return static_cast<DecorType>(randomIndex);
}

void DungeonProceduralGenerator::splitBSP(BSPNode* node, int minSize, QVector<BSPNode*>& leaves) {
    if (!node) {
        qWarning() << "splitBSP called with nullptr node";
        return;
    }
    if (minSize <= 0) {
        qWarning() << "Invalid minSize in splitBSP:" << minSize;
        return;
    }

    const QRect& room = node->room;

    if (room.width() > minSize * 2 || room.height() > minSize * 2) {
        bool splitH = room.width() < room.height();

        if (room.width() > room.height() && QRandomGenerator::global()->bounded(2)) {
            splitH = false;
        }

        int maxSplitPos = (splitH ? room.height() : room.width()) - minSize;
        if (maxSplitPos <= minSize) {
            qWarning() << "Cannot split, maxSplitPos too small:" << maxSplitPos;
            leaves.append(node);
            return;
        }

        int splitPos = QRandomGenerator::global()->bounded(minSize, maxSplitPos + 1);

        if (splitPos < minSize || splitPos > maxSplitPos) {
            qWarning() << "Invalid split position:" << splitPos;
            leaves.append(node);
            return;
        }

        if (splitH) {
            node->left = new BSPNode{ QRect(room.x(), room.y(), room.width(), splitPos) };
            node->right = new BSPNode{ QRect(room.x(), room.y() + splitPos, room.width(), room.height() - splitPos) };
        } else {
            node->left = new BSPNode{ QRect(room.x(), room.y(), splitPos, room.height()) };
            node->right = new BSPNode{ QRect(room.x() + splitPos, room.y(), room.width() - splitPos, room.height()) };
        }

        if (node->left && node->left->room.isValid()) {
            splitBSP(node->left, minSize, leaves);
        } else {
            qWarning() << "Invalid left partition created, skipping split";
        }

        if (node->right && node->right->room.isValid()) {
            splitBSP(node->right, minSize, leaves);
        } else {
            qWarning() << "Invalid right partition created, skipping split";
        }
    } else {
        leaves.append(node);
    }
}

QSet<QPoint> DungeonProceduralGenerator::createRoomsRandomly(QVector<QRect> rooms) {
    QSet<QPoint> floor;

    for (int i = 0; i < rooms.count(); i++) {
        QRect roomBounds = rooms[i];

        if (roomBounds.width() <= 0 || roomBounds.height() <= 0) {
            qWarning() << "Erreur : Dimensions de la salle invalides à l'index" << i;
            continue;
        }

        QPoint roomCenter = roomBounds.center();
        QSet<QPoint> roomFloor = runRandomWalk(roomCenter);

        for (const QPoint& position : roomFloor) {
            if (position.x() >= (roomBounds.x() + m_offset) &&
                position.x() <= (roomBounds.x() + roomBounds.width() - m_offset) &&
                position.y() >= (roomBounds.y() + m_offset) &&
                position.y() <= (roomBounds.y() + roomBounds.height() - m_offset)) {
                floor.insert(position);
            }
        }
    }

    return floor;
}

QSet<QPoint> DungeonProceduralGenerator::connectRooms(const QVector<QPoint>& roomCenters) {
    if (roomCenters.isEmpty()) {
        qWarning() << "connectRooms called with an empty roomCenters vector.";
        return QSet<QPoint>();
    }

    QVector<QPoint> copyRoomCenters = roomCenters.toList().toVector();
    QSet<QPoint> corridors;

    int randomIndex = QRandomGenerator::global()->bounded(copyRoomCenters.size());
    QPoint currentRoomCenter = copyRoomCenters.at(randomIndex);
    copyRoomCenters.removeOne(currentRoomCenter);

    while (!copyRoomCenters.isEmpty()) {
        QPoint closest = findClosestPointTo(currentRoomCenter, copyRoomCenters);

        if (copyRoomCenters.contains(closest)) {
            copyRoomCenters.removeOne(closest);
            QSet<QPoint> newCorridor = createCorridor(currentRoomCenter, closest);
            corridors.unite(newCorridor);
            currentRoomCenter = closest;
        } else {
            qWarning() << "Closest point not found in copyRoomCenters. Current room center:" << currentRoomCenter;
            break;
        }
    }

    return corridors;
}

QPair<QPair<QList<QPoint>, QList<QString>>, QPair<QList<QPoint>, QList<QString>>> DungeonProceduralGenerator::generateWalls(QSet<QPoint> floorPositions) {
    QPair<QPair<QList<QPoint>, QList<QString>>, QPair<QList<QPoint>, QList<QString>>> wallInfos;

    if (floorPositions.isEmpty()) {
        qWarning() << "Erreur : floorPositions est vide.";
        return wallInfos;
    }

    QSet<QPoint> basicWallPositions = findWallsInDirection(floorPositions, Direction2D::cardinalDirectionList);
    QSet<QPoint> cornerWallPositions = findWallsInDirection(floorPositions, Direction2D::diagonalDirectionList);

    if (basicWallPositions.isEmpty()) {
        qWarning() << "Aucun mur basique trouvé.";
    }

    if (cornerWallPositions.isEmpty()) {
        qWarning() << "Aucun mur de coin trouvé.";
    }

    QPair<QList<QPoint>, QList<QString>> basicWallInfos = createBasicWall(basicWallPositions, floorPositions);
    if (basicWallInfos.first.isEmpty() || basicWallInfos.second.isEmpty()) {
        qWarning() << "Erreur lors de la génération des informations de murs basiques.";
    }

    QPair<QList<QPoint>, QList<QString>> cornerWallInfos = createCornerWall(cornerWallPositions, floorPositions);
    if (cornerWallInfos.first.isEmpty() || cornerWallInfos.second.isEmpty()) {
        qWarning() << "Erreur lors de la génération des informations de murs de coin.";
    }

    return QPair<QPair<QList<QPoint>, QList<QString>>, QPair<QList<QPoint>, QList<QString>>>(basicWallInfos, cornerWallInfos);
}


QPair<QList<QPoint>, QList<QString>> DungeonProceduralGenerator::createBasicWall(QSet<QPoint> basicWallPosition, QSet<QPoint> floorPositions) {
    QList<QPoint> wallPositions;
    QList<QString> neighbourBinaryType;

    if (basicWallPosition.isEmpty()) {
        qWarning() << "Erreur : basicWallPosition est vide.";
        return QPair<QList<QPoint>, QList<QString>>(wallPositions, neighbourBinaryType);
    }

    if (floorPositions.isEmpty()) {
        qWarning() << "Erreur : floorPositions est vide.";
        return QPair<QList<QPoint>, QList<QString>>(wallPositions, neighbourBinaryType);
    }

    for (const QPoint& position : basicWallPosition) {
        QString neighboursBinaryType = "0b";

        if (!basicWallPosition.contains(position)) {
            qWarning() << "Erreur : La position" << position << "n'est pas dans basicWallPosition.";
            continue;
        }

        for (const QPoint& direction : Direction2D::cardinalDirectionList) {
            QPoint neighbourPosition = position + direction;

            if (neighbourPosition.x() < 0 || neighbourPosition.y() < 0) {
                qWarning() << "Erreur : Position voisine" << neighbourPosition << "hors limites.";
                neighboursBinaryType += "0";
                continue;
            }

            if (floorPositions.contains(neighbourPosition)) {
                neighboursBinaryType += "1";
            } else {
                neighboursBinaryType += "0";
            }
        }

        wallPositions.append(position);
        neighbourBinaryType.append(neighboursBinaryType);
    }

    return QPair<QList<QPoint>, QList<QString>>(wallPositions, neighbourBinaryType);
}

QPair<QList<QPoint>, QList<QString>> DungeonProceduralGenerator::createCornerWall(QSet<QPoint> cornerWallPosition, QSet<QPoint> floorPositions) {
    QList<QPoint> wallPositions;
    QList<QString> neighbourBinaryType;

    if (cornerWallPosition.isEmpty()) {
        qWarning() << "Erreur : cornerWallPosition est vide.";
        return QPair<QList<QPoint>, QList<QString>>(wallPositions, neighbourBinaryType);
    }

    if (floorPositions.isEmpty()) {
        qWarning() << "Erreur : floorPositions est vide.";
        return QPair<QList<QPoint>, QList<QString>>(wallPositions, neighbourBinaryType);
    }

    for (const QPoint& position : cornerWallPosition) {
        QString neighboursBinaryType = "0b";

        if (!cornerWallPosition.contains(position)) {
            qWarning() << "Erreur : La position" << position << "n'est pas dans cornerWallPosition.";
            continue;
        }

        for (const QPoint& direction : Direction2D::eightDirectionList) {
            QPoint neighbourPosition = position + direction;

            if (neighbourPosition.x() < 0 || neighbourPosition.y() < 0) {
                qWarning() << "Erreur : Position voisine" << neighbourPosition << "hors limites.";
                neighboursBinaryType += "0";
                continue;
            }

            if (floorPositions.contains(neighbourPosition)) {
                neighboursBinaryType += "1";
            } else {
                neighboursBinaryType += "0";
            }
        }

        wallPositions.append(position);
        neighbourBinaryType.append(neighboursBinaryType);
    }

    return QPair<QList<QPoint>, QList<QString>>(wallPositions, neighbourBinaryType);
}

QSet<QPoint> DungeonProceduralGenerator::findWallsInDirection(QSet<QPoint> floorPositions, QList<QPoint> directionList) {
    QSet<QPoint> wallPositions;

    if (directionList.isEmpty()) {
        qWarning() << "Erreur : La liste des directions est vide.";
        return wallPositions;
    }

    for (const QPoint &position : floorPositions) {
        if (!floorPositions.contains(position)) {
            qWarning() << "Erreur : La position" << position << "n'est pas dans les positions au sol.";
            continue;
        }

        for (const QPoint &direction : directionList) {
            QPoint neighbourPosition = position + direction;

            if (neighbourPosition.x() < 0 || neighbourPosition.y() < 0) {
                qWarning() << "Erreur : Position voisine" << neighbourPosition << "hors limites.";
                continue;
            }

            if (!floorPositions.contains(neighbourPosition)) {
                wallPositions.insert(neighbourPosition);
            }
        }
    }

    return wallPositions;
}

QSet<QPoint> DungeonProceduralGenerator::runRandomWalk(QPoint position) {
    QPoint currentPosition = position;
    QSet<QPoint> floorPositions;

    for (int i = 0; i < m_iterations; i++) {
        QSet<QPoint> path = ProceduralGenerationAlgorithms::simpleRandomWalk(currentPosition, m_walkLength);
        floorPositions.unite(path);

        if (m_startRandomlyEachIteration) {
            if (!floorPositions.isEmpty()) {
                int randomIndex = QRandomGenerator::global()->bounded(floorPositions.size());
                currentPosition = QList<QPoint>(floorPositions.begin(), floorPositions.end()).at(randomIndex);
            } else {
                qWarning() << "Erreur : floorPositions est vide après l'itération" << i << "!";
            }
        }
    }

    return floorPositions;
}

QSet<QPoint> DungeonProceduralGenerator::createCorridor(QPoint first, QPoint second) {
    QSet<QPoint> corridor;

    if (!isPointValid(first) || !isPointValid(second)) {
        qWarning() << "createCorridor called with invalid points:" << first << second;
        return corridor;
    }

    Q_ASSERT(first != second);

    QPoint position = first;
    corridor.insert(position);

    while (position.y() != second.y()) {
        if (second.y() > position.y()) {
            position += QPoint(0, 1);
        } else {
            position += QPoint(0, -1);
        }

        if (isPointValid(position)) {
            corridor.insert(position);
        } else {
            qWarning() << "Position out of bounds during corridor creation:" << position;
            break;
        }
    }

    while (position.x() != second.x()) {
        if (second.x() > position.x()) {
            position += QPoint(1, 0);
        } else {
            position += QPoint(-1, 0);
        }

        if (isPointValid(position)) {
            corridor.insert(position);
        } else {
            qWarning() << "Position out of bounds during corridor creation:" << position;
            break;
        }
    }

    return corridor;
}

bool DungeonProceduralGenerator::isPointValid(const QPoint& point) const {
    int rows = m_tileData.size();
    int cols = rows > 0 ? m_tileData[0].size() : 0;

    return point.x() >= 0 && point.x() < cols && point.y() >= 0 && point.y() < rows;
}

QPoint DungeonProceduralGenerator::findClosestPointTo(QPoint roomCenter, const QVector<QPoint>& roomCenters) {
    if (roomCenters.isEmpty()) {
        qWarning() << "findClosestPointTo called with an empty roomCenters list";
        return QPoint();
    }

    QPoint closest;
    double minDistance = std::numeric_limits<double>::max();

    for (const QPoint& position : roomCenters) {
        double currentDistance = std::hypot(roomCenter.x() - position.x(), roomCenter.y() - position.y());
        if (currentDistance < minDistance) {
            minDistance = currentDistance;
            closest = position;
        }
    }

    if (minDistance == std::numeric_limits<double>::max()) {
        qWarning() << "No valid closest point found, returning default QPoint";
        return QPoint();
    }

    return closest;
}
