#include "include_asm.h"
#include "unk/TskEnemyTurn.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "unk/DwfOutFort.h"
#include "unk/DwfMain.h"
#include "unk/EffMan.h"
#include "unk/00166AD0.h"
#include "unk/001D1BEC.h"
#include "sdk/math.h"
#include "mag/magsystem.h"
#include "mag/magscenewin.h"
#include "game/gamstat.h"
#include "snd/sndman.h"
struct EmyOut;
extern int s_dwfIrritateNextState[];
extern "C" float dwfIrritateGetRange(DwfOutIrritate *self);
extern "C" int dwfIrritatePickMove(DwfOutIrritate *self);



extern float s_dwfFortCheckDist[];
extern const int s_dwfFortGrabMotions[];
extern const int s_dwfFortGrabDurations[];
extern const int s_dwfFortNextState[];
extern const int s_dwfFortExitStates[];

extern "C" float emyOutGetTargetAngle(EmyOut *);
extern "C" void emyOutDropWeapon(EmyOut *);

extern "C" void DwfOutFort__vfunc_02(DwfOutFort *self)
{
    switch ((unsigned int)((EmyMainVCall *)self->m_owner)->getType()) {
    case 0:
        self->m_dwfType = 0;
        break;
    case 1:
        self->m_dwfType = 1;
        break;
    case 2:
        self->m_dwfType = 2;
        break;
    }
    self->m_grabTimer = 0;
    self->m_targetKind = 0;
    self->m_targetOid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;
    self->m_grabSide = ((double)emyOutGetTargetAngle(self) < 1.5707963267948966) ? 0 : 1;
    emyOutTurnTo(self, 0, 0.39269906282424927f);
    self->m_step = 0;
}

extern "C" int utlRandRange(int, int);
extern "C" int emyManHasGrabber(EmyManager *self, int idx);
extern "C" void emyManSetGrabber(EmyManager *self, int idx, int val);
extern "C" void emyManClearGrabber(EmyManager *self, int idx);
extern "C" void objSetRot(ObjStat *, float *);
extern "C" int dwfFortTryJump(DwfOutFort *self);

