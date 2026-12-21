#include "ror.h"
#include "include_asm.h"
#include "bed/bedmemory.h"
#include "unk/0018BD94.h"
extern BedMemory D_006E9800;
#define I(p, off) (*(int *)((char *)(p) + (off)))
extern "C" int func_0018BCC0(MnuRpk *self, int theN);

// NON_MATCHING: close, not identical yet.
#ifdef NON_MATCHING
extern "C" int func_0018BB28(char *self)
{
    int n = I(self, 0x90);
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += i < n ? I(self + i * 0x40, 0x1D0) : 0;
    }
    int r = 1;
    int v = I(self, 0x84);
    if (v < 0xED - total) {
        r = v >= 0xED;
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/spr/sprman", func_0018BB28);
#endif


// NON_MATCHING: 16/35 differ, 1 reloc differs, 9 edits
#ifdef NON_MATCHING
extern "C" void func_001BEB70(FntCanvas *);     // FntCanvas's constructor body (unk/001BE2CC.cpp)
extern "C" void func_0018BB8C(MnuRpk *arg0)
{
    int var_s2;
    FntCanvas *var_a0;
    FntCanvas *var_s1;

    var_s2 = 0;
    var_s1 = arg0->m_canvas;
    func_0018F5B0(&arg0->m_loader);
    var_a0 = var_s1;
    do {
        var_s1 += 1;
        func_001BEB70(var_a0);
        var_s2 -= 1;
        var_a0 = var_s1;
    } while (var_s2 != -1);
    arg0->m_unk8E8 = 0;
    arg0->m_unk4C4 = 0x80;
    arg0->m_unk00 = 0;
    arg0->m_sprTbl = 0;
    arg0->m_tbl = 0;
    arg0->m_active = 0;
    arg0->m_font = 0;
    arg0->m_unk4C8 = 0;
    arg0->m_unk4CC = 0;
    arg0->m_packetByCtx[0] = 0;
    arg0->m_packetByCtx[1] = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/spr/sprman", func_0018BB8C);
#endif

MnuRpk::~MnuRpk()
{
    FntDataHdr **p = &m_font;
    if (*p != 0) {
        *p = 0;
    }
    m_packetByCtx[0] = 0;
    m_packetByCtx[1] = 0;
}

extern "C" int func_0018BCA8(MnuRpk *self)
{
    return func_0018BCC0(self, 0x100);
}


extern "C" int func_0018BCC0(MnuRpk *self, int theN)
{
    self->m_sprCount = theN;
    self->m_active = 0;
    func_0018F60C(&self->m_loader);
    self->m_renderCtx[0] = 0;
    self->m_renderCtx[1] = 0;
    self->m_sprTbl = (MnuSprElem *)D_006E9800.alloc(
        self->m_sprCount * sizeof(MnuSprElem), __FILE__, 0x70, 0, 2);
    if (self->m_sprTbl == 0) {
        return 1;
    }
    self->m_packetByCtx[0] = 0;
    self->m_packetByCtx[1] = 0;
    for (int i = 0; i < self->m_sprCount; i++) {
        func_0018C814(self, &self->m_sprTbl[i]);
    }
    return 0;
}
