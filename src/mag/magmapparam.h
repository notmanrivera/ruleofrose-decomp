// mag/magmapparam.h: "mapparam.bbb" in a map's pack: view distance, fog and
// sounds. Member names are ours, from what MagScene's map loader
// (mag/magscene2.cpp) does with each one.
#ifndef MAG_MAGMAPPARAM_H
#define MAG_MAGMAPPARAM_H

struct MagMapParam {
    int m_viewDist;         // +0x00: 1 to 0xFFFF, else the file is ignored
    int m_fogColor[3];      // +0x04: 0 to 255
    int m_fogNear;          // +0x10
    int m_fogMin;           // +0x14: percent
    int m_fogFar;           // +0x18
    int m_fogMax;           // +0x1C: percent
    int m_defaultSndId;     // +0x20: read when the file is over 0x20 bytes
    int m_mirrorAxis;            // +0x24: MagScene::m_mirrorAxis
    float m_mirrorPos;          // +0x28: MagScene::m_mirrorPos
    int m_shadowAlpha;            // +0x2C: percent; MagScene::m_shadowAlpha, 0 is 100
};

#endif
