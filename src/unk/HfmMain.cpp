#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magscene_actor.h"
#include "emy/emy.h"
#include "unk/HfmMain.h"
#include "unk/TskEnemyMoveClass.h"
#include "mag/magsystem.h"
#include "snd/sndman.h"
#include "unk/EffMan.h"
#include "unk/00166AD0.h"
#include "mag/magscenewin.h"
#include "unk/WrdSrv.h"
#include "unk/MagLifeWindowDebug.h"
#include "snd/rxmpeg.h"
extern "C" int getPcState__9MagSystem(void *sys);
extern "C" int getBwnState__9MagSystem(void *sys);
static inline unsigned int HfmInRange(int num, int minRange, int maxRange)
{
    if (num < minRange) return 0;
    if (num > maxRange) return 0;
    return 1;
}
void *operator new(unsigned int size);
extern "C" void achrSetValue(ACHRstat *obj, int kind, void *param);
extern int _vt$10HfmOutWalk;
extern int _vt$10HfmOutSlap;
extern int _vt$12HfmOutBitten;
extern int _vt$13HfmOutCounter;
extern int _vt$11HfmOutBreak;
extern int _vt$10HfmOutRide;
extern int _vt$10HfmOutDead;
extern int _vt$9HfmOutWin;
extern int _vt$10HfmOutTest;
struct HfmOutBitten;
extern "C" int hfmTickHoldTimer(HfmMain *self);
struct HfmOutRide;
extern "C" int bwnIsBiting(int chrId);
// This file's matched code needs an int-returning emyPlayMotion (a void one
// drops a nop in HfmOutCounter::enter); unk/00166AD0.h declares it void.
extern "C" int emyPlayMotion_v0(EmyOut *out, int mtn, int flg) asm("emyPlayMotion");
extern "C" void hfmRideGrab(HfmOutRide *self);
extern "C" void hfmRideHoldStart(HfmOutRide *self);
extern "C" void hfmRideHoldBack(HfmOutRide *self);
extern "C" void hfmRideHoldWait(HfmOutRide *self);
extern "C" void hfmRideHoldHit(HfmOutRide *self);
extern "C" void hfmRideHoldNext(HfmOutRide *self);
extern "C" void hfmRideFallEnd(HfmOutRide *self);
extern "C" void hfmRideFallEnd2(HfmOutRide *self);
extern "C" void hfmRideShake(HfmOutRide *self);
extern "C" void hfmRideSqueeze(HfmOutRide *self);

struct HfmOutWalk : EmyOut {
    int m_stepTimer;                    // +0x38: frames in the current step, cleared by setStep

    void enter();
    int exec();
    void exit();
    void setStep(int theStep);
};
STATIC_ASSERT(sizeof(HfmOutWalk) == 0x3C, HfmOutWalk_size);

struct HfmOutSlap : EmyOut {
    int m_comboCount;                        // +0x38
    int m_isHeavy;                        // +0x3C
    int m_motionId;                        // +0x40
    int m_chaseFrames;                        // +0x44
    int m_atkFrame;                        // +0x48
    int m_hitStart;                        // +0x4C
    int m_hitEnd;                        // +0x50
    int m_whooshFrame;                        // +0x54
    float m_reach;                      // +0x58
    int m_hitPc;                        // +0x5C
    int m_hitDog;                        // +0x60
    int m_playedWhoosh;                        // +0x64

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutSlap) == 0x68, HfmOutSlap_size);

struct HfmOutBreak : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct HfmOutWalk2 : EmyOut {
    int m_stepTimer;                        // +0x38

    void enter();
    int exec();
    void exit();
    void setStep(int theStep);
};
STATIC_ASSERT(sizeof(HfmOutWalk2) == 0x3C, HfmOutWalk2_size);

struct HfmOutRide : EmyOut {
    int m_chaseLimit;                        // +0x38
    int m_chaseTimer;                        // +0x3C
    int m_subMode;                        // +0x40
    unsigned int m_slapMotion;               // +0x44: the slap's motion (0x14..0x16)
    int m_atkFrame;                        // +0x48
    int m_hitFrame;                        // +0x4C
    int m_unk50;                        // +0x50
    int m_whooshFrame;                        // +0x54
    int m_unk58;                        // +0x58
    int m_unk5C;                        // +0x5C
    int m_grabSide;                        // +0x60
    int m_unk64;                        // +0x64
    int m_holdTimer;                        // +0x68
    int m_squeezeTimer;                        // +0x6C
    int m_hitsLeft;                        // +0x70
    int m_strikeAlt;                        // +0x74
    int m_unk78;                        // +0x78
    int m_hitPc;                        // +0x7C
    int m_hitDog;                        // +0x80
    int m_playedSe;                        // +0x84
    float m_unk88[3];                   // +0x88..+0x93
    float m_followYaw;                      // +0x94

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutRide) == 0x98, HfmOutRide_size);

struct HfmOutDead : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct HfmOutWin : EmyOut {
    float m_stopDist;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutWin) == 0x3C, HfmOutWin_size);

struct HfmOutBitten : EmyOut {
    int m_throwTimer;                        // +0x38

    void enter();
    int exec();
    void exit();
};

struct HfmOutCounter : EmyOut {
    int m_atkFrame;                        // +0x38
    int m_hitPc;                        // +0x3C
    int m_hitDog;                        // +0x40

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutCounter) == 0x44, HfmOutCounter_size);

struct HfmOutTest : EmyOut {
    void enter();
};

extern int _vt$7HfmMain;

extern int s_hfmRideSwingVoices[];
extern MagScene D_006FBD80;
extern int D_00727AE4;
extern int D_00727B1C;
struct SndMan;

extern "C" int utlBeginMenu(void);
extern "C" int utlRandRange(int, int);
extern "C" int utlRandHigh(int, int, int);
extern "C" float utlRandFloat(float, float);
extern "C" int addLight__9MagSystemUiiPfT3(void *, unsigned int, int, int, int);
extern "C" void bwnCtrlStopFind(MagLifeBwnCtrl *);
extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" int setLightSet__8MagScenePii(void *, int *, int);
extern "C" int bwnIsBiting(int);
extern "C" int hfmCheckPcState4(HfmMain *);
extern "C" int hfmCheckNear(HfmMain *);
extern "C" void hfmWalkPickPlace(HfmOutWalk *, float *);
extern "C" void hfmWalkPickStand(HfmOutWalk *, int);
extern "C" void hfmWalk2PickPlace(HfmOutWalk2 *, float *);
extern "C" void hfmWalk2PickStand(HfmOutWalk2 *, int);
extern "C" void hfmWalkPlayMotion(HfmOutWalk2 *, int);
extern "C" void hfmRidePick(HfmOutRide *);
extern "C" void hfmRidePickBlow(HfmOutRide *);
extern "C" void hfmRideFollowPc(HfmOutRide *, float);
extern "C" int hfmRideSlap(HfmOutRide *);
extern "C" int hfmRideJump(HfmOutRide *);
extern "C" void hfmRideThrownOff(HfmOutRide *);
extern "C" int hfmRideHold(HfmOutRide *);
extern "C" int hfmRidePickHold(HfmOutRide *);
extern "C" int hfmRideHang(HfmOutRide *);
extern "C" void hfmRideHangGrab(HfmOutRide *);
extern "C" void hfmRideHangOff(HfmOutRide *);
extern "C" void hfmRideHangWait(HfmOutRide *);
extern "C" void hfmRideHangHit(HfmOutRide *);
extern "C" void hfmRideHangEnd(HfmOutRide *);
extern "C" float emyOutGetTargetAngle(EmyOut *);
// (emyPlayStandMotion comes from unk/00166AD0.h.)
extern "C" void gamMakeObject(GamMan *, int, int, int, int, int);
extern "C" void *objPlayMotionRate(int, int, int, int, float, float, int);   // unk/DisplayMessage.cpp

