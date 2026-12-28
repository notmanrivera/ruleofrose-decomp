// S2dBg: the menus' full-screen background pictures ("data/mnurpk/s2dgen.rpk").
#include "spr/sprtexture.h"
#include "mag/magsystem.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogtexinfo.h"
#include "sdk/string.h"
extern "C" {
int mnuRpkInit(MnuRpk *, int);
int mnuRpkDraw(MnuRpk *);
int mnuRpkStep(MnuRpk *);
int mnuRpkTerm(MnuRpk *);
void mnuRpkInitSprites(MnuRpk *, MnuRpkInitEnt *);
void sprFadeInWithTrack(MnuRpk *, int, int, int, int, int, int *, int *);
void sprFadeOut(MnuRpk *, int, int);
}
extern "C" {
int s2dBgClear(S2dBg *arg0);
void s2dBgClose(S2dBg *arg0);
int s2dBgIsOpen(S2dBg *arg0);
int s2dBgActivate(S2dBg *arg0);
int s2dBgStop(S2dBg *arg0);
int s2dBgStep(S2dBg *arg0);
void s2dBgSetup(S2dBg *arg0);
int s2dBgStepSprites(S2dBg *arg0);
int s2dBgStepIdle(S2dBg *arg0);
int s2dBgStepLoad(S2dBg *arg0);
int s2dBgSetPictureName(S2dBg *arg0, int arg1, const char *arg2);
void s2dBgFadeIn(S2dBg *arg0, int arg1, int arg2);
void s2dBgFadeOut(S2dBg *arg0, int arg1, int arg2);
}
extern int g_sprOpaqueWhiteRgba[];
extern int g_sprClearWhiteRgba[];

// Names of the pictures, set one by one before the file is read.
extern char g_bgTexNames[7][0x40];

// Sprite tables of the menu file: picture cells, key frames, tracks and the
// sprites they make up (mnu/mnucommon.h).
MnuRpkEntry g_bgRpkEntries[] = {
    { -1, g_bgTexNames[0], "sgbg00_tcc", 0, 1, 0 },
    { -1, g_bgTexNames[1], "sgbg01_tcc", 0, 1, 0 },
    { -1, g_bgTexNames[2], "sgbg02_tcc", 0, 1, 0 },
    { -1, g_bgTexNames[3], "sgbg03_tcc", 0, 1, 0 },
    { -1, g_bgTexNames[4], "sgbg04_tcc", 0, 1, 0 },
    { -1, g_bgTexNames[5], "sgbg05_tcc", 0, 1, 0 },
    { -1, g_bgTexNames[6], "sgbg06_tcc", 0, 1, 0 },
    { -1, "", "", 0, 0, 0 },
};

MnuSprCell D_00299D20[] = {
    { 0, 0x0, 0x0, 0x2000, 0x1C00 },
    { 1, 0x0, 0x0, 0x2000, 0x1C00 },
    { 2, 0x0, 0x0, 0x2000, 0x1C00 },
    { 3, 0x0, 0x0, 0x2000, 0x1C00 },
    { 4, 0x0, 0x0, 0x2000, 0x1C00 },
    { 5, 0x0, 0x0, 0x2000, 0x1C00 },
    { 6, 0x0, 0x0, 0x2000, 0x1C00 },
};

