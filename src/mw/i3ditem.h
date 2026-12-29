/* mw/i3ditem.h: the i3r items as the i3d library's own C code sees them
   (built as C with ee-gcc 3.2, so this header is plain C). Names ours. */
#ifndef MW_I3DITEM_H
#define MW_I3DITEM_H

#include "mw/i3ddraw.h"
#include "mw/i3dpicture.h"
#include "mw/i3dtexinfo.h"
#include "target.h"

/* An i3r item and its data, as the per-type accessors after the fixup
   pairs see them (0x22C5A0..0x22E840). */
struct I3rRenderItemEntryData;
struct I3rItemData;

typedef struct I3rRenderItemLink {
    unsigned int m_unk00;
    unsigned int m_unk04;
    union {
        unsigned int m_unk08;
        struct {
            unsigned char m_unk08Byte;
            unsigned char m_unk09;
            unsigned char m_unk0A;
            unsigned char m_unk0B;
        };
    };
    short m_unk0C;
    unsigned short m_unk0E;
} I3rRenderItemLink;

typedef struct I3rItemEntry {       /* 0x10 */
    union {
        int m_unk0;
        struct I3rRenderItemEntryData *m_renderData;
        I3rRenderItemLink *m_renderLink;
    };
    int m_unk4;
    union {
        int m_unk8;
        struct I3rItemData *m_itemData;
    };
    union {
        int m_unkC;
        const char *m_name;
    };
} I3rItemEntry;

typedef struct I3rQuadwordList {
    u_long128 *m_entries;
    unsigned int m_count;
} I3rQuadwordList;

typedef struct I3rAnimationEntry {
    float *m_unk0;
    unsigned int m_unk4;
    unsigned int m_unk8;
    unsigned int m_unkC;
} I3rAnimationEntry;

typedef struct I3rAnimationState {
    float m_unk0;
    unsigned char m_pad04[4];
    unsigned short m_unk8;
    unsigned char m_pad0A[2];
    unsigned char m_unkC;
} I3rAnimationState;

typedef struct I3dScalarCurve I3dScalarCurve;
typedef struct I3dVectorCurve I3dVectorCurve;

struct I3dScalarCurve {
    float m_unk00;
    float m_unk04;
    unsigned int m_unk08;
    const float (*m_unk0C)[2];
    const float *m_unk10;
    unsigned int m_unk14;
    unsigned short m_count;
};

typedef struct I3dAnimationCurveRef {
    const void *m_unk00;
} I3dAnimationCurveRef;

typedef struct I3dAnimatedValue {
    const void *m_unk00;
    unsigned int m_unk04;
    const I3dAnimationCurveRef *m_unk08;
    unsigned int m_unk0C;
} I3dAnimatedValue;

typedef struct I3rRenderItemBounds {
    float m_unk00[3][4];
    float m_unk30[4];
} I3rRenderItemBounds;

/* One list of an item's data: an item's m_data is an array of them
   (accessors read list i at 0x10 * i). */
typedef struct I3rItemData {             /* 0x10 */
    union {
        int m_unk0;                     /* +0x00 */
        const I3rRenderItemBounds *m_bounds;
    };
    union {
        unsigned int m_unk4;        /* +0x04: low 24 bits: entries; read through a union, the library orders it with every store */
    };
    union {
        I3rItemEntry *m_entries;        /* +0x08 */
    };
    int m_unkC;                     /* +0x0C */
} I3rItemData;

typedef struct tag_I3rStqMapEntity_s {
    unsigned char m_pad00[0x41];
    unsigned char m_unk41;
} I3rStqMapEntity;

