#include "include_asm.h"
#include "task/cmnitask.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "mag/magscene.h"
#include "emy/emy.h"
#include "unk/001D1BEC.h"
#include "unk/TskMsgMan.h"
#include "sdk/stddef.h"
extern "C" int func_001CBEDC(GamMan *, unsigned int);
extern "C" int func_001DC48C(void *, int, int, void *);
extern "C" int func_001D05F4(GamMan *, unsigned int, float *);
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
    return s->m_unk837E0;
}

class TskDamage : public CmnITask {
public:
    int (TskDamage::*m_func)();         // +0x04 (8 bytes)
    int m_flags;                        // +0x0C
    int m_oid;                          // +0x10
    int m_unk14;                        // +0x14
    ACHRstat *m_obj;                // +0x18
    int m_unk1C;                        // +0x1C
    int m_damage;                       // +0x20
    int m_unk24;                        // +0x24
    unsigned char m_pad28[0x1C];        // +0x28..+0x43
    unsigned int m_unk44;               // +0x44
    unsigned short m_unk48;             // +0x48

    virtual int get_task_type() { return 0x12; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskDamage() {}
};

extern "C" char vtbl_9TskDamage[] asm("_vt$9TskDamage");
extern "C" void func_001F9E58(TskDamage *);
extern "C" void func_001CB460(GamMan *, int, void *);
extern "C" int func_001CBE38(GamMan *, unsigned int);
extern "C" int func_001FB624(int, int, int);
extern "C" int func_00163E10(void *, int, int);
extern "C" void func_00163C24(EmyManager *, int);
extern "C" void func_00163C50(EmyManager *, int);
extern "C" int func_00163E48(...);
extern "C" int func_00163E74(...);
extern "C" int func_001DA074(...);
extern "C" void func_001DA07C(void *);
extern GamMan D_007812C0;
extern EmyManager D_007B2140;
extern GamTaskMan D_007A3D80;
extern "C" void func_001D890C(ACHRstat *, float *);
extern "C" void func_0014426C(int, int);
extern "C" float func_00217F10(float, float);
extern "C" int func_0010423C(int, int);
extern "C" int func_0010426C(int, int, int);
extern "C" int func_00104438(int, int, int, int);
extern "C" void func_001CB4F0(GamMan *, int, void *);
extern "C" int func_001D0758(GamMan *, unsigned int, float *);
extern "C" float func_0026CB00(float, float);
extern "C" void func_00131690(MagScene *, int, int);
extern "C" int func_00163F44(EmyManager *, unsigned int);
extern "C" int func_00163F9C(EmyManager *, unsigned int);
extern "C" void func_001F184C(TskFrameFunc *, int, void *, int);
extern "C" const int D_002FEEA0[];
extern "C" void func_00176CC8(void *, TskDamageEffParam *);

extern "C" void func_001F9E38(TskDamage *self)
{
    *(void **)self = vtbl_9TskDamage;
    return func_001F9E58(self);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB60);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB68);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB70);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB78);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB80);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB88);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB90);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEB98);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBA0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBA8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBB0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBB8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBC0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBC8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBD0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBD8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBE0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEBE8);

INCLUDE_ASM("asm/nonmatchings/unk/TskDamage", func_001F9E58);