static inline int DwfFortAnimDone(GamMan *world, EmyOut *obj)
{
    int r = gamIsMotionDone(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

static inline bool DwfChkDamage(EmyOut *self, int flg)
{
    ACHRstat *stat = (ACHRstat *)self->m_objStat;
    return (stat->m_damageFlg[0] & flg) != 0;
}

int DwfOutFort::exec()
{
    DwfOutFort *self = this;
    int ret = -1;
    int actor = gamGetChrID(&g_gamMan, self->m_id);
    ACHRstat *stat = (ACHRstat *)self->m_objStat;
    if (DwfChkDamage(self, 8) && DwfChkDamage(self, 16)) {
        return s_dwfFortNextState[self->m_dwfType];
    }
    if (DwfChkDamage(self, 2) && DwfChkDamage(self, 4)) {
        return s_dwfFortNextState[self->m_dwfType];
    }
    switch (self->m_step) {
    case 0:
        if (dwfFortTryJump(self) != 0) {
            self->m_step = 1;
        } else if (self->m_turnResult != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            emyOutStandByLegs(self);
            self->m_step = 0xB;
        }
        break;
    case 1:
        self->m_jumpFrame++;
        if (DwfFortAnimDone(&g_gamMan, self) == 0) {
            if (self->m_jumpFrame >= 0x11 && self->m_jumpFrame <= 0x17) {
                if (emyIsNearAhead(s_dwfFortCheckDist[self->m_dwfType], 0.5235987901687622f, 0, self->m_targetOid, (ACHRstat *)self->m_objStat) == 0) {
                    break;
                }
                if (scenePcMessage(g_magSystem.getScene(), 0x16, 0) != 0) {
                    break;
                }
                if (g_gamMan.chkSysFlg(0x2000) || !g_gamMan.chkSysFlg(4)) {
                    break;
                }
                int target = gamGetChrID(&g_gamMan, self->m_targetOid);
                if ((double)emyOutGetTargetAngle(self) < 1.5707963267948966) {
                    self->m_grabSide = 0;
                    self->m_attachNode = g_magSystem.getScene()->m_actor[target].getNodeIndexByName("p_sp_f");
                } else {
                    self->m_grabSide = 1;
                    self->m_attachNode = g_magSystem.getScene()->m_actor[target].getNodeIndexByName("p_sp_b");
                }
                if (emyManHasGrabber(&g_emyManager, self->m_grabSide) != 0) {
                    break;
                }
                self->m_owner->setThinkEnable(0);
                gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
                gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
                gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
                emyManSetGrabber(&g_emyManager, self->m_grabSide, self->m_id);
                self->m_owner->m_hitPose = 1;
                float pos[4];
                float rot[4];
                pos[0] = pos[1] = pos[2] = pos[3] = 0.0f;
                rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
                objSetPos((ObjStat *)self->m_objStat, pos);
                objSetRot((ObjStat *)self->m_objStat, rot);
                g_magSystem.attachActor(actor, target, self->m_attachNode);
                scenePcMessage(g_magSystem.getScene(), 0, 0);
                emyOutPlayByKind(self, s_dwfFortGrabMotions[self->m_grabSide], 0x100);
                self->m_step = 3;
            }
        } else {
            gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x4000000);
            emyOutPlayByKind(self, 0x30, 0);
            self->m_step = 0xA;
        }
        break;
    case 3:
        if (utlRandRange(0, 0x63) < 4) {
            emyOutPlaySound(self, 5);
            damageHit(0xBU, self->m_id, 0, 0, 0xF, self->m_targetOid, 0);
            self->m_step = 4;
        }
        if (g_magSystem.getPcState() == 3 && ++self->m_grabTimer > s_dwfFortGrabDurations[self->m_dwfType]) {
            self->m_grabTimer = 0;
            scenePcMessage(g_magSystem.getScene(), 1, 0);
            g_magSystem.attachActor(actor, -1, 0);
            emyManClearGrabber(&g_emyManager, self->m_grabSide);
            self->m_owner->m_hitPose = 0;
            emyOutPutAtTarget(self, &self->m_attachNode, &self->m_grabSide);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x4000000);
            emyOutPlayByKind(self, self->m_grabSide == 0 ? 0x3B : 0x3A, 0);
            self->m_step = 5;
        }
        break;
    case 4:
        if (taskIsAlive(&g_gamTaskMan, stat->m_actionTaskID) == 0) {
            emyOutPlayByKind(self, s_dwfFortGrabMotions[self->m_grabSide], 0x100);
            self->m_step = 3;
        }
        break;
    case 5:
        if (DwfFortAnimDone(&g_gamMan, self) != 0) {
            gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x4000000);
            emyOutPlayByKind(self, utlRandRange(0, 2) + 0x2B, 0);
            self->m_owner->m_noBite = 1;
            self->m_step = 6;
        }
        break;
    case 6:
        if (DwfFortAnimDone(&g_gamMan, self) != 0) {
            emyOutPlayByKind(self, 0x34, 0);
            self->m_step = 7;
        }
        break;
    case 7:
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        if (DwfFortAnimDone(&g_gamMan, self) != 0) {
            emyOutPlayByKind(self, 0x30, 0);
            self->m_owner->m_noBite = 0;
            self->m_step = 0xA;
        }
        break;
    case 0xA:
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        if (DwfFortAnimDone(&g_gamMan, self) != 0) {
            self->m_owner->setThinkEnable(1);
            ret = s_dwfFortExitStates[self->m_dwfType];
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
        }
        break;
    case 0xB:
        if (dwfFortTryJump(self) != 0) {
            self->m_step = 1;
        } else if (emyOutIsFacing(self, 0.5235987901687622f, self->m_targetOid) == 0) {
            emyOutTurnTo(self, 0, 0.39269906282424927f);
            self->m_step = 0;
        }
        break;
    }
    return ret;
}

