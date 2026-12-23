#include "include_asm.h"
#include "sdk/vu0copy.h"
#include "utl/gamemath.h"
#include "unk/TskDamage.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamoid.h"
#include "game/gamsnd.h"
#include "mag/magscene.h"
#include "emy/emy.h"
#include "unk/001D1BEC.h"
#include "unk/TskMsgMan.h"
#include "sdk/stddef.h"
#include "unk/0020ED9C.h"
#include "unk/EffMan.h"
#include "mag/magscenewin.h"
extern "C" void func_001FAE14(unsigned int, int);
extern "C" void func_001FB084(unsigned int, int);

struct TskDamageEffParam {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    float m_x;                          // +0x10
    float m_y;                          // +0x14
    float m_z;                          // +0x18
    int m_unk1C;                        // +0x1C
    float m_unk20;                      // +0x20
    int m_unk24;                        // +0x24
    float m_unk28;                      // +0x28
    unsigned char m_pad2C[0x54];        // +0x2C..+0x7F
};

static inline void *getEffMan(MagScene *s)
{
    return s->m_eff_man;
}

extern "C" void func_001F9E58(TskDamage *, int, void *, int *, int);
extern "C" int func_001FB624(int, int, int);
extern GamTaskMan D_007A3D80;
extern "C" void func_0014426C(int, int);
extern "C" float func_00217F10(float, float);
extern "C" int func_0010423C(int, int);
extern "C" int func_0010426C(int, int, int);
extern "C" int func_00104438(int, int, int, int);
extern "C" float func_0026CB00(float, float);
extern "C" void func_001F184C(TskFrameFunc *, int, void *, int);
extern "C" const int D_002FEEA0[];

TskDamage::TskDamage(int theOid, void *theArg1, int *theArg2, int theArg3)
{
    func_001F9E58(this, theOid, theArg1, theArg2, theArg3);
}

