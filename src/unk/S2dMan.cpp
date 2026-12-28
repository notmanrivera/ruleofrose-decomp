// S2dMan: the "now loading" sprites and the movie player's front end.
#include "unk/mnuBase.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogcamera.h"
#include "dog/dogtexinfo.h"
#include "sdk/stdlib.h"
#include "sdk/stddef.h"
#include "game/gamman.h"
#include "game/gamstat.h"
#include "mag/magsystem.h"
#include "unk/0018BD94.h"
#include "spr/sprtexture.h"
#include "snd/rxmpeg.h"
#include "sdk/string.h"
#include "game/gamtrg.h"
#include "unk/00106658.h"
#include "unk/WrdSrv.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
inline void *operator new(size_t, void *p) { return p; }

extern "C" void scenePopMode(MagScene *);
extern "C" void scenePushMode8(MagScene *);
extern "C" int func_00192794(S2dMan *);
extern "C" int mnuRpkInit(MnuRpk *, int);
extern "C" int s2dManStepIdle(S2dMan *);
extern "C" int s2dManStepSprites(S2dMan *);
extern "C" void s2dManSetup(S2dMan *);
extern "C" int s2dManStepStates(S2dMan *);
extern "C" int s2dManStop(S2dMan *);
extern "C" int s2dManStart(S2dMan *);
extern "C" void movieDraw(RxMpegPlayer *, int);
extern "C" void movieInit(RxMpegPlayer *);
extern "C" int movieStart(RxMpegPlayer *);
extern "C" int movieClose(RxMpegPlayer *);
extern "C" int movieIsOver(RxMpegPlayer *);

// Sprite tables of the menu file: picture cells, key frames, tracks and the
// sprites they make up (mnu/mnucommon.h).
MnuRpkEntry D_0029BCF8[] = {
    { 0, "loading.tm2", "sm00_tcc", 0, 1, 0 },
    { -1, "", "", 0, 0, 0 },
};

MnuSprCell D_0029BD28[] = {
    { -1, 0x0, 0x0, 0x100, 0x100 },
    { 0, 0x0, 0x0, 0x1000, 0x400 },
    { 0, 0x0, 0x400, 0x1000, 0x400 },
    { 0, 0x0, 0x800, 0x1000, 0x400 },
    { 0, 0x0, 0xC00, 0x1000, 0x400 },
};