static inline int HfmAnimDone(EmyOut *self, GamMan *world)
{
    int done = gamIsMotionDone(world, self->m_id);
    if (done != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}

extern "C" int cmdGetBwnState(void)
{
    switch (getBwnState__9MagSystem(&g_magSystem)) {
        case 0: return 0x4E554C4C;
        case 1: return 0x57414954;
        case 2: return 0x464F4C57;
        case 3: return 0x53544159;
        case 4: return 0x46494E44;
        case 5: return 0x46444544;
        case 6: return 0x4D4F5645;
        case 7: return 0x4D564544;
        case 8: return 0x524F5441;
        case 9: return 0x52544544;
        case 10: return 0x44414D47;
        case 11: return 0x4241524B;
        case 12: return 0x00485547;
        default: return 0;
    }
}

extern "C" int cmdOpenMenu(HfmCmdArg *cmdArg)
{
    const int tbl[26] = {
        0x4B4C434B, 0x0001000B,
        0x4256494C, 0x0001000C,
        0x424C4E44, 0x0001000D,
        0x42464D4C, 0x0001000E,
        0x4243504C, 0x0001000F,
        0x53504D30, 0x0001000B,
        0x73706D30, 0x0001000B,
        0x00000000, 0x0001000B,
        0x0001000B, 0x0001000B,
        0x53504D31, 0x0001000C,
        0x73706D31, 0x0001000C,
        0x00000001, 0x0001000C,
        0x0001000C, 0x0001000C,
    };
    unsigned int i;

    if (utlBeginMenu() == 0) {
        return 0;
    }
    for (i = 0; i < 26; i += 2) {
        if (tbl[i] == cmdArg->m_arg1) {
            sceneRequestMenu(g_magSystem.getScene(), tbl[i + 1], cmdArg->m_arg2);
            return 0;
        }
    }
    {
        sceneRequestMenu(g_magSystem.getScene(), 0x1000B, cmdArg->m_arg2);
    }
    return 0;
}

extern "C" int utlGetPcEquipChrID();
extern "C" int utlGetPcChrID();
extern "C" int cmdSetPropShown(HfmCmdArg *cmdArg)
{
    int actorNo;
    int cmd = cmdArg->m_arg1;
    if (cmd == 'disp' || cmd == 'DISP' || cmd == 1) {
        actorNo = utlGetPcEquipChrID();
        if (actorNo >= 0) {
            setMagSceneActorHide(D_006FBD80, actorNo, false);
        }
    } else {
        actorNo = utlGetPcEquipChrID();
        if (actorNo >= 0) {
            setMagSceneActorHide(D_006FBD80, actorNo, true);
        }
        actorNo = utlGetPcChrID();
        if (actorNo >= 0) {
            D_006FBD80.getActor(actorNo)->playSubMotionByName(0, 0, 0);
        }
    }
    return 0;
}

extern "C" int cmdFadeIn(HfmCmdArg *cmdArg)
{

    requestFadeIn(g_magSystem.getScene(), cmdArg->m_arg1, 7, 1);
    return 0;
}

extern "C" int cmdFadeOut(HfmCmdArg *cmdArg)
{

    requestFadeOut(g_magSystem.getScene(), cmdArg->m_arg1, 7, 1);
    return 0;
}

extern "C" int cmdSetLightSet(HfmCmdArg *cmdArg)
{
    int arr[8];
    register int lightA PS2_REG("$7") = cmdArg->m_arg2;
    register int lightB PS2_REG("$3") = cmdArg->m_arg3;
    int lightC = cmdArg->m_arg4;

    arr[0] = lightA;
    arr[2] = lightC;
    arr[1] = lightB;
    arr[3] = 0;
    arr[4] = 0;
    arr[5] = 0;
    setLightSet__8MagScenePii(g_magSystem.getScene(), arr, cmdArg->m_arg1);
    return 0;
}

extern "C" int cmdAddLight(HfmCmdArg *cmdArg)
{
    addLight__9MagSystemUiiPfT3(&g_magSystem, (unsigned int)cmdArg->m_arg1, cmdArg->m_arg2, cmdArg->m_arg3, cmdArg->m_arg4);
    return 0;
}

extern "C" int bwnGetFindResult(void)
{
    return D_00727B1C;
}

extern "C" int cmdGetBwnFound(HfmCmdArg *)
{
    MagLifeBwnCtrl *bwnCtrl = D_006FBD80.getBwnCtrl();
    int foundUid;

    foundUid = 0;
    if (bwnCtrl->m_findResult != 0) {
        foundUid = bwnCtrl->m_foundUid;
    }
    return foundUid;
}

extern "C" int bwnGetFindItem(void)
{
    return D_00727AE4;
}

extern "C" int cmdStopBwnFind(void)
{
    bwnCtrlStopFind(D_006FBD80.getBwnCtrl());
    return 0;
}

extern "C" int cmdPcMessage14(void)
{

    scenePcMessage(g_magSystem.getScene(), 0x14, 0);
    return 0;
}

extern "C" short utlGetChrID(int);
#include "mag/maglifebwn.h"  // bwnCtrlSetFind, bwnCtrlSetPos, bwnCtrlSetRot
extern "C" void bwnCtrlMoveTo(MagLifeBwnCtrl *, const float *);
extern "C" void bwnCtrlStopAtRot(MagLifeBwnCtrl *, float);
extern "C" void bwnCtrlTurnTo(MagLifeBwnCtrl *, float);
extern "C" int bwnCtrlIsDone(MagLifeBwnCtrl *);
extern "C" void mimuPrintVec(float *);
static inline int menuRet(MagScene *scene) { return scene->m_menu_ret; }
extern "C" int cmdExec(HfmCmdArg *cmdArg)
{
    MagScene *scene = &D_006FBD80;
    MagLifeBwnCtrl *ctrl = scene->getBwnCtrl();

    switch ((unsigned int)cmdArg->m_cmd) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        return cmdGetBwnState();
    case 4:
    case 5:
    case 10:
    case 11:
        break;
    case 0x14: {
        MagBwnVec4 vec;
        float *vecPtr;
        mimuPrintVec((float *)cmdArg->m_arg1);
        vecPtr = (float *)cmdArg->m_arg1;
        vec.x = vecPtr[0];
        vec.y = vecPtr[1];
        vec.z = vecPtr[2];
        vec.w = vecPtr[3];
        bwnCtrlSetRot(ctrl, &vec);
        break;
    }
    case 0x15: {
        MagBwnVec4 vec;
        float *vecPtr;
        mimuPrintVec((float *)cmdArg->m_arg1);
        vecPtr = (float *)cmdArg->m_arg1;
        vec.x = vecPtr[0];
        vec.y = vecPtr[1];
        vec.z = vecPtr[2];
        vec.w = vecPtr[3];
        bwnCtrlSetPos(ctrl, &vec);
        break;
    }
    case 22:
    case 23:
    case 0x1E:
        break;
    case 0x1F:
        mimuPrintVec((float *)cmdArg->m_arg1);
        bwnCtrlMoveTo(ctrl, (const float *)cmdArg->m_arg1);
        break;
    case 0x21:
        bwnCtrlStopAtRot(ctrl, *(float *)cmdArg->m_arg1);
        break;
    case 0x22:
        bwnCtrlTurnTo(ctrl, *(float *)cmdArg->m_arg1);
        break;
    case 0x20:
    case 0x23:
        return (bwnCtrlIsDone(ctrl) != 0) ? 0 : 0xCCCCCCCC;
    case 0x24:
        return 1;
    case 0x73746664: {
        int mode = 0;
        if (cmdArg->m_arg2 == 'AGIN' || cmdArg->m_arg2 == 'agin' || cmdArg->m_arg2 == 1) {
            mode = 1;
        } else if (cmdArg->m_arg2 == 'OTHR' || cmdArg->m_arg2 == 'othr' || cmdArg->m_arg2 == 0) {
            mode = 0;
        }
        bwnCtrlSetFind(D_006FBD80.getBwnCtrl(), cmdArg->m_arg1, 1, mode);
        break;
    }
    case 0x7365706F: {
        int sepiaFlag = 0;
        if (cmdArg->m_arg1 == 0x4F4E || cmdArg->m_arg1 == 0x6F6E || cmdArg->m_arg1 == 1) {
            sepiaFlag = 1;
        }
        D_006FBD80.m_sepiaOn = sepiaFlag;
        break;
    }
    case 0x73657063: {
        int colR = cmdArg->m_arg1;
        int colG = cmdArg->m_arg2;
        int colB = cmdArg->m_arg3;
        if (colR >= 0x100) {
            colR = 0xFF;
        }
        if (colG >= 0x100) {
            colG = 0xFF;
        }
        if (colB >= 0x100) {
            colB = 0xFF;
        }
        scene->m_tex_info.func_0011626C(colR, colG, colB);
        break;
    }
    case 0x616D7362: {
        int idx = utlGetChrID(cmdArg->m_arg1);
        if (idx < 0) {
            idx = 0;
        }
        scene->m_actor[idx].playSubMotionByName(cmdArg->m_arg2, (const char *)cmdArg->m_arg3, (const char **)cmdArg->m_arg4);
        break;
    }
    case 0x73706D6E:
        return cmdOpenMenu(cmdArg);
    case 0x65716473:
        return cmdSetPropShown(cmdArg);
    case 0x696C7473:
        return cmdSetLightSet(cmdArg);
    // The one-pass loops (a macro, probably) matter: see the loop notes in
    // docs/EE_GCC_TECHNIQUES.md.
    case 0x77687469:
        do {
            return cmdFadeIn(cmdArg);
        } while (0);
    case 0x7768746F:
        do {
            return cmdFadeOut(cmdArg);
        } while (0);
    case 0x676D6E72:
        return menuRet(&D_006FBD80);
    case 0x61646C74:
        return cmdAddLight(cmdArg);
    case 0x67667273:
        return bwnGetFindResult();
    case 0x69667363:
        return cmdGetBwnFound(cmdArg);
    case 0x67666974:
        return bwnGetFindItem();
    case 0x72637374:
        return cmdPcMessage14();
    case 0x636C6664:
        return cmdStopBwnFind();
    default:
        break;
    }
    return 0;
}

extern "C" void hfmMainInit(HfmMain *self) {
    register int const7 PS2_REG("$3") = 7;
    register int const50 PS2_REG("$8") = 0x32;
    register int one PS2_REG("$2") = 1;
    register int three PS2_REG("$5") = 3;
    register int const20 PS2_REG("$6") = 0x14;
    register int cD PS2_REG("$7") = 0xD;
    EmyOut *out;
    tagColParam param;

    self->m_stateModes[3] = const7;
    self->m_stateModes[10] = const50;
    self->m_stateModes[2] = three;
    self->m_stateModes[4] = three;
    self->m_stateModes[5] = three;
    self->m_stateModes[7] = const20;
    self->m_stateModes[9] = cD;
    self->m_isNear = 0;
    self->m_pad229 = 0;
    self->m_atkBuild = 0;
    self->m_stateModes[0] = one;
    self->m_stateModes[1] = one;
    self->m_stateModes[8] = one;
    self->m_stateFlags[1] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[5] = one;
    self->m_stateFlags[6] = one;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[7] = 0;
    self->m_stateFlags[8] = 0;
    self->m_stateFlags[9] = 0;

    out = (EmyOut *)operator new(0x4C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutWalk;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x68);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutSlap;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12HfmOutBitten;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x44);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13HfmOutCounter;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11HfmOutBreak;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x98);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutRide;
    self->m_outs[6] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutDead;
    self->m_outs[7] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9HfmOutWin;
    self->m_outs[8] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutTest;
    self->m_outs[9] = out;

    achrGetValue((ACHRstat *)self->m_objStat, 0x18, &param);
    param.m_unk04 = 2;
    achrSetValue((ACHRstat *)self->m_objStat, 0x18, &param);
    self->m_waitCnt = 0;
    self->m_waitLen = 0;
    self->m_isHolding = 0;
}

