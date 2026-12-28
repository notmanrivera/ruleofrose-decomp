#include "include_asm.h"
#include "unk/TskAttack.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
#include "mag/magscene.h"
#include "game/gamsnd.h"
#include "game/gamstat.h"
extern "C" int utlRandRange(int, int);
extern "C" int gamGetValue(GamMan *, unsigned int, int, void *);
typedef int (TskAttack::*TskAttackFunc)();
extern TskAttackFunc s_attackClawFunc;
extern TskAttackFunc s_attackVomitFunc;
extern TskAttackFunc s_attackVomitAltFunc;
extern TskAttackFunc s_attackWeaponFunc;
extern TskAttackFunc s_attackThrowFunc;
extern TskAttackFunc s_attackWeaponAltFunc;

extern "C" void attackInit(TskAttack *, int, int);

TskAttack::TskAttack(int theOid, void *theParam)
{
    memset(&m_func, 0, 8);
    m_oid = theOid;
    attackInit(this, theOid, (int)theParam);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", s_attackClawFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", s_attackVomitFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", s_attackVomitAltFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", s_attackWeaponFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", s_attackThrowFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", s_attackWeaponAltFunc);

extern "C" void attackInit(TskAttack *attack, int unusedArg, int paramPtr)
{
    TskAttackParam *param = (TskAttackParam *)paramPtr;
    float rot[4];

    attack->m_frame = 0;
    attack->m_step = 0;
    ACHRstat *obj = g_gamMan.getACHRstat(attack->m_oid);
    attack->m_obj = obj;
    attack->m_chrID = obj->m_chrID;
    attack->m_atkKind = param->m_kind;
    attack->m_targetOid = param->m_targetOid;
    gamGetRot(&g_gamMan, attack->m_oid, rot);

    switch (attack->m_atkKind) {
    case 46:
        attack->m_hitRange = param->m_hitRange;
        attack->m_mtnNo = param->m_mtnNo;
        attack->m_hitStart = 0x18;
        attack->m_hitEnd = 0x2B;
        attack->m_func = s_attackClawFunc;
        break;
    case 47:
        attack->m_hitRange = param->m_hitRange;
        attack->m_mtnNo = param->m_mtnNo;
        attack->m_hitStart = 0x23;
        attack->m_hitEnd = 0x37;
        attack->m_func = s_attackVomitFunc;
        break;
    case 48:
        attack->m_hitRange = param->m_hitRange;
        attack->m_mtnNo = param->m_mtnNo;
        attack->m_hitStart = 0x23;
        attack->m_hitEnd = 0x86;
        attack->m_func = s_attackVomitAltFunc;
        break;
    case 18: {
        unsigned short attr;
        unsigned short uid;
        gamGetValue(&g_gamMan, attack->m_oid, 0x66, &uid);
        unqGetValue(g_gamMan.getUnqMan(), uid, 0x28, &attr);
        if (attr == 4) {
            if (utlRandRange(0, 100) < 50) {
                attack->m_mtnNo = 0x42;
                attack->m_hitStart = 0x10;
                attack->m_hitEnd = 0x14;
            } else {
                attack->m_mtnNo = 0x43;
                attack->m_hitStart = 0x1E;
                attack->m_hitEnd = 0x2B;
            }
        } else {
            attack->m_mtnNo = 0x44;
            attack->m_hitStart = 0x14;
            attack->m_hitEnd = 0x17;
        }
        attack->m_func = s_attackWeaponFunc;
        break;
    }
    case 19: {
        attack->m_mtnNo = 0x51;
        attack->m_hitStart = 0x1C;
        attack->m_hitEnd = 0x21;
        attack->m_weaponOid = param->m_weaponOid;
        int chrId = gamGetChrID(&g_gamMan, attack->m_weaponOid);
        char *sys = (char *)&g_magSystem;
        scenePlayMotion((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), chrId, 9, 0, 0, attack->m_weaponOid, 0.016666694f);
        attack->m_func = s_attackWeaponFunc;
        break;
    }
    case 20: {
        attack->m_mtnNo = 0x52;
        attack->m_hitStart = 0x20;
        attack->m_hitEnd = 0x26;
        attack->m_weaponOid = param->m_weaponOid;
        int chrId = gamGetChrID(&g_gamMan, attack->m_weaponOid);
        char *sys = (char *)&g_magSystem;
        scenePlayMotion((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), chrId, 10, 0, 0, attack->m_weaponOid, 0.016666694f);
        attack->m_func = s_attackWeaponFunc;
        break;
    }
    case 21: {
        unsigned short attr;
        unsigned short uid;
        int kind;
        gamGetValue(&g_gamMan, attack->m_oid, 0x66, &uid);
        gamGetValue(&g_gamMan, attack->m_oid, 0x67, &attack->m_itemOid);
        unqGetValue(g_gamMan.getUnqMan(), uid, 0x28, &attr);
        attack->m_mtnNo = 0x45;
        attack->m_hitStart = 0x2E;
        unqGetValue(g_gamMan.getUnqMan(), uid, 0x1B, &kind);
        if (kind == 3) {
            attack->m_hitRange = 70.0f;
        } else if (kind == 2) {
            attack->m_hitRange = 50.0f;
        } else {
            attack->m_hitRange = 20.0f;
        }
        attack->m_throwAngle = param->m_throwAngle;
        attack->m_throwSpeed = param->m_throwSpeed;
        attack->m_func = s_attackThrowFunc;
        break;
    }
    case 38:
        attack->m_mtnNo = 0x14;
        attack->m_hitRange = 110.0f;
        attack->m_hitStart = 0xE;
        attack->m_hitEnd = 0x11;
        attack->m_func = s_attackWeaponAltFunc;
        break;
    case 39:
        attack->m_mtnNo = 0x15;
        attack->m_hitRange = 110.0f;
        attack->m_hitStart = 0x8;
        attack->m_hitEnd = 0xB;
        attack->m_func = s_attackWeaponAltFunc;
        break;
    case 40:
        attack->m_mtnNo = 0x16;
        attack->m_hitRange = 120.0f;
        attack->m_hitStart = 0x4B;
        attack->m_hitEnd = 0x4E;
        attack->m_func = s_attackWeaponAltFunc;
        break;
    }
}

void TskAttack::term()
{
}

int TskAttack::exec(int, int, void *)
{
    if (m_func == 0 || m_oid == -1) {
        return 0;
    }
    return (this->*m_func)();
}

int TskAttack::tickTimer()
{
    return m_timer-- < 1;
}

void TskAttack::create(int theOid, void *theParam)
{
    ACHRstat *obj = g_gamMan.getACHRstat(theOid);
    achrEndTasks(obj);
    int *slot = &obj->m_actionTaskID;
    TskAttack *tsk = new TskAttack(theOid, theParam);
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, tsk, 0, slot, 0x11);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEB40);
