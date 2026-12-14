#include "include_asm.h"
#define MAGLIFE_EXTERNAL_RTTI
#include "mag/maglife.h"
#include "mag/maglifewindow.h"
#include "bed/bedpad.h"
#include "mw/i3dpacket.h"
#include "mag/magscenefocus.h"
extern int D_00298B78;
void vecTurnY(float *, float);
struct NoiseDrawParam {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};
class MagLifeNoise;
extern "C" int func_00223558(void *, Arg223558 *);
extern "C" void func_00223228(void *, int);
extern "C" int func_00223298(void *, float);
extern "C" void func_002232F0(void *, int);
extern "C" int func_0021B260(int, int);
extern "C" int func_0021B4F8(int, int);
extern "C" int func_00130C34(MagLifeNoise *, int, NoiseDrawParam *);
class MagLifeTest : public MagLifeControlChara {
public:
    int m_unk80;                    // +0x80
    float m_unk84;                  // +0x84
};
class MagLifeNoise : public MagLife {
public:
    int m_unk30;                    // +0x30
    int m_unk34;                    // +0x34
    MagLifeNoise() asm("func_00130DA4");
    virtual ~MagLifeNoise() {}
    virtual void render(tag_I3dRenderStage_s *theStage);
};
static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int func_00130A2C(MagLifeNoise *, int, NoiseDrawParam *, int, int, int, int);
extern "C" int func_0021B550(int, int, unsigned long long);
extern "C" MagSceneFocusGif *func_0021B4D0(void *, int, int, int);
extern "C" int rand(void);

MagLifeWindow::MagLifeWindow()
{
    m_unk80 = 0;
    m_unk84 = 0;
    m_unk88 = 0;
    m_unk8C = 0;
    m_unk90 = 0;
    m_w = 0;
    m_h = 0;
    m_unk9C = 0xFF;
    m_unkA0 = 0xFF;
    m_unkA4 = 0xFF;
    m_unkA8 = 0x80;
    m_unkAC = -1;
    m_unkB0 = 128.0f;
    m_unkB4 = 0.0f;
    m_unkB8 = 0.0f;
    m_unkBC = 128.0f;
    m_font_tex = -1;
    m_fntman = 0;
    m_ch_w = 0;
    m_ch_h = 0;
    m_buf_w = 0;
    m_buf_h = 0;
    m_unkD8 = 0;
    m_unkDC = 0;
}