MnuSpriteKey D_0029BD90[] = {
    { { 0x5 }, { -1, 0, 0, 0, 0, 0 } },
    { { 0x1000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029BDC8[] = {
    { { 0x5 }, { -1, 0, 0, 0, 0, 0 } },
    { { 0x5 }, { -1, 0, 0, 0, 0, 0 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029BE20[] = {
    { { 0x6 }, { 1, 0, 0, 0, -16, -16 } },
    { { 0x6 }, { 2, 0, 0, 0, -16, -16 } },
    { { 0x6 }, { 3, 0, 0, 0, -16, -16 } },
    { { 0x6 }, { 4, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteTrack s_loadingManIdleTracks[] = {
    { 0, -1, D_0029BD90 },
    { 0, -1, D_0029BDC8 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029BED8[] = {
    { 0, -1, D_0029BE20 },
    { -1, -1, 0 },
};

int D_0029BEF0[4] = { 255, 0, 0, 0 };
int D_0029BF00[4] = { 255, 0, 0, 128 };
MnuRpkInitEnt D_0029BF10[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32752 }, s_loadingManIdleTracks },
    { 1, 0, 0, 0, 0, 1, 0, 0, 0, { 512, 5920, 524288 }, D_0029BED8 },
    { -1, 0, 0, 0, 0, 1, 0, 1, 0, { 0, 0, 0 }, s_loadingManIdleTracks },
};

int s_manSprMap[1] = { 1 };

S2dMan::S2dMan()
{
    m_active = 0;
    func_00192794(this);
    m_open = 0;
}

S2dMan::~S2dMan()
{
    s2dManStop(this);
    if (m_open == 1) {
        close();
    }
}

void S2dMan::open(I3dDraw *theDraw, MagScene *theScene)
{
    m_scene = theScene;
    mnuRpkInit(&m_rpk, 2);
    m_rpk.m_loader.m_texInfo = &theScene->m_tex_info;
    s2dManStart(this);
    loadRpk();
    m_open = 1;
}

void S2dMan::close()
{
    if (m_open != 0) {
        mnuRpkTerm(&m_rpk);
        s2dManStop(this);
        m_open = 0;
    }
}

int S2dMan::isOpen()
{
    return m_open;
}

void S2dMan::loadRpk()
{
    SprTexture *loader = &m_rpk.m_loader;
    sprTexStartLoad(loader, D_0029BCF8, "data/mnurpk/s2dman.rpk");
    do {

    } while (sprTexStep(loader) == 0);
}

extern "C" int s2dManStep(S2dMan *arg0)
{
    return s2dManStepStates(arg0);
}

extern "C" void s2dManDrawFilm(S2dMan *arg0, I3dDraw *arg1, I3dLightState *arg2, I3dViewState *arg3)
{
    I3dRenderStage *temp_v0;
    RxMpegPlayer *p = &g_rxMpegPlayer;

    if (p->m_playing == 1) {
        temp_v0 = s2dManOpenStage(arg0, arg1, 890.0f);
        if (temp_v0 != 0) {
            func_00223240(temp_v0, arg2);
            func_00223260(temp_v0, arg3);
            func_00223398(temp_v0, func_0021B550(func_00223378(temp_v0), 0x47, 0x5000D));
            movieDraw(p, (int)temp_v0);
        }
    }
}

extern "C" void func_001924D8(void) {
}

extern "C" void s2dManDrawSprites(S2dMan *arg0, I3dDraw *arg1, I3dLightState *arg2, I3dViewState *arg3)
{
    MnuRpk *rpk;
    I3dRenderStage *temp_s0;
    I3dRenderStage *temp_s1;

    temp_s1 = s2dManOpenStage(arg0, arg1, 900.0f);
    temp_s0 = s2dManOpenStage(arg0, arg1, 1000.0f);
    if ((temp_s1 != 0) && (temp_s0 != 0)) {
        func_00223240(temp_s1, arg2);
        func_00223260(temp_s1, arg3);
        func_00223398(temp_s1, func_0021B550(func_00223378(temp_s1), 0x47, 0x5000D));
        func_00223240(temp_s0, arg2);
        func_00223260(temp_s0, arg3);
        func_00223398(temp_s0, func_0021B550(func_00223378(temp_s0), 0x47, 0x5000D));
        rpk = &arg0->m_rpk;
        rpk->m_renderCtx[0] = temp_s1;
        rpk->m_renderCtx[1] = temp_s0;
        mnuRpkDraw(rpk);
    }
}

extern "C" I3dRenderStage *s2dManOpenStage(S2dMan *arg0, I3dDraw *arg1, float fparg0)
{
    MagScene *scene;
    I3dRenderStage *temp_s2;

    temp_s2 = func_0021F7E0(arg1, fparg0);
    scene = arg0->m_scene;
    MagViewParam *projection = &scene->m_view;
    func_00223260(temp_s2, func_00226C58(arg1, projection, scene->getCamera()->getViewMatrix()));
    return temp_s2;
}

extern "C" int s2dManStart(S2dMan *arg0)
{
    if (arg0->m_active == 1) {
        return -1;
    }
    arg0->m_active = 1;
    arg0->m_pauseIdle = 0;
    arg0->m_idleState = 0;
    arg0->m_unk14 = 2;
    arg0->m_state = 0;
    return 0;
}

extern "C" int s2dManStop(S2dMan *arg0)
{
    if (arg0->m_active == 0) {
        return -1;
    }
    arg0->m_active = 0;
    return 0;
}

extern "C" int s2dManStepStates(S2dMan *arg0)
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
        s2dManSetup(arg0);
        break;
    case 4:
        if (arg0->m_pauseIdle == 0) {
            temp_v0 = s2dManStepIdle(arg0);
            switch (temp_v0) {
            case 0:
                break;
            case 1:
                arg0->m_state = 6U;
                break;
            }
        }
        s2dManStepSprites(arg0);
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

extern "C" int func_00192794(S2dMan *)
{
    return 0;
}

extern "C" void s2dManSetup(S2dMan *arg0)
{
    MnuRpk *rpk = &arg0->m_rpk;
    arg0->m_system = MagSystem::m_current_system;
    rpk->m_tbl = D_0029BD28;
    mnuRpkInitSprites(rpk, D_0029BF10);
    rpk->m_active = 1;
}

extern "C" int s2dManStepSprites(S2dMan *arg0)
{
    mnuRpkStep(&arg0->m_rpk);
    return 0;
}

extern "C" int s2dManStepIdle(S2dMan *arg0)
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

void S2dMan::playMovie(const char *thePath)
{
    return playMovieSized(thePath, 0x200, 0x180);
}

void S2dMan::playMovieSized(const char *arg1, int arg2, int arg3)
{
    RxMpegPlayer *base;
    char *p;

    base = &g_rxMpegPlayer;
    p = (char *)base->m_movieName;
    strcpy(p, arg1);
    movieInit(base);
    return (void)movieOpen(base, p, arg2, arg3);
}

extern "C" int s2dIsMovieReady(S2dMan *self)
{
    return movieIsReady(&g_rxMpegPlayer);
}

int S2dMan::startMovie()
{
    scenePushMode8(&m_system->m_scene);
    return movieStart(&g_rxMpegPlayer);
}

extern "C" int s2dIsMovieOver(S2dMan *)
{
    return movieIsOver(&g_rxMpegPlayer);
}

int S2dMan::closeMovie()
{
    int temp_v0;

    temp_v0 = movieClose(&g_rxMpegPlayer);
    if (temp_v0 >= 0) {
        scenePopMode(&m_system->m_scene);
    }
    return temp_v0;
}

extern "C" int s2dManSetOffset(S2dMan *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 > 0) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = s_manSprMap[arg1];
    sub->m_sprTbl[idx].m_shiftX = arg2;
    sub->m_sprTbl[idx].m_shiftY = arg3;
    return 1;
}

extern "C" int s2dManSetPos(S2dMan *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 > 0) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = s_manSprMap[arg1];
    sub->m_sprTbl[idx].m_basePos[0] = arg2;
    sub->m_sprTbl[idx].m_basePos[1] = arg3;
    return 1;
}

extern "C" int s2dManSetShown(S2dMan *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 > 0) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[s_manSprMap[arg1]].m_vis10 = flag;
    return 1;
}

extern "C" int s2dManSetAnimated(S2dMan *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 > 0) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[s_manSprMap[arg1]].m_vis0C = flag;
    return 1;
}

