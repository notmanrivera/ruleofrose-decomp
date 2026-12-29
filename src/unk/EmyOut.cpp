#include "include_asm.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "dog/dogactor.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "unk/TskEnemyTurn.h"
#include "unk/00166AD0.h"
#include "game/gamsnd.h"
extern "C" int emyManHasGrabber(EmyManager *, int);
static inline bool isEmyMotionId(const int &motId)
{
    return motId < 0xF;
}
extern int s_emySoundMotionTwelveTypeOne[];
extern int s_emySoundMotionTwelveTypeTwo[];
extern int s_emySoundMotionTwelveTypeThree[];
extern int s_emySoundMotionTwelveTypeFour[];
extern int s_emySoundMotionSix[];
extern int s_emySoundMotionSeven[];
extern int s_emySoundMotionNineTypeZero[];
extern int s_emySoundMotionNineTypeTwo[];
extern int s_emySoundMotionTen[];
extern int s_emySoundMotionElevenTypeZero[];
extern int s_emyNonMotionSounds[];
extern int s_emySoundMotionElevenTypeTwo[];
extern int s_emySoundMotionThirteenTypeZero[];
extern int s_emySoundMotionThirteenTypeTwo[];
extern int s_emySoundMotionEightTypeZero[];
extern int s_emySoundMotionEightTypeTwo[];
extern int s_emySoundMotionFourteenTypeZero[];
extern int s_emySoundMotionFourteenTypeTwo[];
extern "C" int bwnIsBarking();
extern "C" void achrSetValue(ACHRstat *, int, void *);   // game/gamtrg.cpp
extern "C" void gamSetHidden(GamMan *, unsigned int, int);   // unk/001D1BEC.h
extern "C" void emyManClearGroupEntering(EmyManager *, int);
extern "C" int objPutLimbBack(int, unsigned int);
extern "C" void gamMakeObject(GamMan *, int, int, int, int, int);   // game/gamman.cpp
static inline void *getGamSnd(GamMan *gamMan) { return gamMan->m_snd; }
extern "C" void achrPauseTasks(ACHRstat *, int, int);   // game/gamtrg.cpp
extern "C" int utlRandHigh(int, int, int);
static inline float wrap_angle(float angle)
{
    if (angle < -3.14159265358979323846) {
        angle += 2.0 * 3.14159265358979323846;
    }
    if (angle > 3.14159265358979323846) {
        angle -= 2.0 * 3.14159265358979323846;
    }
    return angle;
}
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))


struct EmyEntry24 {
    unsigned char m_data[0x18];
};

extern EmyEntry24 s_emyMoveParams[];
extern int _vt$6EmyOut;

extern "C" int utlRandRange(int, int);
extern "C" int utlRandHigh(int, int, int);
extern "C" int getPcState__9MagSystem(void *sys);
extern "C" int func_001442D4();
extern "C" void emyOutDropWeapon(EmyOut *);
extern "C" float atan2f(float, float);

extern "C" void emyHoldPose(EmyMain *self)
{
    EmyOut *out = self->m_curOut;
    if (out != 0) {
        emyOutHoldPose(out);
    }
}

extern "C" void emyLeavePose(EmyMain *self)
{
    EmyOut *out = self->m_curOut;
    if (out != 0) {
        emyOutLeavePose(out);
    }
}

extern "C" void emyClearPoseQueued(EmyMain *self)
{
    EmyOut *out = self->m_curOut;
    if (out != 0) {
        out->m_poseQueued = 0;
    }
}

