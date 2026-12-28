#include "include_asm.h"
#include "unk/TskEnemyTurn.h"
#include "unk/NorMain.h"
#include "unk/NorOutAttack.h"
#include "dog/dogactor.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
#include "unk/TskEnemyMoveClass.h"
#include "unk/00166AD0.h"
#include "mag/magscenewin.h"
#include "game/gamsnd.h"
#include "game/gamflags.h"
#include "unk/WrdSrv.h"
#include "unk/MagLifeWindowDebug.h"
extern const int D_002EFA60[];
extern int *D_00298DD8[];

extern MagScene D_006FBD80;

extern "C" int utlRandRange(int, int);
extern "C" int utlRandHigh(int, int, int);
extern "C" float utlRandFloat(float, float);
extern "C" float getCurRotY__8DogActor(void *);
extern "C" int getPcState__9MagSystem(void *);
extern "C" int getBwnState__9MagSystem(void *);
extern "C" int bwnIsBiting(int);
extern "C" void norAtkPick(NorOutAttack *);
extern "C" void norAtkPickSlash(NorOutAttack *);
extern "C" int norSlashStep(NorOutAttack *);
// norThrownOff compiles as in the game only with emyOutGetPos declared
// to return int (one load-delay nop more); emy/emy.h has it as defined, void.

extern "C" int norThrownOff(NorOutAttack *);
extern "C" int norWalkToBite(NorOutAttack *);
extern "C" void norHoldLetGo(NorOutAttack *);
extern "C" int norHold(NorOutAttack *);
extern "C" void norHoldStart(NorOutAttack *);
extern "C" void norHoldTick(NorOutAttack *);
extern "C" void norBite(NorOutAttack *);
extern "C" void norHoldNext(NorOutAttack *);
extern "C" void norHoldFallEnd(NorOutAttack *);
extern "C" void norHoldEnd(NorOutAttack *);
extern "C" void norStruggle(NorOutAttack *);
extern "C" void norHoldFollowPc(NorOutAttack *);
extern "C" int func_001536CC(void);
extern "C" float emyOutGetTargetAngle(EmyOut *);
extern "C" float gamGetGroundYAt(GamMan *, float *);

static inline void NorInc(int *p) { (*p)++; }

static inline unsigned int NorInRange(int n, int lo, int hi)
{
    if (n < lo) return 0;
    if (n > hi) return 0;
    return 1;
}