typedef struct I3rRenderItemInfo {
    float m_unk00;
    unsigned int m_unk04;
    union { unsigned short m_unk08; };
    unsigned char m_unk0A;
    unsigned char m_unk0B;
    unsigned char m_pad0C[4];
    float m_unk10;
    unsigned char m_pad14[0x10];
    unsigned int m_unk24;
    unsigned char m_pad28[4];
    unsigned char m_unk2C;
    unsigned char m_unk2D;
    unsigned char m_pad2E;
    unsigned char m_unk2F;
    unsigned char m_unk30;
    unsigned char m_pad31[2];
    unsigned char m_unk33;
    unsigned char m_pad34;
    unsigned char m_unk35;
} I3rRenderItemInfo;

typedef struct I3rRenderItemEntryData {
    unsigned char m_pad00[0x18];
    const char *m_textureName;
    int m_unk1C;
    unsigned char m_pad20[0x12];
    unsigned char m_unk32;
} I3rRenderItemEntryData;

typedef struct I3rRenderItemAdjustment {
    float m_unk00[4];
    float m_unk10[4];
    float m_unk20;
    unsigned char m_unk24;
    unsigned char m_unk25;
} I3rRenderItemAdjustment;

struct I3dDmaBufferDesc;

typedef struct I3rItem {
    union {
        const I3rRenderItemInfo *m_info;
        const struct I3dDmaBufferDesc *m_dmaBuffer;
    };
    int m_unk4;                     /* +0x04 */
    union { I3rItemData *m_data; }; /* +0x08 */
} I3rItem;

typedef struct I3rItemFixupData {
    unsigned char m_pad00[0x20];
    unsigned int m_unk20;
    unsigned int m_unk24;
    unsigned int m_unk28;
} I3rItemFixupData;

typedef struct I3rItemOffsetPair {
    unsigned char m_pad00[0x14];
    unsigned int m_unk14;
    unsigned int m_unk18;
} I3rItemOffsetPair;

typedef struct I3rItemPointerTable {
    void *m_unk00;
    void **m_unk04;
    unsigned int m_count;
} I3rItemPointerTable;

typedef struct I3rItemPointerArray {
    void **m_entries;
    unsigned short m_count;
} I3rItemPointerArray;

typedef struct I3rItemPointerBlock {
    void *m_unk00;
    void *m_unk04;
    void **m_entries;
    unsigned char m_pad0C[4];
    unsigned short m_count;
} I3rItemPointerBlock;

typedef struct I3rItemPointerList {
    void *m_unk00;
    void **m_unk04;
    void *m_unk08;
    unsigned char m_pad0C[2];
    unsigned char m_count;
} I3rItemPointerList;

typedef float I3dVector[4];
typedef float I3dMatrix[4][4];

/* A vector by its components. Each is in a union: the library orders them with
   every load and store. */
typedef struct I3dVectorFields {
    union { float m_x; };
    union { float m_y; };
    union { float m_z; };
    union { float m_w; };
} I3dVectorFields;

typedef union I3rClipSphere {
    I3dVector m_vector;
    u_long128 m_quadword;
} I3rClipSphere;

typedef struct I3rRootInfo {
    I3rClipSphere m_clipSphere;
    I3dMatrix *m_unk10;
    I3dMatrix *m_unk14;
    const char **m_unk18;
    const unsigned short *m_unk1C;
    const char **m_unk20;
    int m_unk24;
    unsigned char m_pad28[4];
    unsigned short m_unk2C; /* Texture count. */
    unsigned short m_unk2E;
} I3rRootInfo;

typedef struct tag_I3rRoot_s {
    char m_idString[8];
    unsigned int m_version;
    int m_unk0C;
    union {
        struct {
            I3rRootInfo *m_unk10;
            unsigned char m_pad14[3];
            unsigned char m_unk17;
            I3rItemData *m_unk18;
        };
        I3rItemData m_itemData;
        I3rItem m_item;  // the model's own item, with its lists of parts
    };
} I3rRoot;

typedef struct I3mNode {
    const char *m_name;
    unsigned short m_unk04;
    unsigned short m_unk06;
    const unsigned short *m_unk08;
} I3mNode;

