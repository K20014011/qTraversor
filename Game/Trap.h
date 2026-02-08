#ifndef TRAP_H
#define TRAP_H

enum TrapType {
    TRAP_1,
    TRAP_2,
    TRAP_3,
    TRAP_4,

    TRAP_COUNT
};

struct TrapInfo {
    int x;
    int y;

    TrapType type;
};

#endif // TRAP_H