extern "C" int emyWaitEntry(EmyMain *self, int theUnused, const float *thePos, float angle)
{
    int ready = 0;
    float rot[4];
    float pos[4];
    int i;

    switch (self->m_entryStat) {
    case 1:
        if (self->m_entryDelay == 0) {
            self->m_entryStat = 2;
        } else {
            self->m_entryDelay--;
        }
        break;
    case 2:
        ready = 1;
        achrSetValue((ACHRstat *)self->m_objStat, 5, (void *)thePos);
        rot[0] = rot[2] = rot[3] = 0.0f;
        rot[1] = angle;
        achrSetValue((ACHRstat *)self->m_objStat, 6, rot);
        gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
        gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
        achrSetValue((ACHRstat *)self->m_objStat, 0x1B, &self->m_maxHp);
        self->m_entryStat = 3;
        self->m_nextState = 0;
        emyManClearGroupEntering(&g_emyManager, self->m_groupNo);
        self->m_moveTask->resume();
        self->m_turnTask->resume();
        break;
    case 4:
        objGetPos((ObjStat *)self->m_objStat, pos);
        pos[1] += 0.5f;
        objSetPos((ObjStat *)self->m_objStat, pos);
        self->m_sinkTime++;
        if (self->m_sinkTime >= 0x1AU) {
            gamSetHidden(&g_gamMan, self->m_id, 1);
            for (i = 0; i < 5; i++) {
                objPutLimbBack(self->m_id, i);
            }
            ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
            ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
            achrSetValue((ACHRstat *)self->m_objStat, 0x1B, &self->m_maxHp);
            self->m_entryStat = 1;
        }
        break;
    case 0:
        gamSetHidden(&g_gamMan, self->m_id, 1);
        break;
    case 3:
    case 5:
        break;
    }
    return ready;
}


static inline float *getBone_5280(const char *name, float (*mat)[4], DogActor *actor)
{
    actor->vfunc17(mat, actor->getNodeIndexByName(name));
    return mat[3];
}

static inline void copyVec_5280(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

extern "C" void emyGetPos(EmyMain *self, float *outPos)
{
    float statPos[4];
    float mat[4][4];
    float *objStat = (float *)g_gamMan.getACHRstat(self->m_id);
    copyVec_5280(outPos, getBone_5280("Bip01 Spine1", mat, &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_id)]));
    objGetPos((ObjStat *)objStat, statPos);
    outPos[1] = statPos[1];
}

extern "C" void emySetSound(EmyMain *self, int sndId, int sndKind, int maxDelay)
{
    emyStopSounds(self);
    self->m_sndSlots[0].m_sndId = sndId;
    self->m_sndSlots[0].m_sndKind = sndKind;
    self->m_sndSlots[0].m_unk10 = 0;
    self->m_sndSlots[0].m_unk14 = 0;
    self->m_sndSlots[0].m_unk18 = utlRandHigh(1, maxDelay, 4);
}

extern "C" void emyAddSound(EmyMain *self, int sndId, int sndKind, int maxDelay)
{
    for (int i = 0; i < 4; i++) {
        if (self->m_sndSlots[i].m_sndId == 0) {
            self->m_sndSlots[i].m_sndId = sndId;
            self->m_sndSlots[i].m_unk10 = 0;
            self->m_sndSlots[i].m_sndKind = sndKind;
            self->m_sndSlots[i].m_unk14 = 0;
            self->m_sndSlots[i].m_unk18 = utlRandHigh(1, maxDelay, 4);
            return;
        }
    }
}

extern "C" void emyStopSound(EmyMain *self, int sndId)
{
    for (int i = 0; i < 4; i++) {
        if (self->m_sndSlots[i].m_sndId == sndId) {
            if (self->m_sndSlots[i].m_sndKind < 3) {
                gamSndSeMessage((GamSndMan *)(getGamSnd(&g_gamMan)), sndId, 8, 0);
            } else {
                gamSndStreamMessage((GamSndMan *)(getGamSnd(&g_gamMan)), sndId, 8, 0);
            }
            memset(&self->m_sndSlots[i], 0, sizeof(EmySndSlot));
        }
    }
}

