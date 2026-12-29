#include "include_asm.h"
#include "unk/BdlOutAtk.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "unk/TskEnemyTurn.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "snd/sndman.h"
#include "unk/EffMan.h"
#include "unk/00166AD0.h"
#include "game/gamstat.h"
#include "mag/magsystem.h"

extern "C" int utlRandRange(int, int);
extern "C" float atan2f(float, float);

struct BdlPos {
    unsigned long long xy;
    int z;
};

struct BdlDeadEffParam {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_delay;                        // +0x08
    int m_parent;                        // +0x0C
    unsigned long long m_posXY;         // +0x10
    int m_posZ;                         // +0x18
    float m_normalX;                      // +0x1C
    float m_normalY;                      // +0x20
    float m_normalZ;                      // +0x24
    float m_radius;                      // +0x28
    int m_holdFrames;                        // +0x2C
    unsigned char m_pad30[0x50];        // +0x30..+0x7F
};



void BdlOutAtk::enter()
{
    BdlOutAtk *self = this;
    unsigned short val;
    emyPickTarget(self, 0x64);
    self->m_hitFrame = 0;
    achrGetValue((ACHRstat *)self->m_objStat, 0x68, &val);
    int v = val;
    self->m_holdSector = v;
    if (v == 1) {
        self->m_step = 1;
    } else {
        emyOutTurnTo(self, 0, 0.7853981405496597f);
        self->m_step = 0;
    }
}

#define BDL_PI 3.14159265358979323846

static inline unsigned int BdlInRange(int n, int lo, int hi)
{
    if (n < lo) return 0;
    if (n > hi) return 0;
    return 1;
}

