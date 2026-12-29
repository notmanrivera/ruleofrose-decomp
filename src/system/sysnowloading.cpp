#include "sysnowloading.h"
#include "unk/HfmMain.h"
#include "sdk/vu0copy.h"
#include "include_asm.h"
#include "bed/bedmemory.h"
#include "dog/dogcamera.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "game/gamtrg.h"
#include "mag/maghit.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "spr/sprtexture.h"
#include "unk/0020ED9C.h"
#include "unk/TskMsgMan.h"
#include "unk/TskSnd.h"
#include "unk/DwfMain.h"
#include "unk/DisplayMessage.h"
#include "snd/sndman.h"
#include "emy/emy.h"

struct EmyManager;
struct SndMan;
class TskCamera;

// Three floats passed by address from script commands (position, rotation).
struct SnVec3 {
    float m_x;
    float m_y;
    float m_z;
};

extern "C" int sceneGetFadeTime(MagScene *);
extern "C" void sceneSetMotionSpeed(MagScene *, int, float);
extern "C" void camPathSettle(MagScene *, float);
extern "C" void emyManSetGroupState(EmyManager *, int, int);
extern "C" int emyManGetState(EmyManager *, int);
extern "C" int emyManIsGrgNear(EmyManager *, int);
extern "C" void emyManStartGrg(EmyManager *, int);
extern "C" int emyManIsFlag30Bit0(EmyManager *, int);
extern "C" int movieGetFrameNo();
extern "C" int cineScoShow(S2dCineSco *, int);
extern "C" int cineScoHide(S2dCineSco *, int);
extern "C" void gamResetWorld(GamMan *);
extern "C" void gamUnloadPcMotion(GamMan *, int);
extern "C" void gamSetPcType(GamMan *, int);
extern "C" void gamSetDogMode(GamMan *, int);
extern "C" void gamHideEnemies(GamMan *, int);
extern "C" void gamPushCamera(GamMan *);
extern "C" void gamPopCamera(GamMan *);
extern "C" void gamControlOn(GamMan *, int);
extern "C" void gamSet(GamMan *, int, void *);
extern "C" void gamSetCameraMode(GamMan *, unsigned int, unsigned short, int);
extern "C" int gamIsRemovedForGood(GamMan *, int);
extern "C" int gamHasDoorTo(GamMan *, int);
extern "C" int gamQueryDoor(GamMan *, int, int, void *, void *);
extern "C" void gamShowPlacedObject(GamMan *, unsigned short, unsigned int, int);
extern "C" void gamShowPlacedByName(GamMan *, unsigned short, void *, unsigned int, int);
extern "C" void gamDropMap(GamMan *, int);
extern "C" void gamSetPc(GamMan *, int);
extern "C" void gamSetDog(GamMan *, int);
extern "C" void gamSetMurder(GamMan *, int);
extern "C" void gamMakePlacedObject(GamMan *, int, unsigned int, int, unsigned short, void *);
extern "C" void gamMakeObject(GamMan *, int, int, int, int, int);
extern "C" void gamDeletePlaced(GamMan *, int);
extern "C" void gamDropPlacedObjects(GamMan *, int);
extern "C" void gamShowMessageBack(GamMan *, int, int *);
extern "C" void gamSetMessageRect(GamMan *, const GamMsgRect *);
extern "C" void gamCloseMessage(GamMan *);
extern "C" int gamGetValue(GamMan *, unsigned int, int, void *);
extern "C" void gamCopyLights(GamMan *, unsigned int, int);
extern "C" ObjStat *gamGetVFchr(GamMan *, unsigned int);
extern "C" int gamHasVFchrValue(GamMan *, int, int);
extern "C" void gamSetNoise(GamMan *, int);
extern "C" void achrSetMotionSpeed(ACHRstat *, float);
extern "C" void fchrSetValue(FCHRstat *, int, void *);
extern "C" void mapConvertPos(GamMapObj *, unsigned int, float *, int);
extern "C" void trgStopAll(GamTrgMan *);
extern "C" void trgRestart(GamTrgMan *);
extern "C" void trgAddFlag(GamTrgMan *, int, unsigned int);
extern "C" void objTurnTo(unsigned int, float, float);
extern "C" void frameFuncCtor(TskFrameFunc *, int, void *, int);
extern "C" void taskMovieCtor(TskMovie *, const char *);
extern "C" int stepsForTurn(float, float);
extern "C" int cameraTaskInit(TskCamera *, int, void *);
extern "C" int scrGetArg(ScrMan *);
extern "C" void scrClearVars(ScrMan *);
extern "C" int scrWaitSteps(ScrMan *, int);
extern "C" void scrGoto(ScrMan *, int);
extern "C" void scrStart(ScrMan *, int, int, int, int, int, const char *);
extern "C" void scrAddHook(ScrMan *, int, int);
extern "C" void scrStartHook(ScrMan *, unsigned int, int, int);
extern "C" void scrCallHook(ScrMan *, unsigned int, int, int);
extern "C" void scrKill(ScrMan *, int, int);
extern "C" void scrKillByName(ScrMan *, const char *);

extern float g_sysSpawnObjPos[3];
extern GamTaskMan g_gamTaskMan;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern const float s_defaultAmbLightColor[4];
extern const float s_defaultDirLightColor[4];
extern "C" int rand(void);
extern "C" void sysPrintException(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, int *);
extern const char D_002FF8D0[];
extern const unsigned int s_nowLoadingQuadColor[4];
extern void *g_sysPrevExcepHandlers[];
extern int g_sysExcepHooked;
extern BedMemory g_bedMemory;

extern "C" void sysHookExceptions()
{
    int i;

    if (g_sysExcepHooked != 0) {
        return;
    }
    g_sysExcepHooked = 1;
    for (i = 1; i < 8; i++) {
        g_sysPrevExcepHandlers[i] = SetDebugHandler(i, (void *)sysPrintException);
    }
    for (i = 10; i < 14; i++) {
        g_sysPrevExcepHandlers[i] = SetDebugHandler(i, (void *)sysPrintException);
    }
}

extern "C" void sysUnhookExceptions()
{
    int i;

    if (g_sysExcepHooked == 0) {
        return;
    }
    g_sysExcepHooked = 0;
    for (i = 1; i < 8; i++) {
        SetDebugHandler(i, g_sysPrevExcepHandlers[i]);
    }
    for (i = 10; i < 14; i++) {
        SetDebugHandler(i, g_sysPrevExcepHandlers[i]);
    }
}

extern "C" void nowLoadingReadTexture(SysNowLoading *self)
{
    char path[32] = "cdrom0:\\DATA\\CMNTEX\\LOADING.BIN";
    sceGsLoadImage img;
    int fileFd;
    register unsigned char *tex PS2_REG("$16");

    fileFd = sceOpen(path, 1);
    sceRead(fileFd, self->m_texBuf, 0x20000);
    sceClose(fileFd);

    *(SysNowLoadTex64K *)self->m_texBuf = *(SysNowLoadTex64K *)self->m_texBuf;

    tex = (unsigned char *)self->m_texBuf;
    sceGsSetDefLoadImage(&img, 0x1F40, 1, 0, 0, 0, 16, 16);
    tex += 0x10000;
    FlushCache(0);
    sceGsExecLoadImage(&img, tex);
    sceGsSyncPath(0, 0);
}

extern "C" void nowLoadingSetST(SysNowLoading *self, unsigned int *dst, float u, float v)
{
    dst[0] = *(unsigned int *)&u;
    dst[1] = *(unsigned int *)&v;
    dst[2] = 0x3F800000;
    dst[3] = 0;
}

extern "C" void nowLoadingMakePacket(SysNowLoading *self, int idx);
#ifdef TARGET_PS2
static inline void zeroQuad(void *dst) { *(u_long128 *)dst = 0; }
#else
static inline void zeroQuad(void *dst) { u_long128 zero = {{0, 0, 0, 0}}; *(u_long128 *)dst = zero; }
#endif

static inline void setDmaTag(void *dst, unsigned int tag)
{
    zeroQuad(dst);
    *(unsigned int *)dst = tag;
}

static inline void setGifAD(void *dst, u_long64 addr, u_long64 valueWord)
{
    u_long64 *quad = (u_long64 *)dst;
    quad[1] = addr;
    quad[0] = valueWord;
}

// The same quadword written low half first: GIF tags and plain registers.
static inline void setGifTag(void *dst, u_long64 tagWord, u_long64 addr)
{
    u_long64 *quad = (u_long64 *)dst;
    quad[0] = tagWord;
    quad[1] = addr;
}

static inline void setXYZ2(void *dst, unsigned int x, unsigned int y, unsigned int z)
{
    unsigned int *quad = (unsigned int *)dst;
    quad[0] = x;
    quad[1] = y;
    quad[2] = z;
    quad[3] = 0;
}

extern "C" void nowLoadingMakePacket(SysNowLoading *self, int idx)
{
    SysNowLoadQuad col = *(const SysNowLoadQuad *)s_nowLoadingQuadColor;
    SysNowLoadQuad *quads = (SysNowLoadQuad *)self->m_dmaBuf;
    int qidx = 0;

    setDmaTag(quads + qidx, 0x1000000D);
    qidx++;
    setGifTag(quads + qidx, 0x1000000000000005ULL, 0xE);
    qidx++;
    setGifAD(quads + qidx, 0x3F, 0);
    qidx += 2;
    setGifAD(quads + qidx, 0x6, 0x2003E80E21311A40ULL);
    qidx++;
    setGifTag(quads + qidx, 0x60, 0x14);
    qidx++;
    setGifTag(quads + qidx, 0x5, 0x8);
    qidx++;
    setGifTag(quads + qidx, 0x600B400000008001ULL, 0x412412);
    qidx++;

    nowLoadingSetST(self, quads[qidx].m_w, 0.0f, (float)idx * 0.25f);
    qidx++;
    *(u_long128 *)&quads[qidx] = *(u_long128 *)&col;
    qidx++;
    setXYZ2(quads + qidx, 0x8200, 0x8980, 0x10);
    qidx++;

    nowLoadingSetST(self, quads[qidx].m_w, 1.0f, (float)(idx + 1) * 0.25f);
    qidx++;
    *(u_long128 *)&quads[qidx] = *(u_long128 *)&col;
    qidx++;
    setXYZ2(quads + qidx, 0x8E00, 0x8C80, 0x10);
    qidx++;

    setDmaTag(quads + qidx, 0x70000000);
    qidx++;
}

extern "C" void nowLoadingSendTexture(SysNowLoading *self)
{
    sceGsLoadImage *img = &self->m_loadImage;

    sceGsSetDefLoadImage(img, 0x1A40, 4, 0x13, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(img, self->m_texBuf);
    sceGsSyncPath(0, 0);
}

extern "C" void nowLoadingClearVram(SysNowLoading *self)
{
    void *buf;
    unsigned int i;

    buf = g_bedMemory.alloc(0x100000, D_002FF8D0, 0xF6, 0, 2);
    memset(buf, 0, 0x100000);
    for (i = 0; i < 16; i++) {
        sceGsSetDefLoadImage(&self->m_loadImage, (short)(i << 10), 4, 0, 0, 0, 0x100, 0x100);
        FlushCache(0);
        sceGsExecLoadImage(&self->m_loadImage, buf);
        sceGsSyncPath(0, 0);
    }
    g_bedMemory.free(buf);
}

extern "C" void nowLoadingDraw(SysNowLoading *self)
{
    int odd;

    nowLoadingSendTexture(self);
    odd = (sceGsSyncV(0) == 0);
    sceGsSetHalfOffset((self->m_frame & 1) ? &self->m_dbuff.draw1 : &self->m_dbuff.draw0,
                    0x800, 0x800, odd);
    FlushCache(0);
    sceGsSwapDBuff(&self->m_dbuff, self->m_frame & 1);
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(self->m_dmaChan, self->m_dmaBuf);
    self->m_frame++;
    sceGsSyncPath(0, 0);
    if ((self->m_frame % 8) == 0) {
        nowLoadingMakePacket(self, (self->m_frame / 8) % 4);
    }
}

extern "C" void nowLoadingStart(SysNowLoading *self)
{
    self->m_texBuf = g_bedMemory.alloc(0x100000, D_002FF8D0, 0x130, 0, 2);
    self->m_dmaBuf = g_bedMemory.alloc(0x4000, D_002FF8D0, 0x131, 0, 2);
    self->m_dmaChan = sceDmaGetChan(2);
    sceGsSetDefDBuff(&self->m_dbuff, 0, 0x200, 0x1C0, 2, 0x3A, 1);
    *(u_long64 *)&self->m_dbuff.clear0.rgbaq = 0x3F80000000000000ULL;
    *(u_long64 *)&self->m_dbuff.clear1.rgbaq = 0x3F80000000000000ULL;
    nowLoadingMakePacket(self, 0);
    nowLoadingClearVram(self);
    nowLoadingReadTexture(self);
    *T0_MODE = 0x83;
}

extern "C" void nowLoadingEnd(SysNowLoading *self)
{
    void *texBuf;
    void *dmaBuf;

    nowLoadingClearVram(self);
    texBuf = self->m_texBuf;
    if (texBuf != 0) {
        g_bedMemory.free(texBuf);
        self->m_texBuf = 0;
    }
    dmaBuf = self->m_dmaBuf;
    if (dmaBuf != 0) {
        g_bedMemory.free(dmaBuf);
        self->m_dmaBuf = 0;
    }
}


extern "C" int vmGoto(int arg0, int addr)
{
    scrGoto(&g_scrMan, addr);
    return 0xCCCCCCCE;
}


extern "C" int vmResetGame()
{
    scrClearVars(&g_scrMan);
    gamResetWorld(&g_gamMan);
    return 0;
}


struct SysNowLoadVec4 {
    float m_v[4];
};

extern "C" int vmResetLights()
{
    MagScene *scene = &g_magSystem.m_scene;
    float ambColor[4];
    float dirColor[4];

    scene->m_dbgCamMode = 0;
    memcpy(ambColor, s_defaultAmbLightColor, sizeof(ambColor));
    memcpy(dirColor, s_defaultDirLightColor, sizeof(dirColor));
    g_magSystem.setLightSet(1, 1, 1, 1, 1, 1, 0);
    scene->setLightParam(0, 0, 2, ambColor, 0);
    scene->setLightParam(1, 0, 1, dirColor, 0);
    scene->setLightParam(1, 0, 2, ambColor, 0);
    gamCopyLights(&g_gamMan, 1, 0);
    return 0;
}

extern "C" int vmYield()
{
    return 0xCCCCCCCD;
}


INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", s_nowLoadingQuadColor);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_002FF8D0);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", s_defaultAmbLightColor);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", s_defaultDirLightColor);

extern "C" int sceneGetMotionNo(MagScene *, int);
extern "C" int gamClearMapFlags(GamMan *);
extern "C" int gamIsMessageOpen(GamMan *);
extern "C" int scrIsRunning(ScrMan *, unsigned int, int);
extern "C" int scrIsNameRunning(ScrMan *, const char *);
extern "C" int vmWait(unsigned int cmd, unsigned int target, int expect)
{
    int taskID;

    switch (cmd) {
    case 0:
        if (target == 0) {
            return 0;
        }
        return (scrWaitSteps(&g_scrMan, target) == 0) ? 0 : 0xCCCCCCCC;
    case 1:
        return (gamClearMapFlags(&g_gamMan) == 0) ? 0 : 0xCCCCCCCC;
    case 2:
        if (gamExists(&g_gamMan, target) != 0) {
            int id = gamGetChrID(&g_gamMan, target);
            return ((sceneGetMotionNo(g_magSystem.getScene(), id) ^ expect) != 0) ? 0 : 0xCCCCCCCC;
        }
        return 0;
    case 3:
        gamGetValue(&g_gamMan, target, 0x19, &taskID);
        return (taskIsAlive(&g_gamTaskMan, taskID) == 0) ? 0 : 0xCCCCCCCC;
    case 4:
        return (scrIsRunning(&g_scrMan, target, 0) == 0) ? 0 : 0xCCCCCCCC;
    case 5:
        if (gamExists(&g_gamMan, target) != 0) {
            if (g_gamMan.getACHRstat(target)->m_actionTaskID == -1) {
                return 0;
            }
            return 0xCCCCCCCC;
        }
        return 0;
    case 6:
        if (scrWaitSteps(&g_scrMan, 0x11U) != 0) {
            return 0xCCCCCCCC;
        }
        return (g_gamMan.gamIsMenuOpen() == 0) ? 0 : 0xCCCCCCCC;
    case 7:
        return (gamIsMessageOpen(&g_gamMan) == 0) ? 0 : 0xCCCCCCCC;
    case 8:
        return (taskIsAlive(&g_gamTaskMan, g_gamMan.m_seqEvtTaskID) == 0) ? 0 : 0xCCCCCCCC;
    case 9: {
        BedPad *pad = g_magSystem.m_pad_ref[0].m_pad;
        int bit = 1;
        if (target < 0x11U) {
            int mask = bit << target;
            return ((pad->m_press & mask) == mask) ? 0 : 0xCCCCCCCC;
        }
        int mask = bit << (target - 0x10);
        return ((pad->m_trigger & mask) == mask) ? 0 : 0xCCCCCCCC;
    }
    case 10:
        return (taskIsAlive(&g_gamTaskMan, g_gamMan.m_selectTaskID) == 0) ? 0 : 0xCCCCCCCC;
    case 11:
        return (taskIsAlive(&g_gamTaskMan, g_gamMan.m_movieTaskID) == 0) ? 0 : 0xCCCCCCCC;
    case 12:
        if (gamExists(&g_gamMan, target) != 0) {
            if (g_gamMan.getACHRstat(target)->m_rotTaskID == -1) {
                return 0;
            }
            return 0xCCCCCCCC;
        }
        return 0;
    case 13:
        return (taskIsAlive(&g_gamTaskMan, g_gamMan.m_camTaskID) == 0) ? 0 : 0xCCCCCCCC;
    case 14:
        return (taskIsAlive(&g_gamTaskMan, g_gamMan.m_bgLoadTaskID) == 0) ? 0 : 0xCCCCCCCC;
    case 15:
        return (g_magSystem.getScene()->isWindowOpen(g_gamMan.m_sysMsgHND) == 0) ? 0 : 0xCCCCCCCC;
    case 16:
        return (scrIsNameRunning(&g_scrMan, (const char *)target) == 0) ? 0 : 0xCCCCCCCC;
    case 17:
        if (gamExists(&g_gamMan, target) != 0) {
            return (g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, target)].isMotionRunning() == 0) ? 0 : 0xCCCCCCCC;
        }
        return 0;
    case 18:
        return (g_magGameBits->m_flags & 0x40000000) ? 0 : 0xCCCCCCCC;
    default:
        return 0;
    }
}

