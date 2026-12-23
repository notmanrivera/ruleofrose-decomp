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

extern "C" int func_0010423C(int, int);
extern "C" float func_0026CB00(float, float);

struct BdlPos {
    unsigned long long xy;
    int z;
};

struct BdlDeadEffParam {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    unsigned long long m_posXY;         // +0x10
    int m_posZ;                         // +0x18
    float m_unk1C;                      // +0x1C
    float m_unk20;                      // +0x20
    float m_unk24;                      // +0x24
    float m_unk28;                      // +0x28
    int m_unk2C;                        // +0x2C
    unsigned char m_pad30[0x50];        // +0x30..+0x7F
};



void BdlOutAtk::enter()
{
    BdlOutAtk *self = this;
    unsigned short val;
    func_00166DA4(self, 0x64);
    self->m_unk38 = 0;
    func_001DA228((ACHRstat *)self->m_objStat, 0x68, &val);
    int v = val;
    self->m_unk3C = v;
    if (v == 1) {
        self->m_step = 1;
    } else {
        func_00167230(self, 0, 0.7853981405496597f);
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
    int ret = func_001D19A8(&D_007812C0, self->m_id);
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
        if (func_00169BAC(200.0f, 0.7853981405496597f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            self->m_unk4C = 0;
            self->m_unk48 = 0;
            int anim;
            if (func_0010423C(0, 0x63) < 0x42) {
                self->m_step = 3;
                anim = 0x20;
            } else {
                anim = 0x21;
                self->m_step = 4;
            }
            func_001680A0(self, anim, 0);
            self->m_owner->setThinkEnable(0);
            func_001694CC(self, 0xB);
        }
        break;
    case 0: {
        float pos[4];
        float target[4];
        func_00166B74(self, pos);
        func_00166C8C(self, target);
        int hit = 0;
        float ang = func_0026CB00(target[0] - pos[0], target[2] - pos[2]);
        switch (self->m_unk3C) {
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
            func_001680A0(self, 1, 0);
            self->m_step = 2;
        } else if (self->m_unk28 != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            if (self->m_unk28 == 1) {
                self->m_unk4C = 0;
                self->m_unk48 = 0;
                int anim;
                if (func_0010423C(0, 0x63) < 0x42) {
                    self->m_step = 3;
                    anim = 0x20;
                } else {
                    anim = 0x21;
                    self->m_step = 4;
                }
                func_001680A0(self, anim, 0);
                self->m_owner->setThinkEnable(0);
                func_001694CC(self, 0xB);
            } else {
                ret = 7;
            }
        }
        break;
    }
    case 2: {
        float pos[4];
        float target[4];
        func_00166B74(self, pos);
        func_00166C8C(self, target);
        int hit = 0;
        float ang = func_0026CB00(target[0] - pos[0], target[2] - pos[2]);
        switch (self->m_unk3C) {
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
            func_00167230(self, 0, 0.7853981405496597f);
            self->m_step = 0;
        }
        break;
    }
    case 3:
        self->m_unk38++;
        if ((float)BdlInRange(self->m_unk38, 0xC, 0x10) != 0.0f) {
            if (self->m_unk48 == 0 && D_006E9840.func_00118FEC() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                unsigned int target = pcOid;
                if (func_00169F94((unsigned int)self->m_id, 4, pcOid, 40.0f) != 0) {
                    self->m_unk48 = 1;
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x1F, target, 0);
                    func_001694CC(self, 1);
                }
            }
            if (self->m_unk4C == 0 && D_006E9840.func_00119090() != 0xA && D_006E9840.func_00119090() != 0xD) {
                register unsigned int dogOid PS2_REG("$6") = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                unsigned int target = dogOid;
                if (func_00169F94((unsigned int)self->m_id, 4, dogOid, 40.0f) != 0) {
                    self->m_unk4C = 1;
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x1F, target, 0);
                    func_001694CC(self, 1);
                }
            }
        }
        if (self->m_unk38 == 0x10) {
            self->m_step = 5;
        }
        break;
    case 4:
        self->m_unk38++;
        if ((float)BdlInRange(self->m_unk38, 0xC, 0x10) != 0.0f ||
            (float)BdlInRange(self->m_unk38, 0x20, 0x23) != 0.0f ||
            (float)BdlInRange(self->m_unk38, 0x35, 0x38) != 0.0f) {
            if (self->m_unk48 == 0 && D_006E9840.func_00118FEC() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                unsigned int target = pcOid;
                if (func_00169F94((unsigned int)self->m_id, 4, pcOid, 40.0f) != 0) {
                    self->m_unk48 = 1;
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x20, target, 0);
                    func_001694CC(self, 1);
                }
            }
            if (self->m_unk4C == 0 && D_006E9840.func_00119090() != 0xA && D_006E9840.func_00119090() != 0xD) {
                unsigned int target = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (func_00169F94((unsigned int)self->m_id, 4, target, 40.0f) != 0) {
                    self->m_unk4C = 1;
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x20, target, 0);
                    func_001694CC(self, 1);
                }
            }
        }
        if (self->m_unk38 == 0x38) {
            self->m_step = 5;
        }
        break;
    case 5:
        if (BdlAnimDone(self) != 0) {
            self->m_unk4C = 0;
            self->m_unk48 = 0;
            self->m_owner->setThinkEnable(1);
            if (self->m_unk3C == 1) {
                self->m_step = 1;
            } else {
                func_00167230(self, 0, 0.7853981405496597f);
                self->m_step = 0;
            }
            self->m_unk38 = 0;
        }
        break;
    }
    return ret;
}

void BdlOutAtk::exit()
{
    func_00166AD0(this);
}

void BdlOutWin::enter()
{
    BdlOutWin *self = this;
    func_001680A0(self, 0x15, 0x100);
    int snd = func_001694CC(self, 0xD);
    self->m_voiceHandle = snd;
    func_00180EEC(&D_007B2580, snd, 1);
    self->m_step = 1;
}

int BdlOutWin::exec()
{
    BdlOutWin *self = this;
    if ((self->m_step == 0) && (func_001679B4(self, self->m_targetOid, 1, self->m_unk38, 0.7853981405496597f) != 0)) {
        self->m_owner->m_moveTask->stop();
        self->m_step = 1;
    }
    return -1;
}

void BdlOutWin::exit()
{
    func_00166AD0(this);
}

extern "C" void BdlOutDead__vfunc_02(EmyOut *self)
{
    BdlPos pos;
    BdlDeadEffParam param;
    func_001DA228((ACHRstat *)self->m_objStat, 5, &pos);
    {
        float f1 = -1.0f;
        int z = pos.z;
        unsigned long long xy = pos.xy;
        float f0 = 100.0f;
        int kind = 3;
        param.m_posZ = z;
        param.m_kind = kind;
        param.m_posXY = xy;
        param.m_unk20 = f1;
        param.m_unk28 = f0;
    }
    register int num PS2_REG("$2") = 0x5A;
    param.m_unk2C = num;
    param.m_unk1C = 0.0f;
    param.m_unk24 = 0.0f;
    param.m_unk08 = 0;
    func_00176CC8(D_006FBD80.getEffMan(), (Eff0Arg *)&param);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, self->m_id, 0x40);
    func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
    func_001D10D0(&D_007812C0, self->m_id, 0x400);
    func_00165570(self->m_owner);
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
    func_001687BC(self, 0x24, 0x100);
}

int BdlOutDead::exec()
{
    return -1;
}

void BdlOutDead::exit()
{
    func_00166AD0(this);
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF720);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF730);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF740);
