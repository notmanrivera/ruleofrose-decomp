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
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void damageHitDog(unsigned int, int);
extern "C" void damageHitPlayer(unsigned int, int);

struct TskDamageEffParam {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_delay;                        // +0x08
    int m_parent;                        // +0x0C
    float m_x;                          // +0x10
    float m_y;                          // +0x14
    float m_z;                          // +0x18
    int m_dirX;                        // +0x1C
    float m_dirY;                      // +0x20
    int m_dirZ;                        // +0x24
    float m_scale;                      // +0x28
    unsigned char m_pad2C[0x54];        // +0x2C..+0x7F
};

static inline void *getEffMan(MagScene *scene)
{
    return scene->m_eff_man;
}

extern "C" void damageCtor(TskDamage *, int, void *, int *, int);
extern "C" int damageCalc(int, int, int);
extern GamTaskMan g_gamTaskMan;
extern "C" void bwnDamage(int, int);
extern "C" float vecToYaw(float, float);
extern "C" int utlRandRange(int, int);
extern "C" int utlRandMean(int, int, int);
extern "C" int utlRandAround(int, int, int, int);
extern "C" float atan2f(float, float);
extern "C" void frameFuncCtor(TskFrameFunc *, int, void *, int);
extern "C" const int s_damageHitReactKinds[];

TskDamage::TskDamage(int theOid, void *theArg1, int *theArg2, int theArg3)
{
    damageCtor(this, theOid, theArg1, theArg2, theArg3);
}