typedef struct I3mRoot {
    unsigned char m_pad00[8];
    unsigned int m_version;
    unsigned char m_pad0C[4];
    unsigned short m_unk10;
    unsigned short m_unk12;
    union {
        unsigned short m_nodeCount; /* read through a union, the library orders it with every store */
    };
    unsigned short m_unk16;
    float m_unk18; /* Length in seconds: the last key's time (docs/formats/i3m.md). */
    I3mNode *m_nodes;
    unsigned int m_unk20;
    const float *m_unk24;
    unsigned int m_unk28;
} I3mRoot;

// The keyframes of a node in two animations, picked together. Each pointer is
// in a union: the library orders them with every load.
typedef struct I3mKeyframePair {
    union {
        const unsigned short *m_first;
    };
    union {
        const unsigned short *m_second;
    };
} I3mKeyframePair;

typedef struct I3mTrack {
    unsigned char m_pad00[6];
    unsigned short m_unk06; /* Keyframe count. */
} I3mTrack;

/* A collision tree: the box around it, its first node and its vertices. */
typedef struct I3cNodeEntry {
    I3dVector m_center;
    I3dVector m_extent;
    int m_group; /* A query tests one group, or all. */
    void *m_unk24;
    struct I3cTreeNode *m_unk28;
    void *m_unk2C;
} I3cNodeEntry;

typedef struct I3cNode {
    const char *m_name;
    unsigned short m_unk04;
    unsigned short m_unk06;
    I3cNodeEntry *m_unk08;
} I3cNode;

typedef struct I3cRoot {
    unsigned char m_pad00[0x10];
    unsigned char m_unk10;
    unsigned char m_unk11;
    union { unsigned char m_unk12; }; /* Triangles are hit from both sides. */
    unsigned char m_pad13;
    union { unsigned short m_nodeCount; };
    unsigned short m_unk16; /* Group count. */
    union { I3cNode *m_nodes; };
    const char **m_groupNames;
} I3cRoot;

typedef struct I3cTreeNode {
    unsigned short m_countAndFlags;
    signed char m_center[3];
    unsigned char m_extent[3];
    unsigned int m_dataOffset;
} I3cTreeNode;

typedef struct I3cTriangleAttr {
    unsigned short m_unk00[3];
    unsigned char m_unk06;
    unsigned char m_pad07;
} I3cTriangleAttr;

struct I3cQuery {
    void *m_root;
    float (*m_mat)[4][4];
    short *m_colli_tbl;
    int m_group;
    int (*m_func)(struct I3cQuery *theQuery, void *, unsigned short *theTri, float (*theVert)[4],
                  float *theNormal, float *theHit);
    int (*m_nodeFunc)(struct I3cQuery *theQuery, I3cTreeNode *theNode,
                      float *theCenter, float *theExtent, int theGroup);
    void *m_user;
    int m_unk1C;
    int m_unk20;
    int m_unk24;
    int m_unk28;
    int m_unk2C;
};

typedef struct I3cTraverseContext {
    I3dMatrix *m_mat;
    union { const float *m_shape; }; /* In a union: read after the stores before it. */
    struct I3cQuery *m_query;
    int m_group;
    int (*m_boundsTest)(const float *, const float *, const float *);
    int (*m_triTest)(const float *, unsigned short *, I3dVector *, struct I3cQuery *, int, unsigned char, I3dMatrix *);
} I3cTraverseContext;

typedef struct I3dClut {
    I3dTextureResource m_resource;
    union { unsigned int m_unk10; };
    union { unsigned int m_unk14; };
    union { unsigned long long m_unk18; };
    union { unsigned long long m_unk20; };
    union { int m_unk28; };
    union { int m_unk2C; };
    union { int m_unk30; };
    union { int m_unk34; };
} I3dClut;

typedef struct I3dClutDesc {
    unsigned short m_unk00;
    unsigned char m_pad02[2];
    unsigned char m_unk04;
} I3dClutDesc;