static inline int BdlAnimDone(EmyOut *self)
{
    int ret = gamIsMotionDone(&g_gamMan, self->m_id);
    if (ret != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return ret;
}

int BdlOutAtk::exec()
{
    BdlOutAtk *self = this;
    int ret = -1;

    switch (self->m_step) {
    case 1:
        if (emyIsNearAhead(200.0f, 0.7853981405496597f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            self->m_hitDog = 0;
            self->m_hitPc = 0;
            int anim;
            if (utlRandRange(0, 0x63) < 0x42) {
                self->m_step = 3;
                anim = 0x20;
            } else {
                anim = 0x21;
                self->m_step = 4;
            }
            emyPlayMotion(self, anim, 0);
            self->m_owner->setThinkEnable(0);
            emyOutPlaySound(self, 0xB);
        }
        break;
    case 0: {
        float pos[4];
        float target[4];
        emyOutGetPos(self, pos);
        emyOutGetTargetPos(self, target);
        int hit = 0;
        float ang = atan2f(target[0] - pos[0], target[2] - pos[2]);
        switch (self->m_holdSector) {
        case 2:
            if (ang > -BDL_PI / 8.0 && ang < 5.0 * BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        case 3:
            if (ang > 3.0 * BDL_PI / 8.0 || ang < -7.0 * BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        case 4:
            if (ang > 7.0 * BDL_PI / 8.0 || ang < -3.0 * BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        case 5:
            if (ang > -5.0 * BDL_PI / 8.0 && ang < BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        default:
            hit = 1;
            break;
        }
        if (hit == 0) {
            self->m_owner->m_turnTask->m_active = 0;
            emyPlayMotion(self, 1, 0);
            self->m_step = 2;
        } else if (self->m_turnResult != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            if (self->m_turnResult == 1) {
                self->m_hitDog = 0;
                self->m_hitPc = 0;
                int anim;
                if (utlRandRange(0, 0x63) < 0x42) {
                    self->m_step = 3;
                    anim = 0x20;
                } else {
                    anim = 0x21;
                    self->m_step = 4;
                }
                emyPlayMotion(self, anim, 0);
                self->m_owner->setThinkEnable(0);
                emyOutPlaySound(self, 0xB);
            } else {
                ret = 7;
            }
        }
        break;
    }
    case 2: {
        float pos[4];
        float target[4];
        emyOutGetPos(self, pos);
        emyOutGetTargetPos(self, target);
        int hit = 0;
        float ang = atan2f(target[0] - pos[0], target[2] - pos[2]);
        switch (self->m_holdSector) {
        case 2:
            if (ang > -BDL_PI / 8.0 && ang < 5.0 * BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        case 3:
            if (ang > 3.0 * BDL_PI / 8.0 || ang < -7.0 * BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        case 4:
            if (ang > 7.0 * BDL_PI / 8.0 || ang < 5.0 * BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        case 5:
            if (ang > -5.0 * BDL_PI / 8.0 && ang < BDL_PI / 8.0) {
                hit = 1;
            }
            break;
        }
        if (hit != 0) {
            emyOutTurnTo(self, 0, 0.7853981405496597f);
            self->m_step = 0;
        }
        break;
    }
    case 3:
        self->m_hitFrame++;
        if ((float)BdlInRange(self->m_hitFrame, 0xC, 0x10) != 0.0f) {
            if (self->m_hitPc == 0 && g_magSystem.getPcState() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (g_gamMan.m_pc != 0) ? g_gamMan.m_pc->m_oid : 0;
                unsigned int target = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 4, pcOid, 40.0f) != 0) {
                    self->m_hitPc = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x1F, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
            if (self->m_hitDog == 0 && g_magSystem.getBwnState() != 0xA && g_magSystem.getBwnState() != 0xD) {
                register unsigned int dogOid PS2_REG("$6") = (g_gamMan.m_dog != 0) ? g_gamMan.m_dog->m_oid : 0;
                unsigned int target = dogOid;
                if (emyWeaponHits((unsigned int)self->m_id, 4, dogOid, 40.0f) != 0) {
                    self->m_hitDog = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x1F, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
        }
        if (self->m_hitFrame == 0x10) {
            self->m_step = 5;
        }
        break;
    case 4:
        self->m_hitFrame++;
        if ((float)BdlInRange(self->m_hitFrame, 0xC, 0x10) != 0.0f ||
            (float)BdlInRange(self->m_hitFrame, 0x20, 0x23) != 0.0f ||
            (float)BdlInRange(self->m_hitFrame, 0x35, 0x38) != 0.0f) {
            if (self->m_hitPc == 0 && g_magSystem.getPcState() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (g_gamMan.m_pc != 0) ? g_gamMan.m_pc->m_oid : 0;
                unsigned int target = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 4, pcOid, 40.0f) != 0) {
                    self->m_hitPc = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x20, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
            if (self->m_hitDog == 0 && g_magSystem.getBwnState() != 0xA && g_magSystem.getBwnState() != 0xD) {
                unsigned int target = (g_gamMan.m_dog != 0) ? g_gamMan.m_dog->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 4, target, 40.0f) != 0) {
                    self->m_hitDog = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x20, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
        }
        if (self->m_hitFrame == 0x38) {
            self->m_step = 5;
        }
        break;
    case 5:
        if (BdlAnimDone(self) != 0) {
            self->m_hitDog = 0;
            self->m_hitPc = 0;
            self->m_owner->setThinkEnable(1);
            if (self->m_holdSector == 1) {
                self->m_step = 1;
            } else {
                emyOutTurnTo(self, 0, 0.7853981405496597f);
                self->m_step = 0;
            }
            self->m_hitFrame = 0;
        }
        break;
    }
    return ret;
}

void BdlOutAtk::exit()
{
    emyOutReset(this);
}

void BdlOutWin::enter()
{
    BdlOutWin *self = this;
    emyPlayMotion(self, 0x15, 0x100);
    int snd = emyOutPlaySound(self, 0xD);
    self->m_voiceHandle = snd;
    sndSeSetLoop(&g_sndMan, snd, 1);
    self->m_step = 1;
}

int BdlOutWin::exec()
{
    BdlOutWin *self = this;
    if ((self->m_step == 0) && (emyOutCheckReach(self, self->m_targetOid, 1, self->m_stopDist, 0.7853981405496597f) != 0)) {
        self->m_owner->m_moveTask->stop();
        self->m_step = 1;
    }
    return -1;
}

void BdlOutWin::exit()
{
    emyOutReset(this);
}

extern "C" void BdlOutDead__vfunc_02(EmyOut *self)
{
    BdlPos pos;
    BdlDeadEffParam param;
    achrGetValue((ACHRstat *)self->m_objStat, 5, &pos);
    {
        float f1 = -1.0f;
        int z = pos.z;
        unsigned long long xy = pos.xy;
        float f0 = 100.0f;
        int kind = 3;
        param.m_posZ = z;
        param.m_kind = kind;
        param.m_posXY = xy;
        param.m_normalY = f1;
        param.m_radius = f0;
    }
    register int num PS2_REG("$2") = 0x5A;
    param.m_holdFrames = num;
    param.m_normalX = 0.0f;
    param.m_normalZ = 0.0f;
    param.m_delay = 0;
    effSpawn(g_magSystem.m_scene.getEffMan(), (Eff0Arg *)&param);
    self->m_owner->m_canDamage = 0;
    gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    emyStopSounds(self->m_owner);
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
    emyOutPlayByKind(self, 0x24, 0x100);
}

int BdlOutDead::exec()
{
    return -1;
}

void BdlOutDead::exit()
{
    emyOutReset(this);
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF720);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF730);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF740);