extern "C" unsigned int vmRand(int arg0, unsigned int limit)
{
    unsigned int mod = (limit != 0) ? limit : 1;
    return (unsigned int)rand() % mod;
}

extern "C" int vmMessage(int cmd, int msgArg, int optArg)
{
    int tsk;
    GamMan *base;
    int len;
    unsigned char *strPtr;

    switch (cmd) {
    case 1:
        len = 0;
        strPtr = (unsigned char *)msgArg;
        while (*strPtr++ && len++ < 0x200) {}
        if (len >= 0x1FE) {
            strPtr[0] = 0;
            strPtr[1] = 0;
        }
        gamShowMessage(&g_gamMan, (const char *)msgArg, 0, 0xB4);
        break;
    case 2:
        gamShowMessage(&g_gamMan, (const char *)msgArg, optArg, 0xB4);
        break;
    case 3:
        gamOpenSystemMessage(&g_gamMan, msgArg, -1, -1, -1, -1);
        break;
    case 4:
        g_gamMan.m_msgMode = msgArg;
        break;
    case 5:
        gamShowMessage(&g_gamMan, (const char *)msgArg, 0, optArg);
        break;
    case 10:
        gamShowMessageBack(&g_gamMan, 1, (int *)msgArg);
        break;
    case 11:
        gamShowMessageBack(&g_gamMan, 0, (int *)msgArg);
        break;
    case 20:
        base = &g_gamMan;
        base->m_sysFlg2 = (int) (base->m_sysFlg2 | 0x80000);
        tsk = (int)operator new(0x80);
        frameFuncCtor((TskFrameFunc *)tsk, 0x15, 0, 0);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)tsk, 0, &base->m_itemUseTaskID, 0x11);
        break;
    case 21:
        return (taskIsAlive(&g_gamTaskMan, g_gamMan.m_itemUseTaskID) == 0) ? 0 : 0xCCCCCCCC;
    }
    return 0;
}

extern "C" int vmMessageRect(int cmd, const GamMsgRect *rect)
{
    if (cmd == 1) {
        gamSetMessageRect(&g_gamMan, rect);
    }
    return 0;
}


extern "C" int vmCloseMessage(int cmd)
{
    if (cmd == 1) {
        gamCloseMessage(&g_gamMan);
    }
    return 0;
}


extern "C" int func_00205B70()
{
    return 0;
}


extern "C" int func_00205B78()
{
    return 0;
}


extern "C" int func_00205B80()
{
    return 0;
}


extern "C" void gamPushFog(GamMan *);
extern "C" void gamPopFog(GamMan *);
extern "C" void gamKeepLights(GamMan *, int);
extern "C" void gamRestoreLights(GamMan *, int);
extern "C" void sceneFadeFog(MagScene *, MagFogParam *, int);
extern "C" void tskAttachCtor(TskAttach *, unsigned int, int, const char *);

static inline MagFogParam *curFog(MagScene *theScene) { return &theScene->m_fogBlock.m_cur; }

// Script command: the scene's lights and fog (theCmd picks which).
extern MagScene D_006FBD80;
extern "C" int vmLightFog(unsigned int theCmd, float *theVal, int theVal2, const char *theName, int, int theNo)
{
    switch (theCmd) {
    case 0:
        break;
    case 1:
        g_magSystem.getScene()->setLightParam(0, 0, 2, theVal, 0);
        break;
    case 10:
        g_magSystem.getScene()->setLightParam(1, theNo, 1, theVal, 0);
        break;
    case 11:
        g_magSystem.getScene()->setLightParam(1, theNo, 2, theVal, 0);
        break;
    case 20:
        g_magSystem.getScene()->setLightParam(2, theNo, 0, theVal, 0);
        break;
    case 21:
        g_magSystem.getScene()->setLightParam(2, theNo, 2, theVal, 0);
        break;
    case 30:
        g_magSystem.getScene()->setLightParam(3, theNo, 1, theVal, 0);
        break;
    case 31:
        g_magSystem.getScene()->setLightParam(3, theNo, 0, theVal, 0);
        break;
    case 32:
        g_magSystem.getScene()->setLightParam(3, theNo, 2, theVal, 0);
        break;
    case 33:
        g_magSystem.getScene()->setLightParam(3, theNo, 5, theVal, 0);
        break;
    case 40:
        g_magSystem.getScene()->setLightParam(4, theNo, 1, theVal, 0);
        break;
    case 41:
        g_magSystem.getScene()->setLightParam(4, theNo, 2, theVal, 0);
        break;
    case 42:
        g_magSystem.getScene()->setLightParam(4, theNo, 3, theVal, 0);
        break;
    case 50:
        g_magSystem.getScene()->setLightParam(5, theNo, 0, theVal, 0);
        break;
    case 51:
        g_magSystem.getScene()->setLightParam(5, theNo, 2, theVal, 0);
        break;
    case 52:
        g_magSystem.getScene()->setLightParam(5, theNo, 4, theVal, 0);
        break;
    case 70:
        g_magSystem.getScene()->setLightParam(0, 0, 2, theVal, theVal2);
        break;
    case 71:
        g_magSystem.getScene()->setLightParam(1, theNo, 1, theVal, theVal2);
        break;
    case 72:
        g_magSystem.getScene()->setLightParam(1, theNo, 2, theVal, theVal2);
        break;
    case 73:
        g_magSystem.getScene()->setLightParam(2, theNo, 0, theVal, theVal2);
        break;
    case 74:
        g_magSystem.getScene()->setLightParam(2, theNo, 2, theVal, theVal2);
        break;
    case 75:
        g_magSystem.getScene()->setLightParam(3, theNo, 1, theVal, theVal2);
        break;
    case 76:
        g_magSystem.getScene()->setLightParam(3, theNo, 0, theVal, theVal2);
        break;
    case 77:
        g_magSystem.getScene()->setLightParam(3, theNo, 2, theVal, theVal2);
        break;
    case 78:
        g_magSystem.getScene()->setLightParam(3, theNo, 5, theVal, theVal2);
        break;
    case 79:
        g_magSystem.getScene()->setLightParam(4, theNo, 1, theVal, theVal2);
        break;
    case 80:
        g_magSystem.getScene()->setLightParam(4, theNo, 2, theVal, theVal2);
        break;
    case 81:
        g_magSystem.getScene()->setLightParam(4, theNo, 3, theVal, theVal2);
        break;
    case 82:
        g_magSystem.getScene()->setLightParam(5, theNo, 0, theVal, theVal2);
        break;
    case 83:
        g_magSystem.getScene()->setLightParam(5, theNo, 2, theVal, theVal2);
        break;
    case 84:
        g_magSystem.getScene()->setLightParam(5, theNo, 4, theVal, theVal2);
        break;
    case 100:
        g_magSystem.getScene()->getLightParam(0, 0, 2, theVal, 0);
        break;
    case 110:
        g_magSystem.getScene()->getLightParam(1, theNo, 1, theVal, 0);
        break;
    case 111:
        g_magSystem.getScene()->getLightParam(1, theNo, 2, theVal, 0);
        break;
    case 120:
        g_magSystem.getScene()->getLightParam(2, theNo, 0, theVal, 0);
        break;
    case 121:
        g_magSystem.getScene()->getLightParam(2, theNo, 2, theVal, 0);
        break;
    case 130:
        g_magSystem.getScene()->getLightParam(3, theNo, 1, theVal, 0);
        break;
    case 131:
        g_magSystem.getScene()->getLightParam(3, theNo, 0, theVal, 0);
        break;
    case 132:
        g_magSystem.getScene()->getLightParam(3, theNo, 2, theVal, 0);
        break;
    case 133:
        g_magSystem.getScene()->getLightParam(3, theNo, 5, theVal, 0);
        break;
    case 140:
        g_magSystem.getScene()->getLightParam(4, theNo, 1, theVal, 0);
        break;
    case 141:
        g_magSystem.getScene()->getLightParam(4, theNo, 2, theVal, 0);
        break;
    case 142:
        g_magSystem.getScene()->getLightParam(4, theNo, 3, theVal, 0);
        break;
    case 150:
        g_magSystem.getScene()->getLightParam(5, theNo, 0, theVal, 0);
        break;
    case 151:
        g_magSystem.getScene()->getLightParam(5, theNo, 2, theVal, 0);
        break;
    case 152:
        g_magSystem.getScene()->getLightParam(5, theNo, 4, theVal, 0);
        break;
    case 160:
        g_magSystem.getScene()->getLightParam(0, 0, 2, theVal, theVal2);
        break;
    case 300:
        g_magSystem.setActorLight(gamGetChrID(&g_gamMan, (unsigned int)theVal), theVal2);
        break;
    case 400:
        gamPushFog(&g_gamMan);
        break;
    case 401:
        gamPopFog(&g_gamMan);
        break;
    case 402: {
        MagScene *scene = &D_006FBD80;
        const MagFogParam *cur = &scene->m_fogBlock.m_cur;
        theVal[0] = cur->m_color[0];
        theVal[1] = cur->m_color[1];
        theVal[2] = cur->m_color[2];
        theVal[3] = cur->m_color[3];
        theVal[4] = cur->m_near;
        theVal[5] = cur->m_min;
        theVal[6] = cur->m_far;
        theVal[7] = cur->m_max;
        break;
    }
    case 403: {
        MagFogParam fog;
        float comp;
        comp = theVal[0];
        fog.m_color[0] = comp;
        comp = theVal[1];
        fog.m_color[1] = comp;
        comp = theVal[2];
        fog.m_color[2] = comp;
        comp = theVal[3];
        fog.m_color[3] = comp;
        comp = theVal[4];
        fog.m_near = comp;
        comp = theVal[5];
        fog.m_min = comp;
        comp = theVal[6];
        fog.m_far = comp;
        comp = theVal[7];
        fog.m_max = comp;
        if (theVal2 == 0) {
            sceneFadeFog(g_magSystem.getScene(), &fog, 0);
        } else {
            TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
            frameFuncCtor(task, 0xC, &fog, theVal2);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, 0, 1);
        }
        break;
    }
    case 404: {
        MagFogParam fog = *curFog(&D_006FBD80);
        fog.m_near = theVal[0];
        fog.m_min = *(float *)theVal2;
        sceneFadeFog(&D_006FBD80, &fog, 0);
        break;
    }
    case 405: {
        MagFogParam fog = *curFog(&D_006FBD80);
        fog.m_far = theVal[0];
        fog.m_max = *(float *)theVal2;
        sceneFadeFog(&D_006FBD80, &fog, 0);
        break;
    }
    case 60: {
        TskAttach *task = (TskAttach *)operator new(sizeof(TskAttach));
        tskAttachCtor(task, (unsigned int)theVal, theVal2, theName);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, 0, 1);
        break;
    }
    case 200:
        if (theVal != 0) {
            D_006FBD80.m_fogOn = 1;
        } else {
            D_006FBD80.m_fogOn = 0;
        }
        break;
    case 201:
        gamCopyLights(&g_gamMan, (unsigned int)theVal, theVal2);
        break;
    case 202:
        gamKeepLights(&g_gamMan, 2);
        break;
    case 203:
        gamRestoreLights(&g_gamMan, 2);
        break;
    case 204:
        gamKeepLights(&g_gamMan, 1);
        break;
    case 205:
        gamRestoreLights(&g_gamMan, 1);
        break;
    case 206:
        gamKeepLights(&g_gamMan, 0);
        break;
    case 207:
        gamRestoreLights(&g_gamMan, 0);
        break;
    case 500: {
        const int *arg = (const int *)theVal;
        g_magSystem.setLightSet(arg[0], arg[1], arg[2], arg[3], arg[4], arg[5], 0);
        break;
    }
    }
    return 0;
}

extern "C" int func_0020660C()
{
    return 0;
}


extern "C" int vmShowLight(int cmd, int show)
{
    switch (cmd) {
    case 0:
        break;
    case 1:
        D_006FBD80.m_map[0].m_model0.m_hide = (show == 0);
        break;
    }
    return 0;
}

extern "C" int func_00206638()
{
    return 0;
}


extern "C" int vmCamera(unsigned int cmd, int targetArg, int modeArg)
{
    float settleTime;
    register int base4 PS2_REG("$4");
    register int base11 PS2_REG("$11");
    int *field;
    int camTask;
    int modeIdx;
    register int camOrMan PS2_REG("$16");
    register int camPtr PS2_REG("$2");
    register int camPosPtr PS2_REG("$2");
    register int camRotPtr PS2_REG("$2");

    switch (cmd) {
    case 0x1:
        camPtr = (int)&g_magSystem.m_scene;
        camPtr += offsetof(MagScene, m_camera);
        ((DogEntityEx *)camPtr)->m_pos.m_x = (float) ((SnVec3 *)targetArg)->m_x;
        ((DogEntityEx *)camPtr)->m_pos.m_y = (float) ((SnVec3 *)targetArg)->m_y;
        ((DogEntityEx *)camPtr)->m_pos.m_z = (float) ((SnVec3 *)targetArg)->m_z;
        ((DogEntityEx *)camPtr)->m_dirty = 1;
        break;
    case 0x2:
        camOrMan = (int)&g_magSystem.m_scene;
        camOrMan += offsetof(MagScene, m_camera);
        ((DogEntityEx *)camOrMan)->m_rot.m_x = (float) ((SnVec3 *)targetArg)->m_x;
        ((DogEntityEx *)camOrMan)->m_rot.m_y = (float) ((SnVec3 *)targetArg)->m_y;
        ((DogEntityEx *)camOrMan)->m_rot.m_z = (float) ((SnVec3 *)targetArg)->m_z;
        ((DogEntityEx *)camOrMan)->normalizeRot();
        ((DogEntityEx *)camOrMan)->m_dirty = 1;
        break;
    case 0x3:
        camPosPtr = (int)&g_magSystem.m_scene;
        camPosPtr += offsetof(MagScene, m_camera);
        ((SnVec3 *)targetArg)->m_x = (float) ((DogEntityEx *)camPosPtr)->m_pos.m_x;
        ((SnVec3 *)targetArg)->m_y = (float) ((DogEntityEx *)camPosPtr)->m_pos.m_y;
        ((SnVec3 *)targetArg)->m_z = (float) ((DogEntityEx *)camPosPtr)->m_pos.m_z;
        break;
    case 0x4:
        camRotPtr = (int)&g_magSystem.m_scene;
        camRotPtr += offsetof(MagScene, m_camera);
        ((SnVec3 *)targetArg)->m_x = (float) ((DogEntityEx *)camRotPtr)->m_rot.m_x;
        ((SnVec3 *)targetArg)->m_y = (float) ((DogEntityEx *)camRotPtr)->m_rot.m_y;
        ((SnVec3 *)targetArg)->m_z = (float) ((DogEntityEx *)camRotPtr)->m_rot.m_z;
        break;
    case 0x5:
        base4 = (int)&g_magSystem.m_scene;
        ((MagScene *)base4)->getCamera()->setFovScale(((SnVec3 *)targetArg)->m_x);
        break;
    case 0x6:
        base4 = (int)&g_magSystem.m_scene;
        ((SnVec3 *)targetArg)->m_x = ((MagScene *)base4)->getCamera()->getFovScale();
        break;
    case 0x7:
        if (!(g_gamMan.m_sysFlg & 0x20000)) {
            settleTime = (float)(unsigned int)targetArg;
            base4 = (int)&g_magSystem;
            camPathSettle(((MagSystem *)base4)->getScene(), settleTime);
        }
        break;
    case 0x8:
        camOrMan = (int)&g_gamMan;
        ((GamMan *)camOrMan)->m_cameraTarget = gamGetChrID((GamMan *)camOrMan, (unsigned int) targetArg);
        break;
    case 0xA:
        modeIdx = 0;
        gamSetCameraMode(&g_gamMan, targetArg, modeIdx, 0);
        break;
    case 0xB:
        modeIdx = modeArg & 0xFFFF;
        gamSetCameraMode(&g_gamMan, targetArg, modeIdx, 0);
        break;
    case 0x14:
        gamPushCamera(&g_gamMan);
        break;
    case 0x15:
        gamPopCamera(&g_gamMan);
        break;
    case 0x32:
        camTask = (int)operator new(0xC0);
        cameraTaskInit((TskCamera *)camTask, modeArg, (void *)targetArg);
        base11 = (int)&g_gamMan;
        base11 += offsetof(GamMan, m_camTaskID);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)camTask, 0, (int *)base11, 0x11);
        break;
    case 0x33:
        camPtr = (int)&g_gamMan;
        field = &((GamMan *)camPtr)->m_camTaskID;
        if (taskIsAlive(&g_gamTaskMan, *field) != 0) {
            taskKill(&g_gamTaskMan, *field);
            *field = -1;
        }
        break;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00206944()
{
    return 0;
}


