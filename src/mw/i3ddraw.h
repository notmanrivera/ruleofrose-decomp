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
        unsigned int m_stateBits; /* flags; read through a union, the library orders them with every store */
    };
    unsigned int m_vramBlock;
    unsigned int m_blockCount;
    unsigned int m_prevVramBlock;
    I3dTextureResource *m_resource;
};

typedef struct I3dTextureCache {
    int m_baseBlock;
    int m_capacityBlocks;
    unsigned int m_lockedBlocks;
    unsigned int m_acquireStamp;
    I3dTextureCacheNode *m_nodes;
    unsigned int m_nodeCount;
    I3dTextureCacheNode m_sentinel;
    I3dTextureCacheNode **m_freeNodes;
    unsigned int m_freeNodeCount;
    unsigned int m_requestedBlocks;
    unsigned int m_uploadedBlocks;
    unsigned int m_movedBlocks;
} I3dTextureCache;

/* Drawing context kept by MagSystem. i3dGetStructSize reports its size. */
struct I3dDraw {
    I3dTextureCache m_texCache;
    I3dTextureCache m_clutCache;
    struct I3dPacketState *m_rootPacketState;
    int m_bufferCount;
    unsigned int m_bufferIndex;
    void *m_packetBuffer;
    int m_packetBufferSize;
    union { unsigned int m_writeCursor; };
    union { unsigned char *m_tailCursor; };
    struct tag_I3dTexInfo_s *m_texTable;
    unsigned int m_texCount;
    int m_texBasePage;
    int m_texPageCount;
    int m_clutBaseBlock;
    int m_clutBlockCount;
    unsigned int m_frameCount;
    void *m_dmaTag;
    I3dTextureCacheNode m_texCacheNodes[0x200];
    I3dTextureCacheNode *m_texCacheFreeNodes[0x200];
    I3dTextureCacheNode m_clutCacheNodes[0x200];
    I3dTextureCacheNode *m_clutCacheFreeNodes[0x200];
    struct I3dRenderNode *m_pendingTexNodes;
    union { I3dDrawEndCallback m_endCallback; };
    union { void *m_endCallbackContext; };
    float m_guardBandWeight;
    int m_texOverflow;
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