static inline int NorAnimDone(GamMan *world, EmyOut *obj)
{
    int r = gamIsMotionDone(world, (unsigned int)obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

static inline void NorHitSlash(NorOutAttack *self, unsigned int target)
{
    if (emyWeaponHitsXZ((unsigned int)self->m_id, 4, target, 55.0f) != 0) {
        self->m_hitPc = 1;
        emyOutPlaySound(self, 0x51);
        damageHit(0xBU, self->m_id, 0, 0, 0x23, target, 0);
    }
}

static inline void NorHitBite(NorOutAttack *self, unsigned int target)
{
    if (emyWeaponHitsXZ((unsigned int)self->m_id, 2, target, 20.0f) != 0) {
        NorMain *owner = (NorMain *)self->m_owner;
        NorInc(&owner->m_hitCount);
        emyOutPlaySound(self, 0x50);
        self->m_hitPc = 1;
        damageHit(0xBU, self->m_id, 0, 0, 0x21, target, 0);
    }
}

extern "C" int norNextBlow(NorMain *self)
{
    if (++self->m_comboStep == D_002EFA60[self->m_comboPhase]) {
        int r = utlRandRange(0, 0x63);
        if (r < 0x1E) {
            self->m_comboPhase = 0;
        } else if (r < 0x3C) {
            self->m_comboPhase = 1;
        } else if (r < 0x5A) {
            self->m_comboPhase = 2;
        } else {
            self->m_comboPhase = 3;
        }
        self->m_comboStep = 0;
    }
    return D_00298DD8[self->m_comboPhase][self->m_comboStep];
}

void NorOutAttack::enter()
{
    NorOutAttack *self = this;
    emyPickTarget(self, 0x64);
    self->m_owner->m_hitPose = 0;
    norAtkPick(self);
}

int NorOutAttack::exec()
{
    NorOutAttack *self = this;
    int mode;
    int ret;
    int res;

    mode = self->m_mode;
    ret = -1;
    switch (mode) {
        case 0:
            res = norWalkToBite(self);
block_11:
            ret = res;
            break;
        case 1:
            res = norHold(self);
            goto block_11;
        case 2:
            res = norSlashStep(self);
            goto block_11;
        case 3:
            res = norThrownOff(self);
            goto block_11;
    }
    return ret;
}

void NorOutAttack::exit()
{
    NorOutAttack *self = this;
    emyOutReset(this);
    D_007B205C->m_unk650 = 0;
    gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
    gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x40);
    gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
    gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
    self->m_owner->setThinkEnable(1);
    gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
}

extern "C" void norAtkPick(NorOutAttack *self)
{
    float dist;
    self->m_walkTimer = 0;
    self->m_frame = 0;
    self->m_struggleCnt = 0;
    if (((NorMain *)self->m_owner)->m_canAnger == 0) {
        int mode = norNextBlow((NorMain *)self->m_owner);
        self->m_mode = mode;
        switch (mode) {
        case 0: {
            dist = 88.5f;
            int tmp = utlRandHigh(0xA, 0x96, 3);
            self->m_step = 0;
            self->m_walkLimit = tmp;
            break;
        }
        case 1:
            self->m_step = 0;
            dist = 155.999985f;
            break;
        case 2:
            self->m_hitPc = 0;
            self->m_hitDog = 0;
            self->m_frame = 0;
            dist = 386.0f;
            self->m_step = 0;
            break;
        case 3:
            self->m_recoverCnt = 0;
            emyOutTurnTo(self, 0, 0.39269906282424927f);
            self->m_step = 0;
            return self->m_owner->setThinkEnable(0);
        }
    } else {
        int r = utlRandRange(0, 0x63);
        if (((NorMain *)self->m_owner)->m_isAngry == 0) {
            r = 0;
        }
        if (r < 0x32) {
            self->m_mode = 0;
            int tmp = utlRandHigh(0xA, 0x96, 3);
            self->m_step = 0;
            dist = 88.5f;
            self->m_walkLimit = tmp;
        } else {
            self->m_step = 0;
            self->m_mode = 1;
            dist = 155.999985f;
        }
    }
    emyOutMoveTo(self, self->m_targetOid, dist);
}

extern "C" void norAtkPickSlash(NorOutAttack *self)
{
    int rnd;

    self->m_walkTimer = 0;
    self->m_frame = 0;
    self->m_struggleCnt = 0;
    self->m_mode = 0;
    rnd = utlRandHigh(0xA, 0x96, 3);
    self->m_step = 0;
    self->m_walkLimit = rnd;
    emyOutMoveTo(self, self->m_targetOid, 88.5f);
}

extern "C" int norSlashStep(NorOutAttack *self)
{
    float inRange1;
    float inRange2;
    int arrived;
    int state;
    int frame;
    int ret;
    register unsigned int targetPc PS2_REG("$6");
    unsigned int targetDog;

    state = self->m_step;
    ret = -1;
    switch (state) {
        case 0:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                arrived = self->m_moveResult;
                if (arrived == 1) {
                    gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x20000000);
                    gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x40);
                    gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
                    gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
                    gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
                    emyOutPlaySound(self, 0x54);
                    emyOutPlaySound(self, 0x62);
                    emyPlayMotion(self, 0x2B, 0);
                    self->m_step = arrived;
                } else {
                    return 9;
                }
            }
            break;
        case 1:
            frame = self->m_frame + 1;
            self->m_frame = frame;
            inRange1 = (float)NorInRange(frame, 15, 55);
            if (inRange1 != 0.0f) {
                self->m_owner->setThinkEnable(0);
                gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            } else {
                self->m_owner->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            }
            inRange2 = (float)NorInRange(self->m_frame, 20, 50);
            if (inRange2 != 0.0f) {
                if ((self->m_hitPc == 0) && (getPcState__9MagSystem(&D_006E9840) != 9)) {
                    targetPc = 0;
                    if (D_007A3350 != 0) {
                        targetPc = D_007A3350->m_oid;
                    }
                    NorHitSlash(self, targetPc);
                }
                if (self->m_hitDog == 0) {
                    if ((getBwnState__9MagSystem(&D_006E9840) != 0xA) && (getBwnState__9MagSystem(&D_006E9840) != 0xD)) {
                        targetDog = 0;
                        if (D_007A3354 != 0) {
                            targetDog = D_007A3354->m_oid;
                        }
                        if (emyWeaponHitsXZ((unsigned int)self->m_id, 4, targetDog, 55.0f) != 0) {
                            self->m_hitDog = 1;
                            emyOutPlaySound(self, 0x51);
                            damageHit(0xBU, self->m_id, 0, 0, 0x23, targetDog, 0);
                        }
                    }
                }
            }
            if (NorAnimDone(&D_007812C0, self)) {
                ret = 8;
                self->m_owner->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
                gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x40);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
            }
            break;
        default:
            break;
    }
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFA50);

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFA60);

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFA70);

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFA98);

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFAB8);

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFAD8);