struct GamScriptBlock;
extern "C" void gamPauseTasks(GamMan *, int);
extern "C" void func_001C98B8(GamMan *);
extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" void gamSndFadeOutKept(GamSndMan *, int);
extern "C" void gamTakeItem(GamMan *, unsigned short, int);
extern "C" void gamSetSystemMessage(GamMan *, int);
extern "C" void gamSetScriptBlock(GamMan *, int, GamScriptBlock *);
extern "C" void requestFadeIn(MagScene *, int, int, int);
extern "C" void gamPlacePlayer(GamMan *);
extern "C" void trgCallAtPc(GamTrgMan *);
extern "C" void pcPlayLastMotion(GamTrgMan *);
extern "C" int taskIsAlive(GamTaskMan *, int);
extern "C" void taskKill(GamTaskMan *, int);
extern "C" void sysFuncCtor(TskSysFunc *, int, int, int);
extern "C" int gamStoreItem(GamMan *, unsigned short, int);
extern "C" void gamFindGunItem(GamMan *, unsigned short, int);
extern "C" int gamCountItem(GamMan *, unsigned short, int);
extern "C" void gamEquipItem(GamMan *, unsigned short);
extern "C" int scenePlayStart(const char *, int *, int);
extern "C" void scenePlayStartCamera(const char *);
extern "C" void gamPlaceDogByPc(GamMan *);
extern "C" void sceneOpenKeyHole(MagScene *, const char *);
extern "C" void sceneSetKeyHoleZoom(MagScene *, float, int);
extern "C" void sceneCloseKeyHole(MagScene *);
extern int D_007B2048[];

// Accessors: the game works these addresses out from the GamMan each time.
static inline int *seqEvtTaskID(GamMan *game) { return &game->m_seqEvtTaskID; }
static inline int *sysTaskID(GamMan *game) { return &game->m_sysTaskID; }
static inline void setPCPosAMJ(GamMan *game, const float *pos) { vu0CopyVector(game->m_pcPosAMJ, pos); }
// Script command to the system: change map (1-9, 22), items (10-13, 60-68),
// the script hooks (50-53), scenes (70-72), vibration (90), the frame effects.
extern "C" int vmSystem(unsigned int theCmd, int theArg1, int theArg2, int theArg3)
{
    int param[16];
    int fade[4];

    switch (theCmd) {
    case 0:
        break;
    case 1:
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        gamPauseTasks(&g_gamMan, 1);
        sceneRequestMenu(g_magSystem.getScene(), 0x10000, 0);
        break;
    case 2:
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        func_001C98B8(&g_gamMan);
        gamPauseTasks(&g_gamMan, 2);
        sceneRequestMenu(g_magSystem.getScene(), 0x10001, 0);
        break;
    case 3:
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        gamPauseTasks(&g_gamMan, 1);
        sceneRequestMenu(g_magSystem.getScene(), 0x10003, 0);
        break;
    case 4:
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        sceneRequestMenu(g_magSystem.getScene(), 0x10004, 0);
        break;
    case 5:
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        gamPauseTasks(&g_gamMan, 1);
        sceneRequestMenu(g_magSystem.getScene(), 0x10002, 0);
        break;
    case 6:
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        sceneRequestMenu(g_magSystem.getScene(), 0x10006, 0);
        break;
    case 7:
        if (!(theArg1 > 0x20000 && theArg1 < 0x800000)) return 0;
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        gamSndFadeOutKept(g_gamMan.getGamSnd(), 0);
        sceneRequestMenu(g_magSystem.getScene(), theArg1, 0);
        break;
    case 9:
        if (g_gamMan.gamIsMenuOpen()) return 0;
        gamControlOff(&g_gamMan, 0x100000);
        g_gamMan.m_sysFlg |= 0x400;
        sceneRequestMenu(g_magSystem.getScene(), theArg1, 0);
        break;
    case 10:
        gamAddItem(&g_gamMan, (unsigned short)theArg1, 0);
        break;
    case 12:
        return gamHasItem(&g_gamMan, (unsigned short)theArg1, 0);
    case 11:
        gamTakeItem(&g_gamMan, theArg1, 1);
        break;
    case 13:
        gamTakeItem(&g_gamMan, theArg1, 0);
        break;
    case 14:
        return g_gamMan.gamIsMenuOpen() != 0;
    case 15:
        if (g_gamSysWork->m_bootMode != 0) return g_gamSysWork->m_bootMode;
        return g_magSystem.m_scene.m_menu_no;
    case 16: {
        unsigned short uid = theArg1;
        gamAddItem(&g_gamMan, uid, 0);
        param[0] = uid;
        gamSetSystemMessage(&g_gamMan, g_magSystem.getScene()->openSystemMessage(0x11, param, 1));
        break;
    }
    case 17:
        gamAddItem(&g_gamMan, (unsigned short)theArg1, theArg2);
        break;
    case 19:
        gamTakeItemEverywhere(&g_gamMan, (unsigned short)theArg1);
        break;
    case 18: {
        fade[0] = theArg1;
        fade[1] = theArg2;
        fade[2] = theArg3;
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        frameFuncCtor(task, 0x13, fade, 0);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, seqEvtTaskID(&g_gamMan), 0x11);
        break;
    }
    case 20:
        gamSetScriptBlock(&g_gamMan, theArg1, (GamScriptBlock *)theArg2);
        break;
    case 21:
        g_gamMan.m_emyParam = theArg1;
        break;
    case 8:
    case 22:
        requestFadeIn(g_magSystem.getScene(), 0, 7, 0);
        sceneRequestMenu(g_magSystem.getScene(), 0x10005, 0);
        break;
    case 25:
        return gamHasItem(&g_gamMan, (unsigned short)theArg1, 1);
    case 30:
        D_007B2048[theArg1] = theArg2;
        break;
    case 31:
        gamPlacePlayer(&g_gamMan);
        break;
    case 33:
        trgCallAtPc(g_gamMan.getTrgMan());
        break;
    case 34: {
        if (wrdGetRoom(&g_wrdSrv, theArg1)) {
            if (!g_gamMan.chkSysFlg2(0x2000)) {
                if (g_gamMan.chkSysFlg2(0x4000)) {
                    g_gamMan.unsetSysFlg2(0x4000);
                } else {
                    int *taskID = sysTaskID(&g_gamMan);
                    if (taskIsAlive(&g_gamTaskMan, *taskID)) {
                        taskKill(&g_gamTaskMan, *taskID);
                        *taskID = -1;
                    }
                }
            }
        }
        TskSysFunc *task = (TskSysFunc *)operator new(sizeof(TskSysFunc));
        sysFuncCtor(task, 1, 0, theArg1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, sysTaskID(&g_gamMan), 0x11);
        break;
    }
    case 41:
        pcPlayLastMotion(g_gamMan.getTrgMan());
        break;
    case 42: {
        int mot = g_gamMan.m_pcLastMot;
        if (mot == sceneGetMotionNo(g_magSystem.getScene(), g_gamMan.getPcChrNo())) return 0xCCCCCCCC;
        gamControlOn(&g_gamMan, 4);
        break;
    }
    case 50:
        g_gamMan.m_callBackMenu[1] = theArg1;
        g_gamMan.m_callBackMenu[0] = theArg2;
        break;
    case 51:
        g_gamMan.m_callBackSeqEvt[1] = theArg1;
        g_gamMan.m_callBackSeqEvt[0] = theArg2;
        break;
    case 52:
        g_gamMan.m_jumpAreaAct[1] = theArg1;
        g_gamMan.m_jumpAreaAct[0] = theArg2;
        break;
    case 53:
        g_gamMan.m_callBackEhon[1] = theArg1;
        g_gamMan.m_callBackEhon[0] = theArg2;
        g_gamSysWork->m_ehonItem = theArg3;
        break;
    case 60:
        return gamCanTakeItem(&g_gamMan, 0, theArg1);
    case 62:
        return gamStoreItem(&g_gamMan, theArg1, theArg2);
    case 61:
        return gamStoreItem(&g_gamMan, theArg1, 0);
    case 63:
        return gamTakeFromStore(&g_gamMan, theArg1, 1);
    case 64:
        return gamTakeFromStore(&g_gamMan, theArg1, 0);
    case 65:
        gamFindGunItem(&g_gamMan, theArg1, theArg2);
        break;
    case 66:
        return gamCountItem(&g_gamMan, theArg1, 1);
    case 67:
        gamEquipItem(&g_gamMan, 0xA00);
        break;
    case 68:
        gamEquipItem(&g_gamMan, g_gamMan.getPcEquipItem());
        break;
    case 70:
        return scenePlayStart((const char *)theArg1, (int *)theArg2, 1);
    case 71:
        scenePlayStart((const char *)theArg1, (int *)theArg2, 0);
        break;
    case 72:
        scenePlayStartCamera((const char *)theArg1);
        break;
    case 80:
        gamQuery(&g_gamMan, theArg1, (void *)theArg2);
        break;
    case 90:
        if ((unsigned int)theArg1 <= 60) g_magSystem.vibrate(theArg1);
        else g_magSystem.vibrate(15);
        break;
    case 101: {
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        frameFuncCtor(task, 7, (void *)theArg1, 0);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, seqEvtTaskID(&g_gamMan), 0x11);
        break;
    }
    case 102:
        gamPlaceDogByPc(&g_gamMan);
        break;
    case 103:
        setPCPosAMJ(&g_gamMan, (const float *)theArg1);
        break;
    case 200:
        sceneOpenKeyHole(g_magSystem.getScene(), (const char *)theArg1);
        break;
    case 201:
        sceneSetKeyHoleZoom(g_magSystem.getScene(), *(float *)theArg1, theArg2);
        break;
    case 202:
        sceneCloseKeyHole(g_magSystem.getScene());
        break;
    case 300: {
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        frameFuncCtor(task, 0xF, (void *)theArg1, 0x1E);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, seqEvtTaskID(&g_gamMan), 0x11);
        break;
    }
    case 301: {
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        frameFuncCtor(task, 0x10, 0, 0x1E);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, seqEvtTaskID(&g_gamMan), 0x11);
        break;
    }
    case 32:
    case 40:
    case 302:
        break;
    case 999: {
        int *taskID = seqEvtTaskID(&g_gamMan);
        if (taskIsAlive(&g_gamTaskMan, *taskID)) {
            taskKill(&g_gamTaskMan, *taskID);
            *taskID = -1;
        }
        break;
    }
    }
    return 0;
}