extern "C" void func_001FA5BC(int arg0, void *arg1, int *arg2, int arg3)
{
    ACHRstat *obj = func_001D2B8C(&D_007812C0, (unsigned int)arg0);
    if (!(obj->m_flg & 0x400)) {
        int *unk3E0 = &obj->m_unk3E0;
        func_00163E10(&D_007B2140, arg0, 1);
        GamTaskMan *taskMan = &D_007A3D80;
        if (func_001E7D7C(taskMan, *unk3E0) != 0) {
            func_001E7724(taskMan, *unk3E0);
            *unk3E0 = -1;
        }
        TskDamage *task = (TskDamage *)::operator new(0x80);
        ((void (*)(TskDamage *, int, void *, int *, int))func_001F9E38)(task, arg0, arg1, arg2, arg3);
        func_001E71FC(taskMan, 1, -1, 1, 0, task, 0, unk3E0, 0x11);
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
        func_00176CC8(getEffMan(&D_006FBD80), &param);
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
        int flags = self->m_obj->m_unk3EC[0];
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

// NON_MATCHING: 2/43 differ, 2 edits
#ifdef NON_MATCHING
extern "C" void func_001D9F10(void *, int);
extern "C" void func_00212FBC(void *, int);
extern "C" void func_00163624(void *, int, int);
extern int D_007A4440;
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
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskDamage", func_001FA9C4);
#endif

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
    self->m_obj->m_unk3EC[val >> 24] |= (val & mask);
    unsigned int f = self->m_obj->m_unk3EC[0];
    if ((f & 7) == 7 || (f & 0x1E) == 0x1E || (f & 0x19) == 0x19) {
        return 1;
    }
    return 0;
}

extern "C" void TskDamage__vfunc_05(TskDamage *self)
{
    ACHRstat *temp_v0 = self->m_obj;
    if (temp_v0 != 0) {
        func_001DA074(temp_v0);
    }
}

extern "C" int TskDamage__vfunc_04(TskDamage *self)
{
    return (self->*(self->m_func))();
}

extern "C" void func_001FAC60(unsigned int arg0, void *arg1, int arg2, int arg3, int arg4, unsigned int arg5, int arg6)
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
            func_001DC48C(D_007812C0.m_unq, func_001CBEDC(&D_007812C0, arg5), 0x72, &val);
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
        func_001FA5BC((int)arg5, arg1, sp20, arg6);
        return;
    case 3:
        func_001FAE14(reinterpret_cast<unsigned int>(arg1), arg4);
        return;
    case 4:
        func_001FB084(reinterpret_cast<unsigned int>(arg1), arg4);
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
    frame.attackerRotation[0] = actor->m_unk50.m_x;
    frame.attackerRotation[1] = actor->m_unk50.m_y;
    frame.attackerRotation[2] = actor->m_unk50.m_z;
    frame.attackerPosition[0] = actor->m_unk40.m_x;
    frame.attackerPosition[1] = actor->m_unk40.m_y;
    frame.attackerPosition[2] = actor->m_unk40.m_z;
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
    unsigned int flags = frame.dog->getFlg();
    register int test PS2_REG("$2") = damage < hp;
    if (test) {
        test = flags & 0x400;
        if (test == 0) {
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
        test = flags & 0x400;
        if (test == 0) {
            frame.hp = 0;
            func_001D1D5C(&D_007812C0, dogOid, 0x1B, &frame.hp);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskDamage", func_001FAE14);
#endif

// NON_MATCHING: 195/338 differ, 25 relocs differ (size 0x548, game 0x550), 71 edits
#ifdef NON_MATCHING
#define TSKDAMAGE_FB084_LITERAL_ANGLES
extern "C" void func_001FB084(unsigned int attackerOid, int hit)
{
    struct {
        unsigned short hp;
        float yaw;
        float attackerPos[4] __attribute__((aligned(16)));
        float playerPos[4];
    } frame;
    register MagSystem *system PS2_REG("$18") = &D_006E9840;
    register unsigned int attacker PS2_REG("$16") = attackerOid;
    register GamMan *game PS2_REG("$17") = &D_007812C0;
    register ACHRstat *player PS2_REG("$19") = game->m_pc;
    int mode = system->func_00118FEC();
    register int inactiveMode PS2_REG("$3") = 9;
    if (mode == inactiveMode) {
        return;
    }

    register int damage PS2_REG("$20") = func_001FB624(attacker, player->getOID(), hit);
    func_001CB460(game, 0x1B, &frame.hp);
    int actorIndex = func_001CBE38(game, attacker);
    DogActor *actor = reinterpret_cast<DogActor *>(
        reinterpret_cast<char *>(system) + actorIndex * sizeof(DogActor) +
        offsetof(MagSystem, m_scene) + offsetof(MagScene, m_actor));
    frame.attackerPos[0] = actor->m_unk40.m_x;
    frame.attackerPos[1] = actor->m_unk40.m_y;
    frame.attackerPos[2] = actor->m_unk40.m_z;
    register float *playerPos PS2_REG("$3") = game->m_pcPos;
    register float *copiedPos PS2_REG("$4") = frame.playerPos;
    register u_long128 copied PS2_REG("$6") = *(u_long128 *)playerPos;
    *(u_long128 *)copiedPos = copied;
    const float *attackerPos = frame.attackerPos;
    float yaw = func_0026CB00(attackerPos[0] - frame.playerPos[0],
                             attackerPos[2] - frame.playerPos[2]);
    register ACHRstat *currentPlayer PS2_REG("$3") = game->m_pc;
    register unsigned int playerOid PS2_REG("$5") = 0;
    if (currentPlayer != 0) {
        playerOid = currentPlayer->getOID();
    }
    GamMan *yawGame = &D_007812C0;
    func_001D0758(yawGame, playerOid, &frame.yaw);

    register unsigned int flags PS2_REG("$4") = player->getFlg();
    register unsigned int reactionBits PS2_REG("$2") = flags & 0x800;
    register unsigned int react PS2_REG("$18") = reactionBits < 1;
    register int hp PS2_REG("$5") = frame.hp;
    if (damage < hp) {
        if ((flags & 0x400) == 0) {
            register int remaining PS2_REG("$2") = hp - damage;
            frame.hp = remaining;
            func_001CB4F0(game, 0x1B, &frame.hp);
        }

        int reaction = D_002FEEA0[hit];
        switch (reaction) {
        case 2: {
            float delta = yaw - frame.yaw;
            double wide = delta;
            float wrapped = delta;
            const double lower = -3.14159265358979323846;
            if (wide < lower) {
                wrapped = wide + 6.28318530717958647692;
            }
            const double upper = 3.14159265358979323846;
            double wideWrapped = wrapped;
            if (wideWrapped > upper) {
                wrapped = wideWrapped - 6.28318530717958647692;
            }

            float difference;
            if (wrapped < 0.0f) {
                wrapped = delta;
                if (wide < lower) {
                    wrapped = wide + 6.28318530717958647692;
                }
                wideWrapped = wrapped;
                if (wideWrapped > upper) {
                    wrapped = wideWrapped - 6.28318530717958647692;
                }
                difference = -wrapped;
            } else {
                wrapped = delta;
                if (wide < lower) {
                    wrapped = wide + 6.28318530717958647692;
                }
                wideWrapped = wrapped;
                if (wideWrapped > upper) {
                    wrapped = wideWrapped - 6.28318530717958647692;
                }
                difference = wrapped;
            }
            register char *systemBase PS2_REG("$4") = reinterpret_cast<char *>(&D_006E9840);
            if (difference > 1.57079632679489661923) {
                goto rearReaction;
            }
            func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), 5, react);
            return;
rearReaction:
            func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), 4, react);
            return;
        }
        case 9: {
            if (func_00163F44(&D_007B2140, attacker) != 0) {
                register char *systemBase PS2_REG("$4") = reinterpret_cast<char *>(&D_006E9840);
                func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), 11, react);
                return;
            }
            register char *systemBase PS2_REG("$4") = reinterpret_cast<char *>(&D_006E9840);
            func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), 9, react);
            return;
        }
        case 10: {
            if (func_00163F9C(&D_007B2140, attacker) != 0) {
                register char *systemBase PS2_REG("$4") = reinterpret_cast<char *>(&D_006E9840);
                func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), 12, react);
                return;
            }
            register char *systemBase PS2_REG("$4") = reinterpret_cast<char *>(&D_006E9840);
            func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), 10, react);
            return;
        }
        default: {
            register char *systemBase PS2_REG("$4") = reinterpret_cast<char *>(&D_006E9840);
            func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), reaction, react);
            return;
        }
        }
    }

    if ((flags & 0x400) == 0) {
        frame.hp = 0;
        func_001CB4F0(game, 0x1B, &frame.hp);
    }
    register int *eventId PS2_REG("$19") = &game->m_seqEvtTaskID;
    char *systemBase = reinterpret_cast<char *>(&D_006E9840);
    int currentMode = reinterpret_cast<MagSystem *>(systemBase)->func_00118FEC();
    func_00131690(reinterpret_cast<MagScene *>(systemBase + offsetof(MagSystem, m_scene)), 3, react);
    GamTaskMan *taskMan = &D_007A3D80;
    if (func_001E7D7C(taskMan, *eventId) == 0) {
        TskFrameFunc *task = static_cast<TskFrameFunc *>(::operator new(sizeof(TskFrameFunc)));
        func_001F184C(task, 0xE, reinterpret_cast<void *>(currentMode), 0);
        func_001E71FC(taskMan, 1, -1, 1, 0, task, 0, eventId, 0x11);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskDamage", func_001FB084);
#endif

extern "C" void func_001FB5D4(int arg0, int arg1)
{
    int info[4];

    func_001CB460(&D_007812C0, 1, info);
    func_001FB624(info[0], arg0, arg1);
}

#ifndef TSKDAMAGE_FB084_LITERAL_ANGLES
// 8-byte aligned in the original .rodata after func_001FAC60's jump table.
extern "C" const double D_002FED70 ALIGNED(8) = -3.14159265358979323846;

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FED78);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FED80);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FED88);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FED90);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FED98);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEDA0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEDA8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEDB0);
#endif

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
            func_001DC48C(unq, values.weaponUid, 0x2A, &values.bonus);
            func_001DC48C(unq, values.weaponUid, 0x2B, &values.multiplier);
        }
        goto calculate;
    } else if (kind == 5) {
        func_001D1C80(game, attacker, 2, &values.weaponUid);
        void *unq = game->m_unq;
        func_001DC48C(unq, values.weaponUid, 0x2A, &values.bonus);
        func_001DC48C(unq, values.weaponUid, 0x2B, &values.multiplier);
        int factor = func_0010423C(70, 100);
        return static_cast<int>(values.multiplier * factor / 100.0f) * values.bonus;
    } else {
        func_001D1C80(game, attacker, 0x1D, &values.power);
    }
unarmed:
    values.bonus = 0;
    values.multiplier = 1.0f;

calculate:
    char *base = reinterpret_cast<char *>(&D_007812C0);
    func_001DC48C(base + offsetof(GamMan, m_unq), values.targetUid, 0x1E, &values.defense);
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
            func_00163E74((int)&D_007B2140, self->m_oid);
            return 1;
        }
        func_00163E48((int)&D_007B2140, temp_v1_2);
        func_001DA07C(self->m_obj);
        return 1;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEE90);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEEA0);