extern "C" int norAtkReaches(NorOutAttack *self, unsigned int target)
{
    float pos1[4];
    float pos2[4];
    float mat[4][4];

    const char *name1 = "Bip01 Spine1";
    int idx1 = gamGetChrID(&D_007812C0, target);
    DogActor *targetActor = D_006FBD80.getActor(idx1);
    targetActor->vfunc17(mat, targetActor->getNodeIndexByName(name1));
    float *p2 = pos2;
    pos1[0] = mat[3][0];
    pos1[1] = mat[3][1];
    pos1[2] = mat[3][2];

    const char *name2 = "p_hit";
    int idx2 = gamGetChrID(&D_007812C0, (unsigned int)self->m_id);
    DogActor *selfActor = D_006FBD80.getActor(idx2);
    selfActor->vfunc17(mat, selfActor->getNodeIndexByName(name2));
    p2[0] = mat[3][0];
    p2[1] = mat[3][1];
    p2[2] = mat[3][2];

    return isNearXZ(p2, pos1, 55.0f) != 0;
}

extern "C" int norThrownOff(NorOutAttack *self)
{
    float pos[4];

    self->m_owner->setThinkEnable(0);
    gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
    switch (self->m_step) {
    case 0:
        if (self->m_turnResult != 0) {
            int off = 0x18E00;
            self->m_owner->m_turnTask->m_active = 0;
            emyOutGetPos(self, pos);
            gamSndPlayStreamAt((GamSndMan *)((int)&D_007812C0 + off), 0x3B8, 1, (EffVec4 *)pos, 0, 0);
            emyPlayMotion(self, 0x12, 0);
            D_007B205C->m_unk650 = 1;
            self->m_step = 1;
        }
        break;
    case 1:
        if (NorAnimDone(&D_007812C0, self)) {
            emyPlayMotion(self, 0x13, 0x100);
            self->m_recoverCnt = utlRandRange(0x2D, 0x3C);
            self->m_step = 2;
        }
        break;
    case 2:
        if (--self->m_recoverCnt <= 0) {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            self->m_owner->setThinkEnable(1);
            ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
            self->m_owner->m_flag400Timer = 6;
            D_007B205C->m_unk650 = 0;
            norAtkPick(self);
        }
        break;
    }
    return -1;
}

extern "C" int norWalkToBite(NorOutAttack *self)
{
    float inRange;
    int arrived;
    unsigned int frame1;
    unsigned int frame3;
    register unsigned int targetPc PS2_REG("$6");
    unsigned int targetDog;
    EmyMain *owner1;
    EmyMain *owner3;
    NorMain *norOwner;

    switch (self->m_step) {
        case 0:
            arrived = self->m_moveResult;
            if (arrived == 2) {
                self->m_owner->m_moveTask->stop();
                return 9;
            }
            if ((arrived == 1) || ((unsigned int)self->m_walkTimer >= (unsigned int)self->m_walkLimit)) {
                self->m_owner->m_moveTask->stop();
                emyOutPlaySound(self, 0x53);
                emyOutPlaySound(self, 0x63);
                self->m_hitDog = 0;
                self->m_hitPc = 0;
                emyPlayMotion(self, 0x1C, 0);
                self->m_frame = 0;
                self->m_step = 1;
            }
            break;
        case 1:
            owner1 = self->m_owner;
            frame1 = (unsigned int)self->m_frame + 1;
            self->m_frame = (int)frame1;
            if (frame1 >= 0xFU) {
                owner1->setThinkEnable(0);
                gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            } else {
                owner1->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            }
            inRange = (float)NorInRange(self->m_frame, 19, 25);
            if (inRange != 0.0f) {
                if ((self->m_hitPc == 0) && (getPcState__9MagSystem(&D_006E9840) != 9)) {
                    targetPc = 0;
                    if (D_007A3350 != 0) {
                        targetPc = D_007A3350->m_oid;
                    }
                    NorHitBite(self, targetPc);
                }
                norOwner = (NorMain *)self->m_owner;
                if (((norOwner->m_canAnger == 0) || (norOwner->m_isAngry != 0)) && (self->m_hitDog == 0) && (getBwnState__9MagSystem(&D_006E9840) != 0xA) && (getBwnState__9MagSystem(&D_006E9840) != 0xD)) {
                    targetDog = 0;
                    if (D_007A3354 != 0) {
                        targetDog = D_007A3354->m_oid;
                    }
                    if (emyWeaponHitsXZ((unsigned int)self->m_id, 2, targetDog, 20.0f) != 0) {
                        emyOutPlaySound(self, 0x50);
                        self->m_hitDog = 1;
                        damageHit(0xBU, self->m_id, 0, 0, 0x21, targetDog, 0);
                    }
                }
            }
            if (self->m_frame == 0x19) {
                self->m_step = 3;
            }
            break;
        case 3:
            owner3 = self->m_owner;
            frame3 = (unsigned int)self->m_frame + 1;
            self->m_frame = (int)frame3;
            if (frame3 < 0x1EU) {
                owner3->setThinkEnable(0);
                gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            } else {
                owner3->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            }
            if (NorAnimDone(&D_007812C0, self)) {
                self->m_owner->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
                self->m_frame = 0;
                norAtkPick(self);
            }
            break;
    }
    return -1;
}