HfmMain::~HfmMain()
{
    m_vtbl = &_vt$7HfmMain;
}

extern "C" void hfmMakeItem(HfmMain *self)
{
    struct {
        unsigned short sp0;
        unsigned short sp2;
        int sp4;
    } stack;

    achrGetValue((ACHRstat *)self->m_objStat, 0x67, &stack.sp4);
    if (stack.sp4 != 0) {
        char *base;
        achrGetValue((ACHRstat *)self->m_objStat, 0x66, &stack.sp0);
        base = (char *)&g_gamMan;
        unqGetValue(((GamMan *)base)->getUnqMan(), stack.sp0, 0xF, &stack.sp2);
        if (stack.sp2 != 0xFFFF) {
            gamLoadChara((GamMan *)base, stack.sp2, stack.sp4, stack.sp0, 0, -1, 1);
        } else {
            gamMakeObject((GamMan *)base, -1, stack.sp4, stack.sp0, 0, 0);
        }
        emyHoldItem(self->m_id, stack.sp4);
    }
}

extern "C" void think__7HfmMain(HfmMain *self)
{
    int next;
    int seen;

    if ((self->m_thinkEnable != 0) && (next = self->m_nextState, (next == -1))) {
        if ((self->m_condFlags[1] != 0) && (bwnIsBiting(self->m_id) != next)) {
            self->m_nextState = 1;
            self->m_holdTimer = utlRandRange(0x3C, 0x78);
            return;
        }
        if ((self->m_condFlags[2] != 0) && ((self->m_flags30 & 0x11) == 1)) {
            self->m_atkBuild = self->m_atkBuild + 1;
            const int tbl[6] = { 0, 10, 30, 50, 70, 100 };
            if (utlRandRange(0, 0x63) < tbl[self->m_atkBuild]) {
                self->m_atkBuild = 0;
                self->m_nextState = 2;
                return;
            }
        }
        if (self->m_actionDone != 0) {
            seen = hfmCheckNear(self);
            if (self->m_isNear != 0) {
                if (seen == 0) {
                    self->m_isNear = 0;
                    if (self->m_condFlags[4] != 0) {
                        self->m_nextState = 4;
                        return;
                    }
                }
            } else if (seen != 0) {
                self->m_isNear = 1;
                if (self->m_condFlags[3] != 0) {
                    self->m_nextState = 3;
                    return;
                }
            }
            if ((self->m_condFlags[5] != 0) && (self->isHpBelowQuarter() != 0)) {
                self->m_nextState = 5;
            } else if ((self->m_condFlags[6] != 0) && (hfmCheckPcState4(self) != 0)) {
                self->m_nextState = 6;
            }
        }
    }
}

void HfmMain::updateState()
{
    HfmMain *self = this;
    int flags;
    int next;
    int nextState;

    self->m_stateChanged = 0;
    flags = self->m_flags30;
    if (flags & 2) {
        self->m_curState = 7;
        self->m_brain->m_state = 7;
        self->m_stateChanged = 1;
    } else {
        next = self->m_nextState;
        if (next != -1) {
            nextState = brainTake(self->m_brain, next);
            self->m_isNear = 0;
            if (nextState != 0) {
                self->m_curState = nextState;
                self->m_stateChanged = 1;
            } else {
                self->m_brain->m_state = self->m_curState;
            }
        } else if (flags & 1) {
            self->m_brain->m_state = self->m_curState;
            self->m_stateChanged = 1;
        }
    }
    self->m_flags30 = 0;
}

void HfmMain::execState()
{
    HfmMain *self = this;
    EmyOut *curOut;
    EmyVtblEntry *vtblEntry;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vtblEntry = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exit;
        ((void (*)(void *))vtblEntry->m_pfn)((char *)curOut + vtblEntry->m_delta);
        vtblEntry = (EmyVtblEntry *)&((EmyMainVtbl *)self->m_vtbl)->m_vfunc2;
        ((void (*)(void *))vtblEntry->m_pfn)((char *)self + vtblEntry->m_delta);
    }
    curOut = self->m_curOut;
    vtblEntry = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exec;
    self->m_nextState = ((int (*)(void *))vtblEntry->m_pfn)((char *)curOut + vtblEntry->m_delta);
}

static inline bool HfmStateBelowLimit(int state) { return state < 0xA; }