int emyPlaySound(unsigned int, int);
extern "C" float func_0010A650__8DogActor(void *);
extern "C" void func_001DA228(ACHRstat *, int, void *);
extern "C" int func_001330F4(MagScene *, int);
extern "C" int func_001FA768(TskDamage *task, unsigned int kind, int *part);
extern "C" void func_001FA9C4(TskDamage *self);
// Sets a damage task up: theOid is hit by theArg1 (an oid) with theArg2
// (power, weapon, enemy type). Takes the life, picks the reaction by the
// enemy's type and plays its cry.
extern "C" void func_001F9E58(TskDamage *self, int theOid, void *theArg1, int *theArg2, int theArg3)
{
    self->m_unk4C = theArg3;
    self->m_oid = theOid;
    self->m_flags = 0;
    self->m_unk1C = 0;
    self->m_damage = 0;
    self->m_obj = 0;
    self->m_obj = D_007812C0.getACHRstat((unsigned int)theOid);
    self->m_chrID = self->m_obj->m_chrID;
    self->m_power = theArg2[0];
    self->m_unk24 = func_001330F4(D_006E9840.getScene(), self->m_chrID);
    func_001DA228(self->m_obj, 0x1B, &self->m_unk48);
    self->m_unk4A = func_00163D90(&D_007B2140, self->m_oid);
    int rate = self->m_unk48 * 100 / self->m_unk4A;
    if (D_007B205C->m_unk5CC != 0) theArg3 = 0;
    switch (theArg3) {
    case 0:
        self->m_unk40 = 2;
        break;
    case 1:
        self->m_unk40 = 2;
        break;
    case 2:
    default:
        self->m_unk40 = 1;
        break;
    }

    float rot[4];
    int part;
    float from[4];
    float pos[4];
    rot[1] = func_0010A650__8DogActor(D_006FBD80.getActor(self->m_chrID));
    part = 0;
    func_001D05F4(&D_007812C0, (unsigned int)theArg1, from);
    func_001D890C(self->m_obj, pos);
    float ang = func_0026CB00(pos[0] - from[0], pos[2] - from[2]);
    if (ABS(wrapPi(rot[1] - ang)) < 3.14159265358979323846 / 2) {
        part = 1;
        func_00163C50(&D_007B2140, self->m_oid);
    } else {
        func_00163C24(&D_007B2140, self->m_oid);
    }
    self->m_damage = func_001FA768(self, theArg2[2], &part);
    if (self->m_damage == 0) {
        if (self->m_unk40 == 2) {
            func_00163624(&D_007B2140, self->m_oid, 4);
            self->m_damage = part ? 10 : 0;
        } else {
            func_00163624(&D_007B2140, self->m_oid, 8);
            self->m_damage = part ? 30 : 20;
        }
    }
    if (!(self->m_obj->m_flg & 0xC00)) {
        if (self->m_unk48 > self->m_power) {
            self->m_unk48 -= self->m_power;
            func_001D1D5C(&D_007812C0, (unsigned int)self->m_oid, 0x1B, &self->m_unk48);
        } else {
            func_001FA9C4(self);
        }
    }
    func_00163624(&D_007B2140, self->m_oid, 1);
    if (theArg2[1] == 6) {
        func_00163624(&D_007B2140, self->m_oid, 0x10);
    }
    self->m_unk28 = self->m_unk24;
    self->m_flags |= 4;
    self->m_obj->m_flg |= 0x400;
    self->m_obj->m_flg |= 0x200;
    switch (theArg2[2]) {
    case 0:
        self->m_func = &TskDamage::execType0;
        break;
    case 1:
        self->m_func = &TskDamage::execType1;
        break;
    case 7:
        if (func_00163F1C(&D_007B2140, self->m_oid)) {
            self->m_flags |= 8;
            self->m_flags ^= 4;
        }
        self->m_func = &TskDamage::execType7;
        break;
    case 9:
        self->m_func = &TskDamage::execType9;
        break;
    case 10:
        self->m_func = &TskDamage::execType10;
        break;
    case 2:
        self->m_func = &TskDamage::execType2;
        break;
    case 5:
        self->m_func = &TskDamage::execType5;
        break;
    case 6:
        self->m_func = &TskDamage::execType6;
        break;
    case 8:
        self->m_func = &TskDamage::execType8;
        break;
    case 3:
    case 4:
        break;
    }

    int snd = 6;
    switch (theArg2[2]) {
    case 0:
    case 1:
    case 5:
    case 6:
        if (self->m_flags & 0x100) {
            snd = 0xA;
        } else if (self->m_unk40 == 2) {
            snd = func_0010423C(0, 99) < 50 ? 6 : 7;
        } else {
            snd = 8;
        }
        break;
    case 7:
        if (self->m_flags & 0x100) {
            snd = 0x29;
        } else {
            int r = func_0010423C(0, 100);
            switch (theArg2[1]) {
            case 3:
            case 4:
            case 7:
                snd = r < 50 ? 0x2E : 0x2F;
                break;
            case 5:
                snd = r < 50 ? 0x30 : 0x31;
                break;
            case 6:
                snd = 0x23;
                break;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                snd = 0x32;
                break;
            default:
                snd = 0x16;
                break;
            }
        }
        break;
    case 9:
        snd = 0x3A;
        break;
    case 10:
        if (self->m_flags & 0x100) {
            snd = 0x5E;
        } else {
            func_0010423C(0, 100);
            switch (theArg2[1]) {
            case 3:
            case 4:
            case 7:
                snd = 0x5B;
                break;
            case 5:
                snd = 0x5C;
                break;
            case 6:
                snd = 0x5D;
                break;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                snd = 0x52;
                break;
            default:
                snd = 0x57;
                break;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
    case 8:
        snd = 6;
        break;
    }
    emyPlaySound(self->m_oid, snd);
}

extern "C" void func_001FA5BC(int arg0, void *arg1, int *arg2, int arg3)
{
    ACHRstat *obj = D_007812C0.getACHRstat((unsigned int)arg0);
    if (!(obj->m_flg & 0x400)) {
        int *slot = &obj->m_actionTaskID;
        func_00163E10(&D_007B2140, arg0, 1);
        GamTaskMan *taskMan = &D_007A3D80;
        if (func_001E7D7C(taskMan, *slot) != 0) {
            func_001E7724(taskMan, *slot);
            *slot = -1;
        }
        TskDamage *task = new TskDamage(arg0, arg1, arg2, arg3);
        func_001E71FC(taskMan, 1, -1, 1, 0, task, 0, slot, 0x11);
        float pos[4];
        TskDamageEffParam param;
        func_001D890C(obj, pos);
        param.m_kind = 1;
        param.m_x = pos[0];
        param.m_y = pos[1] - 40.0f;
        param.m_z = pos[2];
        param.m_unk20 = -1.0f;
        param.m_unk08 = 0;
        param.m_unk1C = 0;
        param.m_unk24 = 0;
        param.m_unk28 = (arg3 == 2) ? 1.75f : 1.0f;
        func_00176CC8((EffMan *)(getEffMan(&D_006FBD80)), (Eff0Arg *)&param);
    }
}

extern "C" int func_001FA768(TskDamage *task, unsigned int kind, int *part)
{
    register TskDamage *self PS2_REG("$7") = task;
    register int power PS2_REG("$16") = 0;
    register int hit PS2_REG("$3");
    register EmyManager *manager PS2_REG("$4");
    switch (kind) {
    case 0: {
        int flags = self->m_obj->m_damageFlg[0];
        if (__builtin_expect(flags & 8, 0) == 0) {
            goto checkHit;
        }
        do {
            if (flags & 0x10) {
                power = 0x50;
                goto done;
            }
        } while (0);

checkHit:
        hit = self->m_unk24;
        if (hit == 41 || hit == -42 || hit == 40 || hit == -41 ||
            hit == 43 || hit == 44 || hit == 45 || hit == -44 ||
            hit == -45 || hit == -46) {
            do {
                *part = 0;
            } while (0);
            manager = &D_007B2140;
            power = 0x46;
            goto mark;
        }
        if (hit == 47 || hit == -48 || hit == 46 || hit == -47 ||
            hit == 49 || hit == 50 || hit == 51 || hit == -50 ||
            hit == -51 || hit == -52) {
            *part = 1;
            manager = &D_007B2140;
            power = 0x3C;
            goto clear;
        }
        power = 0;
        break;
    }
    case 1: {
        hit = self->m_unk24;
        if (hit == 30 || hit == 40 || hit == 41 || hit == 35 ||
            hit == -31 || hit == -41 || hit == -42 || hit == -36) {
            do {
                *part = 0;
            } while (0);
            manager = &D_007B2140;
            power = 0x46;
clear:
            func_00163C50(manager, self->m_oid);
            return power;
        }
        if (hit == 33 || hit == 42 || hit == 43 || hit == 44 ||
            hit == 45 || hit == 34 || hit == -34 || hit == -43 ||
            hit == -44 || hit == -45 || hit == -46 || hit == -35) {
            *part = 1;
            manager = &D_007B2140;
            power = 0x3C;
mark:
            func_00163C24(manager, self->m_oid);
            return power;
        }
        power = 0;
        break;
    }
    case 8: {
        register int scriptHit PS2_REG("$4") = self->m_unk24;
        if (scriptHit == 20 || scriptHit == 23 || scriptHit == -21) {
            goto scriptDamage;
        }
        {
            register int lastHit PS2_REG("$2") = -24;
            if (scriptHit != lastHit) {
                return power;
            }
        }
scriptDamage:
        power = 0x46;
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
        power = 0;
        break;
    default:
        break;
    }
done:
    return power;
}

extern "C" void func_001D9F10(ACHRstat *, int);
extern "C" void func_00212FBC(ScrMan *, int);
extern "C" void func_001FA9C4(TskDamage *self)
{
    self->m_obj->m_flg |= 0x400;
    self->m_obj->m_flg |= 0x2000;
    func_001D9F10(self->m_obj, 0);
    func_001DA07C(self->m_obj);
    func_00212FBC(&D_007A4440, self->m_oid);
    func_00163624(&D_007B2140, self->m_oid, 2);
    int d = self->m_damage;
    self->m_unk48 = 0;
    self->m_flags |= 0x100;
    self->m_damage = d + 10000;
    func_001D1D5C(&D_007812C0, (unsigned int)self->m_oid, 0x1B, &self->m_unk48);
}

extern "C" int func_0010423C(int, int);
extern "C" int func_001FAA70(TskDamage *self)
{
    unsigned int arr[8];
    int count = 0;
    register unsigned int mask PS2_REG("$17") = 0xFFFFFF;
    ACHRstat *obj = self->m_obj;

    if (!obj->hasDamageFlag(1)) {
        arr[count++] = 1;
    }
    if (!obj->hasDamageFlag(2)) {
        arr[count++] = 2;
    }
    if (!obj->hasDamageFlag(4)) {
        arr[count++] = 4;
    }
    if (!obj->hasDamageFlag(8)) {
        arr[count++] = 8;
    }
    if (!obj->hasDamageFlag(0x10)) {
        arr[count++] = 0x10;
    }
    if (count == 0) {
        return 0;
    }
    unsigned int val = arr[func_0010423C(0, count - 1)];
    self->m_unk44 = val;
    self->m_obj->m_damageFlg[val >> 24] |= (val & mask);
    unsigned int f = self->m_obj->m_damageFlg[0];
    if ((f & 7) == 7 || (f & 0x1E) == 0x1E || (f & 0x19) == 0x19) {
        return 1;
    }
    return 0;
}

void TskDamage::term()
{
    ACHRstat *actor = m_obj;
    if (actor != 0) {
        func_001DA074(actor);
    }
}

int TskDamage::exec(int, int, void *)
{
    return (this->*m_func)();
}

extern "C" void func_001FAC60(unsigned int arg0, unsigned int arg1, int arg2, void *arg3, int arg4, unsigned int arg5, int arg6)
{
    float pos[4];
    int val;
    int sp20[3];

    if (arg0 == 0xB) {
        switch ((arg5 >> 23) & 0x1F) {
        case 0:
            arg0 = 4;
            break;
        case 1:
            arg0 = 3;
            break;
        case 2:
            func_001DC48C((GamUnqMan *)D_007812C0.m_unq, func_001CBEDC(&D_007812C0, arg5), 0x72, &val);
            arg0 = 0;
            switch ((unsigned short)val) {
            case 3:
                arg0 = 1;
                break;
            case 4:
                arg0 = 5;
                break;
            case 5:
                arg0 = 6;
                break;
            case 6:
                arg0 = 7;
                break;
            case 7:
                arg0 = 8;
                break;
            case 8:
                arg0 = 9;
                break;
            case 9:
                arg0 = 2;
                break;
            case 10:
                arg0 = 0xA;
                break;
            case 0:
            case 1:
            case 2:
                arg0 = 0;
                break;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        }
    }
    sp20[2] = arg0;
    switch (arg0) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        func_001D05F4(&D_007812C0, arg5, pos);
        sp20[0] = arg2;
        sp20[1] = arg4;
        func_001FA5BC((int)arg5, (void *)arg1, sp20, arg6);
        return;
    case 3:
        func_001FAE14(arg1, arg4);
        return;
    case 4:
        func_001FB084(arg1, arg4);
        break;
    }
}

// NON_MATCHING: 3/156 differ, 3 edits
#ifdef NON_MATCHING
extern "C" void func_001FAE14(unsigned int attacker, int hit)
{
    struct {
        unsigned short maxHp;
        unsigned short hp;
        float attackerPosition[4] __attribute__((aligned(16)));
        float dogPosition[4];
        float attackerRotation[4];
        int mode;
        ACHRstat *dog;
    } frame;

    register int activeMode PS2_REG("$2") = 1;
    register GamMan *game PS2_REG("$17") = &D_007812C0;
    register int mode PS2_REG("$3") = game->m_inuMode;
    frame.mode = mode;
    if (mode != activeMode || D_006E9840.func_00119090() == 0xA) {
        return;
    }

    register ACHRstat *dog PS2_REG("$4") = game->m_dog;
    register int effect PS2_REG("$21") = 0;
    frame.dog = dog;
    register unsigned int source PS2_REG("$4") = attacker;
    unsigned int dogOid = frame.dog->getOID();
    int damage = func_001FB624(source, dogOid, hit);
    func_001D1C80(game, dogOid, 0x1C, &frame.maxHp);
    func_001D1C80(game, dogOid, 0x1B, &frame.hp);
    int actorIndex = func_001CBE38(game, attacker);
    DogActor *actor = D_006E9840.m_scene.getActor(actorIndex);
    frame.attackerRotation[0] = actor->m_rot.m_x;
    frame.attackerRotation[1] = actor->m_rot.m_y;
    frame.attackerRotation[2] = actor->m_rot.m_z;
    frame.attackerPosition[0] = actor->m_pos.m_x;
    frame.attackerPosition[1] = actor->m_pos.m_y;
    frame.attackerPosition[2] = actor->m_pos.m_z;
    func_001D05F4(game, dogOid, frame.dogPosition);
    func_00217F10(frame.dogPosition[0] - frame.attackerPosition[0],
                  frame.dogPosition[2] - frame.attackerPosition[2]);

    int percent = damage * 100 / frame.maxHp;
    if (percent < 51) {
        effect = frame.mode;
        if (percent < 26) {
            effect = 2;
        }
    }
    if (hit == 0x25) {
        goto suppressEffect;
    }
    if (hit != 0x2D) {
        goto applyDamage;
    }

suppressEffect:
    effect = -1;
applyDamage:
    register int hp PS2_REG("$4") = frame.hp;
    register unsigned int invuln PS2_REG("$3") = frame.dog->getFlg() & 0x400;
    register int test PS2_REG("$2") = damage < hp;
    if (test) {
        if (invuln == 0) {
            frame.hp = hp - damage;
            func_001D1D5C(&D_007812C0, dogOid, 0x1B, &frame.hp);
        }
        switch (effect) {
        case 0:
        case 1:
            func_0014426C(1, damage);
            break;
        case 2:
            func_0014426C(0, damage);
            break;
        }
    } else {
        if (invuln == 0) {
            frame.hp = 0;
            func_001D1D5C(&D_007812C0, dogOid, 0x1B, &frame.hp);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskDamage", func_001FAE14);
#endif

extern "C" void func_001FB084(unsigned int theAttacker, int theHit)
{
    unsigned short hp;
    float yaw;
    TskVec4 from;
    TskVec4 to;
    ACHRstat *pc = D_007812C0.getPCPtr();
    if (D_006E9840.func_00118FEC() == 9) return;
    int damage = func_001FB624(theAttacker, pc->getOID(), theHit);
    func_001CB460(&D_007812C0, 0x1B, &hp);
    DogActor *actor = &D_006E9840.getScene()->m_actor[func_001CBE38(&D_007812C0, theAttacker)];
    from.f[0] = actor->m_pos.m_x;
    from.f[1] = actor->m_pos.m_y;
    from.f[2] = actor->m_pos.m_z;
    vu0CopyVector(to.f, D_007812C0.m_pcPos);
    float dir = func_0026CB00(from.f[0] - to.f[0], from.f[2] - to.f[2]);
    func_001D0758(&D_007812C0, getPCOid(&D_007812C0), &yaw);
    int react = !pc->checkFlg(0x800);
    if (hp > damage) {
        if (!pc->checkFlg(0x400)) {
            hp -= damage;
            func_001CB4F0(&D_007812C0, 0x1B, &hp);
        }
        int kind = D_002FEEA0[theHit];
        switch (kind) {
        case 2:
            if (ABS(wrapPi(dir - yaw)) > 1.57079632679489661923) {
                func_00131690(D_006E9840.getScene(), 4, react);
            } else {
                func_00131690(D_006E9840.getScene(), 5, react);
            }
            break;
        case 9:
            if (func_00163F44(&D_007B2140, theAttacker)) {
                func_00131690(D_006E9840.getScene(), 11, react);
            } else {
                func_00131690(D_006E9840.getScene(), 9, react);
            }
            break;
        case 10:
            if (func_00163F9C(&D_007B2140, theAttacker)) {
                func_00131690(D_006E9840.getScene(), 12, react);
            } else {
                func_00131690(D_006E9840.getScene(), 10, react);
            }
            break;
        default:
            func_00131690(D_006E9840.getScene(), kind, react);
            break;
        }
    } else {
        if (!pc->checkFlg(0x400)) {
            hp = 0;
            func_001CB4F0(&D_007812C0, 0x1B, &hp);
        }
        int *taskID = &D_007812C0.m_seqEvtTaskID;
        int mode = D_006E9840.func_00118FEC();
        func_00131690(D_006E9840.getScene(), 3, react);
        if (func_001E7D7C(&D_007A3D80, *taskID) == 0) {
            TskFrameFunc *task = static_cast<TskFrameFunc *>(::operator new(sizeof(TskFrameFunc)));
            func_001F184C(task, 0xE, reinterpret_cast<void *>(mode), 0);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, taskID, 0x11);
        }
    }
}

extern "C" int func_001FB5D4(int arg0, int arg1)
{
    int info[4];

    func_001CB460(&D_007812C0, 1, info);
    return func_001FB624(info[0], arg0, arg1);
}

extern "C" int func_001FB624(int attacker, int target, int hit)
{
    struct {
        unsigned short targetUid;
        unsigned short attackerUid;
        unsigned short power;
        unsigned short defense;
        int bonus;
        float multiplier;
        unsigned short weaponUid;
    } values;
    GamMan *game = &D_007812C0;
    func_001D1C80(game, target, 2, &values.targetUid);
    func_001D1C80(game, attacker, 2, &values.attackerUid);

    unsigned int kind = (static_cast<unsigned int>(attacker) >> 23) & 0x1F;
    if (kind == 0) {
        func_001CB460(game, 0x1D, &values.power);
        values.weaponUid = game->getPcEquipItem();
        if (values.weaponUid != 0xA00 && hit != 7) {
            goto weaponStats;
        }
        goto unarmed;
    } else if (kind == 2) {
        func_001D1C80(game, attacker, 0x1D, &values.power);
        func_001D1C80(game, attacker, 0x66, &values.weaponUid);
        if (values.weaponUid == 0xA00 || values.weaponUid == 0) {
            goto unarmed;
        }
weaponStats:
        {
            void *unq = game->m_unq;
            func_001DC48C((GamUnqMan *)unq, values.weaponUid, 0x2A, &values.bonus);
            func_001DC48C((GamUnqMan *)unq, values.weaponUid, 0x2B, &values.multiplier);
        }
        goto calculate;
    } else if (kind == 5) {
        func_001D1C80(game, attacker, 2, &values.weaponUid);
        void *unq = game->m_unq;
        func_001DC48C((GamUnqMan *)unq, values.weaponUid, 0x2A, &values.bonus);
        func_001DC48C((GamUnqMan *)unq, values.weaponUid, 0x2B, &values.multiplier);
        int factor = func_0010423C(70, 100);
        return static_cast<int>(values.multiplier * factor / 100.0f) * values.bonus;
    } else {
        func_001D1C80(game, attacker, 0x1D, &values.power);
    }
unarmed:
    values.bonus = 0;
    values.multiplier = 1.0f;

calculate:
    func_001DC48C(D_007812C0.getUnqMan(), values.targetUid, 0x1E, &values.defense);
    float defense = values.defense * static_cast<float>(func_0010423C(90, 110)) / 100.0f;
    float factor;
    switch (hit) {
    case 1:
        factor = func_0010423C(5, 20);
        break;
    case 2:
        factor = func_0010423C(5, 20);
        break;
    case 7:
        factor = func_0010423C(200, 250);
        break;
    case 3:
        factor = func_0010423C(130, 170);
        break;
    case 4:
        factor = func_0010426C(90, 110, 3);
        break;
    case 5:
        factor = func_00104438(70, 160, 100, 8);
        break;
    case 8:
        factor = func_0010423C(60, 140);
        break;
    case 9:
        factor = func_0010423C(80, 160);
        break;
    case 11:
        factor = func_00104438(100, 400, 300, 8);
        break;
    case 13:
        factor = func_0010423C(80, 90);
        break;
    case 17:
        factor = func_0010423C(75, 85);
        break;
    case 6:
    case 12:
    case 21:
    case 22:
        factor = 0.0f;
        break;
    case 23:
        factor = func_0010423C(80, 150);
        break;
    case 24:
        factor = func_0010423C(200, 260);
        break;
    case 19:
        factor = func_0010423C(90, 110);
        break;
    case 20:
        factor = func_0010423C(140, 160);
        break;
    case 38:
        factor = func_0010423C(90, 110);
        break;
    case 39:
        factor = func_0010423C(90, 120);
        break;
    case 40:
        factor = func_0010423C(150, 180);
        break;
    case 41:
        factor = func_0010423C(60, 70);
        break;
    case 42:
        factor = func_0010423C(60, 70);
        break;
    case 43:
        factor = func_0010423C(90, 100);
        break;
    case 44:
        factor = func_0010423C(70, 80);
        break;
    case 34:
        factor = func_0010423C(90, 100);
        break;
    case 35:
        factor = func_0010423C(180, 220);
        break;
    case 36:
        factor = func_0010423C(70, 80);
        break;
    case 37:
    case 45:
        factor = 200.0f;
        break;
    case 29:
        factor = func_0010423C(100, 120);
        break;
    case 30:
        factor = func_0010423C(80, 90);
        break;
    case 31:
        factor = func_0010423C(100, 120);
        break;
    case 32:
        factor = func_0010423C(80, 90);
        break;
    case 47:
        factor = func_0010423C(40, 100);
        break;
    case 48:
        factor = func_0010423C(40, 100);
        break;
    case 49:
        factor = func_0010423C(60, 80);
        break;
    case 50:
        factor = func_0010423C(30, 40);
        break;
    case 15:
    case 16:
    case 33:
    case 46:
    case 51:
        factor = func_0010423C(80, 120);
        break;
    case 26:
        factor = 150.0f;
        break;
    case 27:
        factor = 400.0f;
        break;
    case 28:
        factor = 75.0f;
        break;
    default:
        factor = 100.0f;
        break;
    }
    int damage = static_cast<int>(values.power * factor / 100.0f * values.multiplier);
    damage += values.bonus;
    damage -= static_cast<int>(defense);
    return damage < 0 ? 0 : damage;
}

extern "C" int func_001FBB04(TskDamage *self)
{
    if (self->m_flags & 8) {
        ACHRstat *temp_v1 = self->m_obj;
        temp_v1->m_flg &= ~0x200;
        int temp_v1_2 = self->m_oid;
        if (self->m_damage < 0x2710) {
            func_00163E10(&D_007B2140, temp_v1_2, 0);
            func_00163E74(&D_007B2140, self->m_oid);
            return 1;
        }
        func_00163E48(&D_007B2140, temp_v1_2);
        func_001DA07C(self->m_obj);
        return 1;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEE90);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEEA0);