typedef struct I3dPacketEntry {
    unsigned int m_sortKey;
    struct I3dPacketCommand *m_next;
    unsigned int m_unk08;
    unsigned int m_unk0C;
} I3dPacketEntry;

/* Its fields are in unions: read again after every store. */
typedef struct I3dDmaBuffer {
    union { unsigned int m_unk00; };
    union { unsigned int m_unk04; };
    union { unsigned int m_unk08; };
    union { unsigned int m_unk0C; };
    union { unsigned int m_unk10; };
} I3dDmaBuffer;

/* Its fields are in unions: read again after every store. */
typedef struct I3dDmaBufferDesc {
    union { unsigned int m_unk00; };
    union { unsigned short m_unk04; };
    union { unsigned short m_unk06; };
    union { unsigned char m_unk08; };
} I3dDmaBufferDesc;

typedef struct I3dDmaBufferRef {
    const I3dDmaBufferDesc *m_unk00;
    int m_unk04;
} I3dDmaBufferRef;

typedef struct I3rDmaBufferItem {
    I3rItem m_item;
    int m_unk0C;
} I3rDmaBufferItem;

typedef struct I3dAnimationWeight {
    unsigned int m_index;
    float m_weight;
} I3dAnimationWeight;

typedef struct I3dBlendChannel {
    I3dAnimationWeight m_weights[8];
    int m_count;
} I3dBlendChannel;

typedef struct I3dBlendState {
    int m_unk00;
    I3dBlendChannel m_channels[5];
} I3dBlendState;

typedef struct I3rBlendControl {
    unsigned int m_mask;
    float m_times[5];
} I3rBlendControl;

typedef struct I3dPacketCursor {
    unsigned int m_unk00;
    unsigned long long *m_unk04;
    unsigned int m_unk08[4];
} I3dPacketCursor;

typedef struct I3dPacketContext {
    unsigned char m_pad00[0x12150];
    I3dPacketCursor m_unk12150;
} I3dPacketContext;

typedef struct I3dPacketCommand {
    unsigned int m_sortKey;
    struct I3dPacketCommand *m_next;
    unsigned int m_unk08;
    int (*m_callback)(I3dPacketContext *, struct I3dPacketCommand *);
} I3dPacketCommand;

typedef struct I3dPacketBucket {
    unsigned int m_unk00;
    I3dPacketCommand *m_head;
    unsigned int m_unk08;
    I3dPacketCommand *m_tail;
} I3dPacketBucket;

// A word of a packet for the GS, the GIF or the DMA, whole or by halves.
typedef union I3dGsWord {
    unsigned long long m_value;
    unsigned int m_word[2];
} I3dGsWord;

// A VIF code of a packet.
typedef union I3dVifCode {
    unsigned int m_word;
    struct {
        unsigned short m_immediate;
        unsigned char m_count;          /* For an unpack, its elements. */
        unsigned char m_command;        /* For an unpack, the format is in the low bits. */
    };
} I3dVifCode;

// A pointer field read as the library does it, in its place among the stores
// around it.
typedef union I3dPointerWord {
    void *m_pointer;
    unsigned int m_word;
} I3dPointerWord;

typedef struct I3dPacketExtendedEntry {
    I3dPacketCommand m_command;
    unsigned char m_pad10[8];
    unsigned int m_unk18;
    unsigned int m_unk1C;
} I3dPacketExtendedEntry;

typedef struct I3dPacketDmaCall {
    I3dPacketCommand m_command;
    unsigned int m_unk10;
    const void *m_unk14;
    unsigned long long *m_unk18;
    unsigned int m_pad1C;
} I3dPacketDmaCall;

typedef struct I3dPacketDmaPair {
    I3dPacketCommand m_command;
    union { unsigned int m_unk10; };
    union { unsigned int m_unk14; };
    union { const void *m_unk18; };
    union { unsigned long long *m_unk1C; };
} I3dPacketDmaPair;