extern "C" void norHoldLetGo(NorOutAttack *self)
{
    int off = offsetof(MagSystem, m_scene);
    self->stopVoice();
    self->m_owner->m_hitPose = 0;
    if (self->m_grabSide == 0) {
        scenePcMessage((MagScene *)((int)&D_006E9840 + off), 6, 0);
    } else {
        scenePcMessage((MagScene *)((int)&D_006E9840 + off), 9, 0);
    }
    emyOutPlaySound(self, 0x5B);
    if (((NorMain *)self->m_owner)->m_canAnger == 0) {
        emyOutPlaySound(self, 0x65);
    } else {
        emyOutPlaySound(self, 0x64);
    }
    emyPlayMotion(self, 0x23, 0);
    self->m_step = 6;
    self->m_owner->setThinkEnable(1);
}

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFB28);

extern "C" void norGrab(NorOutAttack *);
extern "C" int norHold(NorOutAttack *self)
{
    struct {
        char pad0[16];
        int sp10;
        int sp14;
        char pad18[8];
    } stack;
    register int minusOne PS2_REG("$16") = -1;
    unsigned int arrived;
    unsigned int st;

    st = (unsigned int)self->m_step;
    if (st == 3 || st == 8) {
        if (bwnIsBiting(self->m_id) != minusOne) {
            bwnUnbite(1);
            norHoldLetGo(self);
            return -1;
        }
    }
    switch ((unsigned int)self->m_step) {
        case 0:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                unsigned int arrived_2 = (unsigned int)self->m_moveResult;
                if (arrived_2 == 1) {
                    emyOutGetPosAhead(self, (float *)&stack, 63.0f);
                    char * tmp = (char *)&D_006FBD80;
                    sctMapFindCells((SctMap *)(tmp + 0x8542C), (float *)&stack, (SctCell **)&stack.sp10, 0, 40.0f, 0.0f);
                    if (!stack.sp14) {
                        norAtkPickSlash(self);
                    } else {
                        emyOutPlaySound(self, 0x54);
                        emyOutPlaySound(self, 0x61);
                        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x40);
                        gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
                        gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
                        emyPlayMotion(self, 0x21, 0);
                        self->m_frame = 0;
                        self->m_step = (int)arrived_2;
                    }
                }
                else
                {
                    return 9;
                }
            }
            return -1;
        case 1:
            norGrab(self);
            return -1;
        case 2:
            norHoldStart(self);
            return -1;
        case 3:
            norHoldTick(self);
            return -1;
        case 8:
            norStruggle(self);
            return -1;
        case 4:
            norBite(self);
            return -1;
        case 5:
            norHoldNext(self);
            return -1;
        case 6:
            norHoldFallEnd(self);
            return -1;
        case 7:
            norHoldEnd(self);
            return -1;
    }
    return -1;
}