int HfmMain::enterState()
{
    HfmMain *self = this;
    int cur;
    EmyOut *obj;
    EmyVtblEntry *vtblEntry;
    const _tagEnemyTransition *tbl;
    unsigned char count;
    register signed char *base PS2_REG("$7");

    cur = self->m_curState;
    if (HfmStateBelowLimit(cur) && (cur > 0)) {
        obj = self->m_outs[cur];
        self->m_curOut = obj;
        vtblEntry = (EmyVtblEntry *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
        ((void (*)(void *))vtblEntry->m_pfn)((char *)obj + vtblEntry->m_delta);
    }
    tbl = self->m_stateTable;
    count = tbl->m_count;
    base = tbl->m_table;
    base += self->m_curState * count;
    for (int i = 0; i < count; ++i) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int hfmIsInPcArea(HfmMain *self)
{
    return emyIsInPcArea(self);
}

extern "C" int func_00145758(void)
{
    return 0;
}

extern "C" int hfmCheckPcState4(HfmMain *)
{
    return getPcState__9MagSystem(&g_magSystem) == 4;
}

extern "C" int hfmCheckNear(HfmMain *self)
{
    float nearDist;
    int pcOid;

    achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &nearDist);
    pcOid = 0;
    if (D_007A3350 != 0) {
        pcOid = D_007A3350->m_oid;
    }
    return emyIsNearAhead(nearDist, 3.14159265f, 1, pcOid, (ACHRstat *)self->m_objStat);
}

extern "C" int HfmMain__vfunc_07(void)
{
    return 1;
}

int HfmMain::tickWait()
{
    int nextWait = m_waitCnt + 1;
    m_waitCnt = nextWait;
    return m_waitLen < nextWait;
}

void HfmMain::setWait(int theN)
{
    m_waitLen = theN;
    m_waitCnt = 0;
}

extern "C" int hfmTickHoldTimer(HfmMain *self)
{
    int nextHold = self->m_holdTimer - 1;
    self->m_holdTimer = nextHold;
    return (unsigned int)~nextHold >> 0x1F;
}

extern "C" void hfmCutHoldTimer(HfmMain *self, int delta)
{
    int remHold = self->m_holdTimer - delta;
    self->m_holdTimer = (remHold < 0) ? 0 : remHold;
}

void HfmOutWalk::enter()
{
    HfmOutWalk *self = this;
    emyPickTarget(self, 0x64);
    emyPlayMotion_v0(self, 0xC, 0);
    self->m_step = 0;
    self->setStep(3);
    self->m_owner->m_hitPose = 0;
}

int HfmOutWalk::exec()
{
    HfmOutWalk *self = this;
    float destPos[4];
    int step;
    int state;
    int roll;
    int pcOid;

    state = self->m_step;
    step = self->m_stepTimer + 1;
    self->m_stepTimer = step;
    switch (state) {
        case 0:
            roll = utlRandRange(1, 0x5F);
            if (roll < 0x51) {
                hfmWalkPickPlace(self, destPos);
                pcOid = 0;
                if (D_007A3350 != 0) {
                    pcOid = D_007A3350->m_oid;
                }
                if (emyIsNearAhead(114.9999924f, 6.283185124397278f, 0, pcOid, (ACHRstat *)self->m_objStat) == 0) {
                    emyOutMoveToPos(self, destPos, 0.0f);
                    self->setStep(1);
                    break;
                }
            }
            hfmWalkPickStand(self, roll);
            break;
        case 1:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                self->setStep(0);
            }
            break;
        case 2:
            if (step >= 0x1E) {
                self->setStep(0);
            }
            break;
        case 3:
            if (HfmAnimDone(self, &g_gamMan) != 0) {
                self->setStep(0);
            }
            break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF318);

extern "C" float utlRandFloat(float minVal, float maxVal);
static inline void HfmCopyVec4(float *dst, const float *src) { int count = 3; do { *dst++ = *src++; } while (count-- != 0); }
extern "C" void hfmWalkPickPlace(HfmOutWalk *self, float *out)
{
    float scales[4] = { 1.0f, 0.7f, 0.39999998f, 0.0999999940395355224609375f };
    float pos[4];
    float selfPos[4];
    float *pSelfPos = selfPos;
    float cand[4];
    float randX[4];
    float randZ[4];
    int i;
    float *pScales;
    float minR;
    float maxR;

    emyOutGetPos(self, pSelfPos);
    minR = -574.99994f;
    maxR = 574.99994f;
    achrGetValue((ACHRstat *)self->m_objStat, 0x59, pos);
    randX[0] = utlRandFloat(minR, maxR);
    randZ[0] = utlRandFloat(minR, maxR);
    pScales = scales;
    for (i = 0; i < 4; i++) {
        randX[1] = randX[0] * *pScales;
        randZ[1] = randZ[0] * *pScales;
        float *dst = cand;
        int coordCnt = 3;
        const float *src = pos;
        do {
            *dst++ = *src++;
        } while (coordCnt-- != 0);
        cand[0] += randX[1];
        cand[2] += randZ[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmCopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] - randX[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmCopyVec4(out, cand);
            return;
        }
        cand[2] = pos[2] - randZ[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmCopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] + randX[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmCopyVec4(out, cand);
            return;
        }
        pScales++;
    }
    HfmCopyVec4(out, pos);
}

extern "C" void hfmWalkPickStand(HfmOutWalk *self, int roll)
{
    if (roll < 0x5B) {
        emyPlayStandMotion(self);
        return self->setStep(2);
    }
    emyPlayMotion_v0(self, 0xC, 0);
    self->setStep(3);
}

void HfmOutWalk::exit()
{
    emyOutReset(this);
}

void HfmOutWalk::setStep(int theStep)
{
    if (m_step != theStep) {
        m_step = theStep;
        m_stepTimer = 0;
    }
}

void HfmOutSlap::enter()
{
    HfmOutSlap *self = this;
    self->m_chaseFrames = 0x2D;
    self->m_comboCount = 0;
    self->m_isHeavy = 0;
    self->m_motionId = 0;
    self->m_atkFrame = 0;
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
    self->m_owner->m_hitPose = 0;
    self->m_step = 0;
}

int HfmOutSlap::exec()
{
    HfmOutSlap *self = this;
    int nextState = -1;

    switch (self->m_step) {
    case 0:
        self->m_chaseFrames++;
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                self->m_playedWhoosh = 0;
                if ((unsigned int)self->m_chaseFrames >= 0x2EU) {
                    self->m_isHeavy = 0;
                    if (self->m_comboCount != 0 && self->m_motionId == 0x15) {
                        goto slap_20;
                    }
                    if (utlRandRange(0, 0x63) < 0x32) {
                    slap_20:
                        self->m_motionId = 0x14;
                        self->m_hitStart = 0xE;
                        self->m_hitEnd = 0x11;
                        self->m_reach = 90.0f;
                        self->m_whooshFrame = 0;
                    } else {
                        self->m_motionId = 0x15;
                        self->m_hitStart = 8;
                        self->m_hitEnd = 0xB;
                        self->m_reach = 85.0f;
                        self->m_whooshFrame = 0;
                    }
                } else {
                    self->m_isHeavy = 1;
                    self->m_motionId = 0x16;
                    self->m_hitStart = 0x4B;
                    self->m_hitEnd = 0x4E;
                    self->m_whooshFrame = 0x46;
                    self->m_reach = 105.0f;
                }
                emyOutPlaySound(self, 0x13);
                emyPlayMotion_v0(self, self->m_motionId, 0);
                self->m_chaseFrames = 0;
                self->m_hitPc = 0;
                self->m_step = 1;
                self->m_hitDog = 0;
            } else {
                return 8;
            }
        }
        break;
    case 1: {
        int thresh;
        self->m_atkFrame++;
        switch (self->m_motionId) {
        case 0x14:
            thresh = 0xD;
            break;
        case 0x16:
            thresh = 0x3A;
            break;
        case 0x15:
            thresh = 0;
            break;
        }
        if (self->m_atkFrame > thresh) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        }
        if (self->m_atkFrame > self->m_whooshFrame && self->m_playedWhoosh == 0) {
            emyOutPlaySound(self, 0x38);
            self->m_playedWhoosh = 1;
        }
        if ((float)HfmInRange(self->m_atkFrame, self->m_hitStart, self->m_hitEnd) != 0.0f) {
            if (self->m_hitPc == 0 && getPcState__9MagSystem(&g_magSystem) != 9) {
                self->m_hitPc = 1;
                unsigned int pcOid = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 1, pcOid, self->m_reach) != 0) {
                    int dmg = (self->m_isHeavy == 0) ? ((self->m_comboCount == 0) ? 0x26 : 0x27) : 0x28;
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, dmg, pcOid, 0);
                }
            }
            if (self->m_hitDog == 0 && getBwnState__9MagSystem(&g_magSystem) != 0xA && getBwnState__9MagSystem(&g_magSystem) != 0xD) {
                self->m_hitDog = 1;
                unsigned int dogOid = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 1, dogOid, self->m_reach) != 0) {
                    int dmg = (self->m_isHeavy == 0) ? ((self->m_comboCount == 0) ? 0x26 : 0x27) : 0x28;
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, dmg, dogOid, 0);
                }
            }
        }
        if (self->m_atkFrame == self->m_hitEnd) {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
            self->m_atkFrame = 0;
            self->m_step = (self->m_isHeavy == 0) ? 2 : 3;
        }
        break;
    }
    case 2:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            if (emyIsNearAhead(91.99999237060547f, 1.0471974611282349f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0 &&
                utlRandRange(0, 0x63) < 0x32) {
                self->m_comboCount++;
                if (self->m_motionId == 0x15) {
                    self->m_motionId = 0x14;
                    self->m_hitStart = 0xE;
                    self->m_hitEnd = 0x11;
                    self->m_reach = 90.0f;
                } else {
                    self->m_motionId = 0x15;
                    self->m_hitStart = 8;
                    self->m_hitEnd = 0xB;
                    self->m_reach = 85.0f;
                }
                emyOutPlaySound(self, 0x13);
                emyOutPlaySound(self, 0x38);
                emyPlayMotion_v0(self, self->m_motionId, 0);
                self->m_chaseFrames = 0;
                self->m_step = 1;
            } else {
                self->m_comboCount = 0;
                goto next_slap;
            }
        }
        break;
    case 3:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
        next_slap:
            if (utlRandRange(0, 0x63) < 0x32) {
                nextState = 7;
            } else {
                emyOutMoveTo(self, self->m_targetOid, 10.0f);
                self->m_step = 0;
            }
        }
        break;
    }
    return nextState;
}

void HfmOutSlap::exit()
{
    emyOutReset(this);
}

void HfmOutBreak::enter()
{
    HfmOutBreak *self = this;
    emyPickTarget(self, 0x64);
    self->m_step = 0;
    self->m_owner->setThinkEnable(0);
    self->m_owner->m_hitPose = 0;
}

int HfmOutBreak::exec()
{
    HfmOutBreak *self = this;
    int state = self->m_step;

    switch (state) {
        case 0:
            emyPlayMotion_v0(self, 0x30, 0);
            emyOutPlaySound(self, 0x2A);
            self->m_step = 1;
            break;
        case 1:
            if (HfmAnimDone(self, &g_gamMan) != 0) {
                self->m_owner->setThinkEnable(1);
                return 7;
            }
            break;
    }
    return -1;
}

void HfmOutBreak::exit()
{
    emyOutReset(this);
}

void HfmOutWalk2::enter()
{
    HfmOutWalk2 *self = this;
    emyPickTarget(self, 0x64);
    emyPlayMotion_v0(self, 0xC, 0);
    self->m_step = 0;
    self->setStep(3);
    self->m_owner->m_hitPose = 0;
}

int HfmOutWalk2::exec()
{
    HfmOutWalk2 *self = this;
    float destPos[4];
    int step;
    int state;
    int roll;

    state = self->m_step;
    step = self->m_stepTimer + 1;
    self->m_stepTimer = step;
    switch (state) {
        case 0:
            roll = utlRandRange(1, 0x5F);
            if (roll < 0x51) {
                hfmWalk2PickPlace(self, destPos);
                if (emyVecLength3(destPos) >= 114.9999924f) {
                    emyOutMoveToPos(self, destPos, 0.0f);
                    self->setStep(1);
                    break;
                }
            }
            hfmWalk2PickStand(self, roll);
            break;
        case 1:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                self->setStep(0);
            }
            break;
        case 2:
            if (step >= 0x1E) {
                self->setStep(0);
            }
            break;
        case 3:
            if (HfmAnimDone(self, &g_gamMan) != 0) {
                self->setStep(0);
            }
            break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF338);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF348);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF358);

extern "C" float utlRandFloat(float minRange, float maxRange);

static inline void HfmWalk2CopyVec4(float *dst, const float *src)
{
    int vecLen = 4;
    while (vecLen--) {
        *dst++ = *src++;
    }
}