typedef struct I3dPacketCall {
    I3dPacketCommand m_command;
    struct I3dPacketState *m_unk10;
    unsigned char m_pad14[0xC];
} I3dPacketCall;

typedef struct I3dPacketPrint {
    I3dPacketCommand m_command;
    const char *m_format;
    unsigned char m_pad14[0xC];
} I3dPacketPrint;

struct tag_I3dRenderStage_s;

typedef struct I3dPacketCallback {
    I3dPacketCommand m_command;
    int (*m_unk10)(struct tag_I3dRenderStage_s *, int);
    struct tag_I3dRenderStage_s *m_unk14;
    int m_unk18;
    unsigned char m_pad1C[4];
} I3dPacketCallback;

typedef struct I3dPacketState {
    unsigned int m_unk00;
    I3dPacketCommand *m_unk04;
    unsigned int m_unk08;
    I3dPacketCommand *m_tail;
    I3dDraw *m_unk10;
    int m_unk14;
    int m_unk18;
    int m_unk1C;
    I3dPacketEntry *m_unk20;
    union { unsigned int m_unk24; }; /* Commands in the list; in a union: counted after every store before it. */
    unsigned int m_unk28;
} I3dPacketState;

typedef struct I3dSpotLight {
    u_long128 m_unk00;
    I3dVector m_direction;
    u_long128 m_unk20;
    float m_unk30; /* the outer angle's cosine */
    float m_unk34; /* 1 / (cos inner - cos outer) */
    float m_unk38; /* the square of the outer angle's cosine */
    float m_unk3C; /* 1 / sin outer */
} I3dSpotLight;

// What the caller gives for each spot light: angles instead of cosines.
typedef struct I3dSpotLightSource {
    u_long128 m_unk00;
    I3dVector m_direction;
    u_long128 m_unk20;
    union {
        struct {
            float m_innerAngle;
            float m_outerAngle;
        };
        u_long128 m_unk30;
    };
} I3dSpotLightSource;

typedef struct I3dRenderData {
    u_long128 m_unk00;
    unsigned int m_unk10;
    void *m_unk14;
    unsigned int m_unk18;
    void *m_unk1C;
    unsigned int m_unk20;
    void *m_unk24;
    unsigned int m_unk28;
    void *m_unk2C;
    unsigned int m_unk30;
    void *m_unk34;
    I3dDraw *m_unk38;
} I3dRenderData;

typedef struct I3dRenderList {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    void *m_unk0C;
    int m_unk10;
} I3dRenderList;

/* A material's drawing: its packets, and the state they go to. The game reads
   the parameters again after storing here, hence the unions. */
typedef struct I3dRenderNode {
    union { unsigned int m_unk0; };
    union { struct I3dRenderNode *m_next; };
    union { struct I3dRenderNode *m_prev; };
    union { I3dPacketState *m_unk0C; };
    union { unsigned long long **m_unk10; };
    union { unsigned int *m_unk14; };
    union { struct tag_I3dRenderStage_s *m_unk18; };
    union { struct I3dRenderNode *m_unk1C; };
    union { float m_unk20; };
    union { unsigned int *m_unk24; };
    union { unsigned int m_unk28; };
    union { unsigned int m_unk2C; };
    union { unsigned int m_unk30; };
    union { unsigned int m_unk34; };
} I3dRenderNode;

typedef union I3dPacketOffset {
    unsigned int m_word;
} I3dPacketOffset;

/* The packets of an item, kept to be drawn again. The fields in a union are
   read again after every store, as the game does. */
