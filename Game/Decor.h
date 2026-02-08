#ifndef DECOR_H
#define DECOR_H

enum DecorType {
    BONE_1,
    BONE_2,
    BONE_3,
    BONE_4,
    BONE_5,
    BONE_6,
    SKULL_1,
    SKULL_2,
    SKULL_3,
    SKULL_4,
    SKULL_5,
    SKULL_6,
    CANDLE_1,
    CANDLE_2,
    CANDLE_3,
    CANDLE_4,
    JAR_1,
    JAR_2,
    JAR_3,
    JAR_4,

    DECOR_COUNT
};

struct DecorInfo {
    int x;
    int y;

    DecorType type;
};

#endif // DECOR_H