extern "C" void hfmWalk2PickPlace(HfmOutWalk2 *self, float *out)
{
    float scales[4] = { 1.0f, 0.7f, 0.39999998f, 0.0999999940395355224609375f };
    float pos[4];
    float selfPos[4];
    register float *pSelfPos PS2_REG("$19") = selfPos;
    float cand[4];
    float randX[4];
    float randZ[4];
    int i;
    register float *pScales PS2_REG("$18");
    register float minR PS2_REG("$f20");
    register float maxR PS2_REG("$f21");

    emyOutGetPos(self, pSelfPos);
    minR = -574.99994f;
    maxR = 574.99994f;
    achrGetValue((ACHRstat *)self->m_objStat, 0x59, pos);
    randX[0] = utlRandFloat(minR, maxR);
    randZ[0] = utlRandFloat(minR, maxR);
    pScales = scales;
    for (i = 0; i < 4; i++) {
        float *dst = cand;
        int coordCnt = 3;
        randX[1] = randX[0] * *pScales;
        const float *src = pos;
        randZ[1] = randZ[0] * *pScales;
        do {
            *dst++ = *src++;
        } while (coordCnt-- != 0);
        cand[0] += randX[1];
        cand[2] += randZ[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] - randX[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        cand[2] = pos[2] - randZ[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] + randX[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        pScales++;
    }
    HfmWalk2CopyVec4(out, pos);
}

extern "C" void hfmWalk2PickStand(HfmOutWalk2 *self, int roll)
{
    if (roll < 0x5B) {
        hfmWalkPlayMotion(self, 1);
        return self->setStep(2);
    }
    emyPlayMotion_v0(self, 0xC, 0);
    self->setStep(3);
}

extern "C" void hfmWalkPlayMotion(HfmOutWalk2 *self, int anim)
{
    float motSpeed;

    motSpeed = self->m_owner->m_motSpeed;
    if (motSpeed != 0.0f) {
        motSpeed = motSpeed * 0.016666666f;
    } else {
        motSpeed = 0.016666666f;
    }
    objPlayMotionRate(self->m_id, anim, -1, 0x100, motSpeed, 32769.0f, 1);
}

void HfmOutWalk2::exit()
{
    emyOutReset(this);
}

void HfmOutWalk2::setStep(int theStep)
{
    if (m_step != theStep) {
        m_step = theStep;
        m_stepTimer = 0;
    }
}

void HfmOutRide::enter()
{
    HfmOutRide *self = this;
    emyPickTarget(self, 0x64);
    self->m_owner->m_hitPose = 0;
    hfmRidePick(self);
}

int HfmOutRide::exec()
{
    HfmOutRide *self = this;
    int mode;
    int nextState;
    int stepResult;

    mode = self->m_subMode;
    nextState = -1;
    switch (mode) {
        case 0:
            stepResult = hfmRideSlap(self);
block_11:
            nextState = stepResult;
            break;
        case 1:
            stepResult = hfmRideJump(self);
            goto block_11;
        case 2:
            stepResult = hfmRideHold(self);
            goto block_11;
        case 3:
            stepResult = hfmRideHang(self);
            goto block_11;
    }
    return nextState;
}

void HfmOutRide::exit()
{
    HfmOutRide *self = this;
    emyOutReset(this);
    ((HfmMain *)self->m_owner)->m_isHolding = 0;
}

extern "C" void hfmRidePick(HfmOutRide *self)
{
    int roll;
    int slapRate;
    int jumpRate;
    int timer;

    self->m_chaseTimer = 0;
    self->m_atkFrame = 0;
    self->m_unk58 = 0;
    self->m_unk5C = utlRandRange(0x3C, 0x5A);
    roll = utlRandRange(0, 0x63);
    if (scenePcMessage(g_magSystem.getScene(), 0x16, 0) != 0) {
        slapRate = 0xA;
        jumpRate = 0x4B;
    } else {
        slapRate = 0x14;
        jumpRate = 0x23;
    }
    if (roll < slapRate) {
        self->m_subMode = 0;
        timer = utlRandHigh(0xA, 0x96, 3);
        self->m_step = 0;
        self->m_chaseLimit = timer;
    } else if (roll < jumpRate) {
        self->m_subMode = 1;
        timer = utlRandHigh(0xA, 0x50, 3);
        self->m_step = 0;
        self->m_chaseLimit = timer;
    } else if (roll < 0x55) {
        self->m_step = 0;
        self->m_subMode = 2;
    } else {
        self->m_step = 0;
        self->m_subMode = 3;
    }
    utlRandRange(0, 0x63);
    emyOutMoveTo(self, self->m_targetOid, 114.9999924f);
}

extern "C" void hfmRidePickBlow(HfmOutRide *self)
{
    int timer;

    self->m_chaseTimer = 0;
    self->m_atkFrame = 0;
    self->m_unk58 = 0;
    self->m_unk5C = utlRandRange(0x3C, 0x5A);
    if (utlRandRange(0, 0x63) < 0x4B) {
        self->m_subMode = 0;
        timer = utlRandHigh(0xA, 0x96, 3);
        self->m_step = 0;
        self->m_chaseLimit = timer;
    } else {
        self->m_subMode = 1;
        timer = utlRandHigh(0xA, 0x50, 3);
        self->m_step = 0;
        self->m_chaseLimit = timer;
    }
    emyOutMoveTo(self, self->m_targetOid, 114.9999924f);
}

extern "C" void hfmRideFollowPc(HfmOutRide *self, float dist)
{
    struct {
        float vec[4];
        int sp10;
        int sp14;
    } stack;
    MagSystem *sys;
    MagScene *scene;

    emyOutGetPos(self, stack.vec);
    stack.vec[3] = self->m_followYaw;
    emyOutGetPosAhead(self, stack.vec, dist);
    sys = &g_magSystem;
    scene = sys->getScene();
    if (scenePcMessage(scene, 0x15, (int)stack.vec) == 0) {
        emyOutGetPosAhead(self, stack.vec, 30.0f);
        if (scenePcMessage(scene, 0x15, (int)stack.vec) == 0) {
            emyOutGetTargetPos(self, stack.vec);
            sctMapFindCells(&sys->getScene()->m_sctMap, stack.vec, (SctCell **)&stack.sp10, 0, 40.0f, 0.0f);
            if (stack.sp14 != 0) {
                objSetPos((ObjStat *)self->m_objStat, stack.vec);
            }
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF378);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF388);

extern "C" int hfmRideSlap(HfmOutRide *self)
{
    switch (self->m_step) {
    case 0:
        self->m_chaseTimer++;
        if (self->m_moveResult == 2) {
            self->m_owner->m_moveTask->stop();
            return 8;
        }
        if (self->m_moveResult == 1) {
            self->m_owner->m_moveTask->stop();
            emyPlayMotion_v0(self, 0x14, 0);
            self->m_atkFrame = 0;
            self->m_step = 1;
            self->m_hitDog = 0;
            self->m_hitPc = 0;
            emyOutPlaySound(self, 0x13);
            emyOutPlaySound(self, 0x38);
            self->m_unk78 = 1;
        } else if ((unsigned int)self->m_chaseTimer >= (unsigned int)self->m_chaseLimit) {
            self->m_owner->m_moveTask->stop();
            emyPlayMotion_v0(self, 0x14, 0);
            self->m_atkFrame = 0;
            self->m_step = 1;
            self->m_hitDog = 0;
            self->m_hitPc = 0;
            emyOutPlaySound(self, 0x13);
            emyOutPlaySound(self, 0x38);
            self->m_unk78 = 0;
        }
        break;
    case 1: {
        int thresh;
        self->m_atkFrame++;
        switch (self->m_slapMotion) {
        case 0x14:
            thresh = 0xD;
            break;
        case 0x16:
            thresh = 0x3A;
            break;
        case 0x15:
            thresh = 0;
            break;
        }
        if (self->m_atkFrame > thresh) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        }
        if ((float)HfmInRange(self->m_atkFrame, 0xE, 0x11) != 0.0f) {
            if (self->m_hitPc == 0 && getPcState__9MagSystem(&g_magSystem) != 9) {
                self->m_hitPc = 1;
                register unsigned int pcOid PS2_REG("$6") = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                unsigned int targetPc = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 1, pcOid, 90.0f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x26, targetPc, 0);
                }
            }
            if (self->m_hitDog == 0 && getBwnState__9MagSystem(&g_magSystem) != 0xA && getBwnState__9MagSystem(&g_magSystem) != 0xD) {
                self->m_hitDog = 1;
                register unsigned int dogOid PS2_REG("$6") = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                unsigned int targetDog = dogOid;
                if (emyWeaponHits((unsigned int)self->m_id, 1, dogOid, 90.0f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x26, targetDog, 0);
                }
            }
        }
        if (self->m_atkFrame == 0x11) {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
            self->m_atkFrame = 0;
            self->m_step = 2;
        }
        break;
    }
    case 2:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion_v0(self, 0x15, 0);
            emyOutPlaySound(self, 0x13);
            emyOutPlaySound(self, 0x38);
            self->m_atkFrame = 0;
            self->m_step = 3;
            self->m_hitDog = 0;
            self->m_hitPc = 0;
        }
        break;
    case 3: {
        int thresh;
        self->m_atkFrame++;
        switch (self->m_slapMotion) {
        case 0x14:
            thresh = 0xD;
            break;
        case 0x16:
            thresh = 0x3A;
            break;
        case 0x15:
            thresh = 0;
            break;
        }
        if (self->m_atkFrame > thresh) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        }
        if ((float)HfmInRange(self->m_atkFrame, 8, 0xB) != 0.0f) {
            if (self->m_hitPc == 0 && getPcState__9MagSystem(&g_magSystem) != 9) {
                self->m_hitPc = 1;
                register unsigned int pcOid PS2_REG("$6") = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                unsigned int targetPc = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 1, pcOid, 85.0f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x27, targetPc, 0);
                }
            }
            if (self->m_hitDog == 0 && getBwnState__9MagSystem(&g_magSystem) != 0xA && getBwnState__9MagSystem(&g_magSystem) != 0xD) {
                self->m_hitDog = 1;
                unsigned int targetDog = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 1, targetDog, 85.0f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x27, targetDog, 0);
                }
            }
        }
        if (self->m_atkFrame == 0xB) {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
            self->m_atkFrame = 0;
            self->m_step = 4;
        }
        break;
    }
    case 4:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion_v0(self, 2, 0);
            self->m_step = 5;
        }
        break;
    case 5:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            hfmRidePick(self);
        }
        break;
    }
    return -1;
}