static inline unsigned short loadingPadBit(unsigned short bits, int bit) { return (bits >> bit) & 1; }
extern "C" unsigned int vmPad(unsigned int cmd, int mask, int *outAxes)
{
    float x, y;
    MagSystem *sys = &g_magSystem;
    MagSystemPad *ref = &sys->m_pad_ref[0];
    ref->m_pad->getStick(&x, &y);
    BedPad *pad = ref->m_pad;
    int state = pad->m_dpadRepeat;
    switch (cmd) {
    case 0: return (pad->m_press >> 0) & 1;
    case 1: return (pad->m_press >> 1) & 1;
    case 2: return (pad->m_press >> 2) & 1;
    case 3: return (pad->m_press >> 3) & 1;
    case 8: return (pad->m_press >> 8) & 1;
    case 9: return (pad->m_press >> 9) & 1;
    case 10: return (pad->m_press >> 10) & 1;
    case 11: return (pad->m_press >> 11) & 1;
    case 12: return (pad->m_press >> 12) & 1;
    case 13: return (pad->m_press >> 14) & 1;
    case 14: return (pad->m_press >> 13) & 1;
    case 15: return (pad->m_press >> 15) & 1;
    case 16: return (pad->m_repeat >> 0) & 1;
    case 17: return (pad->m_repeat >> 1) & 1;
    case 18: return (pad->m_repeat >> 2) & 1;
    case 19: return (pad->m_repeat >> 3) & 1;
    case 24: return (pad->m_repeat >> 8) & 1;
    case 25: return (pad->m_repeat >> 9) & 1;
    case 26: return (pad->m_repeat >> 10) & 1;
    case 27: return (pad->m_repeat >> 11) & 1;
    case 28: return (pad->m_repeat >> 12) & 1;
    case 29: return (pad->m_repeat >> 14) & 1;
    case 30: return (pad->m_repeat >> 13) & 1;
    case 31: return (pad->m_repeat >> 15) & 1;
    case 4: return x < -0.5f;
    case 5: return y > 0.5f;
    case 6: return x > 0.5f;
    case 7: return y < -0.5f;
    case 20: return (state >> 4) & 1;
    case 21: return (state >> 5) & 1;
    case 22: return (state >> 6) & 1;
    case 23: return (state >> 7) & 1;
    case 64: return (pad->m_press & mask) == mask;
    case 65: return (pad->m_trigger & mask) == mask;
    case 66: {
        unsigned short press = pad->m_press;
        unsigned int bits;
        if (loadingPadBit(press, 0) || loadingPadBit(bits = press, 1) || loadingPadBit(bits, 2) || loadingPadBit(bits, 3) || loadingPadBit(bits, 4) || loadingPadBit(bits, 5) || loadingPadBit(bits, 6) || loadingPadBit(bits, 7) || loadingPadBit(bits, 8) || loadingPadBit(bits, 9) || loadingPadBit(bits, 10) || loadingPadBit(bits, 11) || loadingPadBit(bits, 12) || loadingPadBit(bits, 14) || loadingPadBit(bits, 13) || loadingPadBit(bits, 15)) {
            return 1;
        }
        return 0;
    }
    case 128:
        if (mask == 0) {
            if (outAxes != 0) {
                register float scale PS2_REG("$f2") = 128.0f;
                outAxes[0] = (int)(x * scale);
                outAxes[1] = (int)(y * scale);
            }
        } else {
            outAxes[0] = (int)pad->getRightX() << 7;
            outAxes[1] = (int)ref->m_pad->getRightY() << 7;
        }
        if (outAxes[0] || outAxes[1]) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
    return 0;
}

extern "C" float atan2f(float, float);
extern "C" float fmodf(float, float);
extern "C" int rand();

// A vector for the VU0 library calls, made from a script's three floats.
struct ALIGNED(8) ScrVec {
    float x;
    float y;
    float z;
    float w;
};

static inline ScrVec randScrVec()
{
    ScrVec vec;
    vec.x = (float)rand() - 1073741760.0f;
    vec.y = (float)rand() - 1073741760.0f;
    vec.z = (float)rand() - 1073741760.0f;
    vec.w = 0.0f;
    return vec;
}

// Script command: arithmetic on floats and vectors (theCmd picks which).
// theOut is where the result goes, or the angle of the sine and cosine.
extern "C" int vmMath(unsigned int theCmd, int theOut, int theA, int theB, int theC)
{
    switch (theCmd) {
    case 0:
        break;
    case 1:
        *(float *)theA = sinf(*(float *)&theOut * 3.1415926535897932384626433832795 / 180.0);
        break;
    case 2:
        *(float *)theA = cosf(*(float *)&theOut * 3.1415926535897932384626433832795 / 180.0);
        break;
    case 3:
        *(float *)theA = sinf(*(float *)&theOut);
        break;
    case 4:
        *(float *)theA = cosf(*(float *)&theOut);
        break;
    case 5:
        *(float *)theOut = atan2f(*(float *)theA, *(float *)theB);
        break;
    case 10:
        *(float *)theOut = *(float *)theA + *(float *)theB;
        break;
    case 11:
        *(float *)theOut = *(float *)theA - *(float *)theB;
        break;
    case 12:
        *(float *)theOut = *(float *)theA / *(float *)theB;
        break;
    case 13:
        *(float *)theOut = *(float *)theA * *(float *)theB;
        break;
    case 20:
        *(int *)theOut = (int)*(float *)theA;
        break;
    case 21:
        *(float *)theOut = (float)*(int *)theA;
        break;
    case 30:
        *(float *)theOut = sqrtf(*(float *)theA + *(float *)theB);
        break;
    case 50: {
        const float *srcA = (const float *)theA;
        const float *srcB = (const float *)theB;
        float *out = (float *)theOut;
        ScrVec vecOut;
        float angle = *(float *)theC;
        vecOut.x = cosf(angle) * srcB[0] + sinf(angle) * srcB[2] + srcA[0];
        vecOut.y = srcB[1] + srcA[1];
        vecOut.z = -sinf(angle) * srcB[0] + cosf(angle) * srcB[2] + srcA[2];
        out[0] = vecOut.x;
        out[1] = vecOut.y;
        out[2] = vecOut.z;
        break;
    }
    case 51: {
        const float *srcA = (const float *)theA;
        const float *srcB = (const float *)theB;
        float *out = (float *)theOut;
        ScrVec unused;
        ScrVec vecOut;
        ScrVec vecA = { srcA[0], srcA[1], srcA[2], 0.0f };
        ScrVec vecB = { srcB[0], srcB[1], srcB[2], 0.0f };
        sceVu0AddVector(&vecOut.x, &vecA.x, &vecB.x);
        out[0] = vecOut.x;
        out[1] = vecOut.y;
        out[2] = vecOut.z;
        out[3] = vecOut.w;
        break;
    }
    case 52: {
        const float *srcA = (const float *)theA;
        const float *srcB = (const float *)theB;
        float *out = (float *)theOut;
        ScrVec vecOut;
        ScrVec vecA = { srcA[0], srcA[1], srcA[2], 0.0f };
        ScrVec vecB = { srcB[0], srcB[1], srcB[2], 0.0f };
        sceVu0SubVector(&vecOut.x, &vecA.x, &vecB.x);
        out[0] = vecOut.x;
        out[1] = vecOut.y;
        out[2] = vecOut.z;
        out[3] = vecOut.w;
        break;
    }
    case 53: {
        const float *srcA = (const float *)theA;
        float *out = (float *)theOut;
        ScrVec vecOut;
        ScrVec vecA = { srcA[0], srcA[1], srcA[2], 0.0f };
        sceVu0Normalize(&vecOut.x, &vecA.x);
        out[0] = vecOut.x;
        out[1] = vecOut.y;
        out[2] = vecOut.z;
        out[3] = vecOut.w;
        break;
    }
    case 54: {
        const float *vec = (const float *)theOut;
        const float *srcA = (const float *)theA;
        ScrVec vecA = { vec[0], vec[1], vec[2], 0.0f };
        ScrVec vecB = { srcA[0], srcA[1], srcA[2], 0.0f };
        *(float *)theOut = sceVu0InnerProduct(&vecA.x, &vecB.x);
        break;
    }
    case 55: {
        const float *srcA = (const float *)theA;
        const float *srcB = (const float *)theB;
        float *out = (float *)theOut;
        ScrVec vecOut;
        ScrVec vecA = { srcA[0], srcA[1], srcA[2], 0.0f };
        ScrVec vecB = { srcB[0], srcB[1], srcB[2], 0.0f };
        sceVu0OuterProduct(&vecOut.x, &vecA.x, &vecB.x);
        out[0] = vecOut.x;
        out[1] = vecOut.y;
        out[2] = vecOut.z;
        out[3] = vecOut.w;
        break;
    }
    case 56: {
        const float *srcA = (const float *)theA;
        float *out = (float *)theOut;
        *out = sqrtf(srcA[0] * srcA[0] + srcA[1] * srcA[1] + srcA[2] * srcA[2]);
        break;
    }
    case 57: {
        const float *srcA = (const float *)theA;
        float *out = (float *)theOut;
        ScrVec vecOut;
        ScrVec vecA = { srcA[0], srcA[1], srcA[2], 0.0f };
        sceVu0ScaleVectorXYZ(&vecOut.x, &vecA.x, *(float *)theB);
        out[0] = vecOut.x;
        out[1] = vecOut.y;
        out[2] = vecOut.z;
        out[3] = vecOut.w;
        break;
    }
    case 58: {
        const float *srcA = (const float *)theA;
        float *out = (float *)theOut;
        out[0] = srcA[0];
        out[1] = srcA[1];
        out[2] = srcA[2];
        out[3] = srcA[3];
        break;
    }
    case 59: {
        const float *srcA = (const float *)theA;
        const float *srcB = (const float *)theB;
        const float *srcC = (const float *)theC;
        float *out = (float *)theOut;
        out[0] = srcA[0];
        out[1] = srcB[0];
        out[2] = srcC[0];
        out[3] = 0.0f;
        break;
    }
    case 60: {
        float *out = (float *)theOut;
        *out = fmodf(*(float *)theA, 6.2831852f);
        break;
    }
    case 61: {
        float *out = (float *)theOut;
        ScrVec vecOut = randScrVec();
        sceVu0Normalize(&vecOut.x, &vecOut.x);
        out[0] = vecOut.x;
        out[1] = vecOut.y;
        out[2] = vecOut.z;
        out[3] = vecOut.w;
        break;
    }
    }
    return 0;
}

extern "C" int vmFlags(unsigned int cmd, unsigned int flagVal, int costume2)
{
    struct { unsigned int sp0; } stack;
    register GamMan *base4 PS2_REG("$4");
    register GamMan *base3 PS2_REG("$3");
    register GamMan *base2 PS2_REG("$2");
    register unsigned int mask4 PS2_REG("$4");
    int wordSetPtr;
    int wordClrPtr;
    register int sysFlags PS2_REG("$2");
    int foundOid;
    ObjStat *statObj;

    stack.sp0 = flagVal;
    switch (cmd) {
    case 1:
        gamControlOn(&g_gamMan, stack.sp0);
        break;
    case 2:
        gamControlOff(&g_gamMan, stack.sp0);
        if (stack.sp0 == 0x100000) {
            return 0xCCCCCCCD;
        }
        break;
    case 4:
        gamSetDog(&g_gamMan, stack.sp0);
        break;
    case 5:
        gamSetMurder(&g_gamMan, stack.sp0);
        break;
    case 3:
    case 6:
        gamSetPc(&g_gamMan, stack.sp0);
        break;
    case 7:
        wordSetPtr = ((stack.sp0 >> 5) * sizeof(g_magGameBits->m_words[0])) + (int)g_magGameBits->m_words;
        (*(int *)wordSetPtr) |= 1 << (stack.sp0 & 0x1F);
        break;
    case 8:
        wordClrPtr = ((stack.sp0 >> 5) * sizeof(g_magGameBits->m_words[0])) + (int)g_magGameBits->m_words;
        (*(int *)wordClrPtr) &= ~(1 << (stack.sp0 & 0x1F));
        break;
    case 9:
        g_gamSysWork->m_unk174 = stack.sp0;
        gamSet(&g_gamMan, 0x1B, &stack);
        break;
    case 10:
        sysFlags = g_gamMan.m_sysFlg;
        return (sysFlags & stack.sp0) != 0;
    case 11:
        return g_gamMan.m_chapter;
    case 12:
        base2 = &g_gamMan;
        mask4 = stack.sp0;
        base2->m_sysFlg2 = (int) (base2->m_sysFlg2 | mask4);
        break;
    case 13:
        base4 = &g_gamMan;
        base4->m_sysFlg2 = (int) (base4->m_sysFlg2 & ~stack.sp0);
        break;
    case 14:
        sysFlags = (int)g_gamMan.m_sysFlg2;
        return (sysFlags & stack.sp0) != 0;
    case 20:
        gamSetPcType(&g_gamMan, stack.sp0);
        break;
    case 21:
        base3 = &g_gamMan;
        base3->m_pcCostume = stack.sp0;
        base3->m_pcCostume2 = costume2;
        base3->m_sysFlg2 = (int) (base3->m_sysFlg2 | 0x10000000);
        break;
    case 30:
        foundOid = 0;
        statObj = g_gamMan.m_pc;
        goto block_21;
    case 31:
        foundOid = 0;
        statObj = g_gamMan.m_dog;
block_21:
        if (statObj != 0) {
            foundOid = statObj->m_oid;
        }
        return foundOid;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00208394()
{
    return 0;
}



extern "C" int vmTrigger(unsigned int cmd, GamTrgElem *trgArg, unsigned int trgFlags)
{
    register GamMan *gamMan PS2_REG("$4");

    switch (cmd) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5: {
        int flg = trgArg->m_flg | 0x3000000;
        trgArg->m_flg = flg;
        if (flg & 0x103) {
            if (trgArg->m_minX > trgArg->m_maxX) {
                float swapCoord = trgArg->m_minX;
                trgArg->m_minX = trgArg->m_maxX;
                trgArg->m_maxX = swapCoord;
            }
            if (trgArg->m_minZ > trgArg->m_maxZ) {
                float swapCoord = trgArg->m_minZ;
                trgArg->m_minZ = trgArg->m_maxZ;
                trgArg->m_maxZ = swapCoord;
            }
        }
        switch (cmd) {
        case 1:
            gamMan = &g_gamMan;
            trgRegister((GamTrgMan *)gamMan->m_trg, trgArg, 0, -1);
            break;
        case 2:
            gamMan = &g_gamMan;
            trgRegister((GamTrgMan *)gamMan->m_trg, trgArg, 1, -1);
            break;
        case 3:
            gamMan = &g_gamMan;
            trgRegister((GamTrgMan *)gamMan->m_trg, trgArg, 1, 0);
            break;
        case 4:
            gamMan = &g_gamMan;
            trgRegister((GamTrgMan *)gamMan->m_trg, trgArg, 1, 1);
            break;
        case 5:
            gamMan = &g_gamMan;
            trgRegister((GamTrgMan *)gamMan->m_trg, trgArg, 1, 2);
            break;
        }
        break;
    }
    case 10:
        gamMan = &g_gamMan;
        trgRestart((GamTrgMan *)gamMan->m_trg);
        break;
    case 11:
        gamMan = &g_gamMan;
        trgStopAll((GamTrgMan *)gamMan->m_trg);
        break;
    case 30:
        gamMan = &g_gamMan;
        trgAddFlag((GamTrgMan *)gamMan->m_trg, (int)trgArg, trgFlags);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int func_00208508()
{
    return 0;
}


extern "C" int func_00208510()
{
    return 0;
}


extern "C" int vmDialog(unsigned int cmd, int dlgArg0, int dlgArg1, int dlgArg2, int dlgArg3)
{
    register int base11 PS2_REG("$11");

    switch (cmd) {
    case 1: {
        int params[4];
        int dlgTask;
        params[0] = dlgArg0;
        params[1] = dlgArg1;
        params[2] = dlgArg2;
        params[3] = dlgArg3;
        dlgTask = (int)operator new(0x80);
        frameFuncCtor((TskFrameFunc *)dlgTask, 8, (void *)((int)params), 0);
        base11 = (int)&g_gamMan;
        base11 += 0x222AC;
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)dlgTask, 0, (int *)base11, 0x11);
        break;
    }
    case 2: {
        int params[4];
        int dlgTask;
        params[0] = dlgArg0;
        params[1] = dlgArg1;
        params[2] = dlgArg2;
        params[3] = dlgArg3;
        dlgTask = (int)operator new(0x80);
        frameFuncCtor((TskFrameFunc *)dlgTask, 8, (void *)((int)params), 0);
        base11 = (int)&g_gamMan;
        base11 += 0x222A4;
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)dlgTask, 0, (int *)base11, 0x11);
        break;
    }
    case 0:
    case 3:
    case 4:
    case 5:
    default:
        break;
    }
    return 0;
}

void printFreeMem();                    // unk/TskCamera.cpp
extern "C" int vmLoad(unsigned int cmd, unsigned int loadId, unsigned int loadArg1, unsigned int loadArg2, unsigned int loadArg3, unsigned int loadArg4)
{
    printFreeMem();
    switch (cmd) {
    case 2:
        func_001CA0D4(&g_gamMan, loadId, 2);
        break;
    case 3:
        gamLoadChara(&g_gamMan, loadId, loadArg1, 0xFFFF, 0, -1, 1);
        break;
    case 4: {
        GamMan *man = &g_gamMan;
        unsigned int uid = loadId & 0xFFFF;
        unsigned short oid;
        unqGetValue(man->getUnqMan(), uid, 0xF, &oid);
        if (oid != 0xFFFF) {
            gamLoadChara(man, oid, loadArg1, uid, 0, -1, 1);
        } else {
            gamMakeObject(man, -1, loadArg1, uid, 0, 0);
        }
        break;
    }
    case 5: {
        GamMan *man = &g_gamMan;
        unsigned int uid = loadId & 0xFFFF;
        unsigned short oid;
        unqGetValue(man->getUnqMan(), uid, 0xF, &oid);
        if (oid != 0xFFFF) {
            gamLoadChara(man, oid, loadArg1, uid, loadArg2, -1, 1);
        } else {
            gamMakeObject(man, -1, loadArg1, uid, loadArg2, 0);
        }
        break;
    }
    case 6: {
        GamMan *man = &g_gamMan;
        unsigned int uid = loadId & 0xFFFF;
        unsigned short oid;
        unqGetValue(man->getUnqMan(), uid, 0xF, &oid);
        if (oid != 0xFFFF) {
            gamLoadChara(man, oid, loadArg1, uid, loadArg3, loadArg2, 1);
        } else {
            gamMakeObject(man, -1, loadArg1, uid, loadArg3, loadArg2);
        }
        break;
    }
    case 7: {
        GamMan *man = &g_gamMan;
        unsigned int uid = loadId & 0xFFFF;
        unsigned short oid;
        unqGetValue(man->getUnqMan(), uid, 0xF, &oid);
        if (loadArg2 != 0xFFFF) {
            gamLoadChara(man, oid, loadArg1, uid, loadArg4, loadArg3, 1);
        } else {
            gamMakeObject(man, -1, loadArg1, uid, loadArg4, loadArg3);
        }
        break;
    }
    case 8: {
        GamMan *man = &g_gamMan;
        unsigned int uid = loadId & 0xFFFF;
        unsigned short oid;
        SysNowLoadSpawnArgs *args = (SysNowLoadSpawnArgs *)loadArg4;
        unqGetValue(man->getUnqMan(), uid, 0xF, &oid);
        gamMakeEnemyGroup(man, oid, loadArg1, args->m_args[0], args->m_args[1], args->m_args[2], args->m_args[3], args->m_args[4], (float)args->m_rotY, args->m_unk18, uid, (const float *)loadArg3, args->m_blockSlot);
        break;
    }
    case 9:
        gamLoadCharaByName(&g_gamMan, loadId, (const char *)loadArg1, -1, loadArg2, 0xFFFF, loadArg3, -1);
        break;
    case 10:
        func_001CA0D4(&g_gamMan, loadId, 3);
        break;
    case 12:
        gamLoadMap(&g_gamMan, (const char *)loadId, loadArg1, 2);
        break;
    case 13:
        gamLoadMap(&g_gamMan, (const char *)loadId, loadArg1, 3);
        break;
    case 14:
        gamChangeModel(&g_gamMan, loadId & 0xFFFF, loadArg1, loadArg2, 1);
        break;
    case 15:
        gamChangeModel(&g_gamMan, loadId & 0xFFFF, 0, loadArg1, 1);
        break;
    case 20:
        gamLoadPcMotion(&g_gamMan, loadId);
        break;
    case 35:
        gamLoadCharaByName(&g_gamMan, loadArg4, (const char *)loadId, 9, loadArg2, loadArg1, 0, -1);
        break;
    case 36: {
        GamMan *man = &g_gamMan;
        unsigned int uid = loadArg1 & 0xFFFF;
        unsigned short oid;
        unqGetValue(man->getUnqMan(), uid, 0xF, &oid);
        gamLoadChara(man, oid, loadArg2, uid, loadArg3, g_gamSysWork->m_unkB8, 1);
        break;
    }
    case 50:
        gamLoadChara(&g_gamMan, loadId, loadArg1, loadArg2, 0, -1, 1);
        break;
    case 100: {
        GamMan *man = &g_gamMan;
        if (taskIsAlive(&g_gamTaskMan, man->m_bgLoadTaskID) == 0) {
            func_001CD7C0(man, loadId);
        }
        break;
    }
    case 200: {
        GamMan *man = &g_gamMan;
        unsigned int oid = gamLoadCharaByName(man, loadId, (const char *)loadArg1, loadId >> 10, 0, 0xFFFF, loadArg2, -1);
        g_gamSysWork->m_loadedOid = oid;
        if (loadArg3 != 0) {
            gamSetRotY(man, oid, *(float *)loadArg3);
        }
        break;
    }
    case 0:
    case 204:
    default:
        return 0;
    }
    return 0;
}

extern "C" int vmUnload(unsigned int cmd, int targetId)
{
    switch (cmd) {
    case 0:
        break;
    case 1:
        gamDropMap(&g_gamMan, 2);
        break;
    case 2:
        gamDropMap(&g_gamMan, 3);
        break;
    case 3:
        gamRemoveObject(&g_gamMan, targetId);
        break;
    case 10:
        gamDropMap(&g_gamMan, 0);
        break;
    case 20:
        gamUnloadPcMotion(&g_gamMan, targetId);
        break;
    case 30:
        break;
    }
    return 0;
}

extern "C" void gamRequestJump(GamMan *, int, int, int, int, int);

// The change of area a frame task is asked to make (frameFuncCtor, kind 11).
struct ScrJumpArg {
    int m_area;                         // +0x00
    int m_act;                          // +0x04
    int m_mapNo;                        // +0x08
    int m_placement;                        // +0x0C
};