typedef struct I3dRenderBatch {
    unsigned int m_hash;
    struct I3dRenderBatch *m_next;
    struct I3dRenderBatch *m_prev;
    union { I3dRenderNode *m_node; };
    I3dPacketState *m_packetState;
    unsigned int m_unk14;
    unsigned int m_count;
    union { I3dPacketOffset *m_packetOffsets; }; /* Where the packet of each entry starts. */
    unsigned int m_startOffset;
    union { struct I3dLightState *m_light; };
    union { struct I3dViewState *m_view; };
    union { struct I3dFogState *m_fog; };
    union { I3rItem *m_item; };
    unsigned int m_unk34;
} I3dRenderBatch;

/* A ring of batches with the same hash; the last one used is first. */
typedef union I3dRenderBatchList {
    I3dRenderBatch *m_first;
} I3dRenderBatchList;

/* What a batch was built from: it is drawn again only for the same. */
typedef struct I3dRenderBatchKey {
    const struct I3dLightState *m_light;
    const struct I3dViewState *m_view;
    const struct I3dFogState *m_fog;
    const I3rItemEntry *m_item;
    unsigned int m_unk10;
} I3dRenderBatchKey;

typedef struct I3dRenderNodeParams {
    float m_unk00;
    const unsigned int *m_unk04;
    unsigned int m_unk08;
    unsigned int m_unk0C;
    unsigned int m_unk10;
    unsigned int m_unk14;
} I3dRenderNodeParams;

typedef struct I3dRenderStageEntry {
    unsigned long long m_unk0;
    unsigned long long m_unk8;
} I3dRenderStageEntry;

typedef struct I3dViewState {
    I3dMatrix m_unk00;
    I3dMatrix m_unk40;
    I3dVector m_unk80;
    I3dVector m_unk90;
    I3dMatrix m_unkA0;
    I3dMatrix m_unkE0;
    I3dMatrix m_unk120;
    I3dMatrix m_unk160;
    I3dMatrix m_unk1A0;
    I3dMatrix m_unk1E0;
    I3dMatrix m_unk220;
    I3dMatrix m_unk260;
    I3dMatrix m_unk2A0;
    I3dMatrix m_unk2E0;
    I3dMatrix m_unk320;
    I3dMatrix m_unk360;
    I3dMatrix m_unk3A0;
    u_long128 m_unk3E0;
    unsigned long long m_unk3F0;
    unsigned int m_unk3F8;
} I3dViewState;

typedef union I3dVifQuadword {
    u_long128 m_quadword;
    unsigned long long m_dwords[2];
    unsigned int m_words[4];
    unsigned short m_halves[8];
} I3dVifQuadword;

typedef struct I3dViewBounds {
    float m_unk00;
    float m_unk04;
    float m_minX;
    float m_maxX;
    float m_minY;
    float m_maxY;
    float m_unk18;
    float m_unk1C;
} I3dViewBounds;

typedef struct I3dViewParams {
    float m_unk00;
    float m_unk04;
    float m_minX;
    float m_maxX;
    float m_minY;
    float m_maxY;
    I3dViewBounds m_screen;
} I3dViewParams;

typedef struct I3dRenderItemContext {
    I3dMatrix m_unk00;
    I3dMatrix m_unk40;
    u_long128 m_unk80;
    union {
        unsigned int m_unk90;
        int m_address;  // the packet with the textures; DMA tags call it
    };
    union {
        I3dVector *m_unk94;  // the model's world matrix
        I3dPointerWord m_worldMatrix;
    };
    union {
        I3dMatrix *m_unk98;  // the parts' matrices
        I3dMatrix *m_partMatrices;
    };
    const I3rItem *m_unk9C;
    union {
        unsigned int m_unkA0;
        const I3dGsWord *m_unkA0Words;
    };
    union {
        unsigned int m_unkA4;
        const I3dGsWord *m_unkA4Words;
    };
    const I3rRenderItemAdjustment *m_unkA8;
    union { const void *m_unkAC; };
    unsigned char m_padB0[0xF0 - 0xB0];
    I3dBlendState m_unkF0;
    void *m_unk248;
    void *m_unk24C;
    union {
        unsigned int m_unk250;
        int m_hasBlend;
    };
} I3dRenderItemContext;