extern "C" void norGrab(NorOutAttack *self)
{
    self->m_frame++;
    if ((unsigned int)self->m_frame >= 11U) {
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
    } else {
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
    }

    if (NorAnimDone(&D_007812C0, self) == 0) {
        if ((float)NorInRange(self->m_frame, 0x15, 0x19) == 0.0f) {
            return;
        }
        if (emyIsNearAhead(80.0f, 0.7853981633974483f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) == 0) {
            return;
        }
        MagScene *scene = (MagScene *)(D_006E9840.getScene());
        if ((bool)scenePcMessage(scene, 0x16, 0)) {
            return;
        }
        if (D_007812C0.chkSysFlg(0x2000)) {
            return;
        }
        if (!D_007812C0.chkSysFlg(4)) {
            return;
        }
        {
            int anim;
            self->m_owner->setThinkEnable(0);
            gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x40);
            gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
            gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
            self->m_holdYaw = scene->m_actor[gamGetChrID(&D_007812C0, (unsigned int)self->m_id)].getCurRotY();
            gamGetChrID(&D_007812C0, (unsigned int)self->m_targetOid);
            int side = ((double)emyOutGetTargetAngle(self) < 1.57079632679489661923) ^ 1;
            self->m_grabSide = side;
            ((NorMain *)self->m_owner)->m_grabSide = side;
            if (self->m_grabSide == 0) {
                self->m_owner->m_hitPose = 3;
                scenePcMessage(scene, 2, 0);
                anim = 0x28;
                emyOutGetPosAhead(self, self->m_unk68, 60.0f);
                float yaw = (float)((double)self->m_holdYaw - 3.14159265358979323846);
                if ((double)yaw < -3.14159265358979323846) yaw = (float)((double)yaw + 6.28318530717958647692);
                if ((double)yaw > 3.14159265358979323846) yaw = (float)((double)yaw - 6.28318530717958647692);
                self->m_holdYaw = yaw;
            } else {
                self->m_owner->m_hitPose = 4;
                scenePcMessage(scene, 7, 0);
                anim = 0x29;
                emyOutGetPosAhead(self, self->m_unk68, 60.0f);
            }
            emyPlayMotion(self, anim, 0);
            self->m_struggleCnt = 0;
            self->m_frame = 0;
            self->m_step = 2;
        }
    } else {
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
        gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x40);
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
        norAtkPick(self);
    }
}

extern "C" void norHoldStart(NorOutAttack *self)
{
    if (!NorAnimDone(&D_007812C0, self)) {
        return norHoldFollowPc(self);
    }
    emyPlayMotion(self, (self->m_grabSide == 0) ? 0x24 : 0x25, 0x100);
    self->m_step = 3;
    self->m_biteDelay = utlRandRange(5, 0x12);
}

extern "C" void norHoldTick(NorOutAttack *self)
{
    norHoldFollowPc(self);
    emyTickVoice(self, 0xC, 0x1E, 0x58);
    if (--self->m_biteDelay <= 0) {
        self->m_biteCount = utlRandRange(1, 3);
        emyPlayMotion(self, 0x1D, 0);
        self->m_step = 4;
    } else if (getPcState__9MagSystem(&D_006E9840) == 3) {
        emyPlayMotion(self, (self->m_grabSide == 0) ? 0x26 : 0x27, 0x100);
        self->m_step = 8;
    }
}

extern "C" void norBite(NorOutAttack *self)
{
    emyTickVoice(self, 0xC, 0x1E, 0x58);
    if (++self->m_frame == 3) {
        NorInc(&((NorMain *)self->m_owner)->m_hitCount);
        damageHit(0xBU, self->m_id, 0, 0, 0x22, (unsigned int)self->m_targetOid, 0);
        self->m_frame = 0;
        if (--self->m_biteCount == 0) {
            self->m_step = 2;
        } else {
            self->m_step = 5;
        }
    }
}

extern "C" void norHoldNext(NorOutAttack *self)
{
    emyTickVoice(self, 0xC, 0x1E, 0x58);
    if (NorAnimDone(&D_007812C0, self)) {
        if (getPcState__9MagSystem(&D_006E9840) == 3) {
            emyPlayMotion(self, (self->m_grabSide == 0) ? 0x26 : 0x27, 0x100);
            self->m_step = 8;
        } else {
            emyPlayMotion(self, 0x1D, 0);
            self->m_step = 4;
        }
    }
}

extern "C" void norHoldFallEnd(NorOutAttack *self)
{
    if (NorAnimDone(&D_007812C0, self)) {
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
        gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x40);
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
        gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
        norAtkPick(self);
    }
}

extern "C" void norHoldEnd(NorOutAttack *self)
{
    if (NorAnimDone(&D_007812C0, self)) {
        norAtkPick(self);
    }
}

