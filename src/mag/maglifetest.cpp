#include "include_asm.h"
#define MAGLIFE_EXTERNAL_RTTI
#include "mag/maglife.h"
#include "mag/maglifewindow.h"
#include "mag/maglifenoise.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
#include "bed/bedpad.h"
#include "mw/i3dpacket.h"
#include "mag/magscenefocus.h"
#include "mw/i3dbuild.h"
extern int g_lifeTestFrameCnt;
void vecTurnY(float *, float);
struct NoiseDrawParam {
    int m_x;
    int m_y;
    int unk08;
    int unk0C;
    int m_width;
    int m_height;
    int m_level;
};
extern "C" unsigned long long *noiseDraw(MagLifeNoise *, unsigned long long *, NoiseDrawParam *);
class MagLifeTest : public MagLifeControlChara {
public:
    int m_testState;                    // +0x80
    float m_turnYaw;                  // +0x84
};
static inline unsigned int padTriggerU(const BedPad *pad) { return pad->m_trigger; }
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" unsigned long long *noiseDrawQuad(MagLifeNoise *, unsigned long long *, NoiseDrawParam *, int, int, int, int);
extern "C" int rand(void);

MagLifeWindow::MagLifeWindow()
{
    m_lifeTimer = 0;
    m_tex_u0 = 0;
    m_tex_v0 = 0;
    m_tex_u1 = 0;
    m_tex_v1 = 0;
    m_w = 0;
    m_h = 0;
    m_red = 0xFF;
    m_green = 0xFF;
    m_blue = 0xFF;
    m_alpha = 0x80;
    m_fade_time = -1;
    m_fade_step = 128.0f;
    m_fade_max = 0.0f;
    m_fade_min = 0.0f;
    m_fade_alpha = 128.0f;
    m_font_tex = -1;
    m_fntman = 0;
    m_ch_w = 0;
    m_ch_h = 0;
    m_buf_w = 0;
    m_buf_h = 0;
    m_cursorX = 0;
    m_cursorY = 0;
}

extern "C" unsigned long long *noiseDrawQuad(MagLifeNoise *self, unsigned long long *prim, NoiseDrawParam *param, int texW, int texH, int alpha, int flag)
{
    if (flag != 0) {
        prim = i3dPackGsRegWrite(prim, 0x42, ((unsigned long long)alpha << 32) | 0x64);
    } else {
        prim = i3dPackGsRegWrite(prim, 0x42, ((unsigned long long)alpha << 32) | 0x61);
    }
    prim = i3dPackDmaDirectGif(prim, 4, 0x10, 0);
    int texU0 = rand() % texW;
    int texV0 = rand() % texH;
    float randScale = (float)rand() / 2147483520.0f;
    texW /= 2;
    texH /= 2;
    ((MagSceneFocusGif *)prim)->m_tag0 = 0x6400000000008001ULL;
    ((MagSceneFocusGif *)prim)->m_tag1 = 0x5353F0ULL;
    ((MagSceneFocusGif *)prim)->m_prim = 0x156ULL;
    texH += (int)(randScale * (float)texH);
    texW += (int)(randScale * (float)texW);
    ((MagSceneFocusGif *)prim)->m_v0 = (unsigned long long)texU0 | ((unsigned long long)texV0 << 16);
    ((MagSceneFocusGif *)prim)->m_v2 = (unsigned long long)(texU0 + texW * 8) | ((unsigned long long)(texV0 + texH * 8) << 16);
    unsigned long long depthZ = 0x7FFE0ULL << 32;
    ((MagSceneFocusGif *)prim)->m_v1 = (unsigned long long)(param->m_x << 4) | ((unsigned long long)(param->m_y << 4) << 16) | depthZ;
    ((MagSceneFocusGif *)prim)->m_v3 = (unsigned long long)((param->m_x + param->m_width) << 4) | ((unsigned long long)((param->m_y + param->m_height) << 4) << 16) | depthZ;
    return (unsigned long long *)((MagSceneFocusGif *)prim + 1);
}

static inline int clamp0(int count)
{
    if (count < 0) {
        count = 0;
    }
    return count;
}