// Script command: change the area (theCmd picks how).
extern "C" int vmAreaTransition(unsigned int theCmd, int theArg, int theArg2)
{
    unsigned int *act;
    switch (theCmd) {
    case 0:
        break;
    case 1: {
        if (g_gamMan.chkSysFlg(0x800) && taskIsAlive(&g_gamTaskMan, g_gamMan.m_bgLoadTaskID) != 0) {
            return 0xCCCCCCCC;
        }
        GamMan *man = &g_gamMan;
        act = man->m_jumpAreaAct;
        if (act[1] != 0) {
            ScrJumpArg arg;
            arg.m_area = act[0];
            arg.m_act = act[1];
            arg.m_mapNo = theArg;
            arg.m_placement = 0xCCCCCCCC;
            TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
            frameFuncCtor(task, 0xB, &arg, 0);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, 0, 1);
        } else {
            gamRequestJump(man, 2, theArg, 0, -1, 0xCCCCCCCC);
        }
        break;
    }
    case 2: {
        if (g_gamMan.chkSysFlg(0x800) && taskIsAlive(&g_gamTaskMan, g_gamMan.m_bgLoadTaskID) != 0) {
            return 0xCCCCCCCC;
        }
        GamMan *man = &g_gamMan;
        act = man->m_jumpAreaAct;
        if (act[1] != 0) {
            ScrJumpArg arg;
            arg.m_area = act[0];
            arg.m_act = act[1];
            arg.m_mapNo = theArg;
            arg.m_placement = theArg2;
            TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
            frameFuncCtor(task, 0xB, &arg, 0);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, 0, 1);
        } else {
            gamRequestJump(man, 2, theArg, 0, -1, theArg2);
        }
        break;
    }
    case 10:
        gamRequestJump(&g_gamMan, 1, -1, -1, theArg, 0xCCCCCCCC);
        break;
    }
    return 0xCCCCCCCA;
}

extern "C" int func_00208DB4()
{
    return 0;
}


extern "C" int func_00208DBC()
{
    return 0;
}


extern "C" int vmCheckText(int cmd, unsigned char *textPtr)
{
    if (cmd == 10 && (unsigned int)textPtr <= 0x7FFFFFFU) {
        int len = 0;
        while (*textPtr++ && len++ < 0x200) {}
        if (len >= 0x1FE) {
            textPtr[0] = 0;
            textPtr[1] = 0;
        }
    }
    return 0;
}

extern "C" int vmFade(unsigned int cmd, int fadeArg)
{
    struct { int sp10; } stack;
    int taskKind;
    register int data6 PS2_REG("$6");
    register int base2 PS2_REG("$2");
    register int base4 PS2_REG("$4");
    register int base11 PS2_REG("$11");
    float var_f1;
    int stateIn;
    int stateOut;
    int fadeTask;
    MagScene *sceneIn;
    MagScene *sceneOut;

    switch (cmd) {
    case 1:
        base2 = (int)&g_magSystem;
        sceneIn = ((MagSystem *)base2)->getScene();
        stateIn = getFadeState(sceneIn);
        if ((stateIn != 3) && (stateIn != 5) && (stateIn != 0)) {
            requestFadeIn(sceneIn, fadeArg, 7, 0);
            return 1;
        }
        break;
    case 2:
        base2 = (int)&g_magSystem;
        sceneOut = ((MagSystem *)base2)->getScene();
        stateOut = getFadeState(sceneOut);
        if ((stateOut != 4) && (stateOut != 6)) {
            requestFadeOut(sceneOut, fadeArg, 7, 0);
            return 1;
        }
        break;
    case 3:
        base4 = (int)&g_magSystem;
        return sceneGetFadeTime(((MagSystem *)base4)->getScene()) - 1;
    case 4:
        base4 = (int)&g_magSystem;
        return (unsigned int) (getFadeState(((MagSystem *)base4)->getScene()) - 3) < 2U;
    case 5:
        gamSetNoise(&g_gamMan, (int)((float)(unsigned int)fadeArg * 0.5f));
        break;
    case 6:
        base4 = (int)&g_magSystem.m_scene;
        cineScoShow(&((MagScene *)base4)->m_cineSco, fadeArg);
        break;
    case 7:
        base4 = (int)&g_magSystem.m_scene;
        cineScoHide(&((MagScene *)base4)->m_cineSco, fadeArg);
        break;
    case 10:
        stack.sp10 = fadeArg;
        fadeTask = (int)operator new(0x80);
        taskKind = 2;
        goto block_21;
    case 11:
        stack.sp10 = fadeArg;
        fadeTask = (int)operator new(0x80);
        taskKind = 3;
        goto block_21;
    case 12:
        stack.sp10 = fadeArg;
        fadeTask = (int)operator new(0x80);
        taskKind = 4;
        goto block_21;
    case 13:
        stack.sp10 = fadeArg;
        fadeTask = (int)operator new(0x80);
        taskKind = 5;
block_21:
        data6 = (int)&stack.sp10;
        frameFuncCtor((TskFrameFunc *)fadeTask, taskKind, (void *)data6, 0);
        base11 = (int)&g_gamMan;
        base11 += 0x222AC;
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)fadeTask, 0, (int *)base11, 0x11);
        break;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00209090()
{
    return 0;
}


extern "C" int func_00209098()
{
    return 0;
}


extern "C" int vmGetArg(int cmd)
{
    switch (cmd) {
    case 0:
        break;
    case 1:
        return scrGetArg(&g_scrMan);
    }
    return 0;
}

extern "C" int func_002090D8()
{
    return 0;
}



