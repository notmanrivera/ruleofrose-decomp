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
int s2dBgClear(S2dBg *bg);
void s2dBgClose(S2dBg *bg);
int s2dBgIsOpen(S2dBg *bg);
int s2dBgActivate(S2dBg *bg);
int s2dBgStop(S2dBg *bg);
int s2dBgStep(S2dBg *bg);
void s2dBgSetup(S2dBg *bg);
int s2dBgStepSprites(S2dBg *bg);
int s2dBgStepIdle(S2dBg *bg);
int s2dBgStepLoad(S2dBg *bg);
int s2dBgSetPictureName(S2dBg *bg, int sprIdx, const char *texName);
void s2dBgFadeIn(S2dBg *bg, int sprIdx, int fadeFrames);
void s2dBgFadeOut(S2dBg *bg, int sprIdx, int fadeFrames);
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

MnuSprCell s_bgOverlayCells[] = {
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

MnuRpkInitEnt s_bgOverlayInitEnts[] = {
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

extern "C" int s2dBgClear(S2dBg *bg)
{
    bg->m_active = 0;
    bg->m_open = 0;
    bg->m_loadState = 0;
    return 0;
}

extern "C" int s2dBgOpen(S2dBg *bg, DogTexInfo *texInfo)
{
    bg->m_texInfo = texInfo;
    s2dBgActivate(bg);
    bg->m_open = 1;
    return 1;
}

extern "C" void s2dBgClose(S2dBg *bg)
{
    if (bg->m_open != 0) {
        s2dBgStop(bg);
        bg->m_open = 0;
    }
}

extern "C" int s2dBgIsOpen(S2dBg *bg)
{
    return bg->m_open;
}

void S2dBg::live()
{
    this->m_frame = (int) (this->m_frame + 1);
    s2dBgStep(this);
}

void S2dBg::render(tag_I3dRenderStage_s *stage)
{
    if (stage) {
        MnuRpk *rpk = &this->m_rpk;
        rpk->m_renderCtx[0] = stage;
        mnuRpkDraw(rpk);
    }
}

extern "C" int s2dBgActivate(S2dBg *bg)
{
    if (bg->m_active == 1) {
        return -1;
    }
    bg->m_active = 1;
    bg->m_pauseIdle = 0;
    bg->m_idleState = 0;
    bg->m_unk44 = 2;
    bg->m_state = 0;
    return 0;
}

extern "C" int s2dBgStop(S2dBg *bg)
{
    if (bg->m_active == 0) {
        return -1;
    }
    bg->m_active = 0;
    return 0;
}

extern "C" int s2dBgStep(S2dBg *bg)
{
    int idleResult;
    int done = 0;
    unsigned int state;

    if (bg->m_active == 0) {
        return -1;
    }
    state = bg->m_state;
    switch (state) {
    case 0:
        bg->m_state = 3U;
    case 3:
        bg->m_state = 4U;
        s2dBgSetup(bg);
        break;
    case 4:
        if (bg->m_pauseIdle == 0) {
            idleResult = s2dBgStepIdle(bg);
            switch (idleResult) {
            case 0:
                break;
            case 1:
                bg->m_state = 6U;
                break;
            }
        }
        s2dBgStepSprites(bg);
        break;
    case 6:
        bg->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        bg->m_state = 0U;
        done = 1;
        bg->m_idleState = 0;
        break;
    }
    return done;
}

extern "C" void s2dBgSetup(S2dBg *bg)
{
    bg->m_system = MagSystem::m_current_system;
}

extern "C" int s2dBgStepSprites(S2dBg *bg)
{
    s2dBgStepLoad(bg);
    return 0;
}

extern "C" int s2dBgStepIdle(S2dBg *bg)
{
    int idleState = bg->m_idleState;

    if (idleState != 3) {
        if (idleState < 4) {
            if (idleState == 0) {
                bg->m_idleState = 3;
            }
        }
    }
    return 0;
}

extern "C" int s2dBgStepLoad(S2dBg *bg)
{
    int i;
    unsigned int loadState;
    MnuRpk *rpk;

    loadState = bg->m_loadState;
    switch (loadState) {
    case 0:
        break;
    case 1:
        for (i = 0; i < 7; i++) {
            g_bgRpkEntries[i].m_id = -1;
        }
        bg->m_loadState = 2U;
        break;
    case 2:
        break;
    case 3:
    {
        mnuRpkInit(&bg->m_rpk, 7);
        DogTexInfo *texInfo = bg->m_texInfo;
        SprTexture *sub = (SprTexture *)&bg->m_rpk.m_loader;
        sub->m_texInfo = texInfo;
        sprTexStartLoadMode(sub, g_bgRpkEntries, "data/mnurpk/s2dgen.rpk", 1);
        bg->m_loadState = 4U;
        break;
    }
    case 4:
        rpk = &bg->m_rpk;
        if (sprTexStep((SprTexture *)&bg->m_rpk.m_loader) != 0) {
            rpk->m_tbl = s_bgOverlayCells;
            mnuRpkInitSprites(rpk, s_bgOverlayInitEnts);
            rpk->m_active = 1;
            bg->m_loadState = 5U;
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        bg->m_loadState = 8U;
    case 8:
        mnuRpkTerm(&bg->m_rpk);
        bg->m_loadState = 0U;
        break;
    default:
        break;
    }
    mnuRpkStep(&bg->m_rpk);
    return 0;
}

extern "C" int s2dBgSetPictureName(S2dBg *bg, int sprIdx, const char *texName)
{
    if (sprIdx >= 7) {
        return -1;
    }
    char *dst = g_bgTexNames[sprIdx];
    *dst = 0;
    strcpy(dst, texName);
    g_bgRpkEntries[sprIdx].m_id = sprIdx;
    g_bgRpkEntries[sprIdx + 1].m_id = -1;
    return 0;
}

extern "C" void s2dBgFadeIn(S2dBg *bg, int sprIdx, int fadeFrames)
{
    sprFadeInWithTrack(&bg->m_rpk, sprIdx, 1, fadeFrames, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
}

extern "C" void s2dBgFadeOut(S2dBg *bg, int sprIdx, int fadeFrames)
{
    sprFadeOut(&bg->m_rpk, sprIdx, fadeFrames);
}

