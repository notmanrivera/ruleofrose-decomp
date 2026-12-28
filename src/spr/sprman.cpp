#include "ror.h"
#include "include_asm.h"
#include "bed/bedmemory.h"
#include "unk/0018BD94.h"
#include "mcd/mcdman.h"
extern BedMemory g_bedMemory;
extern "C" int mnuRpkInit(MnuRpk *self, int theN);

static inline int fileSize(McdMan *self, int i)
{
    if (i < self->m_dirCount) {
        return self->m_dir[i].FileSizeByte;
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
extern "C" void mnuRpkClear(MnuRpk *arg0)
{
    int var_s2;
    FntCanvas *var_a0;
    FntCanvas *var_s1;

    var_s2 = 0;
    var_s1 = arg0->m_canvas;
    sprTexCtor(&arg0->m_loader);
    var_a0 = var_s1;
    do {
        fntCanvasInit(var_a0);
        var_s1 += 1;
        var_s2 -= 1;
        var_a0 = var_s1;
    } while (var_s2 != -1);
    arg0->m_fadeLuma = 0x80;
    arg0->m_unk00 = 0;
    arg0->m_sprTbl = 0;
    arg0->m_tbl = 0;
    arg0->m_active = 0;
    arg0->m_font = 0;
    arg0->m_noiseState = 0;
    arg0->m_unk4CC = 0;
    arg0->m_packetByCtx[0] = 0;
    arg0->m_packetByCtx[1] = 0;
    arg0->m_useOwnFont = 0;
}

MnuRpk::~MnuRpk()
{
    FntDataHdr **p = &m_font;
    if (*p != 0) {
        *p = 0;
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