extern "C" void emyStopSounds(EmyMain *self)
{
    for (int i = 0; i < 4; i++) {
        int sndId = self->m_sndSlots[i].m_sndId;
        if (sndId != 0) {
            if (self->m_sndSlots[i].m_sndKind < 3) {
                gamSndSeMessage((GamSndMan *)(getGamSnd(&g_gamMan)), sndId, 8, 0);
            } else {
                gamSndStreamMessage((GamSndMan *)(getGamSnd(&g_gamMan)), sndId, 8, 0);
            }
            memset(&self->m_sndSlots[i], 0, sizeof(EmySndSlot));
        }
    }
}

extern "C" void emyForgetSounds(EmyMain *self, int sndKind)
{
    for (int i = 0; i < 4; i++) {
        if (self->m_sndSlots[i].m_sndKind == sndKind) {
            memset(&self->m_sndSlots[i], 0, sizeof(EmySndSlot));
        }
    }
}

extern "C" int func_001656B4(EmyMain *self)
{
    int emyType = ((EmyMainVCall *)self)->getType();

    if (emyType == 3 && self->m_curState == emyType) {
        return 0;
    }
    return self->m_noBite == 0;
}

extern "C" int emyCanBeBitten(EmyMain *self)
{
    if (self->m_noBite != 0) {
        return 0;
    }
    return self->m_stateFlags[self->m_curState] != 0;
}

extern "C" int emyIsInPcArea(EmyMain *self)
{
    int pcArea;
    int emyArea;

    if (g_gamMan.m_pc == 0) {
        return 0;
    }
    achrGetValue(g_gamMan.m_pc, 8, &pcArea);
    achrGetValue((ACHRstat *)self->m_objStat, 8, &emyArea);
    return pcArea == emyArea;
}

