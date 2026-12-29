// unk/TskMsgMan.cpp: the scripted scene tasks (TskFrameFunc and the like), the
// movie, the message window and the attached object.
#include "include_asm.h"
#include "sdk/vu0copy.h"
#include "mag/maghit.h"
#include "utl/gamemath.h"
#include "m2c.h"
#include "utl/utlbtl.h"
#include "unk/0020ED9C.h"
#include "unk/TskMtnMove.h"
#include "game/gamflags.h"
#include "sdk/stddef.h"
#include "mag/magsystem.h"
#include "ror.h"
#include "unk/TskMsgMan.h"
#include "sdk/string.h"
#include "game/gamsnd.h"
#include "sdk/math.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamoid.h"
#include "unk/S2dMan.h"
#include "snd/sndman.h"
#include "snd/rxmpeg.h"
#include "msg/msgman.h"
#include "unk/001D3B44.h"
#include "unk/MagLifeWindowDebug.h"
#include "unk/DisplayMessage.h"
extern "C" int scePrintf(const char *, ...);
extern "C" int s2dBgSetPictureName(S2dBg *, int, const char *);
extern "C" void s2dBgFadeIn(S2dBg *, int, int);
extern "C" void s2dBgFadeOut(S2dBg *, int, int);
static inline S2dBg *getS2dBg(MagScene *scene)
{
    return &scene->m_bg;
}
static inline int s2dBgStart(S2dBg *bg)
{
    int started;
    if (bg->m_loadState == 0) {
        bg->m_loadState = 1;
        started = 1;
    } else {
        started = 0;
    }
    return started;
}
static inline int s2dBgNext(S2dBg *bg)
{
    int advanced;
    if (bg->m_loadState == 2) {
        bg->m_loadState = 3;
        advanced = 1;
    } else {
        advanced = 0;
    }
    return advanced;
}
static inline bool s2dBgIsState(S2dBg *bg, unsigned int state)
{
    return bg->m_loadState == state;
}
static inline bool isState5(int state)
{
    return state == 5;
}
static inline void s2dBgFinish(S2dBg *bg)
{
    if (bg->m_loadState == 5) {
        bg->m_loadState = 6;
    }
}
static inline void s2dBgFinishWait(S2dBg *bg)
{
    if (bg->m_loadState == 6) {
        bg->m_loadState = 7;
    }
}
extern "C" int utlHitLine(UtlHitLine *);
extern "C" void processFadeRequest(MagScene *, int *);
extern "C" void gamSetPcRot(GamMan *, float *);
extern "C" void gamControlOn(GamMan *, int);
extern "C" int mnuSelectClose(MnuSelect *);
extern "C" void mnuSelectDtor(MnuSelect *, int);
extern "C" void scrStartSingle(ScrMan *, unsigned int, int, int, int);
extern "C" int scrIsRunning(ScrMan *, unsigned int, int);
extern "C" void gamRequestJump(GamMan *, int, int, int, int, int);
extern "C" void gamEndItemUse(GamMan *, int);
extern "C" int mnuSelectGetResult(MnuSelect *);
extern "C" int mnuSelectStep(MnuSelect *, int);
extern "C" void gamCloseMessage(GamMan *);
extern "C" void objTurnTo(unsigned int, float, float);
extern "C" int s2dMesClearFlag2(S2dMes *, int);
extern "C" int s2dMesSetFlag2(S2dMes *, int);
extern "C" int s2dMesFadeOut(S2dMes *, int, int);
extern "C" void chrPlayMotion(int, int, int, int, unsigned int, float, const char *);
extern "C" float gamGetRadius(GamMan *, unsigned int, int *);
extern "C" int objCanStandAt(ObjStat *, float *);
extern "C" void msgWinRelease(MsgWin *, int);
static inline void pause_v2(unsigned int winId, MagSystem *sys)
{
    sceneHideWindow(&sys->m_scene, winId, 1);
    S2dMes *mes = &sys->m_scene.m_s2dMes;
    s2dMesSetFlag2(mes, 0);
    s2dMesSetFlag2(mes, 2);
    s2dMesSetFlag2(mes, 1);
    s2dMesSetFlag2(mes, 3);
    s2dMesSetFlag2(mes, 5);
    s2dMesSetFlag2(mes, 4);
    s2dMesSetFlag2(mes, 6);
    s2dMesSetFlag2(mes, 7);
    s2dMesSetFlag2(mes, 8);
    s2dMesSetFlag2(mes, 9);
    s2dMesSetFlag2(mes, 0xA);
    s2dMesSetFlag2(mes, 0xB);
    s2dMesSetFlag2(mes, 0xC);
    s2dMesSetFlag2(mes, 0xD);
}
static inline void resume_v2(unsigned int winId, MagSystem *sys)
{
    sceneHideWindow(&sys->m_scene, winId, 0);
    S2dMes *mes = &sys->m_scene.m_s2dMes;
    s2dMesClearFlag2(mes, 0);
    s2dMesClearFlag2(mes, 2);
    s2dMesClearFlag2(mes, 1);
    s2dMesClearFlag2(mes, 3);
    s2dMesClearFlag2(mes, 5);
    s2dMesClearFlag2(mes, 4);
    s2dMesClearFlag2(mes, 6);
    s2dMesClearFlag2(mes, 7);
    s2dMesClearFlag2(mes, 8);
    s2dMesClearFlag2(mes, 9);
    s2dMesClearFlag2(mes, 0xA);
    s2dMesClearFlag2(mes, 0xB);
    s2dMesClearFlag2(mes, 0xC);
    s2dMesClearFlag2(mes, 0xD);
}
#ifdef TARGET_PC
extern int _vt$9TskMsgMan;
extern int _vt$8TskMovie;
extern int _vt$10TskSysFunc;
extern int _vt$12TskFrameFunc;
extern int _vt$9TskAttach;
extern int _vt$11TskSeqEvent;
#endif
extern int s_sysFuncMessageLightPtr;
// u_long128: include/target.h
struct m2c_block8 { int w[2]; };
extern int s_genFrameFuncPlaySePtr;
extern int D_002FE5E0;
extern int s_seqEventGrowColFunc;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern int D_0073E91C;
extern GamTaskMan g_gamTaskMan;

extern "C" int printf(const char *, ...);
extern "C" void strCopyMax(char *, const char *, int);
extern "C" int mnuSelectCtor(MnuSelect *);
extern "C" int mnuSelectOpen(MnuSelect *);
extern "C" void gamSetPcPos(GamMan *, float *);
extern "C" void gamSetCameraMode(GamMan *, unsigned int, unsigned short, int);

// The four parameters of type 8's menu, and of the door camera of type 7.
struct TskFrameDoor {
    int m_oid;
    float m_yaw;                        // the door's
    float m_dist;                       // the camera's distance
    float m_height;                     // and height
    float m_pitch;
};

