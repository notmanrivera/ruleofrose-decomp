// Texture-pack loader embedded in MnuRpk; layout from 0x18F60C..0x190A77.
#ifndef SPR_SPRLOADER_H
#define SPR_SPRLOADER_H

#include "bed/bedpfh.h"

struct MnuRpkEntry;
struct tag_I3dTexInfo_s;
class DogTexInfo;
class FileReader;

struct SprTexture {
    MnuRpkEntry *m_entries;             // +0x000
    const char *m_packName;             // +0x004
    void *m_data;                       // +0x008
    int m_readSize;                       // +0x00C
    char m_filename[0x100];             // +0x010
    void *m_readBuf;                      // +0x110
    unsigned int m_readLen;              // +0x114
    int m_readOffset;                      // +0x118
    int m_state;                       // +0x11C
    int m_readState;                   // +0x120
    int m_entryIdx;                      // +0x124
    int m_count;                       // +0x128
    int m_texIds[60];                  // +0x12C
    int m_indices[60];                 // +0x21C
    tag_I3dTexInfo_s *m_texPtrs[60];                  // +0x30C
    FileReader *m_reader;              // +0x3FC
    int m_unk400;                      // +0x400
    int m_pollOut[2];                   // +0x404
    int m_readResult;                  // +0x40C
    int m_unk410;                      // +0x410
    DogTexInfo *m_texInfo;             // +0x414
    void *m_drawCmd;                    // +0x418
    BedPfh m_pack;                     // +0x41C
    BedPfh *m_pfh;                     // +0x430
    int m_loadMode;                    // +0x434

    ~SprTexture() asm("sprTexDtor");
};

STATIC_ASSERT(sizeof(SprTexture) == 0x438, SprTexture_size);

#endif