int emyPlaySound(unsigned int, int);
extern "C" float getCurRotY__8DogActor(void *);
extern "C" void achrGetValue(ACHRstat *, int, void *);
extern "C" int sceneGetMotionNo(MagScene *, int);
extern "C" int damagePickByMotion(TskDamage *task, unsigned int kind, int *part);
extern "C" void damageKill(TskDamage *self);
// Sets a damage task up: theOid is hit by theArg1 (an oid) with theArg2
// (power, weapon, enemy type). Takes the life, picks the reaction by the
// enemy's type and plays its cry.
extern "C" void damageCtor(TskDamage *self, int theOid, void *theArg1, int *theArg2, int theArg3)
{
    self->m_unk4C = theArg3;
    self->m_oid = theOid;
    self->m_flags = 0;
    self->m_timer = 0;
    self->m_damage = 0;
    self->m_obj = 0;
    self->m_obj = g_gamMan.getACHRstat((unsigned int)theOid);
    self->m_chrID = self->m_obj->m_chrID;
    self->m_power = theArg2[0];
    self->m_prevMtnNo = sceneGetMotionNo(g_magSystem.getScene(), self->m_chrID);
    achrGetValue(self->m_obj, 0x1B, &self->m_hp);
    self->m_maxHp = emyManGetMaxHp(&g_emyManager, self->m_oid);
    int rate = self->m_hp * 100 / self->m_maxHp;
    if (g_gamSysWork->m_dwfHold != 0) theArg3 = 0;
    switch (theArg3) {
    case 0:
        self->m_hitTier = 2;
        break;
    case 1:
        self->m_hitTier = 2;
        break;
    case 2:
    default:
        self->m_hitTier = 1;
        break;
    }

    float rot[4];
    int part;
    float from[4];
    float pos[4];
    rot[1] = getCurRotY__8DogActor(g_magSystem.m_scene.getActor(self->m_chrID));
    part = 0;
    gamGetPos(&g_gamMan, (unsigned int)theArg1, from);
    objGetPos(self->m_obj, pos);
    float ang = atan2f(pos[0] - from[0], pos[2] - from[2]);
    if (ABS(wrapPi(rot[1] - ang)) < 3.14159265358979323846 / 2) {
        part = 1;
        emyManClearHitSide(&g_emyManager, self->m_oid);
    } else {
        emyManSetHitSide(&g_emyManager, self->m_oid);
    }
    self->m_damage = damagePickByMotion(self, theArg2[2], &part);
    if (self->m_damage == 0) {
        if (self->m_hitTier == 2) {
            emyManSetFlags30(&g_emyManager, self->m_oid, 4);
            self->m_damage = part ? 10 : 0;
        } else {
            emyManSetFlags30(&g_emyManager, self->m_oid, 8);
            self->m_damage = part ? 30 : 20;
        }
    }
    if (!(self->m_obj->m_flg & 0xC00)) {
        if (self->m_hp > self->m_power) {
            self->m_hp -= self->m_power;
            gamSetValue(&g_gamMan, (unsigned int)self->m_oid, 0x1B, &self->m_hp);
        } else {
            damageKill(self);
        }
    }
    emyManSetFlags30(&g_emyManager, self->m_oid, 1);
    if (theArg2[1] == 6) {
        emyManSetFlags30(&g_emyManager, self->m_oid, 0x10);
    }
    self->m_unk28 = self->m_prevMtnNo;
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
        if (emyManGetHfmHold(&g_emyManager, self->m_oid)) {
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
        } else if (self->m_hitTier == 2) {
            snd = utlRandRange(0, 99) < 50 ? 6 : 7;
        } else {
            snd = 8;
        }
        break;
    case 7:
        if (self->m_flags & 0x100) {
            snd = 0x29;
        } else {
            int randNum = utlRandRange(0, 100);
            switch (theArg2[1]) {
            case 3:
            case 4:
            case 7:
                snd = randNum < 50 ? 0x2E : 0x2F;
                break;
            case 5:
                snd = randNum < 50 ? 0x30 : 0x31;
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
            utlRandRange(0, 100);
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

extern "C" void damageStart(int targetOid, void *attackerOid, int *damageArgs, int hitTier)
{
    ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)targetOid);
    if (!(obj->m_flg & 0x400)) {
        int *slot = &obj->m_actionTaskID;
        emyManPause(&g_emyManager, targetOid, 1);
        GamTaskMan *taskMan = &g_gamTaskMan;
        if (taskIsAlive(taskMan, *slot) != 0) {
            taskKill(taskMan, *slot);
            *slot = -1;
        }
        TskDamage *task = new TskDamage(targetOid, attackerOid, damageArgs, hitTier);
        taskAdd(taskMan, 1, -1, 1, 0, task, 0, slot, 0x11);
        float pos[4];
        TskDamageEffParam param;
        objGetPos(obj, pos);
        param.m_kind = 1;
        param.m_x = pos[0];
        param.m_y = pos[1] - 40.0f;
        param.m_z = pos[2];
        param.m_dirY = -1.0f;
        param.m_delay = 0;
        param.m_dirX = 0;
        param.m_dirZ = 0;
        param.m_scale = (hitTier == 2) ? 1.75f : 1.0f;
        effSpawn((EffMan *)(getEffMan(&g_magSystem.m_scene)), (Eff0Arg *)&param);
    }
}

extern "C" int damagePickByMotion(TskDamage *task, unsigned int kind, int *part)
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
        hit = self->m_prevMtnNo;
        if (hit == 41 || hit == -42 || hit == 40 || hit == -41 ||
            hit == 43 || hit == 44 || hit == 45 || hit == -44 ||
            hit == -45 || hit == -46) {
            do {
                *part = 0;
            } while (0);
            manager = &g_emyManager;
            power = 0x46;
            goto mark;
        }
        if (hit == 47 || hit == -48 || hit == 46 || hit == -47 ||
            hit == 49 || hit == 50 || hit == 51 || hit == -50 ||
            hit == -51 || hit == -52) {
            *part = 1;
            manager = &g_emyManager;
            power = 0x3C;
            goto clear;
        }
        power = 0;
        break;
    }
    case 1: {
        hit = self->m_prevMtnNo;
        if (hit == 30 || hit == 40 || hit == 41 || hit == 35 ||
            hit == -31 || hit == -41 || hit == -42 || hit == -36) {
            do {
                *part = 0;
            } while (0);
            manager = &g_emyManager;
            power = 0x46;
clear:
            emyManClearHitSide(manager, self->m_oid);
            return power;
        }
        if (hit == 33 || hit == 42 || hit == 43 || hit == 44 ||
            hit == 45 || hit == 34 || hit == -34 || hit == -43 ||
            hit == -44 || hit == -45 || hit == -46 || hit == -35) {
            *part = 1;
            manager = &g_emyManager;
            power = 0x3C;
mark:
            emyManSetHitSide(manager, self->m_oid);
            return power;
        }
        power = 0;
        break;
    }
    case 8: {
        register int scriptHit PS2_REG("$4") = self->m_prevMtnNo;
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

extern "C" void achrStop(ACHRstat *, int);
extern "C" void scrKillByArg(ScrMan *, int);
extern "C" void damageKill(TskDamage *self)
{
    self->m_obj->m_flg |= 0x400;
    self->m_obj->m_flg |= 0x2000;
    achrStop(self->m_obj, 0);
    achrEndTasks(self->m_obj);
    scrKillByArg(&g_scrMan, self->m_oid);
    emyManSetFlags30(&g_emyManager, self->m_oid, 2);
    int baseDamage = self->m_damage;
    self->m_hp = 0;
    self->m_flags |= 0x100;
    self->m_damage = baseDamage + 10000;
    gamSetValue(&g_gamMan, (unsigned int)self->m_oid, 0x1B, &self->m_hp);
}

extern "C" int utlRandRange(int, int);
extern "C" int damageLoseLimb(TskDamage *self)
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
    unsigned int limbMask = arr[utlRandRange(0, count - 1)];
    self->m_unk44 = limbMask;
    self->m_obj->m_damageFlg[limbMask >> 24] |= (limbMask & mask);
    unsigned int dmgBits = self->m_obj->m_damageFlg[0];
    if ((dmgBits & 7) == 7 || (dmgBits & 0x1E) == 0x1E || (dmgBits & 0x19) == 0x19) {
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

extern "C" void damageHit(unsigned int hitKind, unsigned int attackerOid, int power, void *unusedArg, int atkType, unsigned int targetOid, int hitTier)
{
    float pos[4];
    int emyCategory;
    int dmgParams[3];

    if (hitKind == 0xB) {
        switch ((targetOid >> 23) & 0x1F) {
        case 0:
            hitKind = 4;
            break;
        case 1:
            hitKind = 3;
            break;
        case 2:
            unqGetValue((GamUnqMan *)g_gamMan.m_unq, gamGetUid(&g_gamMan, targetOid), 0x72, &emyCategory);
            hitKind = 0;
            switch ((unsigned short)emyCategory) {
            case 3:
                hitKind = 1;
                break;
            case 4:
                hitKind = 5;
                break;
            case 5:
                hitKind = 6;
                break;
            case 6:
                hitKind = 7;
                break;
            case 7:
                hitKind = 8;
                break;
            case 8:
                hitKind = 9;
                break;
            case 9:
                hitKind = 2;
                break;
            case 10:
                hitKind = 0xA;
                break;
            case 0:
            case 1:
            case 2:
                hitKind = 0;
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
    dmgParams[2] = hitKind;
    switch (hitKind) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        gamGetPos(&g_gamMan, targetOid, pos);
        dmgParams[0] = power;
        dmgParams[1] = atkType;
        damageStart((int)targetOid, (void *)attackerOid, dmgParams, hitTier);
        return;
    case 3:
        damageHitDog(attackerOid, atkType);
        return;
    case 4:
        damageHitPlayer(attackerOid, atkType);
        break;
    }
}

static inline void getActorPos(float *out, const DogActor *actor)
{
    out[0] = actor->m_pos.m_x;
    out[1] = actor->m_pos.m_y;
    out[2] = actor->m_pos.m_z;
}

static inline void getActorRot(float *out, const DogActor *actor)
{
    out[0] = actor->m_rot.m_x;
    out[1] = actor->m_rot.m_y;
    out[2] = actor->m_rot.m_z;
}

static inline bool isFlgOn(unsigned int flg, unsigned int bits)
{
    return (flg & bits) != 0;
}

// Damage to the dog: subtracts it from the dog's HP (unless flag 0x400 makes
// it invulnerable) and plays the hit sound for its share of the maximum HP.
extern "C" void damageHitDog(unsigned int attacker, int hit)
{
    unsigned short maxHp;
    unsigned short dogHp;
    float pos[4] __attribute__((aligned(16)));
    float dogPos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    GamMan *game = &g_gamMan;
    int mode = game->m_inuMode;
    if (mode != 1 || g_magSystem.getBwnState() == 0xA) {
        return;
    }
    ACHRstat *dog = game->m_dog;
    unsigned int oid = dog->getOID();
    int damage = damageCalc(attacker, oid, hit);
    gamGetValue(game, oid, 0x1C, &maxHp);
    gamGetValue(game, oid, 0x1B, &dogHp);
    DogActor *actor = g_magSystem.m_scene.getActor(gamGetChrID(game, attacker));
    getActorRot(rot, actor);
    getActorPos(pos, actor);
    gamGetPos(game, oid, dogPos);
    vecToYaw(dogPos[0] - pos[0], dogPos[2] - pos[2]);
    int percent = damage * 100 / maxHp;
    int effect;
    if (percent > 50) {
        effect = 0;
    } else if (percent > 25) {
        effect = 1;
    } else {
        effect = 2;
    }
    if (hit == 0x25 || hit == 0x2D) {
        effect = -1;
    }
    unsigned int flg = dog->getFlg();
    if (damage < dogHp) {
        if (!isFlgOn(flg, 0x400)) {
            dogHp -= damage;
            gamSetValue(&g_gamMan, oid, 0x1B, &dogHp);
        }
        switch (effect) {
        case 0:
        case 1:
            bwnDamage(1, damage);
            break;
        case 2:
            bwnDamage(0, damage);
            break;
        }
    } else {
        if (!isFlgOn(flg, 0x400)) {
            dogHp = 0;
            gamSetValue(&g_gamMan, oid, 0x1B, &dogHp);
        }
    }
}

extern "C" void damageHitPlayer(unsigned int theAttacker, int theHit)
{
    unsigned short pcHp;
    float yaw;
    TskVec4 from;
    TskVec4 pcPos;
    ACHRstat *pcStat = g_gamMan.getPCPtr();
    if (g_magSystem.getPcState() == 9) return;
#ifdef ROR_ENHANCE
    if (ror_enhance_mercy()) return;
#endif
    int damage = damageCalc(theAttacker, pcStat->getOID(), theHit);
#ifdef ROR_ENHANCE
    damage = ror_enhance_hurt(damage);
#endif
    gamGetPcStat(&g_gamMan, 0x1B, &pcHp);
    DogActor *actor = &g_magSystem.getScene()->m_actor[gamGetChrID(&g_gamMan, theAttacker)];
    from.f[0] = actor->m_pos.m_x;
    from.f[1] = actor->m_pos.m_y;
    from.f[2] = actor->m_pos.m_z;
    vu0CopyVector(pcPos.f, g_gamMan.m_pcPos);
    float dir = atan2f(from.f[0] - pcPos.f[0], from.f[2] - pcPos.f[2]);
    gamGetCurRotY(&g_gamMan, getPCOid(&g_gamMan), &yaw);
    int react = !pcStat->checkFlg(0x800);
    if (pcHp > damage) {
        if (!pcStat->checkFlg(0x400)) {
            pcHp -= damage;
            gamSetPcStat(&g_gamMan, 0x1B, &pcHp);
        }
        int kind = s_damageHitReactKinds[theHit];
        switch (kind) {
        case 2:
            if (ABS(wrapPi(dir - yaw)) > 1.57079632679489661923) {
                scenePcDamage(g_magSystem.getScene(), 4, react);
            } else {
                scenePcDamage(g_magSystem.getScene(), 5, react);
            }
            break;
        case 9:
            if (emyManGetNorGrabSide(&g_emyManager, theAttacker)) {
                scenePcDamage(g_magSystem.getScene(), 11, react);
            } else {
                scenePcDamage(g_magSystem.getScene(), 9, react);
            }
            break;
        case 10:
            if (emyManGetHfmRideSide(&g_emyManager, theAttacker)) {
                scenePcDamage(g_magSystem.getScene(), 12, react);
            } else {
                scenePcDamage(g_magSystem.getScene(), 10, react);
            }
            break;
        default:
            scenePcDamage(g_magSystem.getScene(), kind, react);
            break;
        }
    } else {
        if (!pcStat->checkFlg(0x400)) {
            pcHp = 0;
            gamSetPcStat(&g_gamMan, 0x1B, &pcHp);
        }
        int *taskID = &g_gamMan.m_seqEvtTaskID;
        int mode = g_magSystem.getPcState();
        scenePcDamage(g_magSystem.getScene(), 3, react);
        if (taskIsAlive(&g_gamTaskMan, *taskID) == 0) {
            TskFrameFunc *task = static_cast<TskFrameFunc *>(::operator new(sizeof(TskFrameFunc)));
            frameFuncCtor(task, 0xE, reinterpret_cast<void *>(mode), 0);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, taskID, 0x11);
        }
    }
}

extern "C" int damageCalcByPlayer(int targetOid, int hitKind)
{
    int info[4];

    gamGetPcStat(&g_gamMan, 1, info);
    return damageCalc(info[0], targetOid, hitKind);
}

extern "C" int damageCalc(int attacker, int target, int hit)
{
    struct {
        unsigned short targetUid;
        unsigned short attackerUid;
        unsigned short power;
        unsigned short defense;
        int bonus;
        float multiplier;
        unsigned short weaponUid;
    } calcVars;
    GamMan *game = &g_gamMan;
    gamGetValue(game, target, 2, &calcVars.targetUid);
    gamGetValue(game, attacker, 2, &calcVars.attackerUid);

    unsigned int kind = (static_cast<unsigned int>(attacker) >> 23) & 0x1F;
    if (kind == 0) {
        gamGetPcStat(game, 0x1D, &calcVars.power);
        calcVars.weaponUid = game->getPcEquipItem();
        if (calcVars.weaponUid != 0xA00 && hit != 7) {
            goto weaponStats;
        }
        goto unarmed;
    } else if (kind == 2) {
        gamGetValue(game, attacker, 0x1D, &calcVars.power);
        gamGetValue(game, attacker, 0x66, &calcVars.weaponUid);
        if (calcVars.weaponUid == 0xA00 || calcVars.weaponUid == 0) {
            goto unarmed;
        }
weaponStats:
        {
            void *unq = game->m_unq;
            unqGetValue((GamUnqMan *)unq, calcVars.weaponUid, 0x2A, &calcVars.bonus);
            unqGetValue((GamUnqMan *)unq, calcVars.weaponUid, 0x2B, &calcVars.multiplier);
        }
        goto calculate;
    } else if (kind == 5) {
        gamGetValue(game, attacker, 2, &calcVars.weaponUid);
        void *unq = game->m_unq;
        unqGetValue((GamUnqMan *)unq, calcVars.weaponUid, 0x2A, &calcVars.bonus);
        unqGetValue((GamUnqMan *)unq, calcVars.weaponUid, 0x2B, &calcVars.multiplier);
        int factor = utlRandRange(70, 100);
        return static_cast<int>(calcVars.multiplier * factor / 100.0f) * calcVars.bonus;
    } else {
        gamGetValue(game, attacker, 0x1D, &calcVars.power);
    }
unarmed:
    calcVars.bonus = 0;
    calcVars.multiplier = 1.0f;

calculate:
    unqGetValue(g_gamMan.getUnqMan(), calcVars.targetUid, 0x1E, &calcVars.defense);
    float defense = calcVars.defense * static_cast<float>(utlRandRange(90, 110)) / 100.0f;
    float factor;
    switch (hit) {
    case 1:
        factor = utlRandRange(5, 20);
        break;
    case 2:
        factor = utlRandRange(5, 20);
        break;
    case 7:
        factor = utlRandRange(200, 250);
        break;
    case 3:
        factor = utlRandRange(130, 170);
        break;
    case 4:
        factor = utlRandMean(90, 110, 3);
        break;
    case 5:
        factor = utlRandAround(70, 160, 100, 8);
        break;
    case 8:
        factor = utlRandRange(60, 140);
        break;
    case 9:
        factor = utlRandRange(80, 160);
        break;
    case 11:
        factor = utlRandAround(100, 400, 300, 8);
        break;
    case 13:
        factor = utlRandRange(80, 90);
        break;
    case 17:
        factor = utlRandRange(75, 85);
        break;
    case 6:
    case 12:
    case 21:
    case 22:
        factor = 0.0f;
        break;
    case 23:
        factor = utlRandRange(80, 150);
        break;
    case 24:
        factor = utlRandRange(200, 260);
        break;
    case 19:
        factor = utlRandRange(90, 110);
        break;
    case 20:
        factor = utlRandRange(140, 160);
        break;
    case 38:
        factor = utlRandRange(90, 110);
        break;
    case 39:
        factor = utlRandRange(90, 120);
        break;
    case 40:
        factor = utlRandRange(150, 180);
        break;
    case 41:
        factor = utlRandRange(60, 70);
        break;
    case 42:
        factor = utlRandRange(60, 70);
        break;
    case 43:
        factor = utlRandRange(90, 100);
        break;
    case 44:
        factor = utlRandRange(70, 80);
        break;
    case 34:
        factor = utlRandRange(90, 100);
        break;
    case 35:
        factor = utlRandRange(180, 220);
        break;
    case 36:
        factor = utlRandRange(70, 80);
        break;
    case 37:
    case 45:
        factor = 200.0f;
        break;
    case 29:
        factor = utlRandRange(100, 120);
        break;
    case 30:
        factor = utlRandRange(80, 90);
        break;
    case 31:
        factor = utlRandRange(100, 120);
        break;
    case 32:
        factor = utlRandRange(80, 90);
        break;
    case 47:
        factor = utlRandRange(40, 100);
        break;
    case 48:
        factor = utlRandRange(40, 100);
        break;
    case 49:
        factor = utlRandRange(60, 80);
        break;
    case 50:
        factor = utlRandRange(30, 40);
        break;
    case 15:
    case 16:
    case 33:
    case 46:
    case 51:
        factor = utlRandRange(80, 120);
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
    int damage = static_cast<int>(calcVars.power * factor / 100.0f * calcVars.multiplier);
    damage += calcVars.bonus;
    damage -= static_cast<int>(defense);
#ifdef ROR_ENHANCE
    if (kind == 0) damage = ror_enhance_damage(target, damage);
#endif
    return damage < 0 ? 0 : damage;
}

extern "C" int damageFinish(TskDamage *self)
{
    if (self->m_flags & 8) {
        ACHRstat *objStat = self->m_obj;
        objStat->m_flg &= ~0x200;
        int targetOid = self->m_oid;
        if (self->m_damage < 0x2710) {
            emyManPause(&g_emyManager, targetOid, 0);
            emyManStartFlag400(&g_emyManager, self->m_oid);
            return 1;
        }
        emyManStopMove(&g_emyManager, targetOid);
        achrEndTasks(self->m_obj);
        return 1;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", D_002FEE90);

INCLUDE_RODATA("asm/nonmatchings/unk/TskDamage", s_damageHitReactKinds);
