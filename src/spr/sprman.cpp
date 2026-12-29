#include "ror.h"
#include "include_asm.h"
#include "bed/bedmemory.h"
#include "unk/0018BD94.h"
#include "mcd/mcdman.h"
extern BedMemory g_bedMemory;
extern "C" int mnuRpkInit(MnuRpk *self, int theN);

static inline int fileSize(McdMan *self, int slot)
{
    if (slot < self->m_dirCount) {
        return self->m_dir[slot].FileSizeByte;
    }
    return 0;
}
extern "C" int mcdHasRoomForSave(McdMan *self)
{
    int total = 0;
    for (int i = 0; i < self->m_dirCount; i++) {
        total += fileSize(self, i);
    }
    if (self->m_free >= 0xED - total) {
        return 1;
    }
    if (self->m_free < 0xED) {
        return 0;
    }
    return 1;
}


extern "C" void fntCanvasInit(FntCanvas *);     // FntCanvas's constructor body (unk/001BE2CC.cpp)
extern "C" void mnuRpkClear(MnuRpk *self)
{
    int remain;
    FntCanvas *curCanvas;
    FntCanvas *canvas;

    remain = 0;
    canvas = self->m_canvas;
    sprTexCtor(&self->m_loader);
    curCanvas = canvas;
    do {
        fntCanvasInit(curCanvas);
        canvas += 1;
        remain -= 1;
        curCanvas = canvas;
    } while (remain != -1);
    self->m_fadeLuma = 0x80;
    self->m_unk00 = 0;
    self->m_sprTbl = 0;
    self->m_tbl = 0;
    self->m_active = 0;
    self->m_font = 0;
    self->m_noiseState = 0;
    self->m_unk4CC = 0;
    self->m_packetByCtx[0] = 0;
    self->m_packetByCtx[1] = 0;
    self->m_useOwnFont = 0;
}

MnuRpk::~MnuRpk()
{
    FntDataHdr **fontPtr = &m_font;
    if (*fontPtr != 0) {
        *fontPtr = 0;
    }
    m_packetByCtx[0] = 0;
    m_packetByCtx[1] = 0;
}

extern "C" int mnuRpkInit256(MnuRpk *self)
{
    return mnuRpkInit(self, 0x100);
}


extern "C" int mnuRpkInit(MnuRpk *self, int theN)
{
    self->m_sprCount = theN;
    self->m_active = 0;
    sprTexInit(&self->m_loader);
    self->m_renderCtx[0] = 0;
    self->m_renderCtx[1] = 0;
    self->m_sprTbl = (MnuSprElem *)g_bedMemory.alloc(
        self->m_sprCount * sizeof(MnuSprElem), __FILE__, 0x70, 0, 2);
    if (self->m_sprTbl == 0) {
        return 1;
    }
    self->m_packetByCtx[0] = 0;
    self->m_packetByCtx[1] = 0;
    for (int i = 0; i < self->m_sprCount; i++) {
        sprClear(self, &self->m_sprTbl[i]);
    }
    return 0;
}