extern "C" int vmAreaLinkQuery(unsigned int cmd, int doorId, int queryArg, int *outVal)
{
    switch (cmd) {
    case 1:
        gamQueryDoor(&g_gamMan, doorId, 0, &queryArg, 0);
        break;
    case 2:
        gamQueryDoor(&g_gamMan, doorId, 1, &queryArg, 0);
        break;
    case 3:
        return gamQueryDoor(&g_gamMan, doorId, 2, &queryArg, 0);
    case 4:
        gamQueryDoor(&g_gamMan, doorId, 4, &queryArg, 0);
        break;
    case 5: {
        int linkVal;
        gamQueryDoor(&g_gamMan, doorId, 5, &linkVal, 0);
        return linkVal;
    }
    case 6:
        gamQueryDoor(&g_gamMan, doorId, 9, &queryArg, 0);
        break;
    case 10:
        gamQueryDoor(&g_gamMan, doorId, 11, (void *)queryArg, 0);
        break;
    case 11: {
        int out[4];
        gamQueryDoor(&g_gamMan, doorId, 12, out, 0);
        *(int *)queryArg = out[0];
        *outVal = out[1];
        break;
    }
    case 12:
        gamQueryDoor(&g_gamMan, doorId, 13, (void *)queryArg, 0);
        break;
    case 13:
        gamQueryDoor(&g_gamMan, doorId, 14, (void *)queryArg, 0);
        break;
    case 14:
        gamQueryDoor(&g_gamMan, doorId, 15, (void *)queryArg, 0);
        break;
    case 15:
        gamQueryDoor(&g_gamMan, doorId, 16, (void *)queryArg, 0);
        break;
    case 99:
        gamQueryDoor(&g_gamMan, doorId, 5, &queryArg, outVal);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int vmBrown(int cmdId, int cmdArg1, int cmdArg2, int cmdArg3, int cmdArg4, int cmdArg5)
{
    if (cmdId == 0x65716473) {
        if (cmdArg1 != 0) {
            g_gamMan.setSysFlg2(0x4000000);
        } else {
            g_gamMan.unsetSysFlg2(0x4000000);
        }
    }
    switch (cmdId) {
    case 100:
        gamSetDogMode(&g_gamMan, cmdArg1);
        return 0;
    case 101:
        return g_gamMan.m_inuMode;
    default: {
        HfmCmdArg cmd;
        cmd.m_cmd = cmdId;
        cmd.m_arg1 = cmdArg1;
        cmd.m_arg2 = cmdArg2;
        cmd.m_arg3 = cmdArg3;
        cmd.m_arg4 = cmdArg4;
        cmd.m_arg5 = cmdArg5;
        return cmdExec(&cmd);
    }
    }
}

extern "C" int vmEnd()
{
    return 0xCCCCCCCA;
}


extern "C" int func_00209350()
{
    return 0;
}


extern "C" int func_00209358()
{
    return 0;
}


extern "C" int func_00209360()
{
    return 0;
}


extern "C" int func_00209368()
{
    return 0;
}


extern "C" int func_00209370()
{
    return 0;
}


extern "C" int func_00209378()
{
    return 0;
}


extern "C" int func_00209380()
{
    return 0;
}


extern "C" int func_00209388()
{
    return 0;
}


extern "C" int func_00209390()
{
    return 0;
}


extern "C" int func_00209398()
{
    return 0;
}


extern "C" int func_002093A0()
{
    return 0;
}


extern "C" int func_002093A8()
{
    return 0;
}


extern "C" int func_002093B0()
{
    return 0;
}


extern "C" int func_002093B8()
{
    return 0;
}


extern "C" int func_002093C0()
{
    return 0;
}


extern "C" int func_002093C8()
{
    return 0;
}


extern "C" int func_002093D0()
{
    return 0;
}


extern "C" int func_002093D8()
{
    return 0;
}


extern "C" int func_002093E0()
{
    return 0;
}


extern "C" int func_002093E8()
{
    return 0;
}


extern "C" int func_002093F0()
{
    return 0;
}


extern "C" int func_002093F8()
{
    return 0;
}


extern "C" int func_00209400()
{
    return 0;
}


extern "C" int func_00209408()
{
    return 0;
}


extern "C" int func_00209410()
{
    return 0;
}


extern "C" int func_00209418()
{
    return 0;
}


extern "C" int func_00209420()
{
    return 0;
}


extern "C" int func_00209428()
{
    return 0;
}


extern "C" int func_00209430()
{
    return 0;
}


extern "C" int func_00209438()
{
    return 0;
}


extern "C" int func_00209440()
{
    return 0;
}


extern "C" int func_00209448()
{
    return 0;
}


extern "C" int func_00209450()
{
    return 0;
}


extern "C" int func_00209458()
{
    return 0;
}


extern "C" int func_00209460()
{
    return 0;
}


extern "C" int func_00209468()
{
    return 0;
}


extern "C" int func_00209470()
{
    return 0;
}


extern "C" int func_00209478()
{
    return 0;
}


extern "C" int func_00209480()
{
    return 0;
}


extern "C" int func_00209488()
{
    return 0;
}


extern "C" int func_00209490()
{
    return 0;
}


extern "C" int func_00209498()
{
    return 0;
}


extern "C" int func_002094A0()
{
    return 0;
}


extern "C" int func_002094A8()
{
    return 0;
}


extern "C" int func_002094B0()
{
    return 0;
}


extern "C" int func_002094B8()
{
    return 0;
}


extern "C" int func_002094C0()
{
    return 0;
}


extern "C" int func_002094C8()
{
    return 0;
}


extern "C" int func_002094D0()
{
    return 0;
}


extern "C" int func_002094D8()
{
    return 0;
}


extern "C" int func_002094E0()
{
    return 0;
}


extern "C" int func_002094E8()
{
    return 0;
}


extern "C" int func_002094F0()
{
    return 0;
}


extern "C" int func_002094F8()
{
    return 0;
}


extern "C" int func_00209500()
{
    return 0;
}


extern "C" int func_00209508()
{
    return 0;
}


extern "C" int func_00209510()
{
    return 0;
}


extern "C" int func_00209518()
{
    return 0;
}


extern "C" int func_00209520()
{
    return 0;
}


extern "C" void scenePlayMotion(MagScene *, int, int, int, int, int, float);
extern "C" void sceneChangeMotionByName(MagScene *, int, const char *, int, int, int, float);
extern "C" float sceneGetMotionLength(MagScene *, int, int);
extern "C" void objStopMotion(unsigned int);
extern "C" void chrPlayMotion(int, int, int, int, unsigned int, float, const char *);
extern "C" int vmMotion(unsigned int cmd, unsigned int oid, int motionArg, int blendMode, int weightPtr, int loopFlag)
{
    float stack;
    int chrId;
    int lookupChr;
    register float *weight PS2_REG("$19") = (float *)weightPtr;
    register int mode PS2_REG("$20") = blendMode;

    if (gamExists(&g_gamMan, oid) != 0) {
        chrId = gamGetChrID(&g_gamMan, oid);
        int flags = (loopFlag << 7) & 0x100;
        switch (cmd) {
        case 2:
            objStopMotion(oid);
            scenePlayMotion(g_magSystem.getScene(), chrId, motionArg, mode, flags, 0, 0.016666695f);
            break;
        case 4:
            if (((oid >> 0x1C) & 3) == 1) {
                gamGetCurRotY(&g_gamMan, oid, &stack);
                objPlayMotionTurned(oid, motionArg, mode, flags, 0, *weight, stack);
            } else {
                goto block_16;
            }
            break;
        case 5:
            chrPlayMotion(chrId, 0, mode, flags, oid, *weight, (const char *)motionArg);
            break;
        case 6:
            if (((oid >> 0x1C) & 3) == 1) {
                gamGetCurRotY(&g_gamMan, oid, &stack);
                objPlayMotionTurned(oid, 0, mode, flags, (const char *)motionArg, *weight, stack);
            } else {
                objStopMotion(oid);
                sceneChangeMotionByName(g_magSystem.getScene(), chrId, (const char *)motionArg, mode, flags, oid, *weight);
            }
            break;
        case 7:
            gamGetCurRotY(&g_gamMan, oid, &stack);
            objPlayMotionByName(oid, (const char *)motionArg, mode, flags, *weight, stack);
            break;
        case 8: {
            int motionId = 0;
            lookupChr = gamGetChrID(&g_gamMan, oid);
            if (lookupChr != -1) {
                motionId = g_magSystem.m_scene.m_actor[lookupChr].getMotionIDByName((const char *)motionArg);
            }
            return motionId;
        }
        case 9:
            if (((oid >> 0x1C) & 3) == 1) {
                gamGetCurRotY(&g_gamMan, oid, &stack);
                objPlayMotion(oid, motionArg, mode, flags, 0, *weight, stack);
            } else {
                goto block_16;
            }
            break;
        case 3:
block_16:
            chrPlayMotion(chrId, motionArg, mode, flags, oid, *weight, 0);
            break;
        case 1:
        case 10:
        case 12:
            objStopMotion(oid);
            scenePlayMotion(g_magSystem.getScene(), chrId, motionArg, 0, flags, 0, 0.016666695f);
            break;
        case 30:
            return sceneGetMotionNo(g_magSystem.getScene(), chrId);
        case 31:
            *(float *)motionArg = g_magSystem.m_scene.m_actor[chrId].getMotionTime();
            break;
        case 32:
            *(float *)motionArg = sceneGetMotionLength(g_magSystem.getScene(), chrId, -1);
            break;
        case 0:
        default:
            break;
        }
        return 0;
    }
    return 0;
}

extern "C" int func_002098B8()
{
    return 0;
}


extern "C" int func_002098C0()
{
    return 0;
}


extern "C" int func_002098C8()
{
    return 0;
}


extern "C" int func_002098D0()
{
    return 0;
}


extern "C" int func_002098D8()
{
    return 0;
}



extern "C" int vmMotionSpeed(unsigned int cmd, int oid, float *speedPtr)
{
    if (gamExists(&g_gamMan, oid) == 0) {
        return 0;
    }
    ACHRstat *obj = (ACHRstat *)g_gamMan.getACHRstat(oid);
    register MagSystem *sys PS2_REG("$4") = &g_magSystem;
    MagScene *scene = sys->getScene();
    switch (cmd) {
    case 0:
        break;
    case 1:
        sceneSetMotionSpeed(scene, obj->m_chrID, *speedPtr);
        break;
    case 2:
        achrSetMotionSpeed(obj, *speedPtr);
        break;
    }
    return 0;
}

extern "C" int func_002099A4()
{
    return 0;
}


extern "C" int func_002099AC()
{
    return 0;
}


extern "C" int func_002099B4()
{
    return 0;
}


extern "C" int vmScript(unsigned int cmd, unsigned int scrArg1, unsigned int scrArg2, int scrArg3)
{
    struct { unsigned short sp0; } stack;
    int scrName;
    register int base PS2_REG("$4");
    int saveArgs;
    int objKind;
    unsigned int makeOid;
    unsigned int makeArg;

    switch (cmd) {
    case 0x1:
        scrStart(&g_scrMan, (int) scrArg2, scrArg1, 0, 0, 0, "none");
        break;
    case 0x2:
        makeOid = scrArg1;
        makeArg = scrArg2;
        objKind = 0xFFFF;
        gamMakeObject(&g_gamMan, makeOid, makeArg, objKind, 0U, 0);
        break;
    case 0x3:
        makeArg = scrArg1;
        makeOid = -1U;
        objKind = 0xC00;
        gamMakeObject(&g_gamMan, makeOid, makeArg, objKind, 0U, 0);
        break;
    case 0x4:
        if (scrArg1 != 0xFFFF) {
            base = (int)&g_gamMan;
            unqGetValue(((GamMan *)base)->getUnqMan(), scrArg1 & 0xFFFF, (int) 0xF, &stack);
        } else {
            stack.sp0 = -1U;
        }
        gamMakePlacedObject((GamMan *)&g_gamMan, stack.sp0, (int) scrArg2, scrArg3, scrArg1 & 0xFFFF, 0);
        break;
    case 0xB:
        scrAddHook(&g_scrMan, (int) scrArg2, scrArg1);
        break;
    case 0xD:
        saveArgs = 0;
        scrStartHook(&g_scrMan, scrArg1, 0, saveArgs);
        return 0xCCCCCCCD;
    case 0xE:
        saveArgs = 1;
        scrStartHook(&g_scrMan, scrArg1, 0, 1);
        return 0xCCCCCCCD;
    case 0xF:
        scrCallHook(&g_scrMan, scrArg1, 0, 1);
        return 0xCCCCCCC9;
    case 0x14:
        makeOid = scrArg1;
        makeArg = scrArg2;
        objKind = scrArg3 & 0xFFFF;
        gamMakeObject(&g_gamMan, makeOid, makeArg, objKind, 0U, 0);
        break;
    case 0x15:
        g_sysSpawnObjPos[0] = ((const SnVec3 *)scrArg2)->m_x;
        g_sysSpawnObjPos[1] = ((const SnVec3 *)scrArg2)->m_y;
        g_sysSpawnObjPos[2] = ((const SnVec3 *)scrArg2)->m_z;
        gamMakeObject(&g_gamMan, -1U, scrArg1, 0x1200, (unsigned int)g_sysSpawnObjPos, 0);
        break;
    case 0x1E:
        scrName = (int) scrArg3;
        scrStart(&g_scrMan, (int)scrArg2, scrArg1, 0, 0, 0, (const char *)scrArg3);
        break;
    case 0x1F:
        scrKillByName(&g_scrMan, (const char *)scrArg1);
        break;
    case 0x63:
        scrKill(&g_scrMan, (int) scrArg2, 0);
        break;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00209C0C()
{
    return 0;
}


extern "C" int func_00209C14()
{
    return 0;
}


extern "C" int func_00209C1C()
{
    return 0;
}


extern "C" int func_00209C24()
{
    return 0;
}


extern "C" int func_00209C2C()
{
    return 0;
}


extern "C" int func_00209C34()
{
    return 0;
}


extern "C" int func_00209C3C()
{
    return 0;
}


extern "C" int func_00209C44()
{
    return 0;
}


extern "C" int func_00209C4C()
{
    return 0;
}


extern "C" int func_00209C54()
{
    return 0;
}


extern "C" int func_00209C5C()
{
    return 0;
}


extern "C" int func_00209C64()
{
    return 0;
}


extern "C" int func_00209C6C()
{
    return 0;
}


extern "C" int func_00209C74()
{
    return 0;
}


extern "C" int func_00209C7C()
{
    return 0;
}


extern "C" int func_00209C84()
{
    return 0;
}


extern "C" int func_00209C8C()
{
    return 0;
}


extern "C" int func_00209C94()
{
    return 0;
}


extern "C" int func_00209C9C()
{
    return 0;
}


extern "C" int func_00209CA4()
{
    return 0;
}


extern "C" int func_00209CAC()
{
    return 0;
}


extern "C" int func_00209CB4()
{
    return 0;
}


extern "C" int func_00209CBC()
{
    return 0;
}


extern "C" int func_00209CC4()
{
    return 0;
}


extern "C" int func_00209CCC()
{
    return 0;
}


extern "C" int func_00209CD4()
{
    return 0;
}


extern "C" int func_00209CDC()
{
    return 0;
}


extern "C" int func_00209CE4()
{
    return 0;
}


extern "C" int func_00209CEC()
{
    return 0;
}


extern "C" int func_00209CF4()
{
    return 0;
}


extern "C" int func_00209CFC()
{
    return 0;
}


extern "C" int func_00209D04()
{
    return 0;
}


extern "C" int func_00209D0C()
{
    return 0;
}


extern "C" int func_00209D14()
{
    return 0;
}


extern "C" int func_00209D1C()
{
    return 0;
}


extern "C" int func_00209D24()
{
    return 0;
}


extern "C" int func_00209D2C()
{
    return 0;
}


extern "C" int func_00209D34()
{
    return 0;
}


extern "C" int func_00209D3C()
{
    return 0;
}


extern "C" int func_00209D44()
{
    return 0;
}


struct GamColliQuad;
extern "C" int gamSetValue(GamMan *, unsigned int, int, void *);
extern "C" void gamSetScale(GamMan *, unsigned int, float);
extern "C" void gamAddValue(GamMan *, unsigned int, int, int);
extern "C" void gamSetUidFlag(GamMan *, unsigned int, int, int);
extern "C" int gamSetWork(GamMan *, unsigned int, int, int);
extern "C" int gamAddWork(GamMan *, unsigned int, int, int);
extern "C" void gamSetActorBits(GamMan *, unsigned int, int);
extern "C" void gamFitCorners(GamMan *, unsigned int);
extern "C" float gamGetRadius(GamMan *, unsigned int, int *);
extern "C" void gamAddSolid(GamMan *, int, unsigned int);
extern "C" void gamSetBoxCollision(GamMan *, unsigned int, float *);
extern "C" void gamSetQuadCollision(GamMan *, unsigned int, GamColliQuad *);
extern "C" void gamSetDamageFlag(GamMan *, unsigned int, unsigned int);
extern "C" void gamClearDamageFlag(GamMan *, unsigned int, unsigned int);
extern "C" void unqClearFlag(GamUnqMan *, unsigned short, unsigned int);
extern "C" void unqSetFlag94(GamUnqMan *, unsigned short, int, int);
extern "C" void unqClearFlag94(GamUnqMan *, unsigned short, int, int);

// The box a script gives for an actor's collision (gamSetBoxCollision's floats).
struct ScrColliBox {
    float m_x;                          // +0x00
    float m_y;                          // +0x04
    float m_z;                          // +0x08
    float m_width;                      // +0x0C
    float m_height;                     // +0x10
    float m_depth;                      // +0x14
    float m_angle;                      // +0x18
    float m_unk1C;                      // +0x1C
};

// Script command: change the actor theOid, or an item (theCmd picks which).
extern "C" int vmActorPosition(unsigned int theCmd, int theArg, int theArg2, int theArg3, int theArg4, unsigned int theOid)
{
    if (gamExists(&g_gamMan, theOid) == 0) {
        return 0;
    }
    switch (theCmd) {
    case 0:
        break;
    case 1:
    case 6:
        gamSetPos(&g_gamMan, theOid, (float *)theArg);
        break;
    case 2:
        gamSetRot(&g_gamMan, theOid, (float *)theArg);
        break;
    case 3:
        gamSetScale(&g_gamMan, theOid, *(float *)&theArg);
        break;
    case 5:
        gamSetRotY(&g_gamMan, theOid, *(float *)theArg);
        break;
    case 10:
        gamSetValue(&g_gamMan, theOid, theArg, (void *)theArg2);
        break;
    case 11:
        gamAddValue(&g_gamMan, theOid, theArg, theArg2);
        break;
    case 12:
        gamSetObjFlag(&g_gamMan, theOid, theArg);
        break;
    case 13:
        gamClearObjFlag(&g_gamMan, theOid, theArg);
        break;
    case 15:
        unqSetValue(g_gamMan.getUnqMan(), theOid, theArg, (void *)theArg2);
        break;
    case 16: {
        unsigned short uid = theOid;
        if (theArg == 0) {
            unqSetFlag(g_gamMan.getUnqMan(), uid, theArg2);
        } else {
            unqSetFlag94(g_gamMan.getUnqMan(), uid, (unsigned short)theArg, theArg2);
        }
        break;
    }
    case 17: {
        unsigned short uid = theOid;
        if (theArg == 0) {
            unqClearFlag(g_gamMan.getUnqMan(), uid, theArg2);
        } else {
            unqClearFlag94(g_gamMan.getUnqMan(), uid, (unsigned short)theArg, theArg2);
        }
        break;
    }
    case 18:
        gamSetDamageFlag(&g_gamMan, theOid, theArg);
        break;
    case 19:
        gamClearDamageFlag(&g_gamMan, theOid, theArg);
        break;
    case 20:
        gamSetSector(&g_gamMan, theOid, theArg);
        break;
    case 25:
        gamSetUidFlag(&g_gamMan, theArg & 0xFFFF, theArg2, 1);
        break;
    case 26:
        gamSetUidFlag(&g_gamMan, theArg & 0xFFFF, theArg2, 0);
        break;
    case 30:
        gamSetWork(&g_gamMan, theOid, theArg, theArg2);
        break;
    case 31:
        gamAddWork(&g_gamMan, theOid, theArg, theArg2);
        break;
    case 40:
        if (theArg != 0) {
            gamSetObjFlag(&g_gamMan, theOid, 1);
        } else {
            gamClearObjFlag(&g_gamMan, theOid, 1);
        }
        break;
    case 41:
        gamSetActorBits(&g_gamMan, theOid, theArg);
        break;
    case 42:
        g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, theOid)].setBillboard(theArg);
        break;
    case 50: {
        tagColParam::Quad col;
        gamGetValue(&g_gamMan, theOid, 0x18, &col);
        col.m_count = theArg;
        gamSetValue(&g_gamMan, theOid, 0x18, &col);
        break;
    }
    case 51: {
        tagColParam::Quad col;
        gamGetValue(&g_gamMan, theOid, 0x18, &col);
        col.m_count = theArg;
        if (theArg == 4) {
            col.m_size = *(float *)&theArg2;
        }
        gamSetValue(&g_gamMan, theOid, 0x18, &col);
        break;
    }
    case 52:
        gamSetValue(&g_gamMan, theOid, 0x18, (void *)theArg);
        if (*(int *)theArg == 1) {
            gamFitCorners(&g_gamMan, theOid);
        }
        break;
    case 53: {
        tagColParam::Quad *col = (tagColParam::Quad *)theArg;
        ScrColliBox box = *(ScrColliBox *)theArg2;
        float pts[4][2];
        col->m_count = 4;
        col->m_size = (box.m_width + box.m_height + box.m_depth) / 3.0f;
        gamSetValue(&g_gamMan, theOid, 0x18, col);
        float cosVal = cosf(box.m_angle);
        float halfW = box.m_width / 2;
        float sinVal = sinf(box.m_angle);
        float halfD = box.m_depth / 2;
        pts[0][0] = cosVal * -halfW + sinVal * -halfD + box.m_x;
        pts[0][1] = -sinVal * -halfW + cosVal * -halfD + box.m_z;
        pts[1][0] = cosVal * halfW + sinVal * -halfD + box.m_x;
        pts[1][1] = -sinVal * halfW + cosVal * -halfD + box.m_z;
        pts[3][0] = cosVal * -halfW + sinVal * halfD + box.m_x;
        pts[3][1] = -sinVal * -halfW + cosVal * halfD + box.m_z;
        pts[2][0] = cosVal * halfW + sinVal * halfD + box.m_x;
        pts[2][1] = -sinVal * halfW + cosVal * halfD + box.m_z;
        gamSetValue(&g_gamMan, theOid, 0x1003, pts);
        gamSetPos(&g_gamMan, theOid, &box.m_x);
        gamAddSolid(&g_gamMan, 0, theOid);
        break;
    }
    case 54:
        *(float *)theArg = gamGetRadius(&g_gamMan, theOid, 0);
        break;
    case 55:
        gamSetEdgeCollision(&g_gamMan, theOid, theArg);
        break;
    case 56:
        gamSetBoxCollision(&g_gamMan, theOid, (float *)theArg);
        break;
    case 57:
        gamSetQuadCollision(&g_gamMan, theOid, (GamColliQuad *)theArg);
        break;
    }
    return 0;
}

extern "C" void gamAttach(GamMan *, unsigned int, unsigned int, const char *);
extern "C" int gamGetWork(GamMan *, unsigned int, int);
extern "C" int unqCheckFlag94(GamUnqMan *, unsigned short, int, int);
extern "C" void detachActor__6GamManUiUi(GamMan *, unsigned int, unsigned int);
void vecMoveByYaw(float *thePos, float theAngle, float theDist);   // unk/DisplayMessage.h

// theAngle, brought into -pi..pi.
static inline float wrapScrAngle(float theAngle)
{
    if (theAngle < -3.14159265358979323846) {
        theAngle += 2.0 * 3.14159265358979323846;
    }
    if (theAngle > 3.14159265358979323846) {
        theAngle -= 2.0 * 3.14159265358979323846;
    }
    return theAngle;
}

// Script command: where the actor theOid is, and its items (theCmd picks
// which; 25 and 26 take an item's id instead of an actor's).
extern "C" int vmGetObject(unsigned int theCmd, int theArg, int theArg2, int theArg3, int theArg4, unsigned int theOid)
{
    int chrId = 0;
    if (theCmd != 25 && theCmd != 26) {
        if (gamExists(&g_gamMan, theOid) == 0) {
            return 0;
        }
        chrId = gamGetChrID(&g_gamMan, theOid);
    }
    switch (theCmd) {
    case 0:
        break;
    case 1: {
        float *out = (float *)theArg;
        DogActor *act = &g_magSystem.m_scene.m_actor[chrId];
        out[0] = act->m_pos.m_x;
        out[1] = act->m_pos.m_y;
        out[2] = act->m_pos.m_z;
        break;
    }
    case 2: {
        float *out = (float *)theArg;
        DogActor *act = &g_magSystem.m_scene.m_actor[chrId];
        out[0] = act->m_rot.m_x;
        out[1] = act->m_rot.m_y;
        out[2] = act->m_rot.m_z;
        break;
    }
    case 3: {
        float *out = (float *)theArg;
        DogActor *act = &g_magSystem.m_scene.m_actor[theOid];
        out[0] = act->m_scale.m_x;
        out[1] = act->m_scale.m_y;
        out[2] = act->m_scale.m_z;
        break;
    }
    case 20:
        gamGetValue(&g_gamMan, theOid, theArg, (void *)theArg2);
        break;
    case 21:
        return gamCheckObjFlag(&g_gamMan, theOid, theArg);
    case 22:
        return gamCheckDamageFlag(&g_gamMan, theOid, theArg2);
    case 25:
        unqGetValue(g_gamMan.getUnqMan(), theOid & 0xFFFF, theArg, (void *)theArg2);
        break;
    case 26: {
        unsigned short uid = theOid;
        if (theArg == 0) {
            return unqCheckFlag(g_gamMan.getUnqMan(), uid, theArg2);
        }
        return unqCheckFlag94(g_gamMan.getUnqMan(), uid, theArg & 0xFFFF, theArg2);
    }
    case 30:
        return gamGetWork(&g_gamMan, theOid, theArg);
    case 40: {
        float *out = (float *)theArg;
        DogActor *act = &g_magSystem.m_scene.m_actor[chrId];
        float pos[4];
        float rot[4];
        float *posPtr = pos;
        posPtr[0] = act->m_pos.m_x;
        posPtr[1] = act->m_pos.m_y;
        posPtr[2] = act->m_pos.m_z;
        rot[0] = act->m_pos.m_x;
        rot[1] = act->m_pos.m_y;
        rot[2] = act->m_pos.m_z;
        rot[1] = wrapScrAngle(rot[1] + 3.14159265358979323846);
        vecMoveByYaw(pos, rot[1], *(float *)&theArg2);
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        break;
    }
    case 41: {
        float *out = (float *)theArg;
        DogActor *act = &g_magSystem.m_scene.m_actor[chrId];
        float pos[4];
        float rot[4];
        float *posPtr = pos;
        posPtr[0] = act->m_pos.m_x;
        posPtr[1] = act->m_pos.m_y;
        posPtr[2] = act->m_pos.m_z;
        rot[0] = act->m_pos.m_x;
        rot[1] = act->m_pos.m_y;
        rot[2] = act->m_pos.m_z;
        vecMoveByYaw(pos, rot[1], *(float *)&theArg2);
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        break;
    }
    case 42: {
        float *out = (float *)theArg;
        DogActor *act = &g_magSystem.m_scene.m_actor[chrId];
        float pos[4];
        float *posPtr = pos;
        posPtr[0] = act->m_pos.m_x;
        posPtr[1] = act->m_pos.m_y;
        posPtr[2] = act->m_pos.m_z;
        vecMoveByYaw(pos, *(float *)&theArg2, *(float *)&theArg3);
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        break;
    }
    case 43:
        gamAttach(&g_gamMan, theOid, theArg, (const char *)theArg2);
        break;
    case 44:
        detachActor__6GamManUiUi(&g_gamMan, theOid, theArg);
        break;
    case 50:
        return scrIsNameRunning(&g_scrMan, (const char *)theArg);
    }
    return 0;
}

extern "C" int func_0020A7C0()
{
    return 0;
}


extern "C" int func_0020A7C8()
{
    return 0;
}


extern "C" int vmPlaced(unsigned int cmd, int vfArg1, int vfArg2, int vfArg3, int vfArg4, int vfArg5)
{
    struct { int sp0, sp4, sp8, spC, sp10, sp14; } stack;
    int vfStat3;
    int vfStat4;
    int hasDoor;
    int newOid;
    int unqMan;
    unsigned short tid;
    int base;
    int base20;
    register int ptrSp8 PS2_REG("$20");
    register int ptrSp14 PS2_REG("$21");
    register int base4 PS2_REG("$4");
    register int savedArg2 PS2_REG("$18") = vfArg2;
    register int savedArg3 PS2_REG("$19") = vfArg3;
    register int savedArg5 PS2_REG("$17") = vfArg5;
    stack.sp0 = vfArg1;
    stack.sp4 = vfArg4;
    switch (cmd) {
    case 1:
        fchrSetValue((FCHRstat *)gamGetVFchr(&g_gamMan, savedArg5), stack.sp0, (void *)savedArg2);
        break;
    case 2:
        base = (int)&g_gamMan;
        if (gamGetVFchr((GamMan *)base, savedArg2) == 0) {
            gamMakePlacedObject((GamMan *)base, -1U, savedArg2, stack.sp4, savedArg3 & 0xFFFF, (void *)savedArg5);
            fchrSetValue((FCHRstat *)gamGetVFchr((GamMan *)base, savedArg2), (int)0x1000, &stack);
        }
        break;
    case 3:
        base = (int)&g_gamMan;
        hasDoor = 0;
        if (gamGetVFchr((GamMan *)base, savedArg2) == 0) {
            gamMakePlacedObject((GamMan *)base, -1U, savedArg2, (*(int *)stack.sp4), savedArg3 & 0xFFFF, (void *)savedArg5);
            vfStat3 = (int)gamGetVFchr((GamMan *)base, savedArg2);
            fchrSetValue((FCHRstat *)vfStat3, (int)0x1000, &stack);
            fchrSetValue((FCHRstat *)vfStat3, (int)0x40, (void *)(stack.sp4 + 4));
            break;
        }
        /* Duplicate return node #25. Try simplifying control flow for better match */
        return hasDoor;
    case 4:
        base = (int)&g_gamMan;
        if ((gamGetVFchr((GamMan *)base, savedArg2) == 0) && (gamIsRemovedForGood((GamMan *)base, savedArg2) == 0)) {
            hasDoor = gamHasDoorTo((GamMan *)base, savedArg3);
            if (hasDoor != 0) {
                ptrSp8 = (int)&stack.sp8;
                unqGetValue(((GamMan *)base)->getUnqMan(), (int) (unsigned short) stack.sp0, (int)0xF, (void *)ptrSp8);
                if ((int) stack.sp8 == 0xFFFF) {
                    stack.sp8 = 0x800;
                }
                gamMakePlacedObject((GamMan *)base, -1U, savedArg2, savedArg3, (unsigned short) stack.sp0, (void *)savedArg5);
                gamQuery((GamMan *)base, (int)5, &stack.spC);
                if (savedArg3 == stack.spC) {
                    gamShowPlacedObject((GamMan *)base, (unsigned short)stack.sp8, savedArg2, savedArg5);
                    gamGetValue((GamMan *)base, (unsigned int) savedArg2, 3, &stack.sp10);
                }
                vfStat4 = (int)gamGetVFchr((GamMan *)base, savedArg2);
                fchrSetValue((FCHRstat *)vfStat4, (int)0x1000, (void *)ptrSp8);
                fchrSetValue((FCHRstat *)vfStat4, (int)0x40, &stack.sp4);
                break;
            }
        } else {
            break;
        }
        /* Duplicate return node #25. Try simplifying control flow for better match */
        return hasDoor;
    case 5:
        base20 = (int)&g_gamMan;
        tid = (unsigned short)stack.sp0;
        ptrSp14 = (int)&stack.sp14;
        unqMan = (int)((GamMan *)base20)->getUnqMan();
        stack.sp10 = savedArg2;
        unqGetValue((GamUnqMan *)unqMan, tid, (int)0xF, (void *)ptrSp14);
        unqGetValue((GamUnqMan *)unqMan, tid, (int)0xB, &stack.spC);
        newOid = gamMakeOid((GamMan *)base20, 0, 5, savedArg3);
        gamMakePlacedObject((GamMan *)base20, -1U, newOid, stack.sp10, tid, (void *)((int) stack.sp4));
        gamQuery((GamMan *)base20, (int)5, &stack.sp10);
        if (savedArg2 == stack.sp10) {
            gamShowPlacedByName((GamMan *)base20, (unsigned short)stack.sp14, (void *)(stack.spC), newOid, stack.sp4);
        }
        fchrSetValue((FCHRstat *)gamGetVFchr((GamMan *)base20, newOid), (int)0x1000, (void *)ptrSp14);
        break;
    case 10:
        gamDropPlacedObjects((GamMan *)&g_gamMan, 0);
        break;
    case 11:
        gamDeletePlaced((GamMan *)&g_gamMan, savedArg2);
        break;
    case 20:
        base4 = (int)&g_gamMan;
        mapConvertPos((GamMapObj *)((GamMan *)base4)->getMapObjPtr(), 1, (float *)savedArg2, stack.sp0);
        break;
    case 21:
        base4 = (int)&g_gamMan;
        mapConvertPos((GamMapObj *)((GamMan *)base4)->getMapObjPtr(), 0, (float *)savedArg2, stack.sp0);
        break;
    case 22:
        base4 = (int)&g_gamMan;
        mapConvertPos((GamMapObj *)((GamMan *)base4)->getMapObjPtr(), 2, (float *)(stack.sp0), 0);
        break;
    case 23:
        return gamHasVFchrValue(&g_gamMan, 2, stack.sp0);
    case 0: default: break;
    }
    return 0;
}

// Script command: does a way meet the map? 1: from theArg1 to theArg2;
// 2: from theArg1 along the angle theArg2, theArg3 long; 3: ahead of the
// object theArg1, theArg2 long. theArg3, when given, gets what it met.
extern "C" int vmGroundQuery(unsigned int theCmd, int theArg1, int theArg2, int theArg3)
{
    float rate;

    switch (theCmd) {
    case 1: {
        DogModelHit hit;
        hit.m_node = -1;
        rate = hitMap(&hit, (float *)theArg1, (float *)theArg2);
        if (theArg3) memcpy((void *)theArg3, &hit, sizeof(hit));
        return rate >= 0.0f && rate <= 1.0f ? 1 : 0;
    }
    case 2: {
        TskVec4 from, to;
        DogModelHit hit;
        hit.m_node = -1;
        vu0CopyVector(from.f, (float *)theArg1);
        from.f[1] -= 10.0f;
        vu0CopyVector(to.f, from.f);
        to.f[0] += sinf(*(float *)theArg2) * *(float *)theArg3;
        to.f[1] += cosf(*(float *)theArg2) * *(float *)theArg3;
        rate = hitMap(&hit, from.f, to.f);
        memcpy((void *)theArg3, &hit, sizeof(hit));
        return rate >= 0.0f && rate <= 1.0f ? 1 : 0;
    }
    case 3: {
        TskVec4 from, to, rot;
        DogModelHit hit;
        hit.m_node = -1;
        gamGetPos(&g_gamMan, (unsigned int)theArg1, from.f);
        gamGetRot(&g_gamMan, (unsigned int)theArg1, rot.f);
        from.f[1] -= -10.0f;
        vu0CopyVector(to.f, from.f);
        to.f[0] += sinf(rot.f[1]) * *(float *)theArg2;
        to.f[1] += cosf(rot.f[1]) * *(float *)theArg2;
        rate = hitMap(&hit, from.f, to.f);
        if (theArg3) memcpy((void *)theArg3, &hit, sizeof(hit));
        return rate >= 0.0f && rate <= 1.0f ? 1 : 0;
    }
    case 0:
    default:
        return 0;
    }
}

extern "C" int func_0020B268()
{
    return 0;
}


extern "C" int func_0020B270()
{
    return 0;
}


extern "C" int func_0020B278()
{
    return 0;
}


extern "C" int func_0020B280()
{
    return 0;
}


extern "C" int func_0020B288()
{
    return 0;
}


extern "C" int func_0020B290()
{
    return 0;
}


extern "C" int func_0020B298()
{
    return 0;
}


extern "C" int func_0020B2A0()
{
    return 0;
}


extern "C" int func_0020B2A8()
{
    return 0;
}


extern "C" int func_0020B2B0()
{
    return 0;
}


extern "C" int func_0020B2B8()
{
    return 0;
}


extern "C" int func_0020B2C0()
{
    return 0;
}


extern "C" int func_0020B2C8()
{
    return 0;
}


extern "C" int func_0020B2D0()
{
    return 0;
}


extern "C" int func_0020B2D8()
{
    return 0;
}


extern "C" int func_0020B2E0()
{
    return 0;
}


extern "C" int func_0020B2E8()
{
    return 0;
}


extern "C" int func_0020B2F0()
{
    return 0;
}


extern "C" int func_0020B2F8()
{
    return 0;
}


extern "C" int func_0020B300()
{
    return 0;
}


extern "C" int func_0020B308()
{
    return 0;
}


extern "C" int func_0020B310()
{
    return 0;
}


extern "C" int func_0020B318()
{
    return 0;
}


extern "C" int func_0020B320()
{
    return 0;
}


extern "C" int func_0020B328()
{
    return 0;
}


extern "C" int func_0020B330()
{
    return 0;
}


extern "C" int func_0020B338()
{
    return 0;
}


extern "C" int func_0020B340()
{
    return 0;
}


extern "C" int func_0020B348()
{
    return 0;
}


extern "C" int func_0020B350()
{
    return 0;
}


extern "C" int func_0020B358()
{
    return 0;
}


extern "C" int func_0020B360()
{
    return 0;
}


extern "C" int func_0020B368()
{
    return 0;
}


extern "C" int func_0020B370()
{
    return 0;
}


extern "C" int func_0020B378()
{
    return 0;
}


extern "C" int func_0020B380()
{
    return 0;
}


extern "C" int func_0020B388()
{
    return 0;
}


extern "C" int func_0020B390()
{
    return 0;
}


extern "C" int func_0020B398()
{
    return 0;
}


extern "C" int func_0020B3A0()
{
    return 0;
}


extern "C" int func_0020B3A8()
{
    return 0;
}


extern "C" int func_0020B3B0()
{
    return 0;
}


extern "C" int func_0020B3B8()
{
    return 0;
}



extern "C" int vmTurnMove(unsigned int cmd, int oid, float *turnArg, float *speedOrSteps)
{
    if (gamExists(&g_gamMan, oid) == 0) {
        return 0;
    }
    switch (cmd) {
    case 1:
        objTurnBy(oid, *turnArg, 0);
        break;
    case 2: {
        float angle = *turnArg;
        objTurnBy(oid, angle, stepsForTurn(angle, *speedOrSteps));
        break;
    }
    case 3:
        objTurnBy(oid, *turnArg, (int)speedOrSteps);
        break;
    case 4:
        objTurnTo(oid, *turnArg, *speedOrSteps);
        break;
    case 5:
        objTurnToIn(oid, *turnArg, (int)speedOrSteps);
        break;
    case 6:
        objTurnTo(oid, gamGetDistanceXZ(&g_gamMan, oid, (unsigned int)turnArg), *speedOrSteps);
        break;
    case 7:
        objTurnToIn(oid, gamGetDistanceXZ(&g_gamMan, oid, (unsigned int)turnArg), (int)speedOrSteps);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int func_0020B520()
{
    return 0;
}


static inline GamSysWork *scrWork(ScrMan *theMan)
{
    return reinterpret_cast<GamSysWork *>(theMan->m_varBufA);
}

// Ends the task in theSlot, if it runs.
static inline void killTask(int *theSlot)
{
    if (taskIsAlive(&g_gamTaskMan, *theSlot) != 0) {
        taskKill(&g_gamTaskMan, *theSlot);
        *theSlot = -1;
    }
}


static inline float wrapAngle(float theAngle)
{
    if (theAngle < -3.1415926535897932384626433832795) {
        theAngle += 6.283185307179586476925286766559;
    }
    if (theAngle > 3.1415926535897932384626433832795) {
        theAngle -= 6.283185307179586476925286766559;
    }
    return theAngle;
}

// Script command: moves the object theOid (theCmd picks how).
extern "C" int vmMoveObj(unsigned int theCmd, unsigned int theOid, int theArg, unsigned int theSpeed, int theMode)
{
    if (gamExists(&g_gamMan, theOid) == 0) {
        return 0;
    }
    ACHRstat *achr = g_gamMan.getACHRstat(theOid);
    int *slot = &achr->m_moveTaskID;
    int kind = 0;
    if (achr->m_flg & 0x200000) {
        kind = 8;
    }
    switch (theCmd) {
    case 0:
        break;
    case 1:
        gamAddPos(&g_gamMan, theOid, (GamVec3 *)theArg);
        break;
    case 2: {
        float rot[4];
        float vel[4];
        gamGetRot(&g_gamMan, theOid, rot);
        vel[0] = sinf(wrapAngle(rot[1])) * *(float *)&theArg;
        vel[1] = 0.0f;
        vel[2] = cosf(wrapAngle(rot[1])) * *(float *)&theArg;
        gamAddPos(&g_gamMan, theOid, (GamVec3 *)vel);
        break;
    }
    case 10: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind, theArg, 2, (float)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 11: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 1, theArg, 2, (float)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 12: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 5, theArg, 2, *(float *)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 13: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 3, theArg, 2, *(float *)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 14: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 4, theArg, 2, *(float *)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 20: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 2, theArg, 0, (float)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 21: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 1, theArg, 0, (float)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 22: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 6, theArg, 0, (float)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 23: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 5, theArg, 0, *(float *)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 24: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 3, theArg, 0, *(float *)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 25: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 4, theArg, theMode, *(float *)theSpeed, 0.016666666f);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    }
    return 0;
}

extern "C" int func_0020BCC8()
{
    return 0;
}


extern "C" int func_0020BCD0()
{
    return 0;
}


extern "C" int func_0020BCD8()
{
    return 0;
}


extern "C" int func_0020BCE0()
{
    return 0;
}


extern "C" int func_0020BCE8()
{
    return 0;
}


extern "C" int func_0020BCF0()
{
    return 0;
}


extern "C" int func_0020BCF8()
{
    return 0;
}


extern "C" int func_0020BD00()
{
    return 0;
}



// Script command: walks the object theOid around a target, along points or
// through sectas (theCmd picks which).
extern "C" int vmWalkObj(unsigned int theCmd, unsigned int theOid, int theNum, int theArg, int theArg2, int theLast)
{
    if (gamExists(&g_gamMan, theOid) == 0) {
        return 0;
    }
    ACHRstat *achr = g_gamMan.getACHRstat(theOid);
    int *slot = &achr->m_moveTaskID;
    int turn = scrWork(&g_scrMan)->m_turnMode;
    float step = scrWork(&g_scrMan)->m_moveStep / 10000.0f;
    int kind = scrWork(&g_scrMan)->m_moveKind;
    if (step == 0.0f) {
        step = 0.016666666f;
        turn = 2;
        kind = 0;
    }
    int type;
    switch (theCmd) {
    case 0:
        break;
    case 10: {
        type = kind * 2;
        killTask(slot);
        TskMoveTypeRound *task = new TskMoveTypeRound(theOid, type, theNum, turn, *(float *)&theArg, *(float *)&theArg2, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 11: {
        type = kind * 2 + 1;
        killTask(slot);
        TskMoveTypeRound *task = new TskMoveTypeRound(theOid, type, theNum, turn, *(float *)&theArg, *(float *)&theArg2, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 20: {
        type = kind * 4;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 21: {
        type = kind * 4 + 1;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 22: {
        type = kind * 4 + 2;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 23: {
        type = kind * 4 + 3;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 30: {
        type = kind;
        killTask(slot);
        TskMoveSectaFindPath *task = new TskMoveSectaFindPath(theOid, theNum, 0, turn, type, 0x7F, *(float *)&theArg2, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 40: {
        type = kind * 6;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 41: {
        type = kind * 6 + 1;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 42: {
        type = kind * 6 + 2;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 43: {
        type = kind * 6 + 3;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 50: {
        type = kind * 6 + 4;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, 0, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 51: {
        type = kind * 6 + 5;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theLast, theArg, *(float *)&theArg2, turn, step);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 800:
        achrEndTasks(achr);
        break;
    }
    return 0;
}

extern "C" int vmEnemy(unsigned int cmd, int enemyId, int cmdArg)
{
    switch (cmd) {
    case 10:
        emyManSetActive(&g_emyManager, enemyId, cmdArg != 0);
        break;
    case 20:
        return emyManGetState(&g_emyManager, enemyId);
    case 21:
        emyManSetHfmHold(&g_emyManager, enemyId, cmdArg);
        break;
    case 22:
        return emyManIsGrgNear(&g_emyManager, enemyId);
    case 23:
        emyManStartGrg(&g_emyManager, enemyId);
        break;
    case 24:
        g_emyManager.m_groups[enemyId].m_unk0C = cmdArg;
        break;
    case 30:
        emyManSetGroupState(&g_emyManager, enemyId, cmdArg != 0);
        break;
    case 40:
        return emyManIsFlag30Bit0(&g_emyManager, enemyId) != 0;
    case 50:
        gamHideEnemies(&g_gamMan, enemyId != 0);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int func_0020C5C4()
{
    return 0;
}


extern "C" int func_0020C5CC()
{
    return 0;
}


extern "C" int func_0020C5D4()
{
    return 0;
}


extern "C" int func_0020C5DC()
{
    return 0;
}


extern "C" int func_0020C5E4()
{
    return 0;
}


extern "C" int func_0020C5EC()
{
    return 0;
}


extern "C" int func_0020C5F4()
{
    return 0;
}


extern "C" int func_0020C5FC()
{
    return 0;
}


extern "C" int func_0020C604()
{
    return 0;
}


extern "C" int func_0020C60C()
{
    return 0;
}


extern "C" int func_0020C614()
{
    return 0;
}


extern "C" int func_0020C61C()
{
    return 0;
}


extern "C" int func_0020C624()
{
    return 0;
}


extern "C" int func_0020C62C()
{
    return 0;
}


extern "C" int func_0020C634()
{
    return 0;
}


extern "C" int func_0020C63C()
{
    return 0;
}


extern "C" int func_0020C644()
{
    return 0;
}


extern "C" int func_0020C64C()
{
    return 0;
}


extern "C" int func_0020C654()
{
    return 0;
}


extern "C" int func_0020C65C()
{
    return 0;
}


extern "C" int func_0020C664()
{
    return 0;
}


extern "C" int func_0020C66C()
{
    return 0;
}


extern "C" int func_0020C674()
{
    return 0;
}


extern "C" int func_0020C67C()
{
    return 0;
}


extern "C" int func_0020C684()
{
    return 0;
}


extern "C" int func_0020C68C()
{
    return 0;
}


extern "C" int func_0020C694()
{
    return 0;
}


extern "C" int func_0020C69C()
{
    return 0;
}


extern "C" int func_0020C6A4()
{
    return 0;
}


extern "C" int func_0020C6AC()
{
    return 0;
}


extern "C" int func_0020C6B4()
{
    return 0;
}


extern "C" int func_0020C6BC()
{
    return 0;
}


extern "C" int func_0020C6C4()
{
    return 0;
}


extern "C" int func_0020C6CC()
{
    return 0;
}


extern "C" int func_0020C6D4()
{
    return 0;
}


extern "C" int func_0020C6DC()
{
    return 0;
}


extern "C" int func_0020C6E4()
{
    return 0;
}


extern "C" int func_0020C6EC()
{
    return 0;
}


extern "C" int func_0020C6F4()
{
    return 0;
}


extern "C" int atoi(const char *);
extern "C" void gamSndForgetKept(GamSndMan *, int, int, int);
extern "C" void gamSndSetReverb(GamSndMan *, int, int, int);
extern "C" void gamSndSetSeRange(GamSndMan *, int, int, int, int, int);
extern "C" void gamSndSetStreamRange(GamSndMan *, int, int, int, int, int);
extern "C" void gamSndAddSeAt(GamSndMan *, unsigned int, EffVec3 *, int, int);
extern "C" void gamSndAddSeOn(GamSndMan *, unsigned int, int, int);
extern "C" void gamSndRemoveSeOn(GamSndMan *, int);
extern "C" void gamSndLoadBank(GamSndMan *, char *, int);
extern "C" void gamSndAddStreamAt(GamSndMan *, unsigned int, EffVec3 *, int, int);
extern "C" void gamSndAddStreamOn(GamSndMan *, unsigned int, unsigned int, int);
extern "C" void gamSndRemoveStreamOn(GamSndMan *, int);
extern "C" int gamSndIsVoiceOn(GamSndMan *);
extern "C" int gamSndGetStreamIn(GamSndMan *, int);
extern "C" int gamGetMapNo(GamMan *);
extern "C" void gamLoadEventSeAll(GamMan *, int);
extern "C" void gamLoadEventSe(GamMan *, int);
extern "C" void gamReloadSeAll(GamMan *);
extern "C" void gamReloadSe(GamMan *);

// The first fields of a GamSndMessage, all these requests set.
struct GamSndArg {
    int m_volL;                        // +0x00
    int m_volR;                        // +0x04
    float m_pitch;                      // +0x08
    int m_unk0C;                        // +0x0C
    int m_reverb;                        // +0x10
    int m_unk14[3];                     // +0x14
};

// Script command: sound (theCmd picks which; 40s and up are streams).
extern "C" int vmSound(unsigned int theCmd, int theArg, int theArg2, int theArg3, int theArg4, int theArg5)
{
    GamSndArg arg;
    GamSndMessage req;
    switch (theCmd) {
    case 0:
        break;
    case 1:
        gamSndCommand(g_gamMan.getGamSnd(), 0xD, theArg, theArg2, 0, -1);
        break;
    case 2:
        gamSndCommand(g_gamMan.getGamSnd(), 0xD, theArg, theArg2, theArg3, -1);
        break;
    case 3:
        g_gamMan.getGamSnd()->m_mode = theArg != 0;
        break;
    case 4: {
        GamSndMan *snd = g_gamMan.getGamSnd();
        gamSndForgetKept(snd, 1, 0, -1);
        gamSndCommand(snd, 0x11, 0x40, 0x40, 0, -1);
        break;
    }
    case 5:
        gamSndCommand(g_gamMan.getGamSnd(), 0x12, 0x40, 0x40, 0, -1);
        break;
    case 6:
        gamSndCommand(g_gamMan.getGamSnd(), 0xE, theArg, theArg2, theArg3, -1);
        break;
    case 7:
        gamSndCommand(g_gamMan.getGamSnd(), 0xF, theArg, theArg2, theArg3, -1);
        break;
    case 8:
        gamSndSetReverb(g_gamMan.getGamSnd(), theArg, theArg2, theArg3);
        break;
    case 40:
        gamSndSetSeRange(g_gamMan.getGamSnd(), theArg, theArg2, theArg3, theArg4, theArg5);
        break;
    case 41:
        gamSndSetStreamRange(g_gamMan.getGamSnd(), theArg, theArg2, theArg3, theArg4, theArg5);
        break;
    case 42:
        gamSndCommand(g_gamMan.getGamSnd(), 0x1C, theArg, 0x40, 0, -1);
        break;
    case 43:
        gamSndCommand(g_gamMan.getGamSnd(), 0x1D, theArg, 0x40, 0, -1);
        break;
    case 44:
        gamSndCommand(g_gamMan.getGamSnd(), 0x1E, theArg, 0x40, 0, -1);
        break;
    case 10:
        if (taskIsAlive(&g_gamTaskMan, g_gamMan.m_movieTaskID) == 0) {
            gamSndPlaySeAt(g_gamMan.getGamSnd(), theArg, 1, 0, 0);
        }
        break;
    case 11: {
        GamSndMan *snd = g_gamMan.getGamSnd();
        gamSndForgetKept(snd, 1, theArg, -1);
        gamSndSeMessage(snd, theArg, 1, 0);
        break;
    }
    case 12:
        if (taskIsAlive(&g_gamTaskMan, g_gamMan.m_movieTaskID) == 0) {
            gamSndPlaySeAt(g_gamMan.getGamSnd(), theArg, 0, (EffVec4 *)theArg2, 0);
        }
        break;
    case 13:
        if (taskIsAlive(&g_gamTaskMan, g_gamMan.m_movieTaskID) == 0) {
            gamSndPlaySeAt(g_gamMan.getGamSnd(), theArg, 1, 0, 0);
        }
        break;
    case 14:
        if (taskIsAlive(&g_gamTaskMan, g_gamMan.m_movieTaskID) == 0) {
            gamSndPlaySe(g_gamMan.getGamSnd(), theArg, theArg2, theArg3, *(float *)&theArg4, theArg5, 0, 0);
        }
        break;
    case 15: {
        GamSndMan *snd = g_gamMan.getGamSnd();
        gamSndForgetKept(snd, 1, theArg, -1);
        gamSndSeMessage(snd, theArg, 8, 0);
        break;
    }
    case 16: {
        arg.m_volL = theArg2;
        arg.m_volR = theArg3;
        arg.m_pitch = *(float *)theArg4;
        arg.m_reverb = theArg5;
        gamSndSeMessage(g_gamMan.getGamSnd(), theArg, 5, (GamSndMessage *)&arg);
        break;
    }
    case 17: {
        arg.m_volL = theArg2;
        arg.m_volR = theArg3;
        arg.m_pitch = *(float *)theArg4;
        arg.m_reverb = theArg5;
        gamSndSeMessage(g_gamMan.getGamSnd(), theArg, 0xB, (GamSndMessage *)&arg);
        break;
    }
    case 18: {
        GamSndMessage msg;
        msg.m_volL = theArg2;
        msg.m_volR = theArg3;
        msg.m_frames = theArg4;
        msg.m_id = theArg;
        gamSndSeMessage(g_gamMan.getGamSnd(), theArg, 0x13, &msg);
        break;
    }
    case 19:
        gamSndAddSeAt(g_gamMan.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0);
        break;
    case 20:
        gamSndAddSeOn(g_gamMan.getGamSnd(), theArg, theArg2, 0);
        break;
    case 21:
        gamSndRemoveSeAt(g_gamMan.getGamSnd(), theArg, theArg2);
        break;
    case 22:
        gamSndRemoveSeOn(g_gamMan.getGamSnd(), theArg);
        break;
    case 23: {
        EffVec3 *pos = (EffVec3 *)theArg2;
        int scene = gamGetMapNo(&g_gamMan);
        gamSndAddSeAt(g_gamMan.getGamSnd(), theArg, pos, scene, 4);
        break;
    }
    case 25:
        return gamSndSeMessage(g_gamMan.getGamSnd(), theArg, 0x16, 0);
    case 26:
        gamSndSeMessage(g_gamMan.getGamSnd(), theArg, 6, (GamSndMessage *)&theArg2);
        break;
    case 27:
        gamSndSeMessage(g_gamMan.getGamSnd(), theArg, 0xC, (GamSndMessage *)&theArg2);
        break;
    case 28:
        return gamSndGetSeId(g_gamMan.getGamSnd(), (const char *)theArg);
    case 29:
        gamSndSeMessage(g_gamMan.getGamSnd(), theArg, 4, (GamSndMessage *)theArg2);
        break;
    case 30: {
        req.m_id = theArg;
        req.m_frames = theArg2;
        TskSnd *task = new TskSnd(6, &req);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, 0, 1);
        break;
    }
    case 31:
        gamSndAddSeAt(g_gamMan.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0x20);
        break;
    case 32:
        gamSndAddSeOn(g_gamMan.getGamSnd(), theArg, theArg2, 0x20);
        break;
    case 45:
        gamSndLoadBank(g_gamMan.getGamSnd(), (char *)theArg, 0);
        break;
    case 46:
        gamSndLoadBank(g_gamMan.getGamSnd(), (char *)theArg, 1);
        break;
    case 47: {
        const char *text = reinterpret_cast<const char *>(theArg);
        char num[3];
        num[0] = text[0];
        num[1] = text[1];
        num[2] = 0;
        int n = atoi(num);
        gamSndCommand(g_gamMan.getGamSnd(), 0x19, 0, 0, 0, n);
        break;
    }
    case 48:
        gamLoadEventSeAll(&g_gamMan, theArg);
        break;
    case 100:
        gamLoadEventSe(&g_gamMan, theArg);
        break;
    case 101:
        gamReloadSeAll(&g_gamMan);
        break;
    case 102:
        gamReloadSe(&g_gamMan);
        break;
    case 52:
        return gamSndPlayStreamAt(g_gamMan.getGamSnd(), theArg, 1, 0, 0, 0);
    case 53: {
        GamSndMan *snd = g_gamMan.getGamSnd();
        gamSndForgetKept(snd, 2, 0, theArg);
        gamSndStreamMessage(snd, theArg, 1, 0);
        break;
    }
    case 54:
        gamSndPlayStream(g_gamMan.getGamSnd(), theArg, theArg2, theArg3, theArg5, -1, 0, *(float *)&theArg4);
        break;
    case 55: {
        GamSndMan *snd = g_gamMan.getGamSnd();
        gamSndForgetKept(snd, 2, 0, theArg);
        gamSndStreamMessage(snd, theArg, 8, 0);
        break;
    }
    case 56: {
        arg.m_volL = theArg2;
        arg.m_volR = theArg3;
        gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 2, (GamSndMessage *)&arg);
        break;
    }
    case 57: {
        arg.m_pitch = *(float *)&theArg2;
        gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 3, reinterpret_cast<GamSndMessage *>(&arg.m_pitch));
        break;
    }
    case 58:
        gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 4, (GamSndMessage *)theArg2);
        break;
    case 59: {
        arg.m_volL = theArg2;
        arg.m_volR = theArg3;
        arg.m_pitch = *(float *)&theArg4;
        gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 5, (GamSndMessage *)&arg);
        break;
    }
    case 60: {
        arg.m_volL = theArg2;
        arg.m_volR = theArg3;
        arg.m_pitch = *(float *)&theArg4;
        gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 0xB, (GamSndMessage *)&arg);
        break;
    }
    case 61: {
        GamSndMessage msg;
        msg.m_volL = theArg2;
        msg.m_volR = theArg3;
        msg.m_frames = theArg4;
        msg.m_id = theArg;
        gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 0x13, &msg);
        break;
    }
    case 63:
        gamSndAddStreamAt(g_gamMan.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0);
        break;
    case 64:
        gamSndAddStreamOn(g_gamMan.getGamSnd(), theArg, theArg2, 0);
        break;
    case 65:
        gamSndRemoveStreamAt(g_gamMan.getGamSnd(), theArg, theArg2);
        break;
    case 66:
        gamSndRemoveStreamOn(g_gamMan.getGamSnd(), theArg);
        break;
    case 67: {
        EffVec3 *pos = (EffVec3 *)theArg2;
        int scene = gamGetMapNo(&g_gamMan);
        gamSndAddStreamAt(g_gamMan.getGamSnd(), theArg, pos, scene, 4);
        break;
    }
    case 68:
        return gamSndPlayStreamAt(g_gamMan.getGamSnd(), theArg, theArg2, 0, 0, 0);
    case 69:
        gamSndPlayStream(g_gamMan.getGamSnd(), theArg, theArg2, theArg3, theArg5, -1, 0, *(float *)&theArg4);
        break;
    case 70:
        return gamSndGetStreamId(g_gamMan.getGamSnd(), (const char *)theArg);
    case 71:
        gamSndPlayStreamAt(g_gamMan.getGamSnd(), theArg, -1, (EffVec4 *)theArg2, 0, 0);
        break;
    case 72:
        gamSndAddStreamAt(g_gamMan.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0x20);
        break;
    case 73:
        gamSndAddStreamOn(g_gamMan.getGamSnd(), theArg, theArg2, 0x20);
        break;
    case 80:
        return gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 0x16, 0);
    case 81:
        return gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 0x16, 0) != 0 ? 0 : 0xCCCCCCCC;
    case 82:
        return gamSndStreamMessage(g_gamMan.getGamSnd(), theArg, 0x16, 0) == 0 ? 0 : 0xCCCCCCCC;
    case 90:
        return gamSndPlayStreamAt(g_gamMan.getGamSnd(), theArg, 0, 0, 1, 0);
    case 91:
        return gamSndIsVoiceOn(g_gamMan.getGamSnd());
    case 92: {
        GamSndMan *snd = g_gamMan.getGamSnd();
        int id = gamSndGetStreamIn(snd, theArg);
        if (id == -1) {
            return 0;
        }
        GamSndMessage msg;
        msg.m_volL = theArg2;
        msg.m_volR = theArg3;
        msg.m_frames = theArg4;
        msg.m_id = id;
        gamSndStreamMessage(snd, id, 0x13, &msg);
        break;
    }
    case 200: {
        GamSndMan *snd = g_gamMan.getGamSnd();
        gamSndPlayStreamAt(snd, theArg, 0, 0, 0, 0x100);
        gamSndStreamMessage(snd, theArg, 4, (GamSndMessage *)1);
        break;
    }
    }
    return 0;
}


extern "C" int vmMovie(unsigned int cmd, int movieArg)
{
  BedMemoryInfo info;
  int base;
  int *field;
  int *field2;
  int taskId;
  int prio;
  int movieTask;
  g_bedMemory.getInfo(&info, 0);
  switch (cmd)
  {
    case 1:
      base = (int) (field2 = (int *)&g_gamMan);
      if (taskIsAlive(&g_gamTaskMan, ((GamMan *)base)->m_movieTaskID) == 0)
    {
      field = &((GamMan *)base)->m_movieTaskID;
      sndStopKinds(&g_sndMan, 1);
      if (taskIsAlive(&g_gamTaskMan, *field) == 0)
      {
        movieTask = (int)operator new(0x80);
        taskMovieCtor((TskMovie *)movieTask, (const char *)movieArg);
        prio = -1;
        taskAdd(&g_gamTaskMan, 1, prio, 1, 0, (CmnITask *)movieTask, 0, field, 0x11);
        return 0xCCCCCCCD;
      }
    }
      break;

    case 2:
      base = (int) (&g_gamMan);
      field2 = &((GamMan *)base)->m_movieTaskID;
      if (taskIsAlive(&g_gamTaskMan, *field2) != 0)
    {
      taskKill(&g_gamTaskMan, *field2);
    }
      movieTask = scrWaitSteps(&g_scrMan, 5U);
      if (movieTask == 0)
    {
      return 0;
    }
      return 0xCCCCCCCC;

    case 3:
      return taskIsAlive(&g_gamTaskMan, *((int *) (&g_gamMan.m_movieTaskID)));

    case 4:
      taskId = *((int *) (&g_gamMan.m_movieTaskID));
      if (taskIsAlive(&g_gamTaskMan, taskId) == 0)
    {
      return ((*((int *) (((char *) taskFind(&g_gamTaskMan, taskId)) + 8))) >= 0x65) ? (0) : (0xCCCCCCCC);
    }
      break;

    case 5:
      return movieGetFrameNo();

    case 0:

    case 6:

    case 7:

    case 8:

    case 9:

    case 10:
      break;

  }

  return 0;
}