extern "C" int hfmRideJump(HfmOutRide *self)
{
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 2) {
                return 8;
            }
            emyPlayMotion_v0(self, 0x16, 0);
            self->m_playedSe = 0;
            self->m_whooshFrame = 0x46;
            emyOutPlaySound(self, 0x13);
            self->m_atkFrame = 0;
            self->m_step = 1;
            self->m_hitDog = 0;
            self->m_hitPc = 0;
        }
        break;
    case 1:
        self->m_atkFrame++;
        if (self->m_atkFrame > self->m_whooshFrame && self->m_playedSe == 0) {
            emyOutPlaySound(self, 0x38);
            self->m_playedSe = 1;
        }
        if (self->m_atkFrame >= 0x42) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        } else {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        }
        if ((float)HfmInRange(self->m_atkFrame, 0x4B, 0x4E) != 0.0f) {
            if (self->m_hitPc == 0 && getPcState__9MagSystem(&g_magSystem) != 9) {
                self->m_hitPc = 1;
                register unsigned int pcOid PS2_REG("$6") = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                unsigned int targetPc = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 1, pcOid, 105.0f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x28, targetPc, 0);
                }
            }
            if (self->m_hitDog == 0 && getBwnState__9MagSystem(&g_magSystem) != 0xA && getBwnState__9MagSystem(&g_magSystem) != 0xD) {
                self->m_hitDog = 1;
                unsigned int targetDog = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 1, targetDog, 105.0f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x28, targetDog, 0);
                }
            }
        }
        if (self->m_atkFrame == 0x4E) {
            self->m_step = 2;
        }
        break;
    case 2:
        self->m_atkFrame++;
        if (self->m_atkFrame >= 0x59) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        } else {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        }
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
            self->m_atkFrame = 0;
            hfmRidePick(self);
        }
        break;
    }
    return -1;
}

extern "C" void hfmRideThrownOff(HfmOutRide *self)
{

    self->stopVoice();
    self->m_owner->m_hitPose = 0;
    if (self->m_grabSide == 0) {
        scenePcMessage(g_magSystem.getScene(), 6, 0);
    } else {
        scenePcMessage(g_magSystem.getScene(), 9, 0);
    }
    emyPlayMotion_v0(self, 0x2F, 0);
    ((HfmMain *)self->m_owner)->m_isHolding = 1;
    emyOutPlaySound(self, 0x39);
    self->m_owner->setThinkEnable(1);
    gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
    self->m_atkFrame = 0;
    self->m_step = 7;
    {
        EmyMain *owner = self->m_owner;
        self->m_playedSe = 0;
        owner->setThinkEnable(1);
    }
}

extern "C" int hfmRideHold(HfmOutRide *self)
{
    float vec[4];
    int cells[2];
    unsigned int state = self->m_step;

    if (state == 4 || state == 9 || state == 10) {
        if (bwnIsBiting(self->m_id) != -1) {
            bwnUnbite(1);
            hfmRideThrownOff(self);
            return -1;
        }
    }
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 2) {
                return 8;
            }
            emyOutGetPosAhead(self, vec, 150.0f);
            sctMapFindCells(D_006FBD80.getSctMap(), vec, (SctCell **)cells, 0, 40.0f, 0.0f);
            if (cells[1] == 0) {
                hfmRidePickBlow(self);
            } else {
                emyOutPlaySound(self, 0x13);
                emyOutPlaySound(self, 0x38);
                emyPlayMotion_v0(self, 0x1C, 0);
                self->m_atkFrame = 0;
                self->m_step = 1;
            }
        }
        break;
    case 1:
        hfmRideGrab(self);
        break;
    case 2:
        hfmRideHoldStart(self);
        break;
    case 3:
        hfmRideHoldBack(self);
        break;
    case 4:
        hfmRideHoldWait(self);
        break;
    case 9:
        hfmRideShake(self);
        break;
    case 10:
        hfmRideSqueeze(self);
        break;
    case 5:
        hfmRideHoldHit(self);
        break;
    case 6:
        hfmRideHoldNext(self);
        break;
    case 7:
        hfmRideFallEnd(self);
        break;
    case 8:
        hfmRideFallEnd2(self);
        break;
    }
    return -1;
}

extern "C" void hfmRideGrab(HfmOutRide *self)
{
    self->m_atkFrame++;
    if (self->m_atkFrame >= 7) {
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        ((HfmMain *)self->m_owner)->m_isHolding = 1;
    } else {
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
    }

    if (HfmAnimDone(self, &g_gamMan) == 0) {
        if ((float)HfmInRange(self->m_atkFrame, 0x1B, 0x20) == 0.0f) {
            return;
        }
        if (emyIsNearAhead(60.0f, 0.78539814f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) == 0) {
            return;
        }
        MagScene *scene = (MagScene *)(g_magSystem.getScene());
        if ((bool)scenePcMessage(scene, 0x16, 0)) {
            return;
        }
        if (g_gamMan.chkSysFlg(0x2000)) {
            return;
        }
        if (!g_gamMan.chkSysFlg(4)) {
            return;
        }
        {
                int anim;
                ((HfmMain *)self->m_owner)->m_isHolding = 0;
                self->m_owner->setThinkEnable(0);
                ((HfmMain *)self->m_owner)->setWait(0x28);
                gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
                gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
                gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x04000000);
                self->m_followYaw = scene->m_actor[gamGetChrID(&g_gamMan, (unsigned int)self->m_id)].getCurRotY();
                gamGetChrID(&g_gamMan, (unsigned int)self->m_targetOid);
                int side = ((double)emyOutGetTargetAngle(self) < 1.57079632679489661923) ^ 1;
                self->m_grabSide = side;
                ((HfmMain *)self->m_owner)->m_rideSide = side;
                if (self->m_grabSide == 0) {
                    self->m_owner->m_hitPose = 3;
                    scenePcMessage(scene, 2, 0);
                    anim = 0x1D;
                    emyOutGetPosAhead(self, self->m_unk88, 45.0f);
                    float yaw = (float)((double)self->m_followYaw - 3.14159265358979323846);
                    if ((double)yaw < -3.14159265358979323846) {
                        yaw = (float)((double)yaw + 6.28318530717958647692);
                    }
                    if ((double)yaw > 3.14159265358979323846) {
                        yaw = (float)((double)yaw - 6.28318530717958647692);
                    }
                    self->m_followYaw = yaw;
                } else {
                    self->m_owner->m_hitPose = 4;
                    scenePcMessage(scene, 7, 0);
                    anim = 0x1E;
                    emyOutGetPosAhead(self, self->m_unk88, 60.0f);
                }
                hfmRideFollowPc(self, -3.0f);
                emyPlayMotion_v0(self, anim, 0);
                self->m_atkFrame = 0;
                self->m_step = 2;
        }
    } else {
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        ((HfmMain *)self->m_owner)->m_isHolding = 0;
        self->m_atkFrame = 0;
        self->m_playedSe = 0;
        hfmRidePick(self);
        emyOutPlaySound(self, 0x39);
    }
}

extern "C" void hfmRideHoldStart(HfmOutRide *self)
{
    if (HfmAnimDone(self, &g_gamMan) == 0) {
        hfmRideFollowPc(self, -3.0f);
        return;
    }
    hfmRideFollowPc(self, -3.0f);
    emyPlayMotion_v0(self, (self->m_grabSide == 0) ? 0x24 : 0x25, 0x100);
    hfmRidePickHold(self);
}

extern "C" void hfmRideHoldBack(HfmOutRide *self)
{
    if (HfmAnimDone(self, &g_gamMan) != 0) {
        emyPlayMotion_v0(self, (self->m_grabSide == 0) ? 0x24 : 0x25, 0x100);
        hfmRidePickHold(self);
    }
}

extern "C" void hfmRideHoldWait(HfmOutRide *self)
{
    int sysState;
    int timer;
    int anim;

    emyTickVoice(self, 5, 0xF, 0x25);
    sysState = getPcState__9MagSystem(&g_magSystem);
    if (sysState != 9) {
        hfmRideFollowPc(self, -3.0f);
        timer = self->m_holdTimer - 1;
        self->m_holdTimer = timer;
        self->m_unk64 = self->m_unk64 - 1;
        if (timer <= 0) {
            self->m_hitsLeft = utlRandRange(1, 3);
            if (utlRandRange(0, 0x63) < 0x32) {
                self->m_strikeAlt = 1;
                self->m_hitFrame = 0xC;
                anim = 0x28;
            } else {
                self->m_strikeAlt = 0;
                self->m_hitFrame = 0xC;
                anim = 0x26;
            }
            emyPlayMotion_v0(self, anim, 0);
            self->stopVoice();
            emyOutPlaySound(self, s_hfmRideSwingVoices[utlRandRange(0, 4)]);
            emyOutPlaySound(self, 0x38);
            self->m_step = 5;
            return;
        }
        if (sysState == 3) {
            self->stopVoice();
            emyPlayMotion_v0(self, (self->m_grabSide == 0) ? 0x21 : 0x22, 0x100);
            self->m_step = 9;
        }
    }
}

extern "C" void hfmRideHoldHit(HfmOutRide *self)
{
    int frame;
    int left;

    frame = self->m_atkFrame + 1;
    self->m_atkFrame = frame;
    if (frame == self->m_hitFrame) {
        emyOutPlaySound(self, 0x10);
        damageHit(0xB, self->m_id, 0, 0, 0x2B, (unsigned int)self->m_targetOid, 0);
        self->m_atkFrame = 0;
        left = self->m_hitsLeft - 1;
        self->m_hitsLeft = left;
        if (left == 0) {
            self->m_step = 3;
        } else {
            self->m_step = 6;
        }
    }
}

