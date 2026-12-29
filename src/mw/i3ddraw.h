#ifndef MW_I3DDRAW_H
#define MW_I3DDRAW_H

#include "mw/i3dpicture.h"

typedef unsigned long long I3dDmaEndTag[2];
typedef I3dDmaEndTag *(*I3dDrawEndCallback)(I3dDmaEndTag *, void *);

struct tag_I3dTexInfo_s;

typedef struct I3dTextureCacheLink {
    I3dTextureCacheNode *m_prev;
    I3dTextureCacheNode *m_next;
} I3dTextureCacheLink;

struct I3dTextureCacheNode {
    I3dTextureCacheLink m_links[6];
    union {
        unsigned int m_unk30; /* flags; read through a union, the library orders them with every store */
    };
    unsigned int m_unk34;
    unsigned int m_unk38;
    unsigned int m_unk3C;
    I3dTextureResource *m_unk40;
};

typedef struct I3dTextureCache {
    int m_unk00;
    int m_unk04;
    unsigned int m_unk08;
    unsigned int m_unk0C;
    I3dTextureCacheNode *m_unk10;
    unsigned int m_unk14;
    I3dTextureCacheNode m_sentinel;
    I3dTextureCacheNode **m_unk5C;
    unsigned int m_unk60;
    unsigned int m_unk64;
    unsigned int m_unk68;
    unsigned int m_unk6C;
} I3dTextureCache;

/* Drawing context kept by MagSystem. i3dGetStructSize reports its size. */
struct I3dDraw {
    I3dTextureCache m_unk00;
    I3dTextureCache m_unk70;
    struct I3dPacketState *m_unkE0;
    int m_unkE4;
    unsigned int m_unkE8;
    void *m_unkEC;
    int m_unkF0;
    union { unsigned int m_unkF4; };
    union { unsigned char *m_unkF8; };
    struct tag_I3dTexInfo_s *m_unkFC;
    unsigned int m_unk100;
    int m_unk104;
    int m_unk108;
    int m_unk10C;
    int m_unk110;
    unsigned int m_unk114;
    void *m_dmaTag;
    I3dTextureCacheNode m_unk11C[0x200];
    I3dTextureCacheNode *m_unk891C[0x200];
    I3dTextureCacheNode m_unk911C[0x200];
    I3dTextureCacheNode *m_unk1191C[0x200];
    struct I3dRenderNode *m_unk1211C;
    union { I3dDrawEndCallback m_unk12120; };
    union { void *m_unk12124; };
    float m_unk12128;
    int m_unk1212C;
    unsigned int m_unk12130;
    unsigned int m_unk12134;
    unsigned int m_unk12138;
    unsigned int m_unk1213C;
    unsigned char m_pad12140[0x12168 - 0x12140];
};

#ifndef __cplusplus
typedef struct I3dDraw I3dDraw;
#endif

#endif
