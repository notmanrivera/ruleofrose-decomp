#include "ror.h"
#include "include_asm.h"
extern const char D_002ED258[];
extern const char D_002ED268[];
#undef ASSERT_FILE
#define ASSERT_FILE D_002ED218
extern const char D_002ED218[];
extern const char D_002ED278[];
extern const char D_002ED230[];
extern const char D_002ED200[];
#include "utl/filereader.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogtexinfo.h"
#include "sdk/string.h"
#include "mag/magfadereq.h"
extern "C" void *func_00223298(void *, float);
extern "C" void *func_0021B550(void *, int, unsigned long long);
extern "C" unsigned long long func_0021C940(int, int, int);
extern "C" unsigned long long func_0021C8C8(int, int, int, int, float);
extern "C" void *func_0021C140(void *, unsigned long long, unsigned long long, unsigned long long);
extern "C" void func_002232F0(void *, void *);
extern void *_vt$18MagLifeFadeKeyHole[];
extern void *_vt$12MagLifeFader[];
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern BedMemory D_006E9800;
struct MagFader {
    int m_mode;                     // +0x00
    int m_unk04;                    // +0x04
    int m_unk08;                    // +0x08
    int m_unk0C;                    // +0x0C
    int m_unk10;                    // +0x10
    void *m_vtable;                 // +0x14
    int m_unk18;                    // +0x18
    int m_unk1C;                    // +0x1C
    void *m_scene;                  // +0x20
    int m_hide;                     // +0x24
    int m_unk28;                    // +0x28
    int m_unk2C;                    // +0x2C
    int m_time;                     // +0x30
    int m_count;                    // +0x34
    int m_unk38;                    // +0x38
    unsigned char m_unk3C[4];
    int m_tex;                      // +0x40
};
struct MagFadeKeyHole : public MagFader {
    float m_unk44;                  // +0x44
    unsigned char m_unk48[0x8];
    float m_unk50;                  // +0x50
    float m_unk54;                  // +0x54
};

extern "C" void func_0012F008(MagFader *self)
{
    self->m_vtable = _vt$12MagLifeFader;
#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_unk04 = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_unk04 = -1;
    self->m_unk10 = 1;
    self->m_mode = 0;
    self->m_hide = 0;
    self->m_scene = 0;
    self->m_time = 0;
    self->m_count = 0;
    self->m_unk38 = 0;
}

extern "C" void func_0012F048(MagFader *self, int theMode, int theCount)
{
    self->m_count = theCount;
    self->m_unk04 = -1;
    self->m_mode = theMode;
    self->m_time = 0;
}


extern "C" void func_0012F060(MagFader *self, MagFadeReq *theReq)
{
  MagFader *new_var;
  self->m_mode = theReq->m_mode;
  self->m_unk04 = -1;
  new_var = self;
  self->m_time = 0;
  new_var->m_count = theReq->m_count;
}


extern "C" void func_0012F080(MagFader *self)
{
    self->m_mode = 4;
    self->m_unk04 = -1;
}


