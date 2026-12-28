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

extern "C" void attackInit(TskAttack *arg0, int arg1, int arg2)
{
    TskAttackParam *param = (TskAttackParam *)arg2;
    float rot[4];

    arg0->m_frame = 0;
    arg0->m_step = 0;
    ACHRstat *obj = g_gamMan.getACHRstat(arg0->m_oid);
    arg0->m_obj = obj;
    arg0->m_chrID = obj->m_chrID;
    arg0->m_atkKind = param->m_kind;
    arg0->m_targetOid = param->m_targetOid;
    gamGetRot(&g_gamMan, arg0->m_oid, rot);

    switch (arg0->m_atkKind) {
    case 46:
        arg0->m_hitRange = param->m_hitRange;
        arg0->m_mtnNo = param->m_mtnNo;
        arg0->m_hitStart = 0x18;
        arg0->m_hitEnd = 0x2B;
        arg0->m_func = s_attackClawFunc;
        break;
    case 47:
        arg0->m_hitRange = param->m_hitRange;
        arg0->m_mtnNo = param->m_mtnNo;
        arg0->m_hitStart = 0x23;
        arg0->m_hitEnd = 0x37;
        arg0->m_func = s_attackVomitFunc;
        break;
    case 48:
        arg0->m_hitRange = param->m_hitRange;
        arg0->m_mtnNo = param->m_mtnNo;
        arg0->m_hitStart = 0x23;
        arg0->m_hitEnd = 0x86;
        arg0->m_func = s_attackVomitAltFunc;
        break;
    case 18: {
        unsigned short attr;
        unsigned short uid;
        gamGetValue(&g_gamMan, arg0->m_oid, 0x66, &uid);
        unqGetValue(g_gamMan.getUnqMan(), uid, 0x28, &attr);
        if (attr == 4) {
            if (utlRandRange(0, 100) < 50) {
                arg0->m_mtnNo = 0x42;
                arg0->m_hitStart = 0x10;
                arg0->m_hitEnd = 0x14;
            } else {
                arg0->m_mtnNo = 0x43;
                arg0->m_hitStart = 0x1E;
                arg0->m_hitEnd = 0x2B;
            }
        } else {
            arg0->m_mtnNo = 0x44;
            arg0->m_hitStart = 0x14;
            arg0->m_hitEnd = 0x17;
        }
        arg0->m_func = s_attackWeaponFunc;
        break;
    }
    case 19: {
        arg0->m_mtnNo = 0x51;
        arg0->m_hitStart = 0x1C;
        arg0->m_hitEnd = 0x21;
        arg0->m_weaponOid = param->m_weaponOid;
        int chrId = gamGetChrID(&g_gamMan, arg0->m_weaponOid);
        char *sys = (char *)&g_magSystem;
        scenePlayMotion((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), chrId, 9, 0, 0, arg0->m_weaponOid, 0.016666694f);
        arg0->m_func = s_attackWeaponFunc;
        break;
    }
    case 20: {
        arg0->m_mtnNo = 0x52;
        arg0->m_hitStart = 0x20;
        arg0->m_hitEnd = 0x26;
        arg0->m_weaponOid = param->m_weaponOid;
        int chrId = gamGetChrID(&g_gamMan, arg0->m_weaponOid);
        char *sys = (char *)&g_magSystem;
        scenePlayMotion((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), chrId, 10, 0, 0, arg0->m_weaponOid, 0.016666694f);
        arg0->m_func = s_attackWeaponFunc;
        break;
    }
    case 21: {
        unsigned short attr;
        unsigned short uid;
        int kind;
        gamGetValue(&g_gamMan, arg0->m_oid, 0x66, &uid);
        gamGetValue(&g_gamMan, arg0->m_oid, 0x67, &arg0->m_itemOid);
        unqGetValue(g_gamMan.getUnqMan(), uid, 0x28, &attr);
        arg0->m_mtnNo = 0x45;
        arg0->m_hitStart = 0x2E;
        unqGetValue(g_gamMan.getUnqMan(), uid, 0x1B, &kind);
        if (kind == 3) {
            arg0->m_hitRange = 70.0f;
        } else if (kind == 2) {
            arg0->m_hitRange = 50.0f;
        } else {
            arg0->m_hitRange = 20.0f;
        }
        arg0->m_throwAngle = param->m_throwAngle;
        arg0->m_throwSpeed = param->m_throwSpeed;
        arg0->m_func = s_attackThrowFunc;
        break;
    }
    case 38:
        arg0->m_mtnNo = 0x14;
        arg0->m_hitRange = 110.0f;
        arg0->m_hitStart = 0xE;
        arg0->m_hitEnd = 0x11;
        arg0->m_func = s_attackWeaponAltFunc;
        break;
    case 39:
        arg0->m_mtnNo = 0x15;
        arg0->m_hitRange = 110.0f;
        arg0->m_hitStart = 0x8;
        arg0->m_hitEnd = 0xB;
        arg0->m_func = s_attackWeaponAltFunc;
        break;
    case 40:
        arg0->m_mtnNo = 0x16;
        arg0->m_hitRange = 120.0f;
        arg0->m_hitStart = 0x4B;
        arg0->m_hitEnd = 0x4E;
        arg0->m_func = s_attackWeaponAltFunc;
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