static inline DogCamera *sceneCamera(MagScene *scene) { return &scene->m_camera; }
static inline bool isPcJnfc(GamMan *game) { return game->m_pcType == 2; }
static inline void setPcPosAMJ(GamMan *game, float *pos) { vu0CopyVector(game->m_pcPosAMJ, pos); }
static inline void setVec4(float *dst, float x, float y, float z, float w) { dst[0] = x; dst[1] = y; dst[2] = z; dst[3] = w; }

static inline MagFogParam *sceneFog(MagScene *scene) { return &scene->m_fogBlock.m_cur; }
static inline void setStep(TskFrameFunc *task, int on) { if (on) task->m_step = 200; else task->m_step = 100; }
extern "C" void frameFuncCtor(TskFrameFunc *self, int theType, void *theParam, int theArg)
{
    *(void **)self = (void *)&_vt$12TskFrameFunc;
    self->m_type = theType;
    self->m_step = 0;
    int *prm = (int *)theParam;
    switch (theType) {
    case 0:
        break;
    case 2:
        self->m_param.i[0] = prm[0];
        self->m_func = &TskFrameFunc::execType2;
        break;
    case 3:
        self->m_param.i[0] = prm[0];
        self->m_func = &TskFrameFunc::execType3;
        break;
    case 4:
        self->m_param.i[0] = prm[0];
        self->m_func = &TskFrameFunc::execType4;
        break;
    case 5:
        self->m_param.i[0] = prm[0];
        self->m_func = &TskFrameFunc::execType5;
        break;
    case 6:
        self->m_func = &TskFrameFunc::execType6;
        gamControlOff(&g_gamMan, 0x100000);
        setStep(self, theParam != 0);
        g_gamSysWork->m_menuEvt = 0;
        break;
    case 7: {
        TskVec4 pos;
        TskVec4 eye;
        TskVec4 rot;
        DogActor *actor = &g_magSystem.m_scene.m_actor[g_gamMan.getPcChrNo()];
        int mtnR, mtnO, mtnL, mtnT;
        if (isPcJnfc(&g_gamMan)) {
            mtnR = actor->getMotionNoByFullName("jnfc_doorr_open__x");
            mtnO = actor->getMotionNoByFullName("jnfc_dooro_open__y");
            mtnL = actor->getMotionNoByFullName("jnfc_doorl_open__x");
            mtnT = actor->getMotionNoByFullName("jnfc_doort_open__y");
        } else {
            mtnR = actor->getMotionNoByFullName("pc_doorr_open__x");
            mtnO = actor->getMotionNoByFullName("pc_dooro_open__y");
            mtnL = actor->getMotionNoByFullName("pc_doorl_open__x");
            mtnT = actor->getMotionNoByFullName("pc_doort_open__y");
        }
        TskFrameDoor *door = (TskFrameDoor *)theParam;
        int kind;
        int oid = door->m_oid;
        float pitch = door->m_pitch;
        float dist = door->m_dist;
        float height = door->m_height;
        float ang = door->m_yaw;           // the angle at hand
        float yaw = ang;
        kind = gamGetUid(&g_gamMan, oid);
        gamGetPos(&g_gamMan, oid, pos.f);
        float side = wrapPi(ang - 3.14159265358979323846 / 2);
        float back = wrapPi(ang - 3.14159265358979323846);
        ang = side;
        gamSetCameraMode(&g_gamMan, 1, 0, 0);
        eye.f[0] = pos.f[0] + sinf(yaw) * dist;
        eye.f[2] = pos.f[2] + cosf(yaw) * dist;
        eye.f[1] = pos.f[1] + height;
        eye.f[3] = 0.0f;
        DogCamera *cam = sceneCamera(&g_magSystem.m_scene);
        cam->setPos(eye.f);
        rot.f[0] = pitch;
        rot.f[1] = back;
        rot.f[2] = 0.0f;
        rot.f[3] = 0.0f;
        cam->setRot(rot.f);
        gamGetRot(&g_gamMan, oid, rot.f);
        if (kind == 0x1201) {
            self->m_param.i[1] = ABS(back - rot.f[1]) - 0.1f > 3.14159265358979323846 ? mtnO : mtnT;
            vu0CopyVector(eye.f, pos.f);
            vecMoveByYaw(eye.f, yaw, -50.0f);
            setPcPosAMJ(&g_gamMan, eye.f);
            if (ABS(wrapPi(back - rot.f[1])) < 0.1f) {
                self->m_param.i[1] = mtnO;
                printf("<<1>>\n");
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f - sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f - cosf(side) * -25.0f;
            } else {
                self->m_param.i[1] = mtnT;
                printf("<<2>>\n");
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * -25.0f;
            }
        } else {
            eye.f[0] = pos.f[0];
            eye.f[2] = pos.f[2];
            eye.f[1] = pos.f[1];
            setPcPosAMJ(&g_gamMan, eye.f);
            if (ABS(wrapPi(back - rot.f[1])) < 0.1f) {
                self->m_param.i[1] = mtnR;
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * 25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * 25.0f;
            } else {
                self->m_param.i[1] = mtnL;
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * -25.0f;
            }
        }
        ang = back;
        rot.f[1] = ang;
        rot.f[3] = rot.f[0] = rot.f[2] = 0.0f;
        self->m_param.i[0] = getPCOid(&g_gamMan);
        gamSetPcRot(&g_gamMan, rot.f);
        gamSetObjFlag(&g_gamMan, getPCOid(&g_gamMan), 0x80);
        chrPlayMotion(gamGetChrID(&g_gamMan, oid), 2, oid, 0, 0, 1.0f / 60.0f, 0);
        objPlayMotion(self->m_param.i[0], self->m_param.i[1], 0, 0, 0, 1.0f / 60.0f, rot.f[1]);
        eye.f[1] = pos.f[1];
        gamSetPcPos(&g_gamMan, eye.f);
        self->m_step = 100;
        self->m_cnt = 0;
        self->m_func = &TskFrameFunc::execType7;
        break;
    }
    case 8: {
        int text = prm[0];
        int flags = prm[1];
        int winX = prm[2];
        int winY = prm[3];
        int winZ = 0x8001;
        MnuSelect *sub = (MnuSelect *)operator new(sizeof(MnuSelect));
        mnuSelectCtor(sub);
        self->m_mnuSub = sub;
        mnuSelectOpen(sub);
        MnuSelect *menu = self->m_mnuSub;
        menu->m_winX = winX;
        menu->m_winY = winY;
        menu->m_winZ = winZ;
        mnuSelectSetText(menu, (const char *)text, flags);
        self->m_func = &TskFrameFunc::execType8;
        break;
    }
    case 9:
        self->m_func = &TskFrameFunc::execType9;
        break;
    case 17:
        self->m_func = &TskFrameFunc::execType17;
        break;
    case 21:
        self->m_func = &TskFrameFunc::execType21;
        break;
    case 22:
        self->m_func = &TskFrameFunc::execType22;
        break;
    case 10:
        self->m_func = &TskFrameFunc::execType10;
        break;
    case 11:
        self->m_param.i[0] = prm[0];
        self->m_param.i[1] = prm[1];
        self->m_param.i[2] = prm[2];
        self->m_param.i[3] = prm[3];
        self->m_func = &TskFrameFunc::execType11;
        break;
    case 12:
        self->m_param.fog[0] = *sceneFog(&g_magSystem.m_scene);
        memcpy(&self->m_param.fog[1], theParam, sizeof(MagFogParam));
        self->m_param.i[16] = theArg;
        self->m_cnt = 0;
        self->m_func = &TskFrameFunc::execType12;
        break;
    case 14:
        self->m_param.i[2] = (int)theParam;
        self->m_step = 100;
        self->m_func = &TskFrameFunc::execType14;
        break;
    case 15:
        self->m_step = 100;
        self->m_param.i[9] = theArg;
        self->m_param.i[8] = 0;
        strCopyMax((char *)self->m_param.i, (const char *)theParam, 0x100);
        self->m_func = &TskFrameFunc::execType15;
        break;
    case 16:
        self->m_step = 200;
        self->m_param.i[9] = theArg;
        self->m_func = &TskFrameFunc::execType15;
        break;
    case 18:
        self->m_step = 100;
        self->m_param.i[0] = theArg;
        self->m_func = &TskFrameFunc::execType18;
        break;
    case 19:
        self->m_param.i[0] = prm[0];
        self->m_param.i[1] = prm[1];
        self->m_param.i[3] = prm[2];
        if (self->m_param.i[0] == 0xA64) {
            self->m_step = 300;
            self->m_func = &TskFrameFunc::execType19;
        } else {
            if (gamCountItems(&g_gamMan) == 12) {
                if (self->m_param.i[3]) self->m_step = 200;
                else self->m_step = 300;
            } else {
                if (self->m_param.i[3]) self->m_step = 100;
                else self->m_step = 150;
            }
            self->m_func = &TskFrameFunc::execType19;
        }
        break;
    }
}