extern "C" void hfmRideHoldNext(HfmOutRide *self)
{
    int anim;
    int nextState;

    if (HfmAnimDone(self, &g_gamMan) != 0) {
        if (getPcState__9MagSystem(&g_magSystem) == 3) {
            emyPlayMotion_v0(self, (self->m_grabSide == 0) ? 0x21 : 0x22, 0x100);
            nextState = 9;
        } else {
            if (self->m_strikeAlt == 0) {
                anim = 0x28;
                self->m_strikeAlt = 1;
                self->m_hitFrame = 0xC;
            } else {
                self->m_strikeAlt = 0;
                self->m_hitFrame = 0xC;
                anim = 0x26;
            }
            emyPlayMotion_v0(self, anim, 0);
            self->stopVoice();
            emyOutPlaySound(self, 0x38);
            nextState = 5;
        }
        self->m_step = nextState;
    }
}

extern "C" void hfmRideFallEnd(HfmOutRide *self)
{
    int frame;

    frame = self->m_atkFrame + 1;
    self->m_atkFrame = frame;
    if ((frame >= 0x29) && (self->m_playedSe == 0)) {
        emyOutPlaySound(self, 0x37);
        self->m_playedSe = 1;
    }
    if (HfmAnimDone(self, &g_gamMan) != 0) {
        ((HfmMain *)self->m_owner)->m_isHolding = 0;
        gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x04000000);
        hfmRidePick(self);
    }
}

extern "C" void hfmRideFallEnd2(HfmOutRide *self)
{
    int frame;

    frame = self->m_atkFrame + 1;
    self->m_atkFrame = frame;
    if ((frame >= 0x29) && (self->m_playedSe == 0)) {
        emyOutPlaySound(self, 0x37);
        self->m_playedSe = 1;
    }
    if (HfmAnimDone(self, &g_gamMan) != 0) {
        ((HfmMain *)self->m_owner)->m_isHolding = 0;
        hfmRidePick(self);
    }
}

extern "C" void hfmRideShake(HfmOutRide *self)
{
    if (getPcState__9MagSystem(&g_magSystem) == 3) {
        if (((HfmMain *)self->m_owner)->tickWait() != 0) {
            return hfmRideThrownOff(self);
        }
    } else {
        emyPlayMotion_v0(self, (self->m_grabSide == 0) ? 0x24 : 0x25, 0x100);
        hfmRidePickHold(self);
    }
}

extern "C" void hfmRideSqueeze(HfmOutRide *self)
{
    self->m_squeezeTimer = self->m_squeezeTimer - 1;
    emyTickVoice(self, 1, 0xA, 0x13);
    if (getPcState__9MagSystem(&g_magSystem) == 3) {
        if (((HfmMain *)self->m_owner)->tickWait() != 0) {
            self->stopVoice();
            return hfmRideThrownOff(self);
        }
    } else if (self->m_squeezeTimer <= 0) {
        self->stopVoice();
        damageHit(0xB, self->m_id, 0, 0, 0x2B, (unsigned int)self->m_targetOid, 0);
        emyPlayMotion_v0(self, (self->m_grabSide == 0) ? 0x24 : 0x25, 0x100);
        hfmRidePickHold(self);
    }
}

extern "C" int hfmRidePickHold(HfmOutRide *self)
{
    int roll;

    if (utlRandRange(0, 0x63) < 0x1E) {
        self->m_step = 0xA;
        self->m_squeezeTimer = utlRandRange(0x14, 0x28);
        return emyPlayMotion_v0(self, 0x23, 0x100);
    }
    self->m_step = 4;
    roll = utlRandRange(0, 0x63);
    if (roll < 0x27) {
        self->m_holdTimer = 0x14;
    } else if (roll < 0x4F) {
        self->m_holdTimer = 0x2D;
    } else {
        self->m_holdTimer = 0x4B;
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", s_hfmRideSwingVoices);

extern "C" int hfmRideHang(HfmOutRide *self)
{
    struct {
        float vec[4];
        int sp10;
        int sp14;
    } stack;

    switch (self->m_step) {
        case 0:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                if (self->m_moveResult == 2) {
                    return 8;
                }
                emyOutGetPosAhead(self, stack.vec, 98.0f);
                sctMapFindCells(D_006FBD80.getSctMap(), stack.vec, (SctCell **)&stack.sp10, 0, 40.0f, 0.0f);
                if (stack.sp14 == 0) {
                    hfmRidePickBlow(self);
                } else {
                    self->m_atkFrame = 0;
                    emyPlayMotion_v0(self, 0x18, 0);
                    emyOutPlaySound(self, 0x13);
                    self->m_step = 1;
                }
            }
            break;
        case 1:
            hfmRideHangGrab(self);
            break;
        case 2:
            hfmRideHangWait(self);
            break;
        case 3:
            hfmRideHangHit(self);
            break;
        case 4:
            hfmRideHangEnd(self);
            break;
    }
    return -1;
}

extern "C" void hfmRideHangGrab(HfmOutRide *self)
{
    float vec[4];

    self->m_atkFrame++;
    if (self->m_atkFrame >= 7) {
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
    } else {
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
    }

    if (HfmAnimDone(self, &g_gamMan) == 0) {
        if ((float)HfmInRange(self->m_atkFrame, 0xF, 0x13) != 0.0f &&
            emyIsNearAhead(90.4999924f, 0.78539814f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            MagScene *scene = (MagScene *)(g_magSystem.getScene());
            if (!(bool)scenePcMessage(scene, 0x16, 0) && !g_gamMan.chkSysFlg(0x2000)) {
                if (g_gamMan.chkSysFlg(4)) {
                    self->m_owner->setThinkEnable(0);
                    ((HfmMain *)self->m_owner)->setWait(0x28);
                    gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
                    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
                    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x04000000);
                    self->m_holdTimer = utlRandRange(0x14, 0x28);
                    self->m_owner->m_hitPose = 2;
                    DogActor *actor = &scene->m_actor[gamGetChrID(&g_gamMan, (unsigned int)self->m_targetOid)];
                    emyOutGetPosAhead(self, vec, 26.5f);
                    actor->m_pos.m_x = vec[0];
                    actor->m_pos.m_y = vec[1];
                    actor->m_pos.m_z = vec[2];
                    actor->m_dirty = 1;
                    self->m_followYaw = scene->m_actor[gamGetChrID(&g_gamMan, (unsigned int)self->m_id)].getCurRotY();
                    self->m_grabSide = ((double)emyOutGetTargetAngle(self) < 1.57079632679489661923) ^ 1;
                    ((HfmMain *)self->m_owner)->m_rideSide = self->m_grabSide;
                    if (self->m_grabSide == 0) {
                        float yaw = (float)((double)self->m_followYaw - 3.14159265358979323846);
                        if ((double)yaw < -3.14159265358979323846) {
                            yaw = (float)((double)yaw + 6.28318530717958647692);
                        }
                        if ((double)yaw > 3.14159265358979323846) {
                            yaw = (float)((double)yaw - 6.28318530717958647692);
                        }
                        self->m_followYaw = yaw;
                        scenePcMessage(scene, 0xA, 0);
                    } else {
                        scenePcMessage(scene, 0xC, 0);
                    }
                    hfmRideFollowPc(self, 15.0f);
                    emyPlayMotion_v0(self, 0x1A, 0x100);
                    self->m_atkFrame = 0;
                    int voice = emyOutPlaySound(self, 0x2A);
                    self->m_voiceHandle = voice;
                    self->m_step = 2;
                }
            }
        }
    } else {
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        self->m_atkFrame = 0;
        self->m_playedSe = 0;
        hfmRidePick(self);
    }
}

extern "C" void hfmRideHangOff(HfmOutRide *self)
{

    self->m_owner->m_hitPose = 0;
    if (self->m_grabSide == 0) {
        scenePcMessage(g_magSystem.getScene(), 0xB, 0);
    } else {
        scenePcMessage(g_magSystem.getScene(), 0xD, 0);
    }
    emyPlayMotion_v0(self, 0x19, 0);
    emyOutPlaySound(self, 0x37);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
    gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
    gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x04000000);
    self->m_owner->setThinkEnable(1);
    self->m_atkFrame = 0;
    self->m_playedSe = 0;
    self->m_step = 4;
}

extern "C" void hfmRideHangWait(HfmOutRide *self)
{
    int sysState;
    int timer;

    if (bwnIsBiting(self->m_id) != -1) {
        bwnUnbite(1);
        return hfmRideHangOff(self);
    }
    hfmRideFollowPc(self, 15.0f);
    sysState = getPcState__9MagSystem(&g_magSystem);
    if (sysState != 9) {
        timer = self->m_holdTimer - 1;
        self->m_holdTimer = timer;
        if (timer <= 0) {
            self->m_atkFrame = 0;
            emyPlayMotion_v0(self, 0x35, 0);
            emyOutPlaySound(self, 0x13);
            self->m_step = 3;
            return;
        }
        if (sysState == 3) {
            self->m_unk58 = 0;
            if (((HfmMain *)self->m_owner)->tickWait() != 0) {
                hfmRideHangOff(self);
            }
        }
    }
}

extern "C" void hfmRideHangHit(HfmOutRide *self)
{
    int frame;

    frame = self->m_atkFrame + 1;
    self->m_atkFrame = frame;
    if (frame == 0x12) {
        sndSeStop(&g_sndMan, self->m_voiceHandle);
        emyOutPlaySound(self, 0x10);
        if (self->m_grabSide == 0) {
            damageHit(0xBU, self->m_id, 0, 0, 0x29, (unsigned int)self->m_targetOid, 0);
        } else {
            damageHit(0xBU, self->m_id, 0, 0, 0x2A, (unsigned int)self->m_targetOid, 0);
        }
        self->m_holdTimer = utlRandRange(0x14, 0x28);
    }
    if (HfmAnimDone(self, &g_gamMan) != 0) {
        emyPlayMotion_v0(self, 0x1A, 0x100);
        self->m_atkFrame = 0;
        self->m_step = 2;
    }
}