void DwfOutFort::exit()
{
    DwfOutFort *self = this;
    emyOutReset(self);
}

extern "C" int dwfFortTryJump(DwfOutFort *self)
{
    if (emyIsNearAhead(s_dwfFortCheckDist[self->m_dwfType] + 20.0f, 0.39269906282424927f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
        emyOutPlaySound(self, 0xB);
        emyOutPlayByKind(self, 0x48, 0);
        self->m_jumpFrame = 0;
        emyOutDropWeapon(self);
        self->m_owner->m_turnTask->m_active = 0;
        return 1;
    }
    return 0;
}

void DwfOutIrritate::enter()
{
    DwfOutIrritate *self = this;
    int type = ((EmyMainVCall *)self->m_owner)->getType();
    if (type != 1)
    {
        bool cond = type == 0;
        if (!cond) {
            if (type == 2) {
                self->m_dwfType = 2;
            }
        } else {
            self->m_dwfType = 0;
        }
        emyOutTurnTo(self, 0, 0.3141592741012573f);
        self->m_step = 0;
    }
    else
    {
        self->m_dwfType = 1;
        emyOutTurnTo(self, 0, 0.3141592741012573f);
        self->m_step = 0;
    }
    self->m_motionKind = 0;
}

static inline int DwfAnimDone(GamMan *world, EmyOut *obj)
{
    int r = gamIsMotionDone(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

int DwfOutIrritate::exec()
{
    DwfOutIrritate *self = this;
    int flags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (flags & 8) {
        return s_dwfIrritateNextState[self->m_dwfType];
    }
    if (flags & 0x10) {
        return s_dwfIrritateNextState[self->m_dwfType];
    }
    switch (self->m_step) {
    case 0:
        if (self->m_turnResult != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            if (dwfIrritatePickMove(self) == 0) {
                return s_dwfIrritateNextState[self->m_dwfType];
            }
        }
        break;
    case 1:
        {
            int hit = emyOutCheckReach(self, self->m_targetOid, 1, dwfIrritateGetRange(self) + 50.0f, 0.7853981405496597f);
            if (hit != 0) {
                self->m_owner->m_turnTask->m_active = 0;
                if (hit != 1 || dwfIrritatePickMove(self) == 0) {
                    return s_dwfIrritateNextState[self->m_dwfType];
                }
            }
        }
        break;
    case 2:
        if (DwfAnimDone(&g_gamMan, self)) {
            if (--self->m_repeatCount != 0) {
                emyOutPlayByKind(self, self->m_motionKind, 0);
            } else {
                emyOutTurnTo(self, 0, 0.31415925174951553f);
                self->m_step = 0;
            }
        }
        break;
    case 3:
        if (DwfAnimDone(&g_gamMan, self)) {
            emyOutTurnTo(self, 0, 0.31415925174951553f);
            self->m_step = 0;
        }
        break;
    }
    return -1;
}

void DwfOutIrritate::exit()
{
    DwfOutIrritate *self = this;
    emyOutReset(self);
}

extern "C" float dwfIrritateGetRange(DwfOutIrritate *self)
{
    float base;
    switch (g_gamMan.m_pcEquipItem) {
    case 0xA00:
        base = 50.0f;
        break;
    case 0xA36:
    case 0xA37:
    case 0xA38:
    case 0xA3D:
        base = 110.0f;
        break;
    case 0xA39:
    case 0xA3A:
    case 0xA3C:
        base = 130.0f;
        break;
    case 0xA3B:
        base = 170.0f;
        break;
    case 0xB59:
        base = 170.0f;
        break;
    case 0xA3E:
    case 0xA3F:
    default:
        base = 50.0f;
        break;
    }
    return base + 10.0f;
}

extern "C" void emyAddLocalOffset(EmyOut *self, float *pos, float f1, float f2)
{
    int actorIdx = gamGetChrID(&g_gamMan, self->m_id);
    float rot[8];
    rot[1] = g_magSystem.m_scene.m_actor[actorIdx].getCurRotY();
    float s = sinf(rot[1]);
    float c = cosf(rot[1]);
    pos[0] += f1 * s + f2 * c;
    pos[2] += f1 * c - f2 * s;
}

extern int s_dwfFortTauntMotions[];
extern "C" int utlRandRange(int, int);
static inline int DwfPlayerOid(GamMan *gm)
{
    return gm->m_pc ? gm->m_pc->m_oid : 0;
}
extern "C" int dwfIrritatePickMove(DwfOutIrritate *self)
{
    float pos[4];
    float tgt[4];
    float unused[4];            // the frame has room for one more vector
    emyOutGetPos(self, pos);
    gamGetPcBodyPos(tgt);
    float range = dwfIrritateGetRange(self);
    if (emyIsNearAhead(range, 3.1415926f, 0, DwfPlayerOid(&g_gamMan), (ACHRstat *)self->m_objStat) != 0) {
        int i = 0;
        self->m_repeatCount = 0;
    loop:
        if (self->m_repeatCount == 0) {
            i++;
            if (i >= 3) {
                return 0;
            }
            goto loop;
        }
        self->m_motionKind = s_dwfFortTauntMotions[i];
        emyOutPlayByKind(self, self->m_motionKind, 0);
        self->m_step = 2;
    } else if (isNearXZ(pos, tgt, range + 200.0f) == 0) {
        emyOutMoveTo(self, DwfPlayerOid(&g_gamMan), 10.0f);
        self->m_step = 1;
    } else {
        int r = utlRandRange(0, 99);
        int motion;
        if (r < 10) {
            int prev = self->m_motionKind;
            if (prev == 0) {
                motion = 2;
            } else {
                motion = prev;
            }
        } else if (r < 30) {
            motion = 2;
        } else if (r < 55) {
            motion = (self->m_motionKind == 0x10) ? 0x10 : 0x11;
        } else if (r < 80) {
            motion = (self->m_motionKind == 0x11) ? 0x11 : 0x10;
        } else {
            motion = self->m_motionKind == 0 ? 2 : 6;
        }
        self->m_motionKind = motion;
        emyOutPlayByKind(self, motion, 0);
        if (motion != 2) {
            emyOutPlaySound(self, 0xD);
        }
        self->m_step = 3;
    }
    return 1;
}

struct DwfDeadEffParam {
    int m_kind;
    int m_unk04;
    int m_delay;
    int m_parent;
    float m_pos[3];
    int m_posW;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
extern "C" float gamGetGroundYAt(GamMan *, float *);
extern "C" void emyOutDropWeapon(EmyOut *);
extern "C" int utlRandLow(int, int, int);
extern "C" void achrSetValue(ACHRstat *, int, void *);
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void DwfOutDead__vfunc_02(DwfOutDead *self)
{
    unsigned short sp0;
    float pos[4];
    DwfDeadEffParam param;

    switch ((unsigned int)((EmyMainVCall *)self->m_owner)->getType()) {
    case 0:
        self->m_dwfType = 0;
        break;
    case 1:
        self->m_dwfType = 1;
        break;
    case 2:
        self->m_dwfType = 2;
        break;
    }
    objGetPos((ACHRstat *)self->m_objStat, pos);
    float y = gamGetGroundYAt(&g_gamMan, pos);
    param.m_pos[0] = pos[0];
    param.m_pos[1] = y;
    param.m_pos[2] = pos[2];
    param.m_rot[0] = -1.0f;
    param.m_rot[2] = 100.0f;
    param.m_num = 0x5A;
    param.m_posW = 0;
    param.m_rot[1] = 0.0f;
    param.m_kind = 3;
    param.m_delay = 0;
    effSpawn(g_magSystem.m_scene.getEffMan(), (Eff0Arg *)&param);
    emyOutDropWeapon(self);
    self->m_owner->m_canDamage = 0;
    gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    self->m_reviveTimer = 0;
    emyStopSounds(self->m_owner);
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
    emyOutPlayByKind(self, (self->m_owner->m_hitSide != 0) ? 0x12 : 0x13, 0x100);
    achrGetValue((ACHRstat *)self->m_objStat, 0x5E, &sp0);
#ifdef ROR_ENHANCE
    if (ror_enhance_stay_down()) sp0 = 0;
#endif
    if (sp0 != 0 && self->m_owner->m_groupNo == 0) {
        if (((ACHRstat *)self->m_objStat)->hasDamageFlag(2) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(4)) {
            if (((ACHRstat *)self->m_objStat)->hasDamageFlag(1)) {
                self->m_step = 3;
                return;
            }
            if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
                self->m_step = 3;
                return;
            }
        } else if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
            if (((ACHRstat *)self->m_objStat)->hasDamageFlag(1)) {
                self->m_step = 3;
                return;
            }
        }
        self->m_step = 0;
        sp0 -= utlRandLow(1, sp0, 4);
        achrSetValue((ACHRstat *)self->m_objStat, 0x5E, &sp0);
        self->m_reviveTimer = utlRandLow(0xFA, 0x1D4C, 4);
        return;
    }
    self->m_step = 3;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1138);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfFortCheckDist);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfFortGrabMotions);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfFortGrabDurations);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfFortNextState);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfFortExitStates);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1190);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfIrritateNextState);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfFortTauntMotions);