TskFrameFunc::~TskFrameFunc()
{
}

void TskFrameFunc::term()
{
    TskFrameFunc *self = this;
    MnuSelect *sub;
    MnuSelect *subPtr;

    if (self->m_type == 8) {
        sub = self->m_mnuSub;
        if (sub != 0) {
            mnuSelectClose(sub);
            subPtr = self->m_mnuSub;
            if (subPtr != 0) {
                mnuSelectDtor(subPtr, 3);
            }
            self->m_mnuSub = 0;
        }
    }
}


int TskFrameFunc::exec(int, int, void *)
{
    TskFrameFunc *self = this;
    return (self->*(self->m_func))();
}

extern "C" int frameFuncKeyHole1In(TskFrameFunc *self)
{
    int arr[8];
    int state = self->m_step;
    switch (state) {
    case 0:
    {
        int halfFrames = self->m_param.i[0] / 2;
        self->m_cnt = halfFrames;
        requestFadeOut(g_magSystem.getScene(), halfFrames, 7, 0);
        self->m_step++;
        break;
    }
    case 1:
        if (--self->m_cnt != -1) {
            return 0;
        } else {
            MagScene *scene = g_magSystem.getScene();
            requestFadeIn(scene, 0, 7, 0);
            int halfFrames = self->m_param.i[0] / 2;
            arr[0] = 1;
            arr[2] = halfFrames;
            arr[1] = 2;
            self->m_cnt = halfFrames;
            processFadeRequest(scene, (int *)arr);
            self->m_step = 0x63;
        }
        break;
    case 0x63:
        return --self->m_cnt == -1;
    }
    return 0;
}