extern "C" void hfmRideHangEnd(HfmOutRide *self)
{
    int frame = self->m_atkFrame + 1;
    self->m_atkFrame = frame;
    if ((frame > 0) && (self->m_playedSe == 0)) {
        emyOutPlaySound(self, 0x37);
        self->m_playedSe = 1;
    }
    if (HfmAnimDone(self, &g_gamMan) != 0) {
        hfmRidePick(self);
    }
}

struct HfmVec4 {
    long long xy;
    int z;
    int w;
};
struct HfmEffParam {
    int m_kind;
    int m_unk04;
    int m_delay;
    int m_parent;
    HfmVec4 m_pos;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
void HfmOutDead::enter()
{
    HfmOutDead *self = this;
    HfmVec4 vec;
    HfmEffParam param;

    achrGetValue((ACHRstat *)self->m_objStat, 5, &vec);
    {
        float rotPitch = -1.0f;
        register int z PS2_REG("$6") = vec.z;
        register long long xy PS2_REG("$7") = vec.xy;
        float rotRoll = 100.0f;
        int kind = 3;

        param.m_pos.z = z;
        param.m_kind = kind;
        param.m_pos.xy = xy;
        param.m_rot[0] = rotPitch;
        param.m_rot[2] = rotRoll;
    }
    register int num PS2_REG("$2") = 0x5A;
    param.m_num = num;
    param.m_pos.w = 0;
    param.m_rot[1] = 0.0f;
    param.m_delay = 0;
    effSpawn(D_006FBD80.getEffMan(), (Eff0Arg *)&param);
    self->m_owner->m_canDamage = 0;
    gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
    emyPlayMotion_v0(self, 0x31, 0x100);
    emyStopSounds(self->m_owner);
    self->m_owner->m_hitPose = 0;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
}

int HfmOutDead::exec()
{
    return -1;
}

void HfmOutDead::exit()
{
    emyOutReset(this);
}

void HfmOutWin::enter()
{
    HfmOutWin *self = this;
    self->m_stopDist = utlRandFloat(114.99999237060547f, 172.49998474121094f);
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, self->m_stopDist);
    self->m_step = 0;
    self->m_owner->m_hitPose = 0;
}

int HfmOutWin::exec()
{
    HfmOutWin *self = this;
    if ((self->m_step == 0) && (self->m_moveResult != 0)) {
        self->m_owner->m_moveTask->stop();
        emyPlayMotion_v0(self, 0x16, 0x100);
        self->m_step = 1;
    }
    return -1;
}

void HfmOutWin::exit()
{
    emyOutReset(this);
}

void HfmOutBitten::enter()
{
    HfmOutBitten *self = this;
    self->m_step = 0;
    emyPlayMotion_v0(self, 0xD, 0x100);
}

int HfmOutBitten::exec()
{
    HfmOutBitten *self = this;
    int nextState = -1;
    if (bwnIsBiting(self->m_id) == -1 && self->m_step == 0) {
        bwnUnbite(1);
        return 7;
    }
    switch (self->m_step) {
    case 0:
        emyTickVoice(self, 0xA, 0x19, 0x32);
        if (hfmTickHoldTimer((HfmMain *)self->m_owner) == 0) {
            self->stopVoice();
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
            emyPlayMotion_v0(self, 0xE, 0);
            self->m_throwTimer = 0x19;
            emyOutPlaySound(self, 0x12);
            self->m_step = 1;
        }
        break;
    case 1:
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        if (--self->m_throwTimer == 0) {
            damageHit(0xBU, self->m_id, 0, 0, 0x2D, (unsigned int)g_gamMan.m_dog->m_oid, 0);
            bwnUnbite(0);
            self->m_step = 2;
        }
        break;
    case 2:
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            nextState = 7;
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        }
        break;
    }
    return nextState;
}

void HfmOutBitten::exit()
{
    emyOutReset(this);
}

void HfmOutCounter::enter()
{
    HfmOutCounter *self = this;
    self->m_owner->m_hitPose = 0;
    emyPlayMotion_v0(self, 0x34, 0);
    emyOutPlaySound(self, 0x13);
    self->m_atkFrame = 0;
    self->m_step = 0;
    self->m_owner->setThinkEnable(0);
    self->m_hitDog = 0;
    self->m_hitPc = 0;
    emyPickTarget(self, 0x64);
}

int HfmOutCounter::exec()
{
    HfmOutCounter *self = this;
    int nextState = -1;

    switch (self->m_step) {
    case 0:
        self->m_atkFrame++;
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        if ((float)HfmInRange(self->m_atkFrame, 8, 0x17) != 0.0f) {
            if (self->m_hitPc == 0 && getPcState__9MagSystem(&g_magSystem) != 9) {
                self->m_hitPc = 1;
                register unsigned int pcOid PS2_REG("$6") = (g_gamMan.m_pc != 0) ? g_gamMan.m_pc->m_oid : 0;
                unsigned int targetPc = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 1, pcOid, 126.4999924f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x2C, targetPc, 0);
                }
            }
            if (self->m_hitDog == 0 && getBwnState__9MagSystem(&g_magSystem) != 0xA && getBwnState__9MagSystem(&g_magSystem) != 0xD) {
                self->m_hitDog = 1;
                unsigned int targetDog = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 1, targetDog, 126.4999924f) != 0) {
                    emyOutPlaySound(self, 0x10);
                    damageHit(0xBU, self->m_id, 0, 0, 0x2C, targetDog, 0);
                }
            }
        }
        if (self->m_atkFrame == 0x17) {
            self->m_atkFrame = 0;
            self->m_step = 2;
        }
        break;
    case 2:
        if ((unsigned int)self->m_atkFrame < 0x1CU) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        } else {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        }
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            nextState = 7;
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
            self->m_owner->setThinkEnable(1);
        }
        break;
    }
    return nextState;
}

void HfmOutCounter::exit()
{
    emyOutReset(this);
}

void HfmOutTest::enter()
{
    HfmOutTest *self = this;
    self->m_step = 0;
    emyPlayMotion_v0(self, 0x10, 0);
    self->m_owner->m_hitPose = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF470);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF480);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF490);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF4A0);

extern "C" int HfmOutTest__vfunc_03(HfmOutTest *self)
{
    switch (self->m_step) {
    case 0:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x10, 0);
            self->m_step++;
        }
        break;
    case 1:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x10, 0);
            self->m_step++;
        }
        break;
    case 2:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x10, 0);
            self->m_step++;
        }
        break;
    case 3:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x10, 0);
            self->m_step++;
        }
        break;
    case 4:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x10, 0);
            self->m_step = 0;
        }
        break;
    case 5:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x7, 0);
            self->m_step++;
        }
        break;
    case 6:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0xC, 0);
            self->m_step++;
        }
        break;
    case 7:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x14, 0);
            self->m_step++;
        }
        break;
    case 8:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x15, 0);
            self->m_step++;
        }
        break;
    case 9:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0, 0);
            self->m_step++;
        }
        break;
    case 10:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0, 0);
            self->m_step++;
        }
        break;
    case 11:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x16, 0);
            self->m_step++;
        }
        break;
    case 12:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x17, 0);
            self->m_step++;
        }
        break;
    case 13:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x18, 0);
            self->m_step++;
        }
        break;
    case 14:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x19, 0);
            self->m_step++;
        }
        break;
    case 15:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x1A, 0);
            self->m_step++;
        }
        break;
    case 16:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x1C, 0);
            self->m_step++;
        }
        break;
    case 17:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x1C, 0);
            self->m_step++;
        }
        break;
    case 18:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            self->m_step++;
        }
        break;
    case 19:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x24, 0);
            self->m_step++;
        }
        break;
    case 20:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x21, 0);
            self->m_step++;
        }
        break;
    case 21:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x1F, 0);
            self->m_step++;
        }
        break;
    case 22:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x23, 0);
            self->m_step++;
        }
        break;
    case 23:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x26, 0);
            self->m_step++;
        }
        break;
    case 24:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x27, 0);
            self->m_step++;
        }
        break;
    case 25:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x28, 0);
            self->m_step++;
        }
        break;
    case 26:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x29, 0);
            self->m_step++;
        }
        break;
    case 27:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x2E, 0);
            self->m_step++;
        }
        break;
    case 28:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x2F, 0);
            self->m_step++;
        }
        break;
    case 29:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            self->m_step++;
        }
        break;
    case 30:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            self->m_step++;
        }
        break;
    case 31:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            self->m_step++;
        }
        break;
    case 32:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x25, 0);
            self->m_step++;
        }
        break;
    case 33:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x20, 0);
            self->m_step++;
        }
        break;
    case 34:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x30, 0);
            self->m_step++;
        }
        break;
    case 35:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x13, 0);
            self->m_step++;
        }
        break;
    case 36:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x32, 0);
            self->m_step++;
        }
        break;
    case 37:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x33, 0);
            self->m_step++;
        }
        break;
    case 38:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0xD, 0);
            self->m_step++;
        }
        break;
    case 39:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0xE, 0);
            self->m_step++;
        }
        break;
    case 40:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0xF, 0);
            self->m_step++;
        }
        break;
    case 41:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x12, 0);
            self->m_step++;
        }
        break;
    case 42:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0xB, 0);
            self->m_step++;
        }
        break;
    case 43:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0xA, 0);
            self->m_step++;
        }
        break;
    case 44:
        if (HfmAnimDone(self, &g_gamMan) != 0) {
            emyPlayMotion(self, 0x31, 0);
            self->m_step = 0;
        }
        break;
    }
    return -1;
}
