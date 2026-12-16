#include "include_asm.h"
#include "unk/TskAttack.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
extern "C" int func_0010423C(int, int);
extern "C" int func_001CBE38(int, unsigned int);
extern "C" int func_001D06B8(int, unsigned int, int);
extern "C" int func_001D1C80(GamMan *, unsigned int, int, void *);
extern "C" int func_001DC48C(void *, unsigned short, int, void *);
extern "C" void func_00133144(MagScene *, int, int, int, int, int, float);
typedef int (TskAttack::*TskAttackFunc)();
extern TskAttackFunc D_002FEA90;
extern TskAttackFunc D_002FEA98;
extern TskAttackFunc D_002FEAA0;
extern TskAttackFunc D_002FEAA8;
extern TskAttackFunc D_002FEAB0;
extern TskAttackFunc D_002FEAB8;

extern "C" void func_001DA07C(void *);
extern "C" int func_001E71FC(int, int, int, int, int, int, int, int, int);
extern "C" void func_001F98C0(TskAttack *, int, int);
extern int D_007A3D80;

TskAttack::TskAttack(int theOid, void *theParam)
{
    memset(&m_func, 0, 8);
    m_oid = theOid;
    func_001F98C0(this, theOid, (int)theParam);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEA90);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEA98);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAA0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAA8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAB0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAB8);

extern "C" void func_001F98C0(TskAttack *arg0, int arg1, int arg2)
{
    TskAttackParam *param = (TskAttackParam *)arg2;
    float rot[4];

    arg0->m_unk1C = 0;
    arg0->m_unk20 = 0;
    ACHRstat *obj = D_007812C0.getACHRstat(arg0->m_oid);
    arg0->m_obj = obj;
    arg0->m_chrID = obj->m_chrID;
    arg0->m_unk3C = param->m_kind;
    arg0->m_targetOid = param->m_targetOid;
    func_001D06B8((int)&D_007812C0, arg0->m_oid, (int)rot);

    switch (arg0->m_unk3C) {
    case 46:
        arg0->m_unk40 = param->m_unk28;
        arg0->m_mtnNo = param->m_mtnNo;
        arg0->m_unk44 = 0x18;
        arg0->m_unk48 = 0x2B;
        arg0->m_func = D_002FEA90;
        break;
    case 47:
        arg0->m_unk40 = param->m_unk28;
        arg0->m_mtnNo = param->m_mtnNo;
        arg0->m_unk44 = 0x23;
        arg0->m_unk48 = 0x37;
        arg0->m_func = D_002FEA98;
        break;
    case 48:
        arg0->m_unk40 = param->m_unk28;
        arg0->m_mtnNo = param->m_mtnNo;
        arg0->m_unk44 = 0x23;
        arg0->m_unk48 = 0x86;
        arg0->m_func = D_002FEAA0;
        break;
    case 18: {
        unsigned short attr;
        unsigned short uid;
        func_001D1C80(&D_007812C0, arg0->m_oid, 0x66, &uid);
        func_001DC48C(D_007812C0.m_unq, uid, 0x28, &attr);
        if (attr == 4) {
            if (func_0010423C(0, 100) < 50) {
                arg0->m_mtnNo = 0x42;
                arg0->m_unk44 = 0x10;
                arg0->m_unk48 = 0x14;
            } else {
                arg0->m_mtnNo = 0x43;
                arg0->m_unk44 = 0x1E;
                arg0->m_unk48 = 0x2B;
            }
        } else {
            arg0->m_mtnNo = 0x44;
            arg0->m_unk44 = 0x14;
            arg0->m_unk48 = 0x17;
        }
        arg0->m_func = D_002FEAA8;
        break;
    }
    case 19: {
        arg0->m_mtnNo = 0x51;
        arg0->m_unk44 = 0x1C;
        arg0->m_unk48 = 0x21;
        arg0->m_unk50 = param->m_unk14;
        int chrId = func_001CBE38((int)&D_007812C0, arg0->m_unk50);
        char *sys = (char *)&D_006E9840;
        func_00133144((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), chrId, 9, 0, 0, arg0->m_unk50, 0.016666694f);
        arg0->m_func = D_002FEAA8;
        break;
    }
    case 20: {
        arg0->m_mtnNo = 0x52;
        arg0->m_unk44 = 0x20;
        arg0->m_unk48 = 0x26;
        arg0->m_unk50 = param->m_unk14;
        int chrId = func_001CBE38((int)&D_007812C0, arg0->m_unk50);
        char *sys = (char *)&D_006E9840;
        func_00133144((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), chrId, 10, 0, 0, arg0->m_unk50, 0.016666694f);
        arg0->m_func = D_002FEAA8;
        break;
    }
    case 21: {
        unsigned short attr;
        unsigned short uid;
        int kind;
        func_001D1C80(&D_007812C0, arg0->m_oid, 0x66, &uid);
        func_001D1C80(&D_007812C0, arg0->m_oid, 0x67, &arg0->m_unk4C);
        func_001DC48C(D_007812C0.m_unq, uid, 0x28, &attr);
        arg0->m_mtnNo = 0x45;
        arg0->m_unk44 = 0x2E;
        func_001DC48C(D_007812C0.m_unq, uid, 0x1B, &kind);
        if (kind == 3) {
            arg0->m_unk40 = 70.0f;
        } else if (kind == 2) {
            arg0->m_unk40 = 50.0f;
        } else {
            arg0->m_unk40 = 20.0f;
        }
        arg0->m_unk54 = param->m_unk0C;
        arg0->m_unk58 = param->m_unk10;
        arg0->m_func = D_002FEAB0;
        break;
    }
    case 38:
        arg0->m_mtnNo = 0x14;
        arg0->m_unk40 = 110.0f;
        arg0->m_unk44 = 0xE;
        arg0->m_unk48 = 0x11;
        arg0->m_func = D_002FEAB8;
        break;
    case 39:
        arg0->m_mtnNo = 0x15;
        arg0->m_unk40 = 110.0f;
        arg0->m_unk44 = 0x8;
        arg0->m_unk48 = 0xB;
        arg0->m_func = D_002FEAB8;
        break;
    case 40:
        arg0->m_mtnNo = 0x16;
        arg0->m_unk40 = 120.0f;
        arg0->m_unk44 = 0x4B;
        arg0->m_unk48 = 0x4E;
        arg0->m_func = D_002FEAB8;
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
    char *obj = (char *)D_007812C0.getACHRstat(theOid);
    func_001DA07C(obj);
    obj += 0x3E0;
    TskAttack *tsk = new TskAttack(theOid, theParam);
    func_001E71FC((int)&D_007A3D80, 1, -1, 1, 0, (int)tsk, 0, (int)obj, 0x11);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEB40);