extern "C" void norStruggle(NorOutAttack *self)
{
    emyTickVoice(self, 0xC, 0x1E, 0x58);
    if (getPcState__9MagSystem(&D_006E9840) == 3) {
        if (++self->m_struggleCnt >= 0x51) {
            return norHoldLetGo(self);
        }
    } else {
        emyPlayMotion(self, (self->m_grabSide == 0) ? 0x24 : 0x25, 0x100);
        self->m_step = 3;
        self->m_biteDelay = utlRandRange(5, 0x12);
    }
}

extern "C" void func_00152F34(void)
{
}

extern "C" void norHoldFollowPc(NorOutAttack *self)
{
    struct {
        float vec[4];
        int sp10;
        int sp14;
    } stack;
    int base;
    int s1;

    emyOutGetPos(self, stack.vec);
    stack.vec[3] = self->m_holdYaw;
    base = (int)&D_006E9840;
    s1 = (int)&((MagSystem *)base)->m_scene;
    if (scenePcMessage((MagScene *)s1, 0x15, (int)stack.vec) == 0) {
        emyOutGetPosAhead(self, stack.vec, -30.0f);
        if (scenePcMessage((MagScene *)s1, 0x15, (int)stack.vec) == 0) {
            emyOutGetTargetPos(self, stack.vec);
            sctMapFindCells((SctMap *)(base + 0x9796C), stack.vec, (SctCell **)&stack.sp10, 0, 40.0f, 0.0f);
            if (stack.sp14 != 0) {
                objSetPos((ObjStat *)self->m_objStat, stack.vec);
            }
        } else {
            objSetPos((ObjStat *)self->m_objStat, stack.vec);
        }
    }
}

void NorOutBitten::enter()
{
    NorOutBitten *self = this;
    self->m_step = 0;
    emyPlayMotion(self, 0x17, 0x100);
    self->m_unk44 = 0;
    self->m_hitPc = 0;
}

int NorOutBitten::exec()
{
    NorOutBitten *self = this;
    float inRange;
    int frame;
    int ret = -1;
    unsigned int targetPc;

    if (bwnIsBiting(self->m_id) == -1 && self->m_step == 0) {
        bwnUnbite(1);
        return 8;
    }
    switch (self->m_step) {
        case 0:
            emyTickVoice(self, 0xA, 0x19, 0x52);
            if (norTickHoldTimer((NorMain *)self->m_owner) == 0) {
                self->stopVoice();
                self->m_owner->setThinkEnable(0);
                gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
                emyPlayMotion(self, 0x18, 0);
                self->m_frame = 0;
                self->m_unbiteFrame = 0;
                emyOutPlaySound(self, 0x56);
                emyOutPlaySound(self, 0x63);
                self->m_owner->setThinkEnable(0);
                gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
                self->m_step = 1;
            }
            goto done;
        case 1:
            frame = self->m_frame + 1;
            self->m_frame = frame;
            if (frame < 0x30) {
                self->m_owner->setThinkEnable(0);
                gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            } else {
                self->m_owner->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            }
            inRange = (float)NorInRange(self->m_frame, 0x1D, 0x2B);
            if ((inRange != 0.0f) && (self->m_hitPc == 0) && (getPcState__9MagSystem(&D_006E9840) != 9)) {
                targetPc = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 3, targetPc, 40.0f) != 0) {
                    self->m_hitPc = 1;
                    emyOutPlaySound(self, 0x51);
                    damageHit(0xBU, self->m_id, 0, 0, 0x24, targetPc, 0);
                }
            }
            if (++self->m_unbiteFrame == 0x17) {
                damageHit(0xBU, self->m_id, 0, 0, 0x25, D_007A3354->m_oid, 0);
                bwnUnbite(0);
            }
            if (NorAnimDone(&D_007812C0, self)) {
                ret = 8;
                self->m_owner->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            }
            goto done;
        default:
done:
            return ret;
    }
}

void NorOutBitten::exit()
{
    emyOutReset(this);
}

void NorOutWalk::enter()
{
    NorOutWalk *self = this;
    int timer;

    self->m_unk3A = func_001536CC();
    timer = utlRandRange(0x3E8, 0x7D0);
    self->m_step = 0;
    self->m_unk44 = timer;
}

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFB90);