extern "C" unsigned long long *noiseDraw(MagLifeNoise *self, unsigned long long *prim, NoiseDrawParam *param)
{
    if (param->m_level == 0) {
        return prim;
    }

    prim = i3dPackGsRegWrite(prim, 8, 0);
    prim = i3dPackGsRegWrite(prim, 1, 0x3F202020);
    prim = i3dPackGsRegWrite(prim, 0x47, 0x31001);

    prim = noiseDrawQuad(self, prim, param, 0x190, 0x190, clamp0((param->m_level + 3) / 4), 1);
    prim = noiseDrawQuad(self, prim, param, 0x258, 0x258, clamp0((param->m_level + 2) / 4), 0);
    prim = noiseDrawQuad(self, prim, param, 0x378, 0x378, clamp0((param->m_level + 1) / 4), 1);
    return noiseDrawQuad(self, prim, param, 0x3E8, 0x3E8, clamp0(param->m_level / 4), 0);
}

MagLifeNoise::MagLifeNoise()
{
    m_tex = m_level = 0;
}

extern "C" void noiseSetLevel(MagLifeNoise *self, int level)
{
    self->m_level = level;
}


extern "C" void MagLifeNoise__vfunc_06(MagLifeNoise *self, I3dRenderStage *theStage)
{
    if (self->m_level != 0) {
        NoiseDrawParam param;
        param.m_x = 0x700;
        param.m_y = 0x720;
        param.m_width = 0x200;
        param.m_height = 0x1C0;
        param.m_level = self->m_level;
#ifdef ROR_ENHANCE
        param.m_level = (int)(self->m_level * g_enhance.grain);
        if (param.m_level == 0) return;
        if (ror_fine_grain()) {
            static unsigned int pictures;       // 30 a second, and film has 24
            unsigned long long number = ++pictures * 4 / 5 & 0xFFFF;
            i3dRenderStageCloseColorPacket(theStage, i3dPackGsRegWrite(i3dRenderStageOpenSortedColorPacket(theStage, 895.0f), GS_GRAIN, number << 16 | (unsigned)param.m_level));
            return;
        }
#endif
        param.unk08 = 0;
        param.unk0C = 0;
        Arg223558 renderArg = { 1.0f, &self->m_tex, 1, 0, 0, 0 };
        I3dRenderNode *tex = i3dRenderStageReserveRenderNode(theStage, &renderArg);
        i3dRenderStageSetRenderNode(theStage, tex);
        unsigned long long *ctx = i3dRenderStageOpenSortedColorPacket(theStage, 895.0f);
        i3dRenderStageCloseColorPacket(theStage, noiseDraw(self, i3dPackDmaRefGif(ctx, i3dRenderNodeGetPacketSlot(tex, 0)), &param));
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED3C8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED3D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED408);

extern "C" void live__11MagLifeTest(MagLifeTest *self)
{
    if (self->m_actor == 0) {
        return;
    }
    self->m_actor->getCurRotY();
    int cnt = ++g_lifeTestFrameCnt;
    int mode = self->m_testState;
    if (mode != 0) {
        if (mode == 1) {
            self->m_actor->changeMotion(0xAC, 0, 0.016666694f, -1, -1);
            g_lifeTestFrameCnt = 0;
            self->m_testState = 2;
        } else if (mode == 2) {
            if (cnt >= 0x2B) {
                self->m_actor->changeMotion(5, 0x40, 0.016666694f, -1, -1);
                g_lifeTestFrameCnt = 0;
                self->m_testState = 3;
            }
        } else if (mode == 3) {
            if (cnt >= 5) {
                self->m_actor->changeMotion(1, 1, 0.016666694f, -1, -1);
                g_lifeTestFrameCnt = 0;
                self->m_testState = 0;
            }
        }
    }
    DogVector delta;
    float rot = 0.0f;
    float turn = 0.0f;
    if (self->m_actor->getBlendStep() < 0) {
        float frame = self->m_actor->getMotionFrame();
        if (frame >= 0.0f) {
            DogVector abs;
            self->m_actor->getAuxMove(2.0f * frame, 2.0f * (frame + self->m_actor->m_motion_now.m_main.m_speed / 0.016666694f), delta, &turn, &abs);
            rot = abs.m_y;
        }
        delta.m_y = 0.0f;
        delta.m_w = 1.0f;
        float vry = self->m_actor->m_base_rot.m_y;
        if (!(vry >= -DOG_PI && vry < DOG_PI)) {
            ror_assert("mag/maglifetest.cpp", 0xBA, "(vry >= -DOG_PI) && (vry < DOG_PI)");
        }
        vecTurnY(&delta.m_x, vry);
        self->m_actor->moveBy(delta, rot, self->m_turnYaw);
    }
}

extern "C" void MagLifeTest__vfunc_16(MagLifeTest *self, BedPad *thePad)
{
    if (self->m_actor != 0 && ((padTriggerU(thePad) >> BEDPAD_BIT_R2) & 1)) {
        self->m_testState = 1;
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifetest", D_002ED478);