extern int s_dwfDeadNextState[];
extern "C" void achrSetValue(ACHRstat *obj, int kind, void *val);
extern "C" int DwfOutDead__vfunc_03(DwfOutDead *self)
{
    int ret = -1;
    int motion;     // case 3 counts in it as well
    switch (self->m_step) {
    case 0:
        if (self->m_reviveTimer-- == 1) {
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x2000;
            int val = self->m_owner->m_maxHp;
            achrSetValue((ACHRstat *)self->m_objStat, 0x1B, &val);
            if (self->m_owner->m_hitSide != 0) {
                self->m_step = 1;
                motion = 0x34;
            } else if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
                self->m_owner->m_canDamage = 1;
                ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
                gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
                gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
                gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
                ret = s_dwfDeadNextState[self->m_dwfType];
                motion = 0xA;
            } else {
                self->m_step = 2;
                motion = 0x30;
            }
            emyOutPlayByKind(self, motion, 0);
        }
        break;
    case 1:
        if (DwfAnimDone(&g_gamMan, self)) {
            if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
                self->m_owner->m_canDamage = 1;
                ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
                gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
                gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
                gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
                ret = s_dwfDeadNextState[self->m_dwfType];
                motion = 0xA;
            } else {
                self->m_step = 2;
                motion = 0x30;
            }
            emyOutPlayByKind(self, motion, 0);
        }
        break;
    case 2:
        if (DwfAnimDone(&g_gamMan, self)) {
            self->m_owner->m_canDamage = 1;
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
            gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            ret = s_dwfDeadNextState[self->m_dwfType];
        }
        break;
    case 3: {
        emyOutNoteFall(self);
        // m_killCounts[m_unk04], counted the way the game indexes it.
        unsigned int idx = self->m_owner->m_kind + GAMVAR_KILLCOUNT;
        motion = *(g_gamSysWork->m_var + idx);
        motion++;
        *(g_gamSysWork->m_var + idx) = motion;
        self->m_step = 4;
        break;
    }
    case 4:
        break;
    }
    return ret;
}

void DwfOutDead::exit()
{
    DwfOutDead *self = this;
    ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
    emyOutReset(self);
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F11E8);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", s_dwfDeadNextState);