extern "C" int emyCheckStare(EmyMain *self)
{
    float selfPos[4];
    float targetPos[4];
    float targetRot[4];

    if (self->m_stareCooldown >= 0) {
        self->m_stareCooldown--;
        return 0;
    }
    if (bwnIsBarking() != 0) {
        gamGetDogBodyPos(targetPos);
        emyGetPos(self, selfPos);
        self->m_stareDelay--;
        if (self->m_stareDelay < 0 && isNearXZ(selfPos, targetPos, 300.0f) != 0) {
            float yaw = atan2f(selfPos[0] - targetPos[0], selfPos[2] - targetPos[2]);
            targetRot[1] = g_magSystem.m_scene.m_actor[g_gamMan.m_dog->m_chrID].getCurRotY();
            float diff = yaw - targetRot[1];
            if (ABS_F(wrap_angle(diff)) < 3.14159265358979323846 / 4.0) {
                self->m_stareDelay = utlRandRange(0, 0x14);
                self->m_stareCooldown = utlRandRange(0x3C, 0x78);
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int emyIsPcState1(EmyMain *self)
{
    if (!(getPcState__9MagSystem(&g_magSystem) != 1) || !(func_001442D4() != 0)) {
        return 1;
    }
    return 0;
}

extern "C" int emyIsPcAimingAhead(EmyMain *self)
{
    float targetPos[4];
    float selfPos[4];
    int bit = ((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 1;

    if (bit == 1) {
        return 0;
    }
    MagSystem *sys = &g_magSystem;
    if ((unsigned int)(sys->getPcState() - 6) < 3U) {
        gamGetPcBodyPos(targetPos);
        emyGetPos(self, selfPos);
        float diff = atan2f(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]) -
                     sys->m_scene.m_actor[gamGetChrID(&g_gamMan, (unsigned int)self->m_id)].getCurRotY();
        if (ABS_F(wrap_angle(diff)) < 3.14159265358979323846 / 8.0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int emyIsPcState2(EmyMain *self)
{
    if (!(getPcState__9MagSystem(&g_magSystem) != 2) || !(func_001442D4() != 1)) {
        return 1;
    }
    return 0;
}

extern "C" int emyIsPcState7(EmyMain *self)
{
    float targetPos[4];
    float selfPos[4];
    int bit = ((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 1;

    if (bit == 1) {
        return 0;
    }
    MagSystem *sys = &g_magSystem;
    if (sys->getPcState() == 7) {
        emyGetPos(self, selfPos);
        gamGetPcBodyPos(targetPos);
        float diff = atan2f(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]) -
                     sys->m_scene.m_actor[gamGetChrID(&g_gamMan, (unsigned int)self->m_id)].getCurRotY();
        if (ABS_F(wrap_angle(diff)) > 0.0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int emyIsNearPc(EmyMain *self)
{
    struct {
        char pad0[16];
        float sp10;
    } stack;

    emyGetPos(self, (float *)&stack);
    gamGetPcBodyPos(&stack.sp10);
    return isNearXZ((const float *)&stack, &stack.sp10, 60.0f);
}

int EmyMain::isPlayerOrDogNear()
{
    int pcOid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;
    int nearPc = emyIsNearAhead(60.0f, 6.2831853f, 0, pcOid, (ACHRstat *)m_objStat);
    int nearDog = emyIsNearAhead(60.0f, 6.2831853f, 0, g_gamMan.m_dog->m_oid, (ACHRstat *)m_objStat);
    return (nearPc != 0) | (nearDog != 0);
}

int EmyMain::isHpBelowQuarter()
{
    float unusedPad[4];
    (void)unusedPad;

    return ((ACHRstat *)m_objStat)->m_lp < (unsigned int)((unsigned short)m_maxHp >> 2);
}

extern "C" int emyIsPcHeld(EmyMain *self)
{
    if (emyManHasGrabber(&g_emyManager, 0) && emyManHasGrabber(&g_emyManager, 0)) {
        return 1;
    }
    return 0;
}

int EmyMain::isHpBelowHalf()
{
    float unusedPad[4];
    (void)unusedPad;

    return ((ACHRstat *)m_objStat)->m_lp < (unsigned int)((unsigned short)m_maxHp >> 1);
}

extern "C" int emyIsPcState4(EmyMain *self)
{
    if (!(getPcState__9MagSystem(&g_magSystem) != 4) || !(func_001442D4() != 2)) {
        return 1;
    }
    return 0;
}

extern "C" void emySetFlags30(EmyMain *self, int flag)
{
    if (((unsigned int)(flag - 1) >= 2U) && (flag != 4)) {
        if (flag == 8) {
            goto set_flag;
        }
    } else {
set_flag:
        self->m_wasHit = 1;
    }
    self->m_flags30 |= flag;
}

extern "C" void emyMakeWeapon(EmyMain *self)
{
    unsigned short weaponUid;
    unsigned short chrKind;
    int weaponOid;

    achrGetValue((ACHRstat *)self->m_objStat, 0x66, &weaponUid);
    if (weaponUid == 0xA00) {
        weaponUid = 0;
        weaponOid = 0;
        achrSetValue((ACHRstat *)self->m_objStat, 0x66, &weaponUid);
        achrSetValue((ACHRstat *)self->m_objStat, 0x67, &weaponOid);
        return;
    }
    weaponOid = gamMakeOid(&g_gamMan, 2, 5U, -1);
    achrSetValue((ACHRstat *)self->m_objStat, 0x67, &weaponOid);
    if (weaponOid == 0) {
        weaponUid = 0;
        achrSetValue((ACHRstat *)self->m_objStat, 0x66, &weaponUid);
        return;
    }
    achrGetValue((ACHRstat *)self->m_objStat, 0x66, &weaponUid);
    unqGetValue(g_gamMan.getUnqMan(), weaponUid, 0xF, &chrKind);
    if (chrKind != 0xFFFF) {
        gamLoadChara(&g_gamMan, chrKind, weaponOid, weaponUid, 0, -1, 1);
    } else {
        gamMakeObject(&g_gamMan, -1, (unsigned int)weaponOid, weaponUid, 0, 0);
    }
    emyHoldItem(self->m_id, (unsigned int)weaponOid);
}

void EmyMain::setGroup(int theGroup)
{
    m_groupNo = theGroup;
    m_deadNo = 0;
    m_entryDelay = 0;
    m_entryStat = 0;
}

extern "C" void emySetActive(EmyMain *self, int active)
{
    self->m_active = active;
    if (active == 0) {
        achrPauseTasks((ACHRstat *)self->m_objStat, active, 1);
        self->pause(1);
        ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
        ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
    } else {
        self->pause(0);
        ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
        ((ACHRstat *)self->m_objStat)->m_flg &= ~0x2000;
    }
}

extern "C" int func_0016640C(EmyMain *self)
{
    int hpOut;

    achrSetValue((ACHRstat *)self->m_objStat, 0x1B, &hpOut);
    return hpOut;
}

extern "C" void emyRunCallback(EmyMain *self)
{
#ifdef TARGET_PC
    // The PC compiler's pointer to member function (guest_member_pointers_install).
    (self->**(void (EmyMain::**)())&self->m_callback)();
#else
    short idx = self->m_callback.m_index;
    long ent;
    int funcAddr;
    if (idx >= 0) {
        int vtblPtr = *(int *)((char *)self + (short)self->m_callback.m_pfn);
        vtblPtr += idx * 8;
        ent = *((long *)vtblPtr - 1);
        funcAddr = (int)(ent >> 32);
    } else {
        funcAddr = self->m_callback.m_pfn;
    }
    short base = self->m_callback.m_delta;
    int off = (idx >= 0) ? (short)ent + base : base;
    ((void (*)(char *))funcAddr)((char *)self + off);
#endif
}

void EmyMain::setThinkEnable(int theOn)
{
    m_thinkEnable = theOn;
}

void EmyMain::pause(int theOn)
{
    achrPauseTasks((ACHRstat *)m_objStat, theOn, 0);
    if (theOn == 1) {
        m_moveTask->suspend();
        return m_turnTask->suspend();
    }
    m_moveTask->resume();
    m_turnTask->resume();
}

extern "C" void emyDropWeapon(EmyMain *self)
{
    emyOutDropWeapon(self->m_curOut);
}

extern "C" void emyTickFlag400(EmyMain *self)
{
    int remFrames = self->m_flag400Timer - 1;
    self->m_flag400Timer = remFrames;
    if (remFrames <= 0) {
        self->m_flag400Timer = 0;
        ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
    }
}

int EmyMain::selectByVariant(int *tbl)
{
    unsigned char idx = m_variant;

    if (idx == 2) {
        int pickFirst = utlRandRange(0, 0x63) < 0x32;
        idx = !pickFirst;
    }
    return tbl[idx];
}

extern "C" int emyGetSoundNo(EmyMain *self, int sndIdx)
{
    int over = !isEmyMotionId(sndIdx);
    if (over) {
        return s_emyNonMotionSounds[sndIdx];
    }

    int seId = 0;
    int type = ((EmyMainVCall *)self)->getType();

    switch (sndIdx) {
    case 0:
        seId = 0x0C000368;
        break;
    case 1:
        seId = 0x0C000369;
        break;
    case 2:
        seId = 0x0C000376;
        break;
    case 5:
        seId = 0x0C00037C;
        break;
    case 12:
        switch (type) {
        case 0:
            seId = 0x0C00037B;
            break;
        case 1:
            seId = s_emySoundMotionTwelveTypeOne[self->m_variant];
            break;
        case 2:
            seId = self->selectByVariant(s_emySoundMotionTwelveTypeTwo);
            break;
        case 3:
            seId = s_emySoundMotionTwelveTypeThree[self->m_variant];
            break;
        case 4:
            seId = s_emySoundMotionTwelveTypeFour[self->m_variant];
            break;
        case 5:
            seId = 0x0C0204BF;
            break;
        }
        break;
    case 6:
        seId = self->selectByVariant(s_emySoundMotionSix);
        break;
    case 7:
        seId = self->selectByVariant(s_emySoundMotionSeven);
        break;
    case 9:
        switch (type) {
        case 0:
            seId = self->selectByVariant(s_emySoundMotionNineTypeZero);
            break;
        case 1:
            seId = 0x0C000394;
            break;
        case 2:
            seId = self->selectByVariant(s_emySoundMotionNineTypeTwo);
            break;
        case 4:
            seId = 0x0C010467;
            break;
        case 5:
            seId = 0x0C01046E;
            break;
        case 3:
            seId = 0x0C0204C4;
            break;
        }
        break;
    case 10:
        seId = self->selectByVariant(s_emySoundMotionTen);
        break;
    case 11:
        switch (type) {
        case 0:
            seId = self->selectByVariant(s_emySoundMotionElevenTypeZero);
            break;
        case 1:
            seId = 0x0C000398;
            break;
        case 2:
            seId = self->selectByVariant(s_emySoundMotionElevenTypeTwo);
            break;
        case 4:
            seId = 0x0C01046A;
            break;
        case 5:
            seId = 0x0C010471;
            break;
        case 3:
            seId = 0x0C0204C8;
            break;
        }
        break;
    case 13:
        switch (type) {
        case 0:
            seId = self->selectByVariant(s_emySoundMotionThirteenTypeZero);
            break;
        case 1:
            seId = 0x0C000395;
            break;
        case 2:
            seId = self->selectByVariant(s_emySoundMotionThirteenTypeTwo);
            break;
        case 4:
            seId = 0x0C010468;
            break;
        case 5:
            seId = 0x0C01046F;
            break;
        case 3:
            seId = 0x0C0204C5;
            break;
        }
        break;
    case 8:
        switch (type) {
        case 0:
            seId = self->selectByVariant(s_emySoundMotionEightTypeZero);
            break;
        case 1:
            seId = 0x0C000393;
            break;
        case 2:
            seId = self->selectByVariant(s_emySoundMotionEightTypeTwo);
            break;
        case 3:
            seId = 0x0C0204C2;
            break;
        }
        break;
    case 14:
        switch (type) {
        case 0:
            seId = self->selectByVariant(s_emySoundMotionFourteenTypeZero);
            break;
        case 1:
            seId = 0x0C000396;
            break;
        case 2:
            seId = self->selectByVariant(s_emySoundMotionFourteenTypeTwo);
            break;
        case 3:
            seId = 0x0C0204C6;
            break;
        }
        break;
    }

    return seId;
}

extern "C" void *emyGetMoveParam(EmyMain *self)
{
    unsigned short idx;

    unqGetValue((GamUnqMan *)g_gamMan.m_unq, gamGetUid(&g_gamMan, self->m_id), 0x20, &idx);
    return &s_emyMoveParams[idx];
}

int EmyMain::isFlag30Bit0()
{
    if (m_flags30 & 1) {
        return 1;
    }
    return 0;
}

// No return value: the int return type keeps the game's epilogue order.
extern "C" int __6EmyOutiPvP7EmyMain(EmyOut *self, int theId, void *theObjStat, EmyMain *theOwner)
{
    self->m_id = theId;
    self->m_objStat = (int)theObjStat;
    self->m_owner = theOwner;
    self->m_voiceHandle = -1;
    self->m_vtbl = &_vt$6EmyOut;
    self->m_poseQueued = 0;
    self->m_unk20 = 0;
    self->m_voiceWait = utlRandRange(8, 0x18);
#ifdef AVOID_UB
    return (int)self;               // as every g++ 2.96 constructor
#endif
}

EmyOut::~EmyOut()
{
    m_vtbl = &_vt$6EmyOut;
    emyOutReset(this);
}

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16A8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionTwelveTypeOne);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionTwelveTypeTwo);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionTwelveTypeThree);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionTwelveTypeFour);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionSix);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionSeven);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionNineTypeZero);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionNineTypeTwo);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionTen);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionElevenTypeZero);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emyNonMotionSounds);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionElevenTypeTwo);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionThirteenTypeZero);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionThirteenTypeTwo);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionEightTypeZero);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionEightTypeTwo);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionFourteenTypeZero);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emySoundMotionFourteenTypeTwo);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", s_emyMoveParams);
