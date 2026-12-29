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
inline void *operator new(size_t, void *place) { return place; }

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
MnuRpkEntry s_loadingManRpkEntries[] = {
    { 0, "loading.tm2", "sm00_tcc", 0, 1, 0 },
    { -1, "", "", 0, 0, 0 },
};

MnuSprCell s_loadingManCells[] = {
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

int s_loadingManClearRedRgba[4] = { 255, 0, 0, 0 };
int s_loadingManOpaqueRedRgba[4] = { 255, 0, 0, 128 };
MnuRpkInitEnt s_loadingManInitEnts[] = {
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
    sprTexStartLoad(loader, s_loadingManRpkEntries, "data/mnurpk/s2dman.rpk");
    do {

    } while (sprTexStep(loader) == 0);
}

extern "C" int s2dManStep(S2dMan *man)
{
    return s2dManStepStates(man);
}

extern "C" void s2dManDrawFilm(S2dMan *man, I3dDraw *draw, I3dLightState *light, I3dViewState *view)
{
    I3dRenderStage *stage;
    RxMpegPlayer *player = &g_rxMpegPlayer;

    if (player->m_playing == 1) {
        stage = s2dManOpenStage(man, draw, 890.0f);
        if (stage != 0) {
            i3dRenderStageSetLightState(stage, light);
            i3dRenderStageSetViewState(stage, view);
            i3dRenderStageCloseStagePacket(stage, i3dPackGsRegWrite(i3dRenderStageOpenStagePacket(stage), 0x47, 0x5000D));
            movieDraw(player, (int)stage);
        }
    }
}

extern "C" void func_001924D8(void) {
}

extern "C" void s2dManDrawSprites(S2dMan *man, I3dDraw *draw, I3dLightState *light, I3dViewState *view)
{
    MnuRpk *rpk;
    I3dRenderStage *stageHi;
    I3dRenderStage *stageLo;

    stageLo = s2dManOpenStage(man, draw, 900.0f);
    stageHi = s2dManOpenStage(man, draw, 1000.0f);
    if ((stageLo != 0) && (stageHi != 0)) {
        i3dRenderStageSetLightState(stageLo, light);
        i3dRenderStageSetViewState(stageLo, view);
        i3dRenderStageCloseStagePacket(stageLo, i3dPackGsRegWrite(i3dRenderStageOpenStagePacket(stageLo), 0x47, 0x5000D));
        i3dRenderStageSetLightState(stageHi, light);
        i3dRenderStageSetViewState(stageHi, view);
        i3dRenderStageCloseStagePacket(stageHi, i3dPackGsRegWrite(i3dRenderStageOpenStagePacket(stageHi), 0x47, 0x5000D));
        rpk = &man->m_rpk;
        rpk->m_renderCtx[0] = stageLo;
        rpk->m_renderCtx[1] = stageHi;
        mnuRpkDraw(rpk);
    }
}

extern "C" I3dRenderStage *s2dManOpenStage(S2dMan *man, I3dDraw *draw, float fparg0)
{
    MagScene *scene;
    I3dRenderStage *stage;

    stage = i3dDrawCreateStage(draw, fparg0);
    scene = man->m_scene;
    MagViewParam *projection = &scene->m_view;
    i3dRenderStageSetViewState(stage, i3dDrawBuildPerspectiveView(draw, projection, scene->getCamera()->getViewMatrix()));
    return stage;
}

extern "C" int s2dManStart(S2dMan *man)
{
    if (man->m_active == 1) {
        return -1;
    }
    man->m_active = 1;
    man->m_pauseIdle = 0;
    man->m_idleState = 0;
    man->m_unk14 = 2;
    man->m_state = 0;
    return 0;
}

extern "C" int s2dManStop(S2dMan *man)
{
    if (man->m_active == 0) {
        return -1;
    }
    man->m_active = 0;
    return 0;
}

extern "C" int s2dManStepStates(S2dMan *man)
{
    int idleResult;
    int done = 0;
    unsigned int state;

    if (man->m_active == 0) {
        return -1;
    }
    state = man->m_state;
    switch (state) {
    case 0:
        man->m_state = 3U;
    case 3:
        man->m_state = 4U;
        s2dManSetup(man);
        break;
    case 4:
        if (man->m_pauseIdle == 0) {
            idleResult = s2dManStepIdle(man);
            switch (idleResult) {
            case 0:
                break;
            case 1:
                man->m_state = 6U;
                break;
            }
        }
        s2dManStepSprites(man);
        break;
    case 6:
        man->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        man->m_state = 0U;
        done = 1;
        man->m_idleState = 0;
        break;
    }
    return done;
}

extern "C" int func_00192794(S2dMan *)
{
    return 0;
}

extern "C" void s2dManSetup(S2dMan *man)
{
    MnuRpk *rpk = &man->m_rpk;
    man->m_system = MagSystem::m_current_system;
    rpk->m_tbl = s_loadingManCells;
    mnuRpkInitSprites(rpk, s_loadingManInitEnts);
    rpk->m_active = 1;
}

extern "C" int s2dManStepSprites(S2dMan *man)
{
    mnuRpkStep(&man->m_rpk);
    return 0;
}

extern "C" int s2dManStepIdle(S2dMan *man)
{
    int idleState = man->m_idleState;

    if (idleState != 3) {
        if (idleState < 4) {
            if (idleState == 0) {
                man->m_idleState = 3;
            }
        }
    }
    return 0;
}

void S2dMan::playMovie(const char *thePath)
{
    return playMovieSized(thePath, 0x200, 0x180);
}

void S2dMan::playMovieSized(const char *fileName, int width, int height)
{
    RxMpegPlayer *base;
    char *nameBuf;

    base = &g_rxMpegPlayer;
    nameBuf = (char *)base->m_movieName;
    strcpy(nameBuf, fileName);
    movieInit(base);
    return (void)movieOpen(base, nameBuf, width, height);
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
    int closeResult;

    closeResult = movieClose(&g_rxMpegPlayer);
    if (closeResult >= 0) {
        scenePopMode(&m_system->m_scene);
    }
    return closeResult;
}

extern "C" int s2dManSetOffset(S2dMan *man, int iconIdx, int shiftX, int shiftY)
{
    MnuRpk *sub;
    int idx;

    if (iconIdx > 0) {
        return 0;
    }
    sub = &man->m_rpk;
    idx = s_manSprMap[iconIdx];
    sub->m_sprTbl[idx].m_shiftX = shiftX;
    sub->m_sprTbl[idx].m_shiftY = shiftY;
    return 1;
}

extern "C" int s2dManSetPos(S2dMan *man, int iconIdx, int posX, int posY)
{
    MnuRpk *sub;
    int idx;

    if (iconIdx > 0) {
        return 0;
    }
    sub = &man->m_rpk;
    idx = s_manSprMap[iconIdx];
    sub->m_sprTbl[idx].m_basePos[0] = posX;
    sub->m_sprTbl[idx].m_basePos[1] = posY;
    return 1;
}

extern "C" int s2dManSetShown(S2dMan *man, int iconIdx, int shown)
{
    int flag;

    flag = (int) (shown == 1);
    if (iconIdx > 0) {
        return 0;
    }
    man->m_rpk.m_sprTbl[s_manSprMap[iconIdx]].m_vis10 = flag;
    return 1;
}

extern "C" int s2dManSetAnimated(S2dMan *man, int iconIdx, int animated)
{
    int flag;

    flag = (int) (animated == 1);
    if (iconIdx > 0) {
        return 0;
    }
    man->m_rpk.m_sprTbl[s_manSprMap[iconIdx]].m_vis0C = flag;
    return 1;
}

