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
static inline int s2dBgStart(S2dBg *p)
{
    int ret;
    if (p->m_loadState == 0) {
        p->m_loadState = 1;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
static inline int s2dBgNext(S2dBg *p)
{
    int ret;
    if (p->m_loadState == 2) {
        p->m_loadState = 3;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
static inline bool s2dBgIsState(S2dBg *p, unsigned int v)
{
    return p->m_loadState == v;
}
static inline bool isState5(int v)
{
    return v == 5;
}
static inline void s2dBgFinish(S2dBg *p)
{
    if (p->m_loadState == 5) {
        p->m_loadState = 6;
    }
}
static inline void s2dBgFinishWait(S2dBg *p)
{
    if (p->m_loadState == 6) {
        p->m_loadState = 7;
    }
}
extern "C" int func_0010456C(UtlHitLine *);
extern "C" void processFadeRequest(MagScene *, int *);
extern "C" void gamSetPcRot(GamMan *, float *);
extern "C" void gamControlOn(GamMan *, int);
extern "C" int mnuSelectClose(MnuSub104 *);
extern "C" void mnuSelectDtor(MnuSub104 *, int);
extern "C" void scrStartSingle(ScrMan *, unsigned int, int, int, int);
extern "C" int scrIsRunning(ScrMan *, unsigned int, int);
extern "C" void gamRequestJump(GamMan *, int, int, int, int, int);
extern "C" void gamEndItemUse(GamMan *, int);
extern "C" int mnuSelectGetResult(MnuSub104 *);
extern "C" int mnuSelectStep(MnuSub104 *, int);
extern "C" void gamCloseMessage(GamMan *);
extern "C" void func_001F0F9C(unsigned int, float, float);
extern "C" int s2dMesClearFlag2(S2dMes *, int);
extern "C" int s2dMesSetFlag2(S2dMes *, int);
extern "C" int s2dMesFadeOut(S2dMes *, int, int);
extern "C" void chrPlayMotion(int, int, int, int, unsigned int, float, const char *);
extern "C" float func_001D4A3C(GamMan *, unsigned int, int *);
extern "C" int objCanStandAt(ObjStat *, float *);
extern "C" void msgWinRelease(MsgWin *, int);
static inline void pause_v2(unsigned int no, MagSystem *sys)
{
    sceneHideWindow(&sys->m_scene, no, 1);
    S2dMes *s = &sys->m_scene.m_s2dMes;
    s2dMesSetFlag2(s, 0);
    s2dMesSetFlag2(s, 2);
    s2dMesSetFlag2(s, 1);
    s2dMesSetFlag2(s, 3);
    s2dMesSetFlag2(s, 5);
    s2dMesSetFlag2(s, 4);
    s2dMesSetFlag2(s, 6);
    s2dMesSetFlag2(s, 7);
    s2dMesSetFlag2(s, 8);
    s2dMesSetFlag2(s, 9);
    s2dMesSetFlag2(s, 0xA);
    s2dMesSetFlag2(s, 0xB);
    s2dMesSetFlag2(s, 0xC);
    s2dMesSetFlag2(s, 0xD);
}
static inline void resume_v2(unsigned int no, MagSystem *sys)
{
    sceneHideWindow(&sys->m_scene, no, 0);
    S2dMes *s = &sys->m_scene.m_s2dMes;
    s2dMesClearFlag2(s, 0);
    s2dMesClearFlag2(s, 2);
    s2dMesClearFlag2(s, 1);
    s2dMesClearFlag2(s, 3);
    s2dMesClearFlag2(s, 5);
    s2dMesClearFlag2(s, 4);
    s2dMesClearFlag2(s, 6);
    s2dMesClearFlag2(s, 7);
    s2dMesClearFlag2(s, 8);
    s2dMesClearFlag2(s, 9);
    s2dMesClearFlag2(s, 0xA);
    s2dMesClearFlag2(s, 0xB);
    s2dMesClearFlag2(s, 0xC);
    s2dMesClearFlag2(s, 0xD);
}
extern DogActor D_006FE6A0[];
#ifdef TARGET_PC
extern int _vt$9TskMsgMan;
extern int _vt$8TskMovie;
extern int _vt$10TskSysFunc;
extern int _vt$12TskFrameFunc;
extern int _vt$9TskAttach;
extern int _vt$11TskSeqEvent;
#endif
extern int D_002FE590;
// u_long128: include/target.h
struct m2c_block8 { int w[2]; };
extern int D_002FE588;
extern int D_002FE5E0;
extern int D_002FE5E8;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern MagScene D_006FBD80;
extern int D_0073E91C;
extern GamTaskMan D_007A3D80;

extern "C" int printf(const char *, ...);
extern "C" void func_0021838C(char *, const char *, int);
extern "C" int mnuSelectCtor(MnuSub104 *);
extern "C" int mnuSelectOpen(MnuSub104 *);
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
static inline bool isPcJnfc(GamMan *gm) { return gm->m_pcType == 2; }
static inline void setPcPosAMJ(GamMan *gm, float *pos) { vu0CopyVector(gm->m_pcPosAMJ, pos); }
static inline void setVec4(float *v, float x, float y, float z, float w) { v[0] = x; v[1] = y; v[2] = z; v[3] = w; }

static inline MagFogParam *sceneFog(MagScene *scene) { return &scene->m_fogBlock.m_cur; }
static inline void setStep(TskFrameFunc *t, int on) { if (on) t->m_step = 200; else t->m_step = 100; }
extern "C" void frameFuncCtor(TskFrameFunc *arg0, int theType, void *theParam, int theArg)
{
    *(void **)arg0 = (void *)&_vt$12TskFrameFunc;
    arg0->m_type = theType;
    arg0->m_step = 0;
    int *prm = (int *)theParam;
    switch (theType) {
    case 0:
        break;
    case 2:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType2;
        break;
    case 3:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType3;
        break;
    case 4:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType4;
        break;
    case 5:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType5;
        break;
    case 6:
        arg0->m_func = &TskFrameFunc::execType6;
        gamControlOff(&D_007812C0, 0x100000);
        setStep(arg0, theParam != 0);
        D_007B205C->m_unk54 = 0;
        break;
    case 7: {
        TskVec4 pos;
        TskVec4 eye;
        TskVec4 rot;
        DogActor *actor = &D_006FE6A0[D_007812C0.getPcChrNo()];
        int mtnR, mtnO, mtnL, mtnT;
        if (isPcJnfc(&D_007812C0)) {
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
        kind = gamGetUid(&D_007812C0, oid);
        gamGetPos(&D_007812C0, oid, pos.f);
        float side = wrapPi(ang - 3.14159265358979323846 / 2);
        float back = wrapPi(ang - 3.14159265358979323846);
        ang = side;
        gamSetCameraMode(&D_007812C0, 1, 0, 0);
        eye.f[0] = pos.f[0] + sinf(yaw) * dist;
        eye.f[2] = pos.f[2] + cosf(yaw) * dist;
        eye.f[1] = pos.f[1] + height;
        eye.f[3] = 0.0f;
        DogCamera *cam = sceneCamera(&D_006FBD80);
        cam->setPos(eye.f);
        rot.f[0] = pitch;
        rot.f[1] = back;
        rot.f[2] = 0.0f;
        rot.f[3] = 0.0f;
        cam->setRot(rot.f);
        gamGetRot(&D_007812C0, oid, rot.f);
        if (kind == 0x1201) {
            arg0->m_param.i[1] = ABS(back - rot.f[1]) - 0.1f > 3.14159265358979323846 ? mtnO : mtnT;
            vu0CopyVector(eye.f, pos.f);
            vecMoveByYaw(eye.f, yaw, -50.0f);
            setPcPosAMJ(&D_007812C0, eye.f);
            if (ABS(wrapPi(back - rot.f[1])) < 0.1f) {
                arg0->m_param.i[1] = mtnO;
                printf("<<1>>\n");
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f - sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f - cosf(side) * -25.0f;
            } else {
                arg0->m_param.i[1] = mtnT;
                printf("<<2>>\n");
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * -25.0f;
            }
        } else {
            eye.f[0] = pos.f[0];
            eye.f[2] = pos.f[2];
            eye.f[1] = pos.f[1];
            setPcPosAMJ(&D_007812C0, eye.f);
            if (ABS(wrapPi(back - rot.f[1])) < 0.1f) {
                arg0->m_param.i[1] = mtnR;
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * 25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * 25.0f;
            } else {
                arg0->m_param.i[1] = mtnL;
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * -25.0f;
            }
        }
        ang = back;
        rot.f[1] = ang;
        rot.f[3] = rot.f[0] = rot.f[2] = 0.0f;
        arg0->m_param.i[0] = getPCOid(&D_007812C0);
        gamSetPcRot(&D_007812C0, rot.f);
        gamSetObjFlag(&D_007812C0, getPCOid(&D_007812C0), 0x80);
        chrPlayMotion(gamGetChrID(&D_007812C0, oid), 2, oid, 0, 0, 1.0f / 60.0f, 0);
        func_001F5BDC(arg0->m_param.i[0], arg0->m_param.i[1], 0, 0, 0, 1.0f / 60.0f, rot.f[1]);
        eye.f[1] = pos.f[1];
        gamSetPcPos(&D_007812C0, eye.f);
        arg0->m_step = 100;
        arg0->m_cnt = 0;
        arg0->m_func = &TskFrameFunc::execType7;
        break;
    }
    case 8: {
        int text = prm[0];
        int flags = prm[1];
        int p2 = prm[2];
        int p3 = prm[3];
        int p4 = 0x8001;
        MnuSub104 *sub = (MnuSub104 *)operator new(sizeof(MnuSub104));
        mnuSelectCtor(sub);
        arg0->m_mnuSub = sub;
        mnuSelectOpen(sub);
        MnuSub104 *menu = arg0->m_mnuSub;
        menu->m_unk54 = p2;
        menu->m_unk58 = p3;
        menu->m_unk5C = p4;
        mnuSelectSetText(menu, (const char *)text, flags);
        arg0->m_func = &TskFrameFunc::execType8;
        break;
    }
    case 9:
        arg0->m_func = &TskFrameFunc::execType9;
        break;
    case 17:
        arg0->m_func = &TskFrameFunc::execType17;
        break;
    case 21:
        arg0->m_func = &TskFrameFunc::execType21;
        break;
    case 22:
        arg0->m_func = &TskFrameFunc::execType22;
        break;
    case 10:
        arg0->m_func = &TskFrameFunc::execType10;
        break;
    case 11:
        arg0->m_param.i[0] = prm[0];
        arg0->m_param.i[1] = prm[1];
        arg0->m_param.i[2] = prm[2];
        arg0->m_param.i[3] = prm[3];
        arg0->m_func = &TskFrameFunc::execType11;
        break;
    case 12:
        arg0->m_param.fog[0] = *sceneFog(&D_006FBD80);
        memcpy(&arg0->m_param.fog[1], theParam, sizeof(MagFogParam));
        arg0->m_param.i[16] = theArg;
        arg0->m_cnt = 0;
        arg0->m_func = &TskFrameFunc::execType12;
        break;
    case 14:
        arg0->m_param.i[2] = (int)theParam;
        arg0->m_step = 100;
        arg0->m_func = &TskFrameFunc::execType14;
        break;
    case 15:
        arg0->m_step = 100;
        arg0->m_param.i[9] = theArg;
        arg0->m_param.i[8] = 0;
        func_0021838C((char *)arg0->m_param.i, (const char *)theParam, 0x100);
        arg0->m_func = &TskFrameFunc::execType15;
        break;
    case 16:
        arg0->m_step = 200;
        arg0->m_param.i[9] = theArg;
        arg0->m_func = &TskFrameFunc::execType15;
        break;
    case 18:
        arg0->m_step = 100;
        arg0->m_param.i[0] = theArg;
        arg0->m_func = &TskFrameFunc::execType18;
        break;
    case 19:
        arg0->m_param.i[0] = prm[0];
        arg0->m_param.i[1] = prm[1];
        arg0->m_param.i[3] = prm[2];
        if (arg0->m_param.i[0] == 0xA64) {
            arg0->m_step = 300;
            arg0->m_func = &TskFrameFunc::execType19;
        } else {
            if (gamCountItems(&D_007812C0) == 12) {
                if (arg0->m_param.i[3]) arg0->m_step = 200;
                else arg0->m_step = 300;
            } else {
                if (arg0->m_param.i[3]) arg0->m_step = 100;
                else arg0->m_step = 150;
            }
            arg0->m_func = &TskFrameFunc::execType19;
        }
        break;
    }
}

TskFrameFunc::~TskFrameFunc()
{
}

void TskFrameFunc::term()
{
    TskFrameFunc *arg0 = this;
    MnuSub104 *temp_v0;
    MnuSub104 *temp_v0_2;

    if (arg0->m_type == 8) {
        temp_v0 = arg0->m_mnuSub;
        if (temp_v0 != 0) {
            mnuSelectClose(temp_v0);
            temp_v0_2 = arg0->m_mnuSub;
            if (temp_v0_2 != 0) {
                mnuSelectDtor(temp_v0_2, 3);
            }
            arg0->m_mnuSub = 0;
        }
    }
}


int TskFrameFunc::exec(int, int, void *)
{
    TskFrameFunc *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int frameFuncKeyHole1In(TskFrameFunc *arg0)
{
    int arr[8];
    int state = arg0->m_step;
    switch (state) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 2;
        arg0->m_cnt = t;
        requestFadeOut(D_006E9840.getScene(), t, 7, 0);
        arg0->m_step++;
        break;
    }
    case 1:
        if (--arg0->m_cnt != -1) {
            return 0;
        } else {
            MagScene *p = D_006E9840.getScene();
            requestFadeIn(p, 0, 7, 0);
            int t = arg0->m_param.i[0] / 2;
            arr[0] = 1;
            arr[2] = t;
            arr[1] = 2;
            arg0->m_cnt = t;
            processFadeRequest(p, (int *)arr);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return --arg0->m_cnt == -1;
    }
    return 0;
}


extern "C" int frameFuncKeyHole1Out(TskFrameFunc *arg0)
{
    int arr[8];
    switch (arg0->m_step) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 4;
        arr[2] = t;
        arr[0] = 1;
        arr[1] = 6;
        MagScene *p = D_006E9840.getScene();
        processFadeRequest(p, (int *)arr);
        arg0->m_step++;
        arg0->m_cnt = arg0->m_param.i[0] / 2;
        break;
    }
    case 1:
        if (arg0->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *p = D_006E9840.getScene();
            arg0->m_cnt = arg0->m_param.i[0] / 2;
            arr[0] = 1;
            arr[1] = 0;
            arr[2] = 0;
            processFadeRequest(p, (int *)arr);
            requestFadeIn(p, arg0->m_cnt, 7, 0);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return arg0->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int frameFuncKeyHole2In(TskFrameFunc *arg0)
{
    int arr[8];
    switch (arg0->m_step) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 2;
        arg0->m_cnt = t;
        requestFadeOut(D_006E9840.getScene(), t, 7, 0);
        arg0->m_step++;
        break;
    }
    case 1:
        if (arg0->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *p = D_006E9840.getScene();
            requestFadeIn(p, 0, 7, 0);
            int t = arg0->m_param.i[0] / 2;
            arr[0] = 2;
            arr[1] = 2;
            arg0->m_cnt = t;
            arr[2] = t;
            processFadeRequest(p, (int *)arr);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return arg0->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int frameFuncKeyHole2Out(TskFrameFunc *arg0)
{
    int arr[8];
    switch (arg0->m_step) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 4;
        arr[0] = 2;
        arr[1] = 6;
        arr[2] = t;
        MagScene *scene = D_006E9840.getScene();
        processFadeRequest(scene, arr);
        arg0->m_step++;
        arg0->m_cnt = arg0->m_param.i[0] / 2;
        break;
    }
    case 1:
        if (arg0->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *scene = D_006E9840.getScene();
            arg0->m_cnt = arg0->m_param.i[0] / 2;
            arr[0] = 2;
            arr[1] = 0;
            arr[2] = 0;
            processFadeRequest(scene, arr);
            requestFadeIn(scene, arg0->m_cnt, 7, 0);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return arg0->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int gamIsMessageOpen(GamMan *);
extern "C" int func_001F2D38(TskFrameFunc *arg0)
{
    switch (arg0->m_step) {
    case 100:
        requestFadeIn(D_006E9840.getScene(), 0xA, 7, 0);
        gamOpenSystemMessage(&D_007812C0, 0xD, -1, -1, -1, -1);
        if (gamIsMessageOpen(&D_007812C0) == 0) return 0;
        ++arg0->m_step;
        break;
    case 101:
        if (gamIsMessageOpen(&D_007812C0)) return 0;
        ++arg0->m_step;
        break;
    case 102:
        gamControlOn(&D_007812C0, 0x100000);
        gamControlOff(&D_007812C0, 0x8000);
        return 1;
    case 200:
        requestFadeIn(D_006E9840.getScene(), 0xA, 7, 0);
        gamOpenSystemMessage(&D_007812C0, 0xE, -1, -1, -1, -1);
        if (gamIsMessageOpen(&D_007812C0) == 0) return 0;
        ++arg0->m_step;
        break;
    case 201:
        if (gamIsMessageOpen(&D_007812C0)) return 0;
        ++arg0->m_step;
        break;
    case 202:
        gamControlOn(&D_007812C0, 0x100000);
        return 1;
    }
    return 0;
}

extern "C" int frameFuncOpenDoor(TskFrameFunc *arg0)
{
    if (arg0->m_step == 0x64) {
        return gamIsMotionDone(&D_007812C0, arg0->m_param.u[0]) != 0;
    }
    arg0->m_cnt = arg0->m_cnt + 1;
    return 0;
}

extern "C" void taskPauseAll(GamTaskMan *, int);
extern "C" void effManRemoveAll(EffMan *);
extern "C" void gamEndWorld(GamMan *);
extern "C" void sceneSetFocusMode(MagScene *, int);
extern "C" void func_001F438C(TskMovie *, const char *);
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" int frameFuncDeath(TskFrameFunc *arg0)
{
    TskVec4 pos;
    TskVec4 probe;
    TskVec4 rot;
    char movie[64] = "DEATH_J.PSS";
    char movieB[64] = "DEATH_B.PSS";

    switch (arg0->m_step) {
    case 100:
        gamControlOff(&D_007812C0, 0x100000);
        arg0->m_cnt = 1;
        requestFadeOut(D_006E9840.getScene(), 0x78, 7, 0);
        arg0->m_step = 101;
        break;
    case 101: {
        arg0->m_cnt = 0x77;
        arg0->m_step = 102;
        ObjStat *pc = D_007812C0.getPCPtr();
        if (pc == 0 || arg0->m_param.i[2] == 0xB) break;
        vu0CopyVector(rot.f, D_007812C0.m_pcRot);
        vu0CopyVector(pos.f, D_007812C0.m_pcPos);
        func_001F5BDC(getPCOid(&D_007812C0), 0x2C, 0x1E, 0, 0, 1.0f / 60.0f, 32769.0f);
        float angle = rot.f[1];
        int i;
        probe.f[1] = pos.f[1];
        probe.f[0] = pos.f[0] + sinf(angle) * 50.0f;
        probe.f[2] = pos.f[2] + cosf(angle) * 50.0f;
        if (objCanStandAt(pc, probe.f)) return 0;
        probe.f[0] = pos.f[0] + sinf(angle) * 140.0f;
        probe.f[2] = pos.f[2] + cosf(angle) * 140.0f;
        if (objCanStandAt(pc, probe.f)) return 0;
        for (i = 0; i < 15; i++) {
            angle = wrapPi(angle + 3.14159265358979323846f / 8);
            probe.f[0] = pos.f[0] + sinf(angle) * 50.0f;
            probe.f[2] = pos.f[2] + cosf(angle) * 50.0f;
            if (objCanStandAt(pc, probe.f)) {
                probe.f[0] = pos.f[0] + sinf(angle) * 140.0f;
                probe.f[2] = pos.f[2] + cosf(angle) * 140.0f;
                if (objCanStandAt(pc, probe.f)) {
                    func_001F0F9C(getPCOid(&D_007812C0), angle, 1.0f);
                    return 0;
                }
            }
        }
        break;
    }
    case 102:
        if (arg0->m_cnt-- <= 0) {
            taskPauseAll(&D_007A3D80, 1);
            effManRemoveAll(D_006FBD80.getEffMan());
            gamEndWorld(&D_007812C0);
            arg0->m_cnt = 0;
            arg0->m_step = 103;
        }
        break;
    case 103:
        if (arg0->m_cnt-- <= 0) {
            arg0->m_cnt = 0x28;
            MagScene *scene = D_006E9840.getScene();
            sceneSetFocusMode(scene, 0);
            requestFadeIn(scene, arg0->m_cnt, 7, 0);
            TskMovie *task = (TskMovie *)operator new(sizeof(TskMovie));
            func_001F438C(task, movie);
            taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, arg0->m_param.i, 0x11);
            arg0->m_step = 104;
        }
        break;
    case 104:
        if (taskIsAlive(&D_007A3D80, arg0->m_param.i[0])) return 0;
        arg0->m_cnt = 0x3C;
        requestFadeOut(D_006E9840.getScene(), 0x3C, 7, 0);
        arg0->m_step = 105;
        break;
    case 105:
        if (arg0->m_cnt-- <= 0) return 0;
#ifdef ROR_ENHANCE
        ror_enhance_retry();
#endif
        gamRequestJump(&D_007812C0, 1, -1, -1, 0x63, 0xCCCCCCCC);
        arg0->m_step = 999;
        break;
    case 999:
        return 1;
    }
    return 0;
}

extern "C" int frameFuncPicture(TskFrameFunc *arg0)
{
    switch (arg0->m_step) {
    case 100:
        if (s2dBgStart(getS2dBg(&D_006FBD80)) == 1) {
            arg0->m_step = 101;
        }
        break;
    case 101:
        if (s2dBgIsState(getS2dBg(&D_006FBD80), 2)) {
            s2dBgSetPictureName(getS2dBg(&D_006FBD80), 0, (const char *)arg0->m_param.i);
            arg0->m_step = 102;
        }
        break;
    case 102:
        if (s2dBgNext(getS2dBg(&D_006FBD80)) == 1) {
            arg0->m_step = 103;
        }
        break;
    case 103:
        if (isState5(D_0073E91C)) {
            arg0->m_step = 104;
        }
        break;
    case 104:
        s2dBgFinish(getS2dBg(&D_006FBD80));
        s2dBgFadeIn(getS2dBg(&D_006FBD80), 0, arg0->m_param.i[9]);
        return 1;
    case 105:
        break;
    case 200:
        s2dBgFadeOut(getS2dBg(&D_006FBD80), 0, arg0->m_param.i[9]);
        arg0->m_cnt = arg0->m_param.i[9];
        arg0->m_step = 201;
        break;
    case 201:
        if (arg0->m_cnt-- <= 0) {
            s2dBgFinishWait(getS2dBg(&D_006FBD80));
            return 1;
        }
        break;
    case 202:
        break;
    }
    return 0;
}

extern "C" int frameFuncSelect(TskFrameFunc *arg0)
{
    if (mnuSelectStep(arg0->m_mnuSub,
                          (int)MagSystem::m_current_system->m_pad) != 0) {
        D_007B205C->m_unkB4 = mnuSelectGetResult(arg0->m_mnuSub);
        return 1;
    }
    return 0;
}

extern "C" int frameFuncEndItemUse()
{
    gamEndItemUse(&D_007812C0, 1);
    return 1;
}

extern "C" int func_001F3788()
{
    D_007812C0.unsetSysFlg2(0x100);
    return 1;
}

extern "C" int func_001F37B8()
{
    if (D_007812C0.chkSysFlg(4)) {
        D_007812C0.unsetSysFlg2(0x800);
    }
    D_007812C0.unsetSysFlg2(0x400000);
    return 1;
}

extern "C" int gamIsFading(GamMan *);
extern "C" int s2dMesSetShown(S2dMes *, int, int);
extern "C" int s2dMesSetAnimated(S2dMes *, int, int);
extern "C" int s2dMesSetTrackNo(S2dMes *, int, int);
extern "C" int s2dMesResetColor(S2dMes *, int);
static inline S2dMes *s2dMesOf(MagScene *s) { return &s->m_s2dMes; }
extern "C" int func_001F3824(TskFrameFunc *arg0)
{
    switch (arg0->m_step) {
    case 0:
        if (D_007812C0.chkSysFlg2(0x80000)) {
            if ((unsigned int)(D_006E9840.getPcState() - 5) >= 3) {
                D_007812C0.unsetSysFlg2(0x80000);
            D_007812C0.unsetSysFlg2(0x40000);
                return 1;
            }
            arg0->m_step = 1;
            break;
        }
        return 1;
    case 1:
        if (!gamIsFading(&D_007812C0)) {
        if ((unsigned int)(D_006E9840.getPcState() - 5) >= 3) {
            D_007812C0.unsetSysFlg2(0x80000);
            D_007812C0.unsetSysFlg2(0x40000);
            return 1;
        }
            gamControlOff(&D_007812C0, 0x100000);
            func_001F5BDC(getPCOid(&D_007812C0), 1, 0x1E, 0, 0, 1.0f / 60.0f, 32769.0f);
            int prm[16];
            memset(prm, 0, sizeof(prm));
            if (D_007812C0.chkSysFlg2(0x40000)) arg0->m_param.i[2] = D_006E9840.getScene()->openSystemMessage(0x16, prm, 1);
            else arg0->m_param.i[2] = D_006E9840.getScene()->openSystemMessage(0xB, prm, 1);
            D_007812C0.unsetSysFlg2(0x80000);
            D_007812C0.unsetSysFlg2(0x40000);
            arg0->m_cnt = 1;
            arg0->m_step = 3;
        }
        break;
    case 2:
        if (D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2])) arg0->m_step = 3;
        break;
    case 3:
        if (arg0->m_cnt-- > 0) {
            S2dMes *mes = s2dMesOf(&D_006FBD80);
            s2dMesClearFlag2(mes, 2);
            s2dMesResetColor(mes, 2);
            s2dMesSetShown(mes, 2, 1);
            s2dMesSetAnimated(mes, 2, 1);
            s2dMesSetTrackNo(mes, 2, 2);
        }
        if (!D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2])) arg0->m_step = 4;
        break;
    case 4:
        if (!D_007812C0.chkSysFlg2(8)) {
            gamCloseMessage(&D_007812C0);
            gamControlOn(&D_007812C0, 0x100000);
            return 1;
        }
        break;
    }
    return 0;
}

extern "C" int frameFuncResetPcRot()
{
    float rotation[4];
    memset(rotation, 0, sizeof(rotation));
    gamSetPcRot(&D_007812C0, rotation);
    return 1;
}

extern "C" int frameFuncScriptJump(TskFrameFunc *arg0)
{
    int temp_v1;

    temp_v1 = arg0->m_step;
    switch (temp_v1) {                              
    case 0:
        scrStartSingle(&D_007A4440, arg0->m_param.u[0], arg0->m_param.i[1], 0, 0);
        arg0->m_step = arg0->m_step + 1;
block_6:
        return 0;
    case 1:
        if (scrIsRunning(&D_007A4440, arg0->m_param.u[0], 0) == 0) {
            gamRequestJump(&D_007812C0, 2, arg0->m_param.i[2], 0, -1, arg0->m_param.i[3]);
            D_007812C0.m_jumpAreaAct[1] = 0;
            D_007812C0.m_jumpAreaAct[0] = 0;
            return 1;
        }
        goto block_6;
    default:
        return 0;
    }
}

extern "C" int frameFuncFadeFog(TskFrameFunc *arg0)
{
    float stack[8];
    int temp_v1;
    int temp_a0;
    float temp_f0;
    float temp_f1;

    temp_v1 = arg0->m_cnt;
    temp_a0 = arg0->m_param.i[16];
    if (temp_v1 < temp_a0) {
        temp_f0 = (float)temp_v1 / (float)temp_a0;
        temp_f1 = 1.0f - temp_f0;
        float f0 = arg0->m_param.f[8] * temp_f0 + arg0->m_param.f[0] * temp_f1;
        float f1 = arg0->m_param.f[9] * temp_f0 + arg0->m_param.f[1] * temp_f1;
        float f2 = arg0->m_param.f[10] * temp_f0 + arg0->m_param.f[2] * temp_f1;
        float f3 = arg0->m_param.f[11] * temp_f0 + arg0->m_param.f[3] * temp_f1;
        float f4 = arg0->m_param.f[12] * temp_f0 + arg0->m_param.f[4] * temp_f1;
        float f5 = arg0->m_param.f[13] * temp_f0 + arg0->m_param.f[5] * temp_f1;
        float f6 = arg0->m_param.f[14] * temp_f0 + arg0->m_param.f[6] * temp_f1;
        float f7 = arg0->m_param.f[15] * temp_f0 + arg0->m_param.f[7] * temp_f1;
        stack[0] = f0;
        stack[1] = f1;
        stack[2] = f2;
        stack[3] = f3;
        stack[4] = f4;
        stack[5] = f5;
        stack[6] = f6;
        stack[7] = f7;
        sceneFadeFog(D_006E9840.getScene(), (MagFogParam *)stack, 0);
        arg0->m_cnt++;
        return 0;
    }
    return 1;
}

extern "C" int func_001F3D90()
{
    return 1;
}


extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" int cineScoHide(S2dCineSco *, int);
extern "C" int frameFuncGetItem(TskFrameFunc *arg0)
{
    int data[16];
    switch (arg0->m_step) {
    case 100:
        memset(data, 0, sizeof(data));
        gamSndPlaySeAt(D_007812C0.getGamSnd(), 17, 0, 0, 0);
        data[0] = arg0->m_param.us[0];
        data[1] = 1;
        arg0->m_param.i[2] = D_006E9840.getScene()->openSystemMessage(17, data, 1);
        arg0->m_step = 101;
        break;
    case 101:
        if (D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2]) != 0) {
            break;
        }
    case 150:
        gamAddItem(&D_007812C0, arg0->m_param.us[0], 0);
        return 1;
    case 200:
        memset(data, 0, sizeof(data));
        gamSndPlaySeAt(D_007812C0.getGamSnd(), 17, 0, 0, 0);
        data[0] = arg0->m_param.us[0];
        arg0->m_param.i[2] = D_006E9840.getScene()->openSystemMessage(19, data, 1);
        arg0->m_step = 201;
        break;
    case 201:
        if (D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2]) == 0) {
            cineScoHide(&D_006E9840.getScene()->m_cineSco, 0);
            reinterpret_cast<ScrVarBufB *>(D_007A4440.m_varBufB)->setFlag(0x3C);
            sceneRequestMenu(D_006E9840.getScene(), 0x10000, 0);
            D_007A4440.m_flags |= 1;
            arg0->m_step = 202;
        }
        break;
    case 202:
        if (D_007812C0.gamIsMenuOpen() == 0) {
            return 0;
        }
        arg0->m_step = 203;
        break;
    case 203:
        if (D_007812C0.gamIsMenuOpen() != 0) {
            break;
        }
        D_007A4440.m_flags &= ~1;
        gamAddItem(&D_007812C0, arg0->m_param.us[0], 0);
    case 300:
        return 1;
    }
    return 0;
}