int NorOutWalk::exec()
{
    NorOutWalk *self = this;
    struct {
        int flags[3];
        int pad;
        float target[4];
        float origin[4];
    } stack;
    float *dst;
    float *src;
    float val;
    int rnd;
    int timer;
    int animDone;
    int waitTimer;
    int count;
    register int tries PS2_REG("$18");
    unsigned int state;
    unsigned int stepCount;

    state = (unsigned int)self->m_step;
    self->m_unk44 = self->m_unk44 - 1;
    switch (state) {
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
walk_success:
            emyOutMoveToPos(self, &stack.target[0], 0.0f);
            self->m_step = 1;
            goto walk_after;

        case 0:
            stack.flags[2] = 0;
            tries = 0;
            stack.flags[1] = 0;
            stack.flags[0] = 0;
            emyOutGetPos(self, &stack.origin[0]);
            rnd = utlRandRange(0, 0x59);
            do {
                dst = &stack.target[0];
                count = 3;
                src = &stack.origin[0];
                do {
                    val = *src;
                    src++;
                    count -= 1;
                    *dst = val;
                    dst++;
                } while (count != -1);
                if (stack.flags[0] == 0) {
                    if (rnd >= 0x1E) {
                        goto block_11;
                    }
                    stack.target[0] += utlRandFloat(-120.0f, -80.0f);
                    stack.target[2] += utlRandFloat(80.0f, 120.0f);
                    stack.flags[0] = 1;
                } else {
block_11:
                    if ((stack.flags[1] == 0) && (rnd < 0x3C)) {
                        stack.target[0] += utlRandFloat(-20.0f, 20.0f);
                        stack.target[2] += utlRandFloat(120.0f, 160.0f);
                        stack.flags[1] = 1;
                    } else {
                        stack.target[0] += utlRandFloat(-20.0f, 20.0f);
                        stack.target[2] += utlRandFloat(120.0f, 160.0f);
                        stack.flags[2] = 1;
                    }
                }
                stack.target[1] += gamGetGroundYAt(&D_007812C0, &stack.origin[0]);
                if (emyHasPath(&stack.origin[0], &stack.target[0]) == 0) {
                    tries += 1;
                } else {
                    goto walk_success;
                }
            } while (tries < 3);
walk_after:
            if (tries == 3) {
                if (self->m_idleWalks >= 2U) {
                    utlRandRange(0, 0x63);
                }
                emyPlayMotion(self, 0xC, 0);
                self->m_step = 4;
            }
            break;

        case 1:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                self->m_idleWalks = 0U;
                self->m_step = 0;
            }
            break;

        case 3:
            timer = self->m_waitTimer - 1;
            self->m_waitTimer = timer;
            if (timer < 0) {
                self->m_step = 0;
                self->m_idleWalks = self->m_idleWalks + 1;
            }
            break;

        case 4:
            animDone = gamIsMotionDone(&D_007812C0, (unsigned int)self->m_id);
            if (animDone != 0) {
                tries = animDone != 0;
                self->m_owner->m_actionDone = 1;
                if (tries) {
                    stepCount = self->m_idleWalks + 1;
                    self->m_idleWalks = stepCount;
                    if ((stepCount < 3U) && (utlRandRange(0, 0x63) < 0x32)) {
                        self->m_step = 0;
                    } else {
                        emyPlayStandMotion(self);
                        waitTimer = utlRandRange(0x14, 0x32);
                        self->m_waitTimer = waitTimer;
                        self->m_step = 3;
                    }
                }
            }
            break;
    }

    return -1;
}

extern "C" int func_001536CC(void)
{
    return 0;
}

extern "C" int func_001536D4(void)
{
    return 0;
}

void NorOutWalk::exit()
{
    emyOutReset(this);
}

void NorOutDead::enter()
{
    NorOutDead *self = this;
    ACHRstat *stat0;
    ACHRstat *stat1;

    stat0 = (ACHRstat *)self->m_objStat;
    stat0->m_flg |= 0x400;
    stat1 = (ACHRstat *)self->m_objStat;
    stat1->m_flg |= 0x2000;
    emyPlayMotion(self, 1, 0x100);
}

int NorOutDead::exec()
{
    return -1;
}

void NorOutDead::exit()
{
    emyOutReset(this);
}

void NorOutBrownEv::enter()
{
    NorOutBrownEv *self = this;
    emyPlayMotion(self, 1, 0);
    self->m_step = 0;
    D_007B205C->m_unk64C = 1;
}

int NorOutBrownEv::exec()
{
    NorOutBrownEv *self = this;
    if (NorAnimDone(&D_007812C0, self)) {
        D_007B205C->m_unk64C = 0;
        return 8;
    }
    return -1;
}

