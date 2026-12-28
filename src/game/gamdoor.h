// game/gamdoor.h: DOOR_OBJ_HEAD and DOOR_OBJ layouts used by game/gamman.cpp.
// Kept out of game/gamman.h so unrelated files that include it keep matching.
#ifndef GAME_GAMDOOR_H
#define GAME_GAMDOOR_H

// Named coordinates, not an array: indexing a float[4] compiles differently
// (gamQueryDoor).
struct DoorVec4 {
    float x, y, z, w;
};

struct DOOR_OBJ_HEAD {
    int m_unk00;                // +0x00
    int m_unk04;                // +0x04
    unsigned short m_doorCount;     // +0x08
    unsigned short m_unk0A;     // +0x0A
    unsigned char m_pad0C[0x10];
    int m_version;                // +0x1C: 1 for 0x50-byte door entries
};

struct DOOR_OBJ {
    int m_oid;                // +0x00
    int m_flg;                // +0x04
    int m_linkKind;                // +0x08
    int m_state;                // +0x0C
    DoorVec4 m_linkPos;           // +0x10
    float m_rotY;              // +0x20
    int m_unk24;                // +0x24
    int m_frontMap;                // +0x28
    int m_backMap;                // +0x2C
    DoorVec4 m_sidePos[2];        // +0x30
};

#endif