// NON_MATCHING: 5/37 differ, 5 edits
#ifdef NON_MATCHING
extern "C" void MagLifeFader__vfunc_02(MagFader *self)
{
    int done = 0;
    int mode = self->m_mode;
    self->m_unk04++;
    if (mode < 2) {
    } else if (mode < 4) {
        int more = ++self->m_time < self->m_count;
        done = (more == 0);
    } else if (mode < 8) {
        if (mode >= 6) {
            int more = ++self->m_time < self->m_count;
            done = (more == 0);
        }
    }
    if (done) {
        int next;
        if (mode < 2) {
            return;
        } else if (mode < 4) {
            next = 4;
        } else if (mode < 8) {
            if (mode >= 6) {
                next = 8;
            } else {
                return;
            }
        } else {
            return;
        }
        self->m_mode = next;
        self->m_unk04 = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifefadekey", MagLifeFader__vfunc_02);
#endif

// D_002ED148: the end of mag/maglifemenusp's .rodata now (config/splits_manual.tsv)

// D_002ED158: the end of mag/maglifemenusp's .rodata now (config/splits_manual.tsv)

// D_002ED170: the end of mag/maglifemenusp's .rodata now (config/splits_manual.tsv)

extern "C" void MagLifeFader__vfunc_06(MagFader *self, void *renderStage)
{
    int alpha = 0;
    switch (self->m_mode) {
    case 2:
    case 3:
        if (self->m_count > 0 && self->m_time < self->m_count) {
            alpha = ((self->m_count - self->m_time) * 0x80) / self->m_count;
        }
        break;
    case 6:
    case 7: {
        int denom = self->m_count - 2;
        if (denom <= 0) {
            denom = 1;
        }
        if (self->m_time < denom) {
            alpha = (self->m_time * 0x80) / denom;
        } else {
            alpha = 0x80;
        }
        break;
    }
    case 1:
    case 8:
        alpha = 0x80;
        break;
    default:
        return;
    }

    void *pkt = func_0021B550(func_00223298(renderStage, 0.0f), 0x42, 0x44);
    unsigned long long p0 = func_0021C940(0x7000, 0x7200, 0x80000);
    unsigned long long p1 = func_0021C940(0x9000, 0x8E00, 0x80000);
    int c = self->m_unk38;
    func_002232F0(renderStage, func_0021C140(pkt, p0, p1, func_0021C8C8(c, c, c, alpha, 1.0f)));
}

extern "C" void func_0012F298(MagFadeKeyHole *self)
{
#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_unk04 = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_unk10 = 1;
    self->m_unk04 = -1;
    self->m_mode = 0;
    self->m_hide = 0;
    self->m_scene = 0;
    self->m_vtable = _vt$18MagLifeFadeKeyHole;
    self->m_time = 0;
    self->m_count = 0;
    self->m_tex = -1;
    self->m_unk44 = 1.0f;
    self->m_unk50 = self->m_unk54 = 0.0f;
}

extern "C" int func_0012F2F0(MagFader *self, DogTexInfo *theTexInfo, int theN)
{
    char tmp[0x840];
    memset(tmp, 0, sizeof(tmp));
    FileReader reader;
    FileReadReq req;
    req.m_name = D_002ED200;
    req.m_size = 0x800;
    req.m_buf = (void *)((int)tmp / 0x40 * 0x40 + 0x40);
    reader.func_001BE524(&req, 0);
    BedPfh pfh_head(req.m_buf);
#line 77
    ASSERT_S(pfh_head.getFileOffset(0) == (2048), D_002ED230);
    int filelen = pfh_head.getFileSize(theN);
#line 81
    ASSERT_S(filelen > 0, D_002ED258);
    int size = (filelen + 0x7FF) / 0x800 * 0x800;
#line 86
    void *p = D_006E9800.alloc(size, ASSERT_FILE, 86, 0, 1);
    ASSERT_S(p != __null, D_002ED268);
    req.m_offset = pfh_head.getFileOffset(theN);
    req.m_size = size;
    req.m_buf = p;
    req.m_unk20 = 1;
    req.m_unk14 = 0;
    reader.func_001BE524(&req, 0);
    self->m_tex = theTexInfo->loadTM2(D_002ED278, p, 1, -1);
    D_006E9800.free(p);
    return 0;
}


INCLUDE_RODATA("asm/nonmatchings/mag/maglifefadekey", D_002ED1D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifefadekey", D_002ED200);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifefadekey", D_002ED218);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifefadekey", D_002ED230);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifefadekey", D_002ED258);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifefadekey", D_002ED268);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifefadekey", D_002ED278);

extern "C" int func_0012F518(MagFader *self, DogTexInfo *theTexInfo, const char *theName)
{
#line 110
    ASSERT(theName);
    char tmp[0x840];
    memset(tmp, 0, sizeof(tmp));
    FileReader reader;
    FileReadReq req;
    req.m_name = D_002ED200;
    req.m_size = 0x800;
    req.m_buf = (void *)((int)tmp / 0x40 * 0x40 + 0x40);
    reader.func_001BE524(&req, 0);
    BedPfh pfh_head(req.m_buf);
#line 132
    ASSERT_S(pfh_head.getFileOffset(0) == (2048), D_002ED230);
    int fileno = pfh_head.getIndex(theName);
#line 135
    ASSERT(fileno >= 0);
    int filelen = pfh_head.getFileSize(fileno);
#line 139
    ASSERT_S(filelen > 0, D_002ED258);
    int size = (filelen + 0x7FF) / 0x800 * 0x800;
#line 144
    void *p = D_006E9800.alloc(size, ASSERT_FILE, 144, 0, 1);
    ASSERT_S(p != __null, D_002ED268);
    req.m_offset = pfh_head.getFileOffset(fileno);
    req.m_size = size;
    req.m_buf = p;
    req.m_unk20 = 1;
    req.m_unk14 = 0;
    reader.func_001BE524(&req, 0);
    self->m_tex = theTexInfo->loadTM2(D_002ED278, p, 1, -1);
    D_006E9800.free(p);
    return 0;
}


extern "C" void func_0012F790(MagFader *self, DogTexInfo *theTexInfo)
{
#line 168
    ASSERT(theTexInfo);
    if (self->m_tex >= 0) {
        theTexInfo->releaseTex(self->m_tex);
        self->m_tex = -1;
    }
}