void NorOutCounter::enter()
{
    NorOutCounter *self = this;
    self->m_owner->m_hitPose = 0;
    emyOutPlaySound(self, 0x56);
    emyOutPlaySound(self, 0x63);
    emyPlayMotion(self, 0x2A, 0);
    self->m_frame = 0;
    self->m_hitDog = 0;
    self->m_hitPc = 0;
    self->m_step = 0;
    emyPickTarget(self, 0x64);
}

extern "C" int NorOutCounter__vfunc_03(NorOutCounter *self)
{
    int ret = -1;
    unsigned int targetPc;
    unsigned int targetDog;

    switch (self->m_step) {
        case 0:
            self->m_frame++;
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            if ((float)NorInRange(self->m_frame, 17, 38) != 0.0f) {
                if ((self->m_hitPc == 0) && (getPcState__9MagSystem(&D_006E9840) != 9)) {
                    register unsigned int pcOid PS2_REG("$6") = (D_007812C0.m_pc != 0) ? D_007812C0.m_pc->m_oid : 0;
                    targetPc = pcOid;
                    if (emyWeaponHits((unsigned int)self->m_id, 4, pcOid, 65.0f) != 0) {
                        NorInc(&((NorMain *)self->m_owner)->m_hitCount);
                        emyOutPlaySound(self, 0x50);
                        self->m_hitPc = 1;
                        damageHit(0xBU, self->m_id, 0, 0, 0x24, targetPc, 0);
                    }
                }
                NorMain *norOwner = (NorMain *)self->m_owner;
                if (((norOwner->m_canAnger == 0) || (norOwner->m_isAngry != 0)) && (self->m_hitDog == 0) && (getBwnState__9MagSystem(&D_006E9840) != 0xA) && (getBwnState__9MagSystem(&D_006E9840) != 0xD)) {
                    targetDog = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                    if (emyWeaponHits((unsigned int)self->m_id, 4, targetDog, 65.0f) != 0) {
                        emyOutPlaySound(self, 0x50);
                        self->m_hitDog = 1;
                        damageHit(0xBU, self->m_id, 0, 0, 0x24, targetDog, 0);
                    }
                }
            }
            if (self->m_frame == 0x26) {
                self->m_step = 2;
            }
            break;
        case 2:
            self->m_frame++;
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            if (NorAnimDone(&D_007812C0, self)) {
                ret = 8;
                self->m_owner->setThinkEnable(1);
                gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            }
            break;
    }
    return ret;
}

void NorOutCounter::exit()
{
    emyOutReset(this);
}

void NorOutCoax::enter()
{
    NorOutCoax *self = this;
    emyOutTurnTo(self, 0, 0.39269906282424927f);
    self->m_step = 0;
    self->m_owner->setThinkEnable(0);
}

int NorOutCoax::exec()
{
    NorOutCoax *self = this;
    self->m_owner->setThinkEnable(0);
    gamSetObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
    if (norCheckCoax((NorMain *)self->m_owner) == 0 && self->m_step != 2) {
        emyPlayMotion(self, 0x14, 0);
        self->m_step = 2;
    }
    switch (self->m_step) {
    case 0:
        if (self->m_turnResult != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            emyOutPlaySound(self, 0x59);
            emyPlayMotion(self, 0x12, 0);
            self->m_step = 1;
        }
        break;
    case 1:
        if (NorAnimDone(&D_007812C0, self)) {
            emyPlayMotion(self, 0x13, 0x100);
        }
        break;
    case 2:
        if (NorAnimDone(&D_007812C0, self)) {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&D_007812C0, (unsigned int)self->m_id, 0x400);
            self->m_owner->setThinkEnable(1);
            return 8;
        }
        break;
    }
    return -1;
}

void NorOutTest::enter()
{
    NorOutTest *self = this;
    self->m_step = 0;
    emyPlayMotion(self, 0x21, 0);
}

int NorOutTest::exec()
{
    NorOutTest *self = this;
    switch (self->m_step) {
    case 0:
        if (NorAnimDone(&D_007812C0, self)) {
            emyPlayMotion(self, 0x28, 0);
            self->m_step = 1;
        }
        break;
    case 1:
        if (NorAnimDone(&D_007812C0, self)) {
            emyPlayMotion(self, 0x28, 0);
            self->m_step = 2;
        }
        break;
    case 2:
        if (NorAnimDone(&D_007812C0, self)) {
            emyPlayMotion(self, 0x28, 0);
            self->m_step = 0;
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFBC8);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFBD8);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFBE8);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFBF8);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFC08);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFC18);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFC28);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFC38);
INCLUDE_RODATA("asm/nonmatchings/unk/NorOutAttack", D_002EFC48);