extern "C" int frameFuncKeyHole1Out(TskFrameFunc *self)
{
    int arr[8];
    switch (self->m_step) {
    case 0:
    {
        int quarterFrames = self->m_param.i[0] / 4;
        arr[2] = quarterFrames;
        arr[0] = 1;
        arr[1] = 6;
        MagScene *scene = g_magSystem.getScene();
        processFadeRequest(scene, (int *)arr);
        self->m_step++;
        self->m_cnt = self->m_param.i[0] / 2;
        break;
    }
    case 1:
        if (self->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *scene = g_magSystem.getScene();
            self->m_cnt = self->m_param.i[0] / 2;
            arr[0] = 1;
            arr[1] = 0;
            arr[2] = 0;
            processFadeRequest(scene, (int *)arr);
            requestFadeIn(scene, self->m_cnt, 7, 0);
            self->m_step = 0x63;
        }
        break;
    case 0x63:
        return self->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int frameFuncKeyHole2In(TskFrameFunc *self)
{
    int arr[8];
    switch (self->m_step) {
    case 0:
    {
        int halfFrames = self->m_param.i[0] / 2;
        self->m_cnt = halfFrames;
        requestFadeOut(g_magSystem.getScene(), halfFrames, 7, 0);
        self->m_step++;
        break;
    }
    case 1:
        if (self->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *scene = g_magSystem.getScene();
            requestFadeIn(scene, 0, 7, 0);
            int halfFrames = self->m_param.i[0] / 2;
            arr[0] = 2;
            arr[1] = 2;
            self->m_cnt = halfFrames;
            arr[2] = halfFrames;
            processFadeRequest(scene, (int *)arr);
            self->m_step = 0x63;
        }
        break;
    case 0x63:
        return self->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int frameFuncKeyHole2Out(TskFrameFunc *self)
{
    int arr[8];
    switch (self->m_step) {
    case 0:
    {
        int quarterFrames = self->m_param.i[0] / 4;
        arr[0] = 2;
        arr[1] = 6;
        arr[2] = quarterFrames;
        MagScene *scene = g_magSystem.getScene();
        processFadeRequest(scene, arr);
        self->m_step++;
        self->m_cnt = self->m_param.i[0] / 2;
        break;
    }
    case 1:
        if (self->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *scene = g_magSystem.getScene();
            self->m_cnt = self->m_param.i[0] / 2;
            arr[0] = 2;
            arr[1] = 0;
            arr[2] = 0;
            processFadeRequest(scene, arr);
            requestFadeIn(scene, self->m_cnt, 7, 0);
            self->m_step = 0x63;
        }
        break;
    case 0x63:
        return self->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int gamIsMessageOpen(GamMan *);
extern "C" int msgManRunFadeSystemMsg(TskFrameFunc *self)
{
    switch (self->m_step) {
    case 100:
        requestFadeIn(g_magSystem.getScene(), 0xA, 7, 0);
        gamOpenSystemMessage(&g_gamMan, 0xD, -1, -1, -1, -1);
        if (gamIsMessageOpen(&g_gamMan) == 0) return 0;
        ++self->m_step;
        break;
    case 101:
        if (gamIsMessageOpen(&g_gamMan)) return 0;
        ++self->m_step;
        break;
    case 102:
        gamControlOn(&g_gamMan, 0x100000);
        gamControlOff(&g_gamMan, 0x8000);
        return 1;
    case 200:
        requestFadeIn(g_magSystem.getScene(), 0xA, 7, 0);
        gamOpenSystemMessage(&g_gamMan, 0xE, -1, -1, -1, -1);
        if (gamIsMessageOpen(&g_gamMan) == 0) return 0;
        ++self->m_step;
        break;
    case 201:
        if (gamIsMessageOpen(&g_gamMan)) return 0;
        ++self->m_step;
        break;
    case 202:
        gamControlOn(&g_gamMan, 0x100000);
        return 1;
    }
    return 0;
}

extern "C" int frameFuncOpenDoor(TskFrameFunc *self)
{
    if (self->m_step == 0x64) {
        return gamIsMotionDone(&g_gamMan, self->m_param.u[0]) != 0;
    }
    self->m_cnt = self->m_cnt + 1;
    return 0;
}

extern "C" void taskPauseAll(GamTaskMan *, int);
extern "C" void effManRemoveAll(EffMan *);
extern "C" void gamEndWorld(GamMan *);
extern "C" void sceneSetFocusMode(MagScene *, int);
extern "C" void taskMovieCtor(TskMovie *, const char *);
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" int frameFuncDeath(TskFrameFunc *self)
{
    TskVec4 pos;
    TskVec4 probe;
    TskVec4 rot;
    char movie[64] = "DEATH_J.PSS";
    char movieB[64] = "DEATH_B.PSS";

    switch (self->m_step) {
    case 100:
        gamControlOff(&g_gamMan, 0x100000);
        self->m_cnt = 1;
        requestFadeOut(g_magSystem.getScene(), 0x78, 7, 0);
        self->m_step = 101;
        break;
    case 101: {
        self->m_cnt = 0x77;
        self->m_step = 102;
        ObjStat *pcObj = g_gamMan.getPCPtr();
        if (pcObj == 0 || self->m_param.i[2] == 0xB) break;
        vu0CopyVector(rot.f, g_gamMan.m_pcRot);
        vu0CopyVector(pos.f, g_gamMan.m_pcPos);
        objPlayMotion(getPCOid(&g_gamMan), 0x2C, 0x1E, 0, 0, 1.0f / 60.0f, 32769.0f);
        float angle = rot.f[1];
        int i;
        probe.f[1] = pos.f[1];
        probe.f[0] = pos.f[0] + sinf(angle) * 50.0f;
        probe.f[2] = pos.f[2] + cosf(angle) * 50.0f;
        if (objCanStandAt(pcObj, probe.f)) return 0;
        probe.f[0] = pos.f[0] + sinf(angle) * 140.0f;
        probe.f[2] = pos.f[2] + cosf(angle) * 140.0f;
        if (objCanStandAt(pcObj, probe.f)) return 0;
        for (i = 0; i < 15; i++) {
            angle = wrapPi(angle + 3.14159265358979323846f / 8);
            probe.f[0] = pos.f[0] + sinf(angle) * 50.0f;
            probe.f[2] = pos.f[2] + cosf(angle) * 50.0f;
            if (objCanStandAt(pcObj, probe.f)) {
                probe.f[0] = pos.f[0] + sinf(angle) * 140.0f;
                probe.f[2] = pos.f[2] + cosf(angle) * 140.0f;
                if (objCanStandAt(pcObj, probe.f)) {
                    objTurnTo(getPCOid(&g_gamMan), angle, 1.0f);
                    return 0;
                }
            }
        }
        break;
    }
    case 102:
        if (self->m_cnt-- <= 0) {
            taskPauseAll(&g_gamTaskMan, 1);
            effManRemoveAll(g_magSystem.m_scene.getEffMan());
            gamEndWorld(&g_gamMan);
            self->m_cnt = 0;
            self->m_step = 103;
        }
        break;
    case 103:
        if (self->m_cnt-- <= 0) {
            self->m_cnt = 0x28;
            MagScene *scene = g_magSystem.getScene();
            sceneSetFocusMode(scene, 0);
            requestFadeIn(scene, self->m_cnt, 7, 0);
            TskMovie *task = (TskMovie *)operator new(sizeof(TskMovie));
            taskMovieCtor(task, movie);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, self->m_param.i, 0x11);
            self->m_step = 104;
        }
        break;
    case 104:
        if (taskIsAlive(&g_gamTaskMan, self->m_param.i[0])) return 0;
        self->m_cnt = 0x3C;
        requestFadeOut(g_magSystem.getScene(), 0x3C, 7, 0);
        self->m_step = 105;
        break;
    case 105:
        if (self->m_cnt-- <= 0) return 0;
#ifdef ROR_ENHANCE
        ror_enhance_retry();
#endif
        gamRequestJump(&g_gamMan, 1, -1, -1, 0x63, 0xCCCCCCCC);
        self->m_step = 999;
        break;
    case 999:
        return 1;
    }
    return 0;
}

extern "C" int frameFuncPicture(TskFrameFunc *self)
{
    switch (self->m_step) {
    case 100:
        if (s2dBgStart(getS2dBg(&g_magSystem.m_scene)) == 1) {
            self->m_step = 101;
        }
        break;
    case 101:
        if (s2dBgIsState(getS2dBg(&g_magSystem.m_scene), 2)) {
            s2dBgSetPictureName(getS2dBg(&g_magSystem.m_scene), 0, (const char *)self->m_param.i);
            self->m_step = 102;
        }
        break;
    case 102:
        if (s2dBgNext(getS2dBg(&g_magSystem.m_scene)) == 1) {
            self->m_step = 103;
        }
        break;
    case 103:
        if (isState5(D_0073E91C)) {
            self->m_step = 104;
        }
        break;
    case 104:
        s2dBgFinish(getS2dBg(&g_magSystem.m_scene));
        s2dBgFadeIn(getS2dBg(&g_magSystem.m_scene), 0, self->m_param.i[9]);
        return 1;
    case 105:
        break;
    case 200:
        s2dBgFadeOut(getS2dBg(&g_magSystem.m_scene), 0, self->m_param.i[9]);
        self->m_cnt = self->m_param.i[9];
        self->m_step = 201;
        break;
    case 201:
        if (self->m_cnt-- <= 0) {
            s2dBgFinishWait(getS2dBg(&g_magSystem.m_scene));
            return 1;
        }
        break;
    case 202:
        break;
    }
    return 0;
}

extern "C" int frameFuncSelect(TskFrameFunc *self)
{
    if (mnuSelectStep(self->m_mnuSub,
                          (int)MagSystem::m_current_system->m_pad) != 0) {
        g_gamSysWork->m_selectResult = mnuSelectGetResult(self->m_mnuSub);
        return 1;
    }
    return 0;
}

int TskFrameFunc::execType9()
{
    gamEndItemUse(&g_gamMan, 1);
    return 1;
}

int TskFrameFunc::execType17()
{
    g_gamMan.unsetSysFlg2(0x100);
    return 1;
}

int TskFrameFunc::execType22()
{
    if (g_gamMan.chkSysFlg(4)) {
        g_gamMan.unsetSysFlg2(0x800);
    }
    g_gamMan.unsetSysFlg2(0x400000);
    return 1;
}

extern "C" int gamIsFading(GamMan *);
extern "C" int s2dMesSetShown(S2dMes *, int, int);
extern "C" int s2dMesSetAnimated(S2dMes *, int, int);
extern "C" int s2dMesSetTrackNo(S2dMes *, int, int);
extern "C" int s2dMesResetColor(S2dMes *, int);
static inline S2dMes *s2dMesOf(MagScene *scene) { return &scene->m_s2dMes; }
extern "C" int msgManRunPcInspectMsg(TskFrameFunc *self)
{
    switch (self->m_step) {
    case 0:
        if (g_gamMan.chkSysFlg2(0x80000)) {
            if ((unsigned int)(g_magSystem.getPcState() - 5) >= 3) {
                g_gamMan.unsetSysFlg2(0x80000);
            g_gamMan.unsetSysFlg2(0x40000);
                return 1;
            }
            self->m_step = 1;
            break;
        }
        return 1;
    case 1:
        if (!gamIsFading(&g_gamMan)) {
        if ((unsigned int)(g_magSystem.getPcState() - 5) >= 3) {
            g_gamMan.unsetSysFlg2(0x80000);
            g_gamMan.unsetSysFlg2(0x40000);
            return 1;
        }
            gamControlOff(&g_gamMan, 0x100000);
            objPlayMotion(getPCOid(&g_gamMan), 1, 0x1E, 0, 0, 1.0f / 60.0f, 32769.0f);
            int prm[16];
            memset(prm, 0, sizeof(prm));
            if (g_gamMan.chkSysFlg2(0x40000)) self->m_param.i[2] = g_magSystem.getScene()->openSystemMessage(0x16, prm, 1);
            else self->m_param.i[2] = g_magSystem.getScene()->openSystemMessage(0xB, prm, 1);
            g_gamMan.unsetSysFlg2(0x80000);
            g_gamMan.unsetSysFlg2(0x40000);
            self->m_cnt = 1;
            self->m_step = 3;
        }
        break;
    case 2:
        if (g_magSystem.getScene()->isWindowOpen(self->m_param.i[2])) self->m_step = 3;
        break;
    case 3:
        if (self->m_cnt-- > 0) {
            S2dMes *mes = s2dMesOf(&g_magSystem.m_scene);
            s2dMesClearFlag2(mes, 2);
            s2dMesResetColor(mes, 2);
            s2dMesSetShown(mes, 2, 1);
            s2dMesSetAnimated(mes, 2, 1);
            s2dMesSetTrackNo(mes, 2, 2);
        }
        if (!g_magSystem.getScene()->isWindowOpen(self->m_param.i[2])) self->m_step = 4;
        break;
    case 4:
        if (!g_gamMan.chkSysFlg2(8)) {
            gamCloseMessage(&g_gamMan);
            gamControlOn(&g_gamMan, 0x100000);
            return 1;
        }
        break;
    }
    return 0;
}

int TskFrameFunc::execType10()
{
    float rotation[4];
    memset(rotation, 0, sizeof(rotation));
    gamSetPcRot(&g_gamMan, rotation);
    return 1;
}

extern "C" int frameFuncScriptJump(TskFrameFunc *self)
{
    int step;

    step = self->m_step;
    switch (step) {                              
    case 0:
        scrStartSingle(&g_scrMan, self->m_param.u[0], self->m_param.i[1], 0, 0);
        self->m_step = self->m_step + 1;
block_6:
        return 0;
    case 1:
        if (scrIsRunning(&g_scrMan, self->m_param.u[0], 0) == 0) {
            gamRequestJump(&g_gamMan, 2, self->m_param.i[2], 0, -1, self->m_param.i[3]);
            g_gamMan.m_jumpAreaAct[1] = 0;
            g_gamMan.m_jumpAreaAct[0] = 0;
            return 1;
        }
        goto block_6;
    default:
        return 0;
    }
}

extern "C" int frameFuncFadeFog(TskFrameFunc *self)
{
    float stack[8];
    int cnt;
    int total;
    float ratio;
    float invRatio;

    cnt = self->m_cnt;
    total = self->m_param.i[16];
    if (cnt < total) {
        ratio = (float)cnt / (float)total;
        invRatio = 1.0f - ratio;
        float fog0 = self->m_param.f[8] * ratio + self->m_param.f[0] * invRatio;
        float fog1 = self->m_param.f[9] * ratio + self->m_param.f[1] * invRatio;
        float fog2 = self->m_param.f[10] * ratio + self->m_param.f[2] * invRatio;
        float fog3 = self->m_param.f[11] * ratio + self->m_param.f[3] * invRatio;
        float fog4 = self->m_param.f[12] * ratio + self->m_param.f[4] * invRatio;
        float fog5 = self->m_param.f[13] * ratio + self->m_param.f[5] * invRatio;
        float fog6 = self->m_param.f[14] * ratio + self->m_param.f[6] * invRatio;
        float fog7 = self->m_param.f[15] * ratio + self->m_param.f[7] * invRatio;
        stack[0] = fog0;
        stack[1] = fog1;
        stack[2] = fog2;
        stack[3] = fog3;
        stack[4] = fog4;
        stack[5] = fog5;
        stack[6] = fog6;
        stack[7] = fog7;
        sceneFadeFog(g_magSystem.getScene(), (MagFogParam *)stack, 0);
        self->m_cnt++;
        return 0;
    }
    return 1;
}

int TskFrameFunc::execType18()
{
    return 1;
}


extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" int cineScoHide(S2dCineSco *, int);
extern "C" int frameFuncGetItem(TskFrameFunc *self)
{
    int data[16];
    switch (self->m_step) {
    case 100:
        memset(data, 0, sizeof(data));
        gamSndPlaySeAt(g_gamMan.getGamSnd(), 17, 0, 0, 0);
        data[0] = self->m_param.us[0];
        data[1] = 1;
        self->m_param.i[2] = g_magSystem.getScene()->openSystemMessage(17, data, 1);
        self->m_step = 101;
        break;
    case 101:
        if (g_magSystem.getScene()->isWindowOpen(self->m_param.i[2]) != 0) {
            break;
        }
    case 150:
        gamAddItem(&g_gamMan, self->m_param.us[0], 0);
        return 1;
    case 200:
        memset(data, 0, sizeof(data));
        gamSndPlaySeAt(g_gamMan.getGamSnd(), 17, 0, 0, 0);
        data[0] = self->m_param.us[0];
        self->m_param.i[2] = g_magSystem.getScene()->openSystemMessage(19, data, 1);
        self->m_step = 201;
        break;
    case 201:
        if (g_magSystem.getScene()->isWindowOpen(self->m_param.i[2]) == 0) {
            cineScoHide(&g_magSystem.getScene()->m_cineSco, 0);
            reinterpret_cast<ScrVarBufB *>(g_scrMan.m_varBufB)->setFlag(0x3C);
            sceneRequestMenu(g_magSystem.getScene(), 0x10000, 0);
            g_scrMan.m_flags |= 1;
            self->m_step = 202;
        }
        break;
    case 202:
        if (g_gamMan.gamIsMenuOpen() == 0) {
            return 0;
        }
        self->m_step = 203;
        break;
    case 203:
        if (g_gamMan.gamIsMenuOpen() != 0) {
            break;
        }
        g_scrMan.m_flags &= ~1;
        gamAddItem(&g_gamMan, self->m_param.us[0], 0);
    case 300:
        return 1;
    }
    return 0;
}

TskGenFrameFunc::TskGenFrameFunc(int theMode, void *theParam, int theUnused)
{
    m_param = (int)theParam;
    if (theMode == 1) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_genFrameFuncPlaySePtr;
    }
}

TskGenFrameFunc::~TskGenFrameFunc()
{
}

int TskGenFrameFunc::exec(int, int, void *)
{
    TskGenFrameFunc *self = this;
    return (self->*(self->m_func))();
}

extern "C" int genFrameFuncPlaySe(TskGenFrameFunc *self)
{
    sndPlaySe(&g_sndMan, self->m_param);
    return 1;
}


extern "C" void sysFuncCtor(TskSysFunc *self, int type, int arg2, int mesParam)
{
    *(void **)self = (void *)&_vt$10TskSysFunc;
    self->m_step = 0;
    self->m_type = type;
    if (type >= 2) {
        return;
    }
    if (type < 0) {
        return;
    }
    self->m_mesParam = mesParam;
    self->m_step = 0x64;
    self->m_startLevel = 0x1E;
    self->m_endLevel = 0xF;
    self->m_waitCnt = 0x1B;
    *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_sysFuncMessageLightPtr;
}

TskSysFunc::~TskSysFunc()
{
}

void TskSysFunc::term()
{
    TskSysFunc *self = this;
    int type = self->m_type;

    if (type == 1) {
        MagScene *base = &g_magSystem.m_scene;
        S2dMes *mes = &base->m_s2dMes;

        if (mes->m_showReq == type) {
            mes->m_fadeFrames = 0;
            mes->m_showReq = 0;
        }
    }
}

int TskSysFunc::exec(int, int, void *)
{
    TskSysFunc *self = this;
    return (self->*(self->m_func))();
}

extern "C" int sysFuncMessageLight(TskSysFunc *self)
{
    int level;
    switch (self->m_step) {
    case 0x64: {
        volatile S2dMes *mes = g_magSystem.m_scene.getS2dMes();
        mes->m_roomNo = self->m_mesParam;
        level = self->m_startLevel;
        if (mes->m_showReq == 0) {
            mes->m_fadeFrames = level;
            mes->m_showReq = 1;
        }
        self->m_step = 0x65;
        self->m_cnt = self->m_waitCnt;
        break;
    }
    case 0x65:
        if (self->m_cnt-- <= 0) {
            unsigned int fadeFrames = self->m_endLevel;
            volatile S2dMes *mes = g_magSystem.m_scene.getS2dMes();
            if (mes->m_showReq == 1) {
                mes->m_fadeFrames = fadeFrames;
                mes->m_showReq = 0;
            }
            return 1;
        }
        break;
    }
    level = 0;
    return level;
}

extern "C" void taskMovieCtor(TskMovie *self, const char *fileName)
{
    int off = offsetof(GamMan, m_snd);
    int vRate = 1;
    *(void **)self = (void *)&_vt$8TskMovie;
    gamSndCommand((GamSndMan *)((int)&g_gamMan + off), 0x1D, 1, 0x40, 0, -1);
    sndStopKinds(&g_sndMan, 8);
    self->m_unk04 = 0;
    char *dstName = self->m_fileName;
    strncpy(dstName, fileName, 0x40);
    MagScene *scene = &g_magSystem.m_scene;
    s2dMesFadeOut(&scene->m_s2dMes, 3, 0x1E);
    self->m_step = 0x64;
    int *flagsPtr = &g_magGameBits->m_flags;
    *flagsPtr |= 0x08000000;
    scene->getS2dMan()->playMovie((const char *)dstName);
    MagSystem::m_v_rate = vRate;
}

TskMovie::~TskMovie()
{
    TskMovie::term();
}

void TskMovie::term()
{
    int *flagsPtr = &g_magGameBits->m_flags;

    *flagsPtr &= 0xF7FFFFFF;
    gamCloseMessage(&g_gamMan);
    g_magSystem.m_scene.getS2dMan()->closeMovie();
    int vRate = 2;
    MagSystem::m_v_rate = vRate;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", s_genFrameFuncPlaySePtr);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", s_sysFuncMessageLightPtr);

extern int D_0079A0C0;
extern "C" int TskMovie__vfunc_04(TskMovie *self) {
    // The game keeps these member offsets in registers; offsetof keeps that.
    int movieOff = offsetof(MagScene, m_s2d_man);
    int sceneOff = offsetof(MagSystem, m_scene);
    int actorOff = offsetof(GamMan, m_snd);
    int padOff = offsetof(MagSystem, m_pad_ref);
    switch(self->m_step) {
    case 100:
        if(s2dIsMovieReady((S2dMan *)((int)&g_magSystem.m_scene + movieOff)) == 1) self->m_step = 101;
        break;
    case 101:
        if(((S2dMan *)((int)&g_magSystem.m_scene + movieOff))->startMovie() >= 0) {
            self->m_cnt = 2;
            self->m_step = 102;
        }
        break;
    case 102:
        if(self->m_cnt-- <= 0) {
            requestFadeIn((MagScene *)((int)&g_magSystem + sceneOff), 10, 7, 0);
            self->m_step = 103;
        }
        break;
    case 103: {
        int one = 1;
        BedPad **pad = (BedPad **)((char *)&g_magSystem + padOff);
        if(!(~(*pad)->m_press & 8)) {
            requestFadeOut((MagScene *)((int)&g_magSystem + sceneOff), 0, 7, 0);
            self->m_step = 104;
        } else if(movieIsEnding(&g_rxMpegPlayer) == one) {
            self->m_step = 104;
        }
        break;
    }
    case 104: {
        GamSndMan *sndMan = (GamSndMan *)&D_0079A0C0;
        self->m_savedVolL = sndMan->m_masterLeft;
        self->m_savedVolR = sndMan->m_masterRight;
        gamSndCommand(sndMan, 13, 0, 0, 20, -1);
        self->m_cnt = 0;
        self->m_step = 105;
        break;
    }
    case 105:
        if(self->m_cnt++ >= 31) {
            int *flags = &g_magGameBits->m_flags;
            // __builtin_expect: the game branches with bltz here, not bltzl.
            if(__builtin_expect(*flags >= 0, 0)) requestFadeIn((MagScene *)((int)&g_magSystem + sceneOff), 30, 7, 0);
            else *flags &= 0x7FFFFFFF;
            ((S2dMan *)((int)&g_magSystem.m_scene + movieOff))->closeMovie();
            int rate = 2;
            MagSystem::m_v_rate = rate;
            self->m_step = 106;
            GamSndMan *actor = (GamSndMan *)((int)&g_gamMan + actorOff);
            gamSndCommand(actor, 13, self->m_savedVolL, self->m_savedVolR, 10, -1);
            gamSndCommand(actor, 30, 1, 64, 0, -1);
        }
        break;
    case 106:
        return 1;
    default:
        return 1;
    }
    return 0;
}

extern "C" void seqEventCtor(TskSeqEvent *self, int oid, int type, const TskSeqEvent::Params *params)
{
    *(void **)self = (void *)&_vt$11TskSeqEvent;
    self->m_type = type;
    if (type == 0) {
        self->m_frameCnt = 0;
        self->m_frameMax = params->m_frameMax;
        self->m_colScaleDist = params->m_colScaleDist;
        self->m_obj = g_gamMan.getACHRstat((unsigned int)oid);
        if (!(self->m_colScaleDist <= 1.0f)) {
            *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_seqEventGrowColFunc;
            return;
        }
    }
    *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&D_002FE5E0;
}

void TskSeqEvent::term()
{
}

int TskSeqEvent::exec(int, int, void *)
{
    TskSeqEvent *self = this;
    return (self->*(self->m_func))();
}

extern "C" int func_001F4910()
{
    return 1;
}


extern "C" int seqEventGrowCol(TskSeqEvent *self)
{
    int prev = self->m_frameCnt++;
    if (prev < self->m_frameMax) {
        if (gamExists(&g_gamMan, self->m_obj->getOID()) != 0) {
            float ratio = (float)self->m_frameCnt / (float)self->m_frameMax;
            self->m_unk4C = ratio;
            tagColParam::Quad col;
            col.m_type = 2;
            col.m_count = 4;
            col.m_size = self->m_colScaleDist * ratio;
            self->m_obj->setColPrmImdy(*(tagColParam *)&col);
            return 0;
        }
    }
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE5E0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", s_seqEventGrowColFunc);

typedef MsgWin MnuMsgWin;
extern "C" void msgWinCtor(MnuMsgWin *);
extern "C" int taskMsgCtor(TskMsgMan *self, const char *msgText, int arg2, GamMsgRect *rect, int isAlpha, int mode, int time)
{
    int winNo;
    MsgWin *cur;
    int openedWin;
    register int rem PS2_REG("$17");
    char *text;
    register MagScene *scene PS2_REG("$16");

    rem = 1;
    cur = self->m_sub;
    *(void **)self = (void *)&_vt$9TskMsgMan;
    do {
        msgWinCtor((MnuMsgWin *)cur++);
        rem -= 1;
    } while (rem != -1);
    text = self->m_text;
    strcpy(self->m_text, "#C");
    strncpy(self->m_text + strlen(text), msgText, 0x200);
    self->m_rect = *rect;
    self->m_msgPtr = text;
    scene = g_magSystem.getScene();
    self->m_mode = mode;
    self->m_cnt = 0;
    openedWin = sceneOpenWindow(scene, rect->m_h, rect->m_texH, rect->m_unk18, -1);
    self->m_time = time;
    self->m_window_no = openedWin;
    self->m_cnt = 0;
    rect->m_w = 0x8001;
    g_magSystem.setWindowRect(self->m_window_no, rect->m_x, rect->m_y, 0x8001, rect->m_h, rect->m_texH);
    sceneSetWindowTexRect(scene, self->m_window_no, 0, 0, rect->m_h, rect->m_texH);
    winNo = self->m_window_no;
    if (isAlpha != 0) {
        sceneSetPageAlpha(scene, winNo, 1);
        sceneSetPageBgColor(scene, self->m_window_no, 0);
    } else {
        sceneSetPageAlpha(scene, winNo, 0);
        sceneSetPageBgColor(scene, self->m_window_no, 1);
    }
    sceneClearPage(g_magSystem.getScene(), self->m_window_no);
    msgWinOpenAll(self->m_sub);
    msgWinShowText(self->m_sub, self->m_window_no, self->m_msgPtr, rect->m_unk14);
    scePrintf("TskMsgMan::TskMsgMan \n");
    scePrintf("m_window_no : %d %s \n", self->m_window_no, (int)self->m_msgPtr);
    return scePrintf("======= ======= ======= ======= ======= ======= ======= ======= ======= \n");
}

// Written out as a function: as a real destructor GCC 2.96 destroys m_sub
// itself, testing this + 0x224 against 0 in another order than the game.

extern "C" void dtor_9TskMsgMan(TskMsgMan *self, int flags) asm("_$_9TskMsgMan");
extern "C" void dtor_9TskMsgMan(TskMsgMan *self, int flags)
{
    MsgWin *end;
    MsgWin *begin;

    *(void **)self = (void *)&_vt$9TskMsgMan;
    self->TskMsgMan::term();
    begin = self->m_sub;
    if (begin != 0) {
        end = begin + 2;
        while (begin != end) {
            end--;
            msgWinDtor((MsgWin *)end, 2);
        }
    }
    if (flags & 1) {
        return operator delete(self);
    }
}

void TskMsgMan::term()
{
    TskMsgMan *self = this;
    MagSystem *sys = &g_magSystem;

    msgWinCloseAll(self->m_sub);
    MagScene *scene = &sys->m_scene;
    sceneHideWindow(scene, (unsigned int)self->m_window_no, 1);
    sceneClearPage(scene, (unsigned int)self->m_window_no);
    sceneCloseWindow(scene, (unsigned int)self->m_window_no);
    self->m_mode = 0;
}

void TskMsgMan::pause(bool paused)
{
    TskMsgMan *self = this;
    unsigned int winNo = (unsigned int)self->m_window_no;
    if (paused != 0) {
        pause_v2(winNo, &g_magSystem);
        return;
    }
    resume_v2(winNo, &g_magSystem);
}

static inline unsigned int padTrigU_04(int padPtr) { return ((const BedPad *)padPtr)->m_trigger; }
int TskMsgMan::exec(int, int, void *)
{
    TskMsgMan *self = this;
    int done = 0;
    int off = offsetof(MagSystem, m_pad_ref);
    int *pad = (int *)((char *)&g_magSystem + off);
    switch ((unsigned int)self->m_mode) {
    case 0:
        break;
    case 1:
    {
        int curCnt = self->m_cnt;
        self->m_cnt = curCnt + 1;
        done = self->m_time < curCnt;
        break;
    }
    case 2:
        if (msgWinGetState(self->m_sub, self->m_window_no) == 0) {
            done = (((padTrigU_04(*pad) >> 0xE) & 1) && (self->m_cnt >= 0xB));
        }
        self->m_cnt++;
        break;
    case 3:
        if (msgWinGetState(self->m_sub, self->m_window_no) == 0) {
            done = ((self->m_cnt >= 0xB) && ((padTrigU_04(*pad) >> 0xE) & 1));
        }
        if (done == 0) {
            done = self->m_cnt > self->m_time;
        }
        self->m_cnt++;
        break;
    case 4:
        done = msgWinGetState(self->m_sub, self->m_window_no) == 0;
        self->m_cnt++;
        break;
    }
    if (done != 0) {
        msgWinRelease(self->m_sub, self->m_window_no);
        return 1;
    }
    msgWinStepAll(self->m_sub);
    return 0;
}

extern "C" void taskMsgSetText(TskMsgMan *self, const char *msgText, int msgParam, int arg3, int isAlpha)
{
    MsgWin *sub = self->m_sub;
    MagScene *scene;
    unsigned int winNo;

    strncpy(self->m_text, msgText, 0x200);
    self->m_msgPtr = msgText;
    self->m_unk208 = msgParam;
    msgWinCloseAll(sub);
    scene = g_magSystem.getScene();
    sceneHideWindow(scene, (unsigned int)self->m_window_no, 1);
    sceneClearPage(scene, (unsigned int)self->m_window_no);
    sceneCloseWindow(scene, (unsigned int)self->m_window_no);
    self->m_rect.m_w = 0x8001;
    winNo = sceneOpenWindow(scene, self->m_rect.m_h, self->m_rect.m_texH, self->m_rect.m_unk18, -1);
    self->m_window_no = winNo;
    g_magSystem.setWindowRect(winNo, self->m_rect.m_x, self->m_rect.m_y, self->m_rect.m_w, self->m_rect.m_h, self->m_rect.m_texH);
    sceneSetWindowTexRect(scene, (unsigned int)self->m_window_no, 0, 0, self->m_rect.m_h, self->m_rect.m_texH);
    if (isAlpha != 0) {
        sceneSetPageAlpha(scene, (unsigned int)self->m_window_no, 1);
        sceneSetPageBgColor(scene, (unsigned int)self->m_window_no, 0);
    } else {
        sceneSetPageAlpha(scene, (unsigned int)self->m_window_no, 0);
        sceneSetPageBgColor(scene, (unsigned int)self->m_window_no, 1);
    }
    sceneClearPage(g_magSystem.getScene(), (unsigned int)self->m_window_no);
    msgWinOpenAll(sub);
    msgWinShowText((MsgWin *)sub, 0, self->m_msgPtr, self->m_rect.m_unk14);
}

struct TskAttachCtor {
    void *vt;
    unsigned int m_oid;
    int m_chrID;
    const char *m_nodeName;
    int m_attachID;
    TskAttachCtor(unsigned int oid, int *attachIdPtr, const char *nodeName) asm("tskAttachCtor");
};

TskAttachCtor::TskAttachCtor(unsigned int oid, int *attachIdPtr, const char *nodeName)
    : m_oid(oid)
{
    vt = (void *)&_vt$9TskAttach;
    m_chrID = gamGetChrID(&g_gamMan, oid);
    m_nodeName = nodeName;
    m_attachID = *attachIdPtr;
}

TskAttach::~TskAttach()
{
}

void TskAttach::term()
{
}

int TskAttach::exec(int, int, void *)
{
    TskAttach *self = this;
    struct { char pad0[48]; int sp30; } stack;

    g_magSystem.getActorNodeMatrix(self->m_chrID, (tag_I3dMatrixF4x4_s *)&stack, self->m_nodeName);
    g_magSystem.m_scene.setLightParam(2, self->m_attachID, 0, (float *)&stack.sp30, 0);
    return 0;
}

extern "C" int objIsNear(unsigned int objOid, unsigned int targetOid, float fparg0)
{
    UtlHitLine hit;
    TskVec4 pos1;
    TskVec4 pos0;
    TskVec4 rot0;

    gamGetPos(&g_gamMan, targetOid, (float *)&pos1);
    gamGetRot(&g_gamMan, objOid, (float *)&rot0);
    gamGetPos(&g_gamMan, objOid, (float *)&pos0);
    pos1.f[3] = gamGetRadius(&g_gamMan, targetOid, 0);
    pos0.f[3] = fparg0;
    hit.m_origin_pos = pos0.f;
    hit.m_dir = 0;
    hit.m_angle = fparg0;
    hit.m_target_pos = pos1.f;
    return utlHitLine((UtlHitLine *)&hit) != 0;
}

extern "C" int objIsNearNode(unsigned int objOid, unsigned int targetOid, int nodeName, float fparg0)
{
    TskVec4 pos0;
    TskVec4 pos1;
    UtlHitLine hit;
    DogActor *actor = &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, objOid)];

    int idx = actor->getNodeIndexByName((const char *)nodeName);
    pos0.f[0] = pos0.f[1] = pos0.f[2] = 0.0f;
    pos0.f[3] = 1.0f;
    actor->vfunc18(*(DogVector *)&pos0, idx);
    gamGetPos(&g_gamMan, targetOid, (float *)&pos1);
    pos1.f[3] = 50.0f;
    pos0.f[3] = fparg0;
    hit.m_origin_pos = pos0.f;
    hit.m_dir = 0;
    hit.m_angle = 0.0f;
    hit.m_target_pos = pos1.f;
    hit.m_scale = 0.0f;
    return utlHitLine((UtlHitLine *)&hit) != 0;
}

extern "C" int objGetNodePos(unsigned int oid, float *outPos, const char *nodeName)
{
    DogActor *actor = (DogActor *)gamGetActor(&g_gamMan, oid);
    if (actor == 0) {
        return 0;
    }
    if (g_gamMan.m_sysFlg2 & 0x3000) {
        return 0;
    }
    int idx = actor->getNodeIndexByName(nodeName);
    if (idx < 0) {
        return 0;
    }
    float vec[4];
    vec[0] = vec[1] = vec[2] = 0.0f;
    vec[3] = 1.0f;
    actor->vfunc18(*(DogVector *)vec, idx);
    outPos[0] = vec[0];
    outPos[1] = vec[1];
    outPos[2] = vec[2];
    outPos[3] = vec[3];
    return 1;
}

extern "C" int objPutLimbBack(int oid, unsigned int limbIdx) {
    ACHRstat *obj = g_gamMan.getACHRstat(oid);
    int chrId = obj->m_chrID;
    int node = -1;
    switch (limbIdx) {
    case 0:
        if (!obj->hasDamageFlag(1)) return 0;
        node = g_magSystem.m_scene.getActor(chrId)->getNodeIndexByName("Bip01 Neck");
        obj->m_damageFlg[0] &= ~1;
        break;
    case 1:
        if (!obj->hasDamageFlag(2)) return 0;
        node = g_magSystem.m_scene.getActor(chrId)->getNodeIndexByName("Bip01 R UpperArm");
        obj->m_damageFlg[0] &= ~2;
        break;
    case 2:
        if (!obj->hasDamageFlag(4)) return 0;
        node = g_magSystem.m_scene.getActor(chrId)->getNodeIndexByName("Bip01 L UpperArm");
        obj->m_damageFlg[0] &= ~4;
        break;
    case 3:
        if (!obj->hasDamageFlag(8)) return 0;
        node = g_magSystem.m_scene.getActor(chrId)->getNodeIndexByName("Bip01 R Thigh");
        obj->m_damageFlg[0] &= ~8;
        break;
    case 4:
        if (!obj->hasDamageFlag(16)) return 0;
        node = g_magSystem.m_scene.getActor(chrId)->getNodeIndexByName("Bip01 L Thigh");
        obj->m_damageFlg[0] &= ~16;
        break;
    }
    g_magSystem.m_scene.getActor(chrId)->setNodeScale(node, 1.0f);
    return 1;
}