// NON_MATCHING: 4/130 differ, 4 edits
#ifdef NON_MATCHING
extern "C" int func_00130A2C(MagLifeNoise *self, int prim, NoiseDrawParam *param, int w, int h, int alpha, int flag)
{
    if (flag != 0) {
        prim = func_0021B550(prim, 0x42, ((unsigned long long)alpha << 32) | 0x64);
    } else {
        prim = func_0021B550(prim, 0x42, ((unsigned long long)alpha << 32) | 0x61);
    }
    prim = (int)func_0021B4D0((void *)prim, 4, 0x10, 0);
    int u0 = rand() % w;
    int v0 = rand() % h;
    float r = (float)rand() / 2147483520.0f;
    h /= 2;
    w /= 2;
    ((MagSceneFocusGif *)prim)->m_tag0 = 0x6400000000008001ULL;
    ((MagSceneFocusGif *)prim)->m_tag1 = 0x5353F0ULL;
    ((MagSceneFocusGif *)prim)->m_prim = 0x156ULL;
    h += (int)(r * (float)h);
    w += (int)(r * (float)w);
    ((MagSceneFocusGif *)prim)->m_v0 = (unsigned long long)u0 | ((unsigned long long)v0 << 16);
    ((MagSceneFocusGif *)prim)->m_v2 = (unsigned long long)(u0 + w * 8) | ((unsigned long long)(v0 + h * 8) << 16);
    unsigned long long z = 0x7FFE0ULL << 32;
    ((MagSceneFocusGif *)prim)->m_v1 = (unsigned long long)(param->unk00 << 4) | ((unsigned long long)(param->unk04 << 4) << 16) | z;
    ((MagSceneFocusGif *)prim)->m_v3 = (unsigned long long)((param->unk00 + param->unk10) << 4) | ((unsigned long long)((param->unk04 + param->unk14) << 4) << 16) | z;
    return (int)((MagSceneFocusGif *)prim + 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifetest", func_00130A2C);
#endif

static inline int clamp0(int n)
{
    if (n < 0) {
        n = 0;
    }
    return n;
}

extern "C" int func_00130C34(MagLifeNoise *self, int prim, NoiseDrawParam *param)
{
    if (param->unk18 == 0) {
        return prim;
    }

    prim = func_0021B550(prim, 8, 0);
    prim = func_0021B550(prim, 1, 0x3F202020);
    prim = func_0021B550(prim, 0x47, 0x31001);

    prim = func_00130A2C(self, prim, param, 0x190, 0x190, clamp0((param->unk18 + 3) / 4), 1);
    prim = func_00130A2C(self, prim, param, 0x258, 0x258, clamp0((param->unk18 + 2) / 4), 0);
    prim = func_00130A2C(self, prim, param, 0x378, 0x378, clamp0((param->unk18 + 1) / 4), 1);
    return func_00130A2C(self, prim, param, 0x3E8, 0x3E8, clamp0(param->unk18 / 4), 0);
}

// NON_MATCHING: 2/15 differ, 4 edits
#ifdef NON_MATCHING
MagLifeNoise::MagLifeNoise() : m_unk30(0)
{
    m_unk34 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifetest", func_00130DA4);
#endif

extern "C" void func_00130DE0(int arg0, int arg1)
{
    (*(int *)(int *)((char *)(arg0) + 0x30)) = arg1;
}


// NON_MATCHING: 5/64 differ, 4 edits
#ifdef NON_MATCHING
extern "C" void MagLifeNoise__vfunc_06(MagLifeNoise *self, void *theStage)
{
    if (self->m_unk30 != 0) {
        NoiseDrawParam param;
        Arg223558 q;
        param.unk00 = 0x700;
        param.unk04 = 0x720;
        param.unk10 = 0x200;
        param.unk14 = 0x1C0;
        param.unk18 = self->m_unk30;
        param.unk08 = 0;
        param.unk0C = 0;
        q.unk00 = 1.0f;
        q.unk04 = &self->m_unk34;
        q.unk08 = 1;
        q.unk0C = 0;
        q.unk10 = 0;
        q.unk14 = 0;
        int tex = func_00223558(theStage, &q);
        func_00223228(theStage, tex);
        int ctx = func_00223298(theStage, 895.0f);
        func_002232F0(theStage, func_00130C34(self, func_0021B4F8(ctx, func_0021B260(tex, 0)), &param));
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifetest", MagLifeNoise__vfunc_06);
#endif

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED3C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED3D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED408);

extern "C" void live__11MagLifeTest(MagLifeTest *self)
{
    if (self->m_actor == 0) {
        return;
    }
    self->m_actor->func_0010A650();
    int cnt = ++D_00298B78;
    int mode = self->m_unk80;
    if (mode != 0) {
        if (mode == 1) {
            self->m_actor->func_0010B1B0(0xAC, 0, 0.016666694f, -1, -1);
            D_00298B78 = 0;
            self->m_unk80 = 2;
        } else if (mode == 2) {
            if (cnt >= 0x2B) {
                self->m_actor->func_0010B1B0(5, 0x40, 0.016666694f, -1, -1);
                D_00298B78 = 0;
                self->m_unk80 = 3;
            }
        } else if (mode == 3) {
            if (cnt >= 5) {
                self->m_actor->func_0010B1B0(1, 1, 0.016666694f, -1, -1);
                D_00298B78 = 0;
                self->m_unk80 = 0;
            }
        }
    }
    DogVector delta;
    float rot = 0.0f;
    float turn = 0.0f;
    if (self->m_actor->func_0010DB18() < 0) {
        float t = self->m_actor->func_0010DA4C();
        if (t >= 0.0f) {
            DogVector abs;
            self->m_actor->func_00109348(2.0f * t, 2.0f * (t + self->m_actor->m_motion_now.m_main.m_speed / 0.016666694f), delta, &turn, &abs);
            rot = abs.m_y;
        }
        delta.m_y = 0.0f;
        delta.m_w = 1.0f;
        float vry = self->m_actor->m_base_rot.m_y;
        if (!(vry >= -DOG_PI && vry < DOG_PI)) {
            ror_assert("mag/maglifetest.cpp", 0xBA, "(vry >= -DOG_PI) && (vry < DOG_PI)");
        }
        vecTurnY(&delta.m_x, vry);
        self->m_actor->func_0010A038(delta, rot, self->m_unk84);
    }
}

extern "C" void MagLifeTest__vfunc_16(MagLifeTest *self, BedPad *thePad)
{
    if (self->m_actor != 0 && ((padTriggerU(thePad) >> BEDPAD_BIT_R2) & 1)) {
        self->m_unk80 = 1;
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED478);