/* What the functions that build a batch of parts in memory (i3rItemEntryDrawBoneBatchUnsorted,
   i3rItemEntryDrawBoneBatchSorted) keep of each one until they add its packets. */
typedef struct I3dBatchPart {           /* 0x14 */
    unsigned int m_vertexPacket;        /* +0x00: the packet with its vertices */
    union { unsigned int m_addresses; }; /* +0x04: its table of packet addresses */
    unsigned int m_mode;                /* +0x08 */
    float m_depth;                      /* +0x0C */
    union { int m_flag; };              /* +0x10: needs clipping */
} I3dBatchPart;

/* An entry of that table. */
typedef union I3dAddressWord {
    unsigned int m_word;
} I3dAddressWord;

/* A strip of a group, as i3rItemEntryDrawBlendedStrips draws it. */
typedef struct I3dStripInfo {
    unsigned int m_packet;              /* +0x00: the address of its packet */
    unsigned char m_count;              /* +0x04: the quadwords of that packet */
    unsigned char m_kind;               /* +0x05: its three quadwords of D_00302C40 */
} I3dStripInfo;

typedef struct I3dRenderCacheEntry {
    unsigned char m_pad00[0x10];
    union {
        I3dPacketState *m_unk10;  // the list its packets go to
        unsigned int m_unk10Word;
    };
    unsigned int m_unk14;
    unsigned int m_unk18;
    union {
        unsigned int *m_unk1C;
        unsigned int m_unk1CWord;
    };
    union {
        const I3rItemEntry *m_unk20;
        unsigned int m_unk20Word;
    };
} I3dRenderCacheEntry;

typedef struct I3dLightState I3dLightState;
struct I3dLightState {
    u_long128 m_unk00;
    unsigned int m_unk10;
    I3rClipSphere (*m_unk14)[2];
    unsigned int m_unk18;
    u_long128 (*m_unk1C)[2];
    unsigned int m_unk20;
    I3dSpotLight *m_unk24;
    unsigned int m_unk28;
    u_long128 (*m_unk2C)[3];
    unsigned int m_unk30;
    u_long128 (*m_unk34)[3];
    I3dDraw *m_unk38;
};
typedef struct I3dFogState {
    I3dVector m_unk00 ALIGNED(16);
    float m_unk10;
    float m_unk14;
    union { float m_unk18; unsigned int m_packet; }; /* The address of the packet that sets the fog. */
    float m_unk1C;
} I3dFogState;

/* Render-stage prefix used by the packet wrappers. */
typedef struct tag_I3dRenderStage_s {
    unsigned int m_unk00;
    I3dPacketCommand *m_unk04; /* The list of nodes to draw, as in I3dPacketState. */
    unsigned int m_unk08;
    I3dPacketCommand *m_tail;
    union { unsigned int m_unk10; };
    struct I3dRenderNode *m_nodes[256]; /* Hash table, by the parameters' hash (i3dRenderStageReserveRenderNode). */
    I3dRenderBatchList m_batches[256]; /* Hash table, by the batch's hash (i3dRenderStageAcquireBatch). */
    union { I3dDraw *m_draw; }; /* In a union: read after every store before it. */
    I3dPacketState *m_unk818;
    I3dPacketState *m_unk81C;
    I3dPacketState *m_unk820;
    I3dRenderNode *m_unk824;
    I3dRenderNode *m_unk828;
    I3dLightState *m_unk82C;
    I3dFogState *m_unk830;
    I3dViewState *m_unk834;
    I3dRenderStageEntry m_unk838[0x62];
} I3dRenderStage;

/* The low 24 bits of a word, as the library extracts them (shifts). */
#define I3D_U24(x) (((unsigned int)(x) << 8) >> 8)

#endif