MnuSpriteKey D_00299DB0[] = {
    { { 0x6 }, { 0, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299DE8[] = {
    { { 0x6 }, { 1, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299E20[] = {
    { { 0x6 }, { 2, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299E58[] = {
    { { 0x6 }, { 3, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299E90[] = {
    { { 0x6 }, { 4, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299EC8[] = {
    { { 0x6 }, { 5, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299F00[] = {
    { { 0x6 }, { 6, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteTrack D_00299F38[] = {
    { 0, -1, D_00299DB0 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F50[] = {
    { 0, -1, D_00299DE8 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F68[] = {
    { 0, -1, D_00299E20 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F80[] = {
    { 0, -1, D_00299E58 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F98[] = {
    { 0, -1, D_00299E90 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299FB0[] = {
    { 0, -1, D_00299EC8 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299FC8[] = {
    { 0, -1, D_00299F00 },
    { -1, -1, 0 },
};

MnuRpkInitEnt D_00299FE0[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F38 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F50 },
    { 2, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F68 },
    { 3, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F80 },
    { 4, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F98 },
    { 5, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299FB0 },
    { 6, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299FC8 },
    { -1, 0, 0, 0, 0, 1, 0, 1, 0, { 0, 0, 0 }, 0 },
};

char g_bgTexNames[7][0x40];

S2dBg::S2dBg()
{
    s2dBgClear(this);
}

S2dBg::~S2dBg()
{
    s2dBgStop(this);
    if (m_open == 1) {
        s2dBgClose(this);
    }
}

extern "C" int s2dBgClear(S2dBg *arg0)
{
    arg0->m_active = 0;
    arg0->m_open = 0;
    arg0->m_loadState = 0;
    return 0;
}

extern "C" int s2dBgOpen(S2dBg *arg0, DogTexInfo *arg1)
{
    arg0->m_texInfo = arg1;
    s2dBgActivate(arg0);
    arg0->m_open = 1;
    return 1;
}

extern "C" void s2dBgClose(S2dBg *arg0)
{
    if (arg0->m_open != 0) {
        s2dBgStop(arg0);
        arg0->m_open = 0;
    }
}

extern "C" int s2dBgIsOpen(S2dBg *arg0)
{
    return arg0->m_open;
}

void S2dBg::live()
{
    this->m_frame = (int) (this->m_frame + 1);
    s2dBgStep(this);
}

void S2dBg::render(tag_I3dRenderStage_s *arg1)
{
    if (arg1) {
        MnuRpk *rpk = &this->m_rpk;
        rpk->m_renderCtx[0] = arg1;
        mnuRpkDraw(rpk);
    }
}

extern "C" int s2dBgActivate(S2dBg *arg0)
{
    if (arg0->m_active == 1) {
        return -1;
    }
    arg0->m_active = 1;
    arg0->m_pauseIdle = 0;
    arg0->m_idleState = 0;
    arg0->m_unk44 = 2;
    arg0->m_state = 0;
    return 0;
}

extern "C" int s2dBgStop(S2dBg *arg0)
{
    if (arg0->m_active == 0) {
        return -1;
    }
    arg0->m_active = 0;
    return 0;
}

extern "C" int s2dBgStep(S2dBg *arg0)
{
    int temp_v0;
    int var_s1 = 0;
    unsigned int temp_v1;

    if (arg0->m_active == 0) {
        return -1;
    }
    temp_v1 = arg0->m_state;
    switch (temp_v1) {
    case 0:
        arg0->m_state = 3U;
    case 3:
        arg0->m_state = 4U;
        s2dBgSetup(arg0);
        break;
    case 4:
        if (arg0->m_pauseIdle == 0) {
            temp_v0 = s2dBgStepIdle(arg0);
            switch (temp_v0) {
            case 0:
                break;
            case 1:
                arg0->m_state = 6U;
                break;
            }
        }
        s2dBgStepSprites(arg0);
        break;
    case 6:
        arg0->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        arg0->m_state = 0U;
        var_s1 = 1;
        arg0->m_idleState = 0;
        break;
    }
    return var_s1;
}

extern "C" void s2dBgSetup(S2dBg *arg0)
{
    arg0->m_system = MagSystem::m_current_system;
}

extern "C" int s2dBgStepSprites(S2dBg *arg0)
{
    s2dBgStepLoad(arg0);
    return 0;
}

extern "C" int s2dBgStepIdle(S2dBg *arg0)
{
    int v = arg0->m_idleState;

    if (v != 3) {
        if (v < 4) {
            if (v == 0) {
                arg0->m_idleState = 3;
            }
        }
    }
    return 0;
}

extern "C" int s2dBgStepLoad(S2dBg *arg0)
{
    int i;
    unsigned int temp_v1;
    MnuRpk *temp_s1;

    temp_v1 = arg0->m_loadState;
    switch (temp_v1) {
    case 0:
        break;
    case 1:
        for (i = 0; i < 7; i++) {
            g_bgRpkEntries[i].m_id = -1;
        }
        arg0->m_loadState = 2U;
        break;
    case 2:
        break;
    case 3:
    {
        mnuRpkInit(&arg0->m_rpk, 7);
        DogTexInfo *val = arg0->m_texInfo;
        SprTexture *sub = (SprTexture *)&arg0->m_rpk.m_loader;
        sub->m_texInfo = val;
        sprTexStartLoadMode(sub, g_bgRpkEntries, "data/mnurpk/s2dgen.rpk", 1);
        arg0->m_loadState = 4U;
        break;
    }
    case 4:
        temp_s1 = &arg0->m_rpk;
        if (sprTexStep((SprTexture *)&arg0->m_rpk.m_loader) != 0) {
            temp_s1->m_tbl = D_00299D20;
            mnuRpkInitSprites(temp_s1, D_00299FE0);
            temp_s1->m_active = 1;
            arg0->m_loadState = 5U;
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        arg0->m_loadState = 8U;
    case 8:
        mnuRpkTerm(&arg0->m_rpk);
        arg0->m_loadState = 0U;
        break;
    default:
        break;
    }
    mnuRpkStep(&arg0->m_rpk);
    return 0;
}

extern "C" int s2dBgSetPictureName(S2dBg *arg0, int arg1, const char *arg2)
{
    if (arg1 >= 7) {
        return -1;
    }
    char *dst = g_bgTexNames[arg1];
    *dst = 0;
    strcpy(dst, arg2);
    g_bgRpkEntries[arg1].m_id = arg1;
    g_bgRpkEntries[arg1 + 1].m_id = -1;
    return 0;
}

extern "C" void s2dBgFadeIn(S2dBg *arg0, int arg1, int arg2)
{
    sprFadeInWithTrack(&arg0->m_rpk, arg1, 1, arg2, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
}

extern "C" void s2dBgFadeOut(S2dBg *arg0, int arg1, int arg2)
{
    sprFadeOut(&arg0->m_rpk, arg1, arg2);
}