TskGenFrameFunc::TskGenFrameFunc(int theMode, void *theParam, int theUnused)
{
    m_param = (int)theParam;
    if (theMode == 1) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FE588;
    }
}

TskGenFrameFunc::~TskGenFrameFunc()
{
}

int TskGenFrameFunc::exec(int, int, void *)
{
    TskGenFrameFunc *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int genFrameFuncPlaySe(TskGenFrameFunc *arg0)
{
    sndPlaySe(&D_007B2580, arg0->m_param);
    return 1;
}


extern "C" void func_001F4184(TskSysFunc *arg0, int arg1, int arg2, int arg3)
{
    *(void **)arg0 = (void *)&_vt$10TskSysFunc;
    arg0->m_step = 0;
    arg0->m_type = arg1;
    if (arg1 >= 2) {
        return;
    }
    if (arg1 < 0) {
        return;
    }
    arg0->m_mesParam = arg3;
    arg0->m_step = 0x64;
    arg0->m_startLevel = 0x1E;
    arg0->m_endLevel = 0xF;
    arg0->m_waitCnt = 0x1B;
    *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE590;
}

TskSysFunc::~TskSysFunc()
{
}

void TskSysFunc::term()
{
    TskSysFunc *arg0 = this;
    int temp_a0 = arg0->m_type;

    if (temp_a0 == 1) {
        MagScene *base = &D_006FBD80;
        S2dMes *p = &base->m_s2dMes;

        if (p->m_unk944 == temp_a0) {
            p->m_unk94C = 0;
            p->m_unk944 = 0;
        }
    }
}

int TskSysFunc::exec(int, int, void *)
{
    TskSysFunc *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int func_001F42C4(TskSysFunc *arg0)
{
    int level;
    switch (arg0->m_step) {
    case 0x64: {
        volatile S2dMes *mes = D_006FBD80.getS2dMes();
        mes->m_unk93C = arg0->m_mesParam;
        level = arg0->m_startLevel;
        if (mes->m_unk944 == 0) {
            mes->m_unk94C = level;
            mes->m_unk944 = 1;
        }
        arg0->m_step = 0x65;
        arg0->m_cnt = arg0->m_waitCnt;
        break;
    }
    case 0x65:
        if (arg0->m_cnt-- <= 0) {
            unsigned int val = arg0->m_endLevel;
            volatile S2dMes *mes = D_006FBD80.getS2dMes();
            if (mes->m_unk944 == 1) {
                mes->m_unk94C = val;
                mes->m_unk944 = 0;
            }
            return 1;
        }
        break;
    }
    level = 0;
    return level;
}

extern "C" void func_001F438C(TskMovie *arg0, const char *arg1)
{
    int off = offsetof(GamMan, m_snd);
    int v = 1;
    *(void **)arg0 = (void *)&_vt$8TskMovie;
    gamSndCommand((GamSndMan *)((int)&D_007812C0 + off), 0x1D, 1, 0x40, 0, -1);
    sndStopKinds(&D_007B2580, 8);
    arg0->m_unk04 = 0;
    char *s = arg0->m_fileName;
    strncpy(s, arg1, 0x40);
    MagScene *scene = &D_006FBD80;
    s2dMesFadeOut(&scene->m_s2dMes, 3, 0x1E);
    arg0->m_step = 0x64;
    int *p = &D_007B2060->m_flags;
    *p |= 0x08000000;
    scene->getS2dMan()->playMovie((const char *)s);
    MagSystem::m_v_rate = v;
}

TskMovie::~TskMovie()
{
    TskMovie::term();
}

void TskMovie::term()
{
    int *p = &D_007B2060->m_flags;

    *p &= 0xF7FFFFFF;
    gamCloseMessage(&D_007812C0);
    D_006FBD80.getS2dMan()->closeMovie();
    int v = 2;
    MagSystem::m_v_rate = v;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE588);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE590);

extern int D_0079A0C0;
extern "C" int TskMovie__vfunc_04(TskMovie *arg0) {
    // The game keeps these member offsets in registers; offsetof keeps that.
    int movieOff = offsetof(MagScene, m_s2d_man);
    int sceneOff = offsetof(MagSystem, m_scene);
    int actorOff = offsetof(GamMan, m_snd);
    int padOff = offsetof(MagSystem, m_pad_ref);
    switch(arg0->m_step) {
    case 100:
        if(func_001928B8((S2dMan *)((int)&D_006FBD80 + movieOff)) == 1) arg0->m_step = 101;
        break;
    case 101:
        if(((S2dMan *)((int)&D_006FBD80 + movieOff))->startMovie() >= 0) {
            arg0->m_cnt = 2;
            arg0->m_step = 102;
        }
        break;
    case 102:
        if(arg0->m_cnt-- <= 0) {
            requestFadeIn((MagScene *)((int)&D_006E9840 + sceneOff), 10, 7, 0);
            arg0->m_step = 103;
        }
        break;
    case 103: {
        int one = 1;
        BedPad **pad = (BedPad **)((char *)&D_006E9840 + padOff);
        if(!(~(*pad)->m_press & 8)) {
            requestFadeOut((MagScene *)((int)&D_006E9840 + sceneOff), 0, 7, 0);
            arg0->m_step = 104;
        } else if(func_00181780(&D_007B40C0) == one) {
            arg0->m_step = 104;
        }
        break;
    }
    case 104: {
        GamSndMan *p = (GamSndMan *)&D_0079A0C0;
        arg0->m_savedVolL = p->m_masterLeft;
        arg0->m_savedVolR = p->m_masterRight;
        gamSndCommand(p, 13, 0, 0, 20, -1);
        arg0->m_cnt = 0;
        arg0->m_step = 105;
        break;
    }
    case 105:
        if(arg0->m_cnt++ >= 31) {
            int *flags = &D_007B2060->m_flags;
            // __builtin_expect: the game branches with bltz here, not bltzl.
            if(__builtin_expect(*flags >= 0, 0)) requestFadeIn((MagScene *)((int)&D_006E9840 + sceneOff), 30, 7, 0);
            else *flags &= 0x7FFFFFFF;
            ((S2dMan *)((int)&D_006FBD80 + movieOff))->closeMovie();
            int rate = 2;
            MagSystem::m_v_rate = rate;
            arg0->m_step = 106;
            GamSndMan *actor = (GamSndMan *)((int)&D_007812C0 + actorOff);
            gamSndCommand(actor, 13, arg0->m_savedVolL, arg0->m_savedVolR, 10, -1);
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

extern "C" void func_001F47F0(TskSeqEvent *arg0, int arg1, int arg2, const TskSeqEvent::Params *params)
{
    *(void **)arg0 = (void *)&_vt$11TskSeqEvent;
    arg0->m_type = arg2;
    if (arg2 == 0) {
        arg0->m_frameCnt = 0;
        arg0->m_frameMax = params->m_frameMax;
        arg0->m_colScaleDist = params->m_colScaleDist;
        arg0->m_obj = D_007812C0.getACHRstat((unsigned int)arg1);
        if (!(arg0->m_colScaleDist <= 1.0f)) {
            *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE5E8;
            return;
        }
    }
    *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE5E0;
}

void TskSeqEvent::term()
{
}

int TskSeqEvent::exec(int, int, void *)
{
    TskSeqEvent *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int func_001F4910()
{
    return 1;
}


extern "C" int seqEventGrowCol(TskSeqEvent *arg0)
{
    int prev = arg0->m_frameCnt++;
    if (prev < arg0->m_frameMax) {
        if (gamExists(&D_007812C0, arg0->m_obj->getOID()) != 0) {
            float ratio = (float)arg0->m_frameCnt / (float)arg0->m_frameMax;
            arg0->m_unk4C = ratio;
            tagColParam::Quad col;
            col.m_type = 2;
            col.m_count = 4;
            col.m_size = arg0->m_colScaleDist * ratio;
            arg0->m_obj->setColPrmImdy(*(tagColParam *)&col);
            return 0;
        }
    }
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE5E0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE5E8);

typedef MsgWin MnuMsgWin;
extern "C" void func_0018330C(MnuMsgWin *);
extern "C" int func_001F4A24(TskMsgMan *arg0, const char *arg1, int arg2, GamMsgRect *arg3, int arg4, int arg5, int arg6)
{
    int temp_a1;
    MsgWin *cur;
    int temp_v0_2;
    register int var_s1 PS2_REG("$17");
    char *text;
    register MagScene *scene PS2_REG("$16");

    var_s1 = 1;
    cur = arg0->m_sub;
    *(void **)arg0 = (void *)&_vt$9TskMsgMan;
    do {
        func_0018330C((MnuMsgWin *)cur++);
        var_s1 -= 1;
    } while (var_s1 != -1);
    text = arg0->m_text;
    strcpy(arg0->m_text, "#C");
    strncpy(arg0->m_text + strlen(text), arg1, 0x200);
    arg0->m_rect = *arg3;
    arg0->m_msgPtr = text;
    scene = D_006E9840.getScene();
    arg0->m_mode = arg5;
    arg0->m_cnt = 0;
    temp_v0_2 = sceneOpenWindow(scene, arg3->m_h, arg3->m_unk10, arg3->m_unk18, -1);
    arg0->m_time = arg6;
    arg0->m_window_no = temp_v0_2;
    arg0->m_cnt = 0;
    arg3->m_w = 0x8001;
    D_006E9840.setWindowRect(arg0->m_window_no, arg3->m_x, arg3->m_y, 0x8001, arg3->m_h, arg3->m_unk10);
    sceneSetWindowTexRect(scene, arg0->m_window_no, 0, 0, arg3->m_h, arg3->m_unk10);
    temp_a1 = arg0->m_window_no;
    if (arg4 != 0) {
        sceneSetPageAlpha(scene, temp_a1, 1);
        sceneSetPageBgColor(scene, arg0->m_window_no, 0);
    } else {
        sceneSetPageAlpha(scene, temp_a1, 0);
        sceneSetPageBgColor(scene, arg0->m_window_no, 1);
    }
    sceneClearPage(D_006E9840.getScene(), arg0->m_window_no);
    msgWinOpenAll(arg0->m_sub);
    msgWinShowText(arg0->m_sub, arg0->m_window_no, arg0->m_msgPtr, arg3->m_unk14);
    scePrintf("TskMsgMan::TskMsgMan \n");
    scePrintf("m_window_no : %d %s \n", arg0->m_window_no, (int)arg0->m_msgPtr);
    return scePrintf("======= ======= ======= ======= ======= ======= ======= ======= ======= \n");
}

// Written out as a function: as a real destructor GCC 2.96 destroys m_sub
// itself, testing this + 0x224 against 0 in another order than the game.

extern "C" void dtor_9TskMsgMan(TskMsgMan *arg0, int arg1) asm("_$_9TskMsgMan");
extern "C" void dtor_9TskMsgMan(TskMsgMan *arg0, int arg1)
{
    MsgWin *end;
    MsgWin *begin;

    *(void **)arg0 = (void *)&_vt$9TskMsgMan;
    arg0->TskMsgMan::term();
    begin = arg0->m_sub;
    if (begin != 0) {
        end = begin + 2;
        while (begin != end) {
            end--;
            func_00183B24((MsgWin *)end, 2);
        }
    }
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

void TskMsgMan::term()
{
    TskMsgMan *arg0 = this;
    MagSystem *sys = &D_006E9840;

    msgWinCloseAll(arg0->m_sub);
    MagScene *scene = &sys->m_scene;
    sceneHideWindow(scene, (unsigned int)arg0->m_window_no, 1);
    sceneClearPage(scene, (unsigned int)arg0->m_window_no);
    sceneCloseWindow(scene, (unsigned int)arg0->m_window_no);
    arg0->m_mode = 0;
}

void TskMsgMan::pause(bool arg1)
{
    TskMsgMan *arg0 = this;
    unsigned int no = (unsigned int)arg0->m_window_no;
    if (arg1 != 0) {
        pause_v2(no, &D_006E9840);
        return;
    }
    resume_v2(no, &D_006E9840);
}

static inline unsigned int padTrigU_04(int p) { return ((const BedPad *)p)->m_trigger; }
int TskMsgMan::exec(int, int, void *)
{
    TskMsgMan *arg0 = this;
    int var_s1 = 0;
    int off = offsetof(MagSystem, m_pad_ref);
    int *pad = (int *)((char *)&D_006E9840 + off);
    switch ((unsigned int)arg0->m_mode) {
    case 0:
        break;
    case 1:
    {
        int tmp = arg0->m_cnt;
        arg0->m_cnt = tmp + 1;
        var_s1 = arg0->m_time < tmp;
        break;
    }
    case 2:
        if (msgWinGetState(arg0->m_sub, arg0->m_window_no) == 0) {
            var_s1 = (((padTrigU_04(*pad) >> 0xE) & 1) && (arg0->m_cnt >= 0xB));
        }
        arg0->m_cnt++;
        break;
    case 3:
        if (msgWinGetState(arg0->m_sub, arg0->m_window_no) == 0) {
            var_s1 = ((arg0->m_cnt >= 0xB) && ((padTrigU_04(*pad) >> 0xE) & 1));
        }
        if (var_s1 == 0) {
            var_s1 = arg0->m_cnt > arg0->m_time;
        }
        arg0->m_cnt++;
        break;
    case 4:
        var_s1 = msgWinGetState(arg0->m_sub, arg0->m_window_no) == 0;
        arg0->m_cnt++;
        break;
    }
    if (var_s1 != 0) {
        msgWinRelease(arg0->m_sub, arg0->m_window_no);
        return 1;
    }
    msgWinStepAll(arg0->m_sub);
    return 0;
}

extern "C" void func_001F50B8(TskMsgMan *arg0, const char *arg1, int arg2, int arg3, int arg4)
{
    MsgWin *sub = arg0->m_sub;
    MagScene *scene;
    unsigned int no;

    strncpy(arg0->m_text, arg1, 0x200);
    arg0->m_msgPtr = arg1;
    arg0->m_unk208 = arg2;
    msgWinCloseAll(sub);
    scene = D_006E9840.getScene();
    sceneHideWindow(scene, (unsigned int)arg0->m_window_no, 1);
    sceneClearPage(scene, (unsigned int)arg0->m_window_no);
    sceneCloseWindow(scene, (unsigned int)arg0->m_window_no);
    arg0->m_rect.m_w = 0x8001;
    no = sceneOpenWindow(scene, arg0->m_rect.m_h, arg0->m_rect.m_unk10, arg0->m_rect.m_unk18, -1);
    arg0->m_window_no = no;
    D_006E9840.setWindowRect(no, arg0->m_rect.m_x, arg0->m_rect.m_y, arg0->m_rect.m_w, arg0->m_rect.m_h, arg0->m_rect.m_unk10);
    sceneSetWindowTexRect(scene, (unsigned int)arg0->m_window_no, 0, 0, arg0->m_rect.m_h, arg0->m_rect.m_unk10);
    if (arg4 != 0) {
        sceneSetPageAlpha(scene, (unsigned int)arg0->m_window_no, 1);
        sceneSetPageBgColor(scene, (unsigned int)arg0->m_window_no, 0);
    } else {
        sceneSetPageAlpha(scene, (unsigned int)arg0->m_window_no, 0);
        sceneSetPageBgColor(scene, (unsigned int)arg0->m_window_no, 1);
    }
    sceneClearPage(D_006E9840.getScene(), (unsigned int)arg0->m_window_no);
    msgWinOpenAll(sub);
    msgWinShowText((MsgWin *)sub, 0, arg0->m_msgPtr, arg0->m_rect.m_unk14);
}

struct TskAttachCtor {
    void *vt;
    unsigned int m_oid;
    int m_chrID;
    const char *m_nodeName;
    int m_attachID;
    TskAttachCtor(unsigned int arg1, int *arg2, const char *arg3) asm("func_001F5244");
};

TskAttachCtor::TskAttachCtor(unsigned int arg1, int *arg2, const char *arg3)
    : m_oid(arg1)
{
    vt = (void *)&_vt$9TskAttach;
    m_chrID = gamGetChrID(&D_007812C0, arg1);
    m_nodeName = arg3;
    m_attachID = *arg2;
}

TskAttach::~TskAttach()
{
}

void TskAttach::term()
{
}

int TskAttach::exec(int, int, void *)
{
    TskAttach *arg0 = this;
    struct { char pad0[48]; int sp30; } stack;

    D_006E9840.getActorNodeMatrix(arg0->m_chrID, (tag_I3dMatrixF4x4_s *)&stack, arg0->m_nodeName);
    D_006E9840.m_scene.setLightParam(2, arg0->m_attachID, 0, (float *)&stack.sp30, 0);
    return 0;
}

extern "C" int func_001F5350(unsigned int arg0, unsigned int arg1, float fparg0)
{
    UtlHitLine hit;
    TskVec4 pos1;
    TskVec4 pos0;
    TskVec4 rot0;

    gamGetPos(&D_007812C0, arg1, (float *)&pos1);
    gamGetRot(&D_007812C0, arg0, (float *)&rot0);
    gamGetPos(&D_007812C0, arg0, (float *)&pos0);
    pos1.f[3] = func_001D4A3C(&D_007812C0, arg1, 0);
    pos0.f[3] = fparg0;
    hit.m_origin_pos = pos0.f;
    hit.m_dir = 0;
    hit.m_angle = fparg0;
    hit.m_target_pos = pos1.f;
    return func_0010456C((UtlHitLine *)&hit) != 0;
}

extern "C" int func_001F5410(unsigned int arg0, unsigned int arg1, int arg2, float fparg0)
{
    TskVec4 pos0;
    TskVec4 pos1;
    UtlHitLine hit;
    DogActor *actor = &D_006FE6A0[gamGetChrID(&D_007812C0, arg0)];

    int idx = actor->getNodeIndexByName((const char *)arg2);
    pos0.f[0] = pos0.f[1] = pos0.f[2] = 0.0f;
    pos0.f[3] = 1.0f;
    actor->vfunc18(*(DogVector *)&pos0, idx);
    gamGetPos(&D_007812C0, arg1, (float *)&pos1);
    pos1.f[3] = 50.0f;
    pos0.f[3] = fparg0;
    hit.m_origin_pos = pos0.f;
    hit.m_dir = 0;
    hit.m_angle = 0.0f;
    hit.m_target_pos = pos1.f;
    hit.m_scale = 0.0f;
    return func_0010456C((UtlHitLine *)&hit) != 0;
}

extern "C" int func_001F5558(unsigned int arg0, float *arg1, const char *arg2)
{
    DogActor *actor = (DogActor *)gamGetActor(&D_007812C0, arg0);
    if (actor == 0) {
        return 0;
    }
    if (D_007812C0.m_sysFlg2 & 0x3000) {
        return 0;
    }
    int idx = actor->getNodeIndexByName(arg2);
    if (idx < 0) {
        return 0;
    }
    float vec[4];
    vec[0] = vec[1] = vec[2] = 0.0f;
    vec[3] = 1.0f;
    actor->vfunc18(*(DogVector *)vec, idx);
    arg1[0] = vec[0];
    arg1[1] = vec[1];
    arg1[2] = vec[2];
    arg1[3] = vec[3];
    return 1;
}

extern "C" int func_001F5680(int arg0, unsigned int arg1) {
    ACHRstat *obj = D_007812C0.getACHRstat(arg0);
    int id = obj->m_chrID;
    int node = -1;
    switch (arg1) {
    case 0:
        if (!obj->hasDamageFlag(1)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 Neck");
        obj->m_damageFlg[0] &= ~1;
        break;
    case 1:
        if (!obj->hasDamageFlag(2)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 R UpperArm");
        obj->m_damageFlg[0] &= ~2;
        break;
    case 2:
        if (!obj->hasDamageFlag(4)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 L UpperArm");
        obj->m_damageFlg[0] &= ~4;
        break;
    case 3:
        if (!obj->hasDamageFlag(8)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 R Thigh");
        obj->m_damageFlg[0] &= ~8;
        break;
    case 4:
        if (!obj->hasDamageFlag(16)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 L Thigh");
        obj->m_damageFlg[0] &= ~16;
        break;
    }
    D_006FBD80.getActor(id)->setNodeScale(node, 1.0f);
    return 1;
}
