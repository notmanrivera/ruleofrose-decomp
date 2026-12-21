#include "include_asm.h"
#include "unk/TskEnemyMove.h"
#include "unk/EffMan.h"
#include "unk/DisplayMessage.h"

extern float D_002FF230[];
extern float D_002FF240[];
extern int D_002FF250[];
extern float D_002FF260[];
extern float D_002FF270[];
extern int D_002FF280[];
extern const char D_002FF2F0[];
extern const char D_002FF2F8[];

extern "C" int func_001FD424(TskEnemyAct *arg0)
{
    DogActor *actor = &D_006FE6A0[arg0->m_chrID];
    switch (arg0->m_step) {
    case 0:
        emyPlaySound(arg0->m_oid, 0xB);
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->func_0010A650());
        arg0->m_step = 1;
        arg0->m_timer = 0;
        break;
    case 1: {
        int cur = arg0->m_timer;
        int start = arg0->m_unk44;
        int end = arg0->m_unk48;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            int hit = 0;
            unsigned int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
            if (D_006E9840.func_00118FEC() != 9 &&
                func_00169F94(arg0->m_oid, 1U, pcOid, arg0->m_unk40) != 0) {
                hit = 1;
                func_001FAC60(0xB, arg0->m_oid, 0, 0, arg0->m_unk3C, pcOid, 0);
            }
            unsigned int dogOid = D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0;
            if (D_006E9840.func_00119090() != 0xA &&
                D_006E9840.func_00119090() != 0xD &&
                func_00169F94(arg0->m_oid, 1U, dogOid, arg0->m_unk40) != 0) {
                hit = 1;
                func_001FAC60(0xB, arg0->m_oid, 0, 0, arg0->m_unk3C, dogOid, 0);
            }
            if (hit != 0) {
                emyPlaySound(arg0->m_oid, 1);
            }
        }
        if (arg0->m_timer == arg0->m_unk48) {
            arg0->m_step = 3;
        }
        break;
    }
    case 2:
        if (arg0->m_timer == 30) {
            return 1;
        }
        break;
    case 3:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FD6BC(TskEnemyAct *arg0)
{
    DogActor *actor = &D_006FE6A0[arg0->m_chrID];
    switch (arg0->m_step) {
    case 0:
        emyPlaySound(arg0->m_oid, 0xB);
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->func_0010A650());
        arg0->m_step++;
        arg0->m_timer = 0;
        break;
    case 1: {
        int cur = arg0->m_timer;
        int start = arg0->m_unk44;
        int end = arg0->m_unk48;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            unsigned short uid;
            unsigned short hitType;
            unsigned int wepOid;
            float range;
            int hit = 0;
            func_001D1C80(&D_007812C0, arg0->m_oid, 0x66, &uid);
            func_001D1C80(&D_007812C0, arg0->m_oid, 0x67, &wepOid);
            func_001DC48C(D_007812C0.getUnqMan(), uid, 0x22, &hitType);
            func_001DC48C(D_007812C0.getUnqMan(), uid, 0x30, &range);
            unsigned int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
            if (D_006E9840.func_00118FEC() != 9 &&
                func_00169F94(wepOid, hitType, pcOid, range) != 0) {
                hit = 1;
                func_001FAC60(0xB, arg0->m_oid, 0, 0, arg0->m_unk3C, pcOid, 0);
            }
            unsigned int dogOid = D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0;
            if (D_006E9840.func_00119090() != 0xA &&
                D_006E9840.func_00119090() != 0xD &&
                func_00169F94(wepOid, hitType, dogOid, range) != 0) {
                hit = 1;
                func_001FAC60(0xB, arg0->m_oid, 0, 0, arg0->m_unk3C, dogOid, 0);
            }
            if (hit != 0) {
                emyPlaySound(arg0->m_oid, 3);
            }
        }
        if (arg0->m_timer == arg0->m_unk48) {
            arg0->m_step = 20;
        }
        break;
    }
    case 10:
        if (arg0->m_timer == 30) {
            return 1;
        }
        break;
    case 20:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

struct TskEnemyThrowParam {
    float m_v[8];
};

extern "C" int func_001FD9BC(TskEnemyAct *arg0)
{
    float rot[4];
    float pos[4];
    float mtx[4][4];
    float offset[4];
    TskEnemyThrowParam motion;
    TskEnemyThrowParam temp;
    DogActor *actor = D_006FBD80.getActor(arg0->m_chrID);
    switch (arg0->m_step) {
    case 0:
        emyPlaySound(arg0->m_oid, 0xB);
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->func_0010A650());
        arg0->m_step++;
        arg0->m_timer = 0;
        break;
    case 1:
        if (arg0->m_timer >= arg0->m_unk44) {
            int index = func_001CBE38(&D_007812C0, arg0->m_unk4C);
            D_006E9840.attachActor(index, -1, 0);
            func_001D06B8(&D_007812C0, arg0->m_oid, rot);
            int bone = D_006FBD80.getActor(arg0->m_chrID)->getNodeIndexByName("p_hn_r");
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            D_006FBD80.getActor(arg0->m_chrID)->vfunc17(mtx, bone);
            pos[0] = mtx[3][0] + offset[0];
            pos[1] = mtx[3][1] + offset[1];
            pos[2] = mtx[3][2] + offset[2];
            func_001D06B8(&D_007812C0, arg0->m_oid, rot);
            func_001CFBE4(&D_007812C0, arg0->m_unk4C, pos);
            float vx = sinf(rot[1]) * arg0->m_unk58[0];
            float vz = cosf(rot[1]) * arg0->m_unk58[0];
            float len = sqrtf(vx * vx + vz * vz);
            memset(&temp, 0, sizeof(temp));
            temp.m_v[0] = vx;
            float vy = len * cosf(arg0->m_unk54f);
            temp.m_v[2] = vz;
            temp.m_v[4] = 1.0f;
            temp.m_v[1] = vy;
            motion = temp;
            func_001CFE78(&D_007812C0, arg0->m_unk4C, rot);
            func_001331F4(&D_006FBD80, index, 1, 0, 0, 0, 0.016666695f);
            CmnITask *task = (CmnITask *)operator new(0x80);
            func_001EEAEC(task, arg0->m_unk4C, &motion);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, 0, 1);
            arg0->m_step = 20;
        }
        break;
    case 10:
        if (arg0->m_timer == 30) {
            return 1;
        }
        break;
    case 20:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FDDB8(TskEnemyAct *arg0)
{
    float pos0[4];
    float pos1[4];
    float baseYaw = D_006FE6A0[arg0->m_chrID].func_0010A650();
    func_001D890C(arg0->m_obj, pos0);
    for (int i = 0; i < 3; i++) {
        float yaw = baseYaw - D_002FF230[i];
        if (yaw < -3.14159265358979323846) {
            yaw += 2.0 * 3.14159265358979323846;
        }
        if (yaw > 3.14159265358979323846) {
            yaw -= 2.0 * 3.14159265358979323846;
        }
        float dist = D_002FF240[i];
        pos1[0] = pos0[0] + sinf(yaw) * dist;
        pos1[2] = pos0[2] + cosf(yaw) * dist;
        pos1[1] = 0.0f;
        if (func_001D7F48(&D_007812C0, pos1, 0) != 0 &&
            func_001D5A0C(&D_007812C0, pos1, arg0->m_oid, 0, 0, 0) == 0) {
            return D_002FF250[i];
        }
    }
    arg0->m_flags |= 8;
    return arg0->m_step;
}

extern "C" int func_001FDF8C(TskEnemyAct *arg0)
{
    float pos0[4];
    float pos1[4];
    float baseYaw = D_006FE6A0[arg0->m_chrID].func_0010A650();
    func_001D890C(arg0->m_obj, pos0);
    for (int i = 0; i < 3; i++) {
        float yaw = baseYaw - D_002FF260[i];
        if (yaw < -3.14159265358979323846) {
            yaw += 2.0 * 3.14159265358979323846;
        }
        if (yaw > 3.14159265358979323846) {
            yaw -= 2.0 * 3.14159265358979323846;
        }
        float dist = D_002FF270[i];
        pos1[0] = pos0[0] + sinf(yaw) * dist;
        pos1[2] = pos0[2] + cosf(yaw) * dist;
        pos1[1] = 0.0f;
        if (func_001D7F48(&D_007812C0, pos1, 0) != 0 &&
            func_001D5A0C(&D_007812C0, pos1, arg0->m_oid, 0, 0, 0) == 0) {
            return D_002FF280[i];
        }
    }
    arg0->m_flags |= 8;
    return arg0->m_step;
}

static inline int chkFlag3EC(const ACHRstat *obj, int mask)
{
    return (obj->m_damageFlg[0] & mask) ? 1 : 0;
}

extern "C" int func_001FE160(TskEnemyAct *arg0)
{
    float rot[4];

    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0: {
            arg0->m_mtnNo = 0x27;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 3), 0);
            int prob = 80;
            int f = arg0->m_obj->m_damageFlg[0];
            if (!(f & 0x800)) {
                prob = (f & 0x400) ? 40 : 10;
            }
            if (func_0010423C(0, 99) < prob) {
                arg0->m_step = func_001FDDB8(arg0) - 1;
            } else {
                arg0->m_flags |= 8;
            }
            break;
        }
        case 10:
            arg0->m_mtnNo = 0x27;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 3), 0);
            if (func_0010423C(0, 99) < 10) {
                arg0->m_step = func_001FDF8C(arg0) - 1;
            } else {
                arg0->m_flags |= 8;
            }
            break;
        case 5000:
            arg0->m_mtnNo = 0x49;
            arg0->m_flags |= 8;
            break;
        case 5001:
            arg0->m_mtnNo = 6;
            arg0->m_flags |= 8;
            break;
        case 5002:
            arg0->m_mtnNo = 0x4A;
            arg0->m_flags |= 8;
            break;
        case 5003:
            arg0->m_mtnNo = 0x4B;
            arg0->m_flags |= 8;
            break;
        case 20:
            arg0->m_mtnNo = 0x29;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 5), 0);
            break;
        case 21:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && func_0010423C(0, 99) < 50) {
                func_0016404C(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_obj->m_flg &= ~0x400;
            arg0->m_mtnNo = 0x2B;
            break;
        case 22:
            arg0->m_mtnNo = func_0010423C(0, 2) + 0x2B;
            break;
        case 23:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_obj->m_flg |= 0x400;
            arg0->m_mtnNo = 0x2A;
            arg0->m_flags |= 8;
            break;
        case 30:
            arg0->m_mtnNo = 0x2F;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 5), 0);
            break;
        case 31:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && func_0010423C(0, 99) < 50) {
                func_0016404C(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_obj->m_flg &= ~0x400;
            arg0->m_mtnNo = 0x31;
            break;
        case 32:
            arg0->m_mtnNo = func_0010423C(0, 2) + 0x31;
            break;
        case 33:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_obj->m_flg |= 0x400;
            arg0->m_mtnNo = 0x30;
            arg0->m_flags |= 8;
            break;
        case 60:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && func_0010423C(0, 99) < 50) {
                func_0016404C(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_mtnNo = 0x2E;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 4), 0);
            break;
        case 61:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_mtnNo = 0x30;
            arg0->m_flags |= 8;
            break;
        case 70:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && func_0010423C(0, 99) < 50) {
                func_0016404C(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_mtnNo = 0x28;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 4), 0);
            break;
        case 71:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_mtnNo = 0x2A;
            arg0->m_flags |= 8;
            break;
        case 80:
            arg0->m_mtnNo = 0x2E;
            arg0->m_flags |= 8;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 4), 0);
            break;
        case 10000:
        case 10010:
            arg0->m_mtnNo = 0x27;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        case 10001:
            arg0->m_mtnNo = 0x29;
            arg0->m_flags |= 8;
            break;
        case 10011:
            arg0->m_mtnNo = 0x2F;
            arg0->m_flags |= 8;
            break;
        case 10020:
            arg0->m_mtnNo = 0x29;
            arg0->m_flags |= 8;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        case 10030:
            arg0->m_mtnNo = 0x2F;
            arg0->m_flags |= 8;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        case 10060:
        case 10080:
            arg0->m_mtnNo = 0x2E;
            arg0->m_flags |= 8;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        case 10070:
            arg0->m_mtnNo = 0x28;
            arg0->m_flags |= 8;
            func_001F97C8(func_00163C74(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        }
        arg0->m_step++;
        if (arg0->m_obj->m_mtnTaskID == -1) {
            func_001D8964(arg0->m_obj, rot);
        } else {
            rot[1] = 32769.0f;
        }
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

struct TskEnemyDropParam {
    float m_x;
    float m_y;
    float m_z;
    int m_unk0C;
    int m_unk10;
};

extern "C" void func_001FE87C(ACHRstat *arg0, unsigned int arg1, int arg2, unsigned short arg3, int arg4)
{
    float mtx[4][4];
    float offset[4];
    unsigned int itemOid;
    unsigned short uid;
    float pos[4];
    TskEnemyDropParam dropParam;

    func_001DA228(arg0, 0x67, &itemOid);
    if (itemOid != 0) {
        int flags = arg0->m_damageFlg[0];
        int drop = 0;
        if (flags & 8) {
            if (flags & 0x10) {
                drop = 1;
            }
        }
        if (arg4 & 0x100) {
            drop = 1;
        }
        if (func_00163BE4(&D_007B2140, arg1) == 2) {
            uid = func_001CBEDC(&D_007812C0, itemOid);
            if (uid == 0xA2E && (arg3 == 0xBC3 || arg3 == 0xBC1)) {
                drop = 1;
            }
        }
        if (arg3 == 0xBC3 || drop != 0) {
            DogActor *actor = &D_006FE6A0[arg2];
            int bone = actor->getNodeIndexByName("p_hn_r");
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            actor->vfunc17(mtx, bone);
            pos[0] = mtx[3][0] + offset[0];
            pos[1] = mtx[3][1] + offset[1];
            pos[2] = mtx[3][2] + offset[2];
            func_001CFBE4(&D_007812C0, itemOid, pos);
            func_001D1410(&D_007812C0, itemOid, 0x04000000);
            D_006E9840.attachActor(func_001CBE38(&D_007812C0, itemOid), -1, 0);
            static const TskEnemyDropParam initParam = { 2.0f, -15.0f, 2.0f, 0, 0 };
            dropParam = initParam;
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, new TskMovePhysic(itemOid, &dropParam), 0, 0, 1);
            uid = 0xA00;
            func_001DA740(arg0, 0x66, &uid);
            itemOid = 0;
            func_001DA740(arg0, 0x67, &itemOid);
        }
    }
}

// NON_MATCHING: 1-insn size diff (0x720 vs 0x724) around flag/arg2 branch scheduling and pre-switch pointer hoisting
#ifdef NON_MATCHING
struct TskEnemyEfxParam {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    float *m_pos;
    float *m_dir;
    float m_unk18;
    union {
        int m_unk1C;
        float m_unk1C_f;
    };
    int m_pad[24];
};

static inline void *getSceneEfx(MagScene *s)
{
    return s->m_eff_man;
}

extern "C" void func_001FEB38(TskEnemyAct *arg0, ACHRstat *arg1, int arg2)
{
    static const unsigned int sPartsUid[3][5] = {
        { 0x0BBF, 0x0BC3, 0x0BC1, 0x0BC2, 0x0BC0 },
        { 0x0BD3, 0x0BD7, 0x0BD5, 0x0BD6, 0x0BD4 },
        { 0x0BCE, 0x0BD2, 0x0BD0, 0x0BD1, 0x0BCF },
    };
    static const float sDownDir[4] = { 0.0f, -1.0f, 0.0f, 0.0f };
    float pos[4];
    float rot[4];
    TskEnemyEfxParam efx;
    int chrID = arg1->m_chrID;
    int bone = -1;
    unsigned short uid = 0;
    int enemyType;

    switch (func_00163BE4(&D_007B2140, arg0->m_oid)) {
    case 0:
        enemyType = 0;
        break;
    case 1:
        enemyType = 1;
        break;
    case 2:
        enemyType = 2;
        break;
    default:
        enemyType = 0;
        break;
    }

    float *efxPos = arg0->m_unk58;
    float *efxDir = arg0->m_unk68;
    int *flags = arg1->m_damageFlg;

    switch (arg2) {
    case 1:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 Neck");
        uid = sPartsUid[enemyType][0];
        break;
    case 2:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 R UpperArm");
        uid = sPartsUid[enemyType][1];
        break;
    case 4:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 L UpperArm");
        uid = sPartsUid[enemyType][2];
        break;
    case 8:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 R Thigh");
        uid = sPartsUid[enemyType][3];
        break;
    case 16:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 L Thigh");
        uid = sPartsUid[enemyType][4];
        break;
    }

    func_001D890C(arg1, pos);
    func_001D8964(arg1, rot);
    func_001FE87C(arg1, arg0->m_oid, chrID, uid, arg0->m_flags);

    arg0->m_unk50 = &D_006FE6A0[chrID];
    switch (arg2) {
    case 1:
    case 2:
    case 4:
        break;
    case 8:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 R Thigh");
        break;
    case 16:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 L Thigh");
        break;
    }
    arg0->m_unk54 = bone;

    efx.m_unk00 = 2;
    efx.m_unk04 = 4;
    efx.m_unk08 = 0;
    efx.m_pos = efxPos;
    efx.m_dir = efxDir;
    efx.m_unk18 = 1.0f;
    efx.m_unk1C = 0x2D;
    func_00176CC8((EffMan *)(getSceneEfx(&D_006FBD80)), (Eff0Arg *)&efx);

    if (*flags & 8) {
        if (*flags & 0x10) {
            if (arg2 == 8 || arg2 == 0x10) {
                TskEnemyEfxParam efx2;
                float mtx2[4][4];
                efx2.m_unk00 = 4;
                efx2.m_unk04 = 4;
                efx2.m_unk08 = 0;
                int rootBone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01");
                D_006FBD80.getActor(chrID)->vfunc17(mtx2, rootBone);
                efx2.m_pos = mtx2[3];
                efx2.m_dir = (float *)sDownDir;
                efx2.m_unk18 = func_001044B8(5.0f, 15.0f);
                efx2.m_unk1C_f = func_001044B8(280.0f, 350.0f);
            }
        }
    }

    {
        float offset[4];
        float mtx[4][4];
        TskEnemyDropParam dropParam;
        DogActor *actor = D_006FBD80.getActor(chrID);
        actor->func_0010EBA0(bone, 0.0f);
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        actor->vfunc17(mtx, bone);
        pos[0] = mtx[3][0] + offset[0];
        pos[1] = mtx[3][1] + offset[1];
        pos[2] = mtx[3][2] + offset[2];
        unsigned int partOid = func_001F6578(uid, pos, rot);
        static const TskEnemyDropParam initParam = { 1.0f, -10.0f, 1.0f, 0, 0 };
        dropParam = initParam;
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, new TskMovePhysic(partOid, &dropParam), 0, 0, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001FD424", func_001FEB38);
#endif

extern "C" void func_001FF25C(TskEnemyAct *arg0)
{
    struct {
        float m[4][4];
    } stack;

    arg0->m_unk50->vfunc17(stack.m, arg0->m_unk54);
    arg0->m_unk58[0] = stack.m[3][0];
    arg0->m_unk58[1] = stack.m[3][1];
    arg0->m_unk58[2] = stack.m[3][2];
    arg0->m_unk58[3] = stack.m[3][3];
    arg0->m_unk68[0] = stack.m[2][0];
    arg0->m_unk68[1] = stack.m[2][1];
    arg0->m_unk68[2] = stack.m[2][2];
    arg0->m_unk68[3] = stack.m[2][3];
}

extern "C" int func_001FF2E0(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0:
        case 20:
        case 10000:
        case 10020:
            arg0->m_mtnNo = 0x20;
            arg0->m_flags |= 8;
            break;
        case 10:
        case 30:
        case 10010:
        case 10030:
            arg0->m_mtnNo = 0x1D;
            arg0->m_flags |= 8;
            break;
        case 60:
        case 10060:
            arg0->m_mtnNo = 0x1F;
            arg0->m_flags |= 8;
            break;
        case 70:
        case 10070:
            arg0->m_mtnNo = 0x1C;
            arg0->m_flags |= 8;
            break;
        }
        arg0->m_step++;
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF190);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", jtbl_002FF1B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", jtbl_002FF1F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF230);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF240);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF250);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF260);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF270);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF280);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF290);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF2A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF2A4);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF2A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF2AC);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF2B0);

static inline void getActorRot(const DogActor *a, float *out)
{
    out[0] = a->m_rot.m_x;
    out[1] = a->m_rot.m_y;
    out[2] = a->m_rot.m_z;
}

extern "C" int func_001FF494(TskEnemyAct *arg0)
{
    switch (arg0->m_step) {
    case 0: {
        float rot[3];
        unsigned int a0 = arg0->m_oid;
        int a1 = arg0->m_mtnNo;
        getActorRot(&D_006FE6A0[arg0->m_chrID], rot);
        func_001F5BDC(a0, a1, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        arg0->m_timer = 0;
        arg0->m_step = 1;
        break;
    }
    case 1:
        if (arg0->m_timer >= arg0->m_unk44) {
            arg0->m_step = 2;
        }
        break;
    case 2:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) == 0) {
            if (arg0->m_timer <= arg0->m_unk48) {
                const char *s = "b_fg_l";
                if (s != 0) {
                    if (func_001F5410(arg0->m_oid, arg0->m_targetOid, s, arg0->m_unk40) != 0 ||
                        func_001F5410(arg0->m_oid, arg0->m_targetOid, "b_fg_r", arg0->m_unk40) != 0) {
                        func_001FAC60(0xBU, arg0->m_oid, 0, 0, arg0->m_unk3C, arg0->m_targetOid, 0);
                        arg0->m_step = 4;
                    }
                }
            }
        } else {
            arg0->m_step = 4;
        }
        break;
    case 3:
        if (arg0->m_timer == 0x1E) {
            return 1;
        }
        break;
    case 4:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FF664(TskEnemyAct *arg0)
{
    switch (arg0->m_step) {
    case 0: {
        float rot[3];
        unsigned int a0 = arg0->m_oid;
        int a1 = arg0->m_mtnNo;
        getActorRot(&D_006FE6A0[arg0->m_chrID], rot);
        func_001F5BDC(a0, a1, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        arg0->m_timer = 0;
        arg0->m_step = 1;
        break;
    }
    case 1:
        if (arg0->m_timer >= arg0->m_unk44) {
            arg0->m_step = 2;
        }
        break;
    case 2:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) == 0) {
            if (arg0->m_timer <= arg0->m_unk48) {
                if (func_001F5410(arg0->m_oid, arg0->m_targetOid, D_002FF2F0, arg0->m_unk40) != 0 ||
                    func_001F5410(arg0->m_oid, arg0->m_targetOid, D_002FF2F8, arg0->m_unk40) != 0) {
                    func_001FAC60(0xBU, arg0->m_oid, 0, 0, arg0->m_unk3C, arg0->m_targetOid, 0);
                }
            }
        } else {
            arg0->m_step = 4;
        }
        break;
    case 3:
        if (arg0->m_timer == 0x1E) {
            return 1;
        }
        break;
    case 4:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FF830(TskEnemyAct *arg0)
{
    switch (arg0->m_step) {
    case 0: {
        float rot[3];
        unsigned int a0 = arg0->m_oid;
        int a1 = arg0->m_mtnNo;
        getActorRot(&D_006FE6A0[arg0->m_chrID], rot);
        func_001F5BDC(a0, a1, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        arg0->m_timer = 0;
        arg0->m_step = 1;
        break;
    }
    case 1:
        if (arg0->m_timer >= arg0->m_unk44) {
            arg0->m_step = 2;
        }
        break;
    case 2:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) == 0) {
            if (arg0->m_timer <= arg0->m_unk48) {
                if (func_001F5410(arg0->m_oid, arg0->m_targetOid, D_002FF2F0, arg0->m_unk40) != 0 ||
                    func_001F5410(arg0->m_oid, arg0->m_targetOid, D_002FF2F8, arg0->m_unk40) != 0) {
                    func_001FAC60(0xBU, arg0->m_oid, 0, 0, arg0->m_unk3C, arg0->m_targetOid, 0);
                }
            }
        } else {
            arg0->m_step = 4;
        }
        break;
    case 3:
        if (arg0->m_timer == 0x1E) {
            return 1;
        }
        break;
    case 4:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FF9FC(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0:
            arg0->m_mtnNo = 8;
            arg0->m_flags |= 8;
            break;
        case 10:
            arg0->m_mtnNo = 7;
            arg0->m_flags |= 8;
            break;
        case 20:
        case 10000:
        case 10020:
            arg0->m_mtnNo = 0xF;
            arg0->m_flags |= 8;
            break;
        case 30:
        case 10010:
        case 10030:
            arg0->m_mtnNo = 0xE;
            arg0->m_flags |= 8;
            break;
        case 40:
        case 10040:
            arg0->m_mtnNo = 0x10;
            arg0->m_flags |= 8;
            break;
        case 50:
        case 10050:
            arg0->m_mtnNo = 0x11;
            arg0->m_flags |= 8;
            break;
        }
        arg0->m_step++;
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FFBC0(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0:
        case 10:
            arg0->m_mtnNo = 0x19;
            arg0->m_flags |= 8;
            break;
        case 20:
            arg0->m_mtnNo = 0x1C;
            arg0->m_flags |= 8;
            break;
        case 30:
            arg0->m_mtnNo = 0x1F;
            arg0->m_flags |= 8;
            break;
        }
        arg0->m_step++;
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FFCE0(TskEnemyAct *arg0)
{
    DogActor *actor = &D_006FE6A0[arg0->m_chrID];
    switch (arg0->m_step) {
    case 0:
        emyPlaySound(arg0->m_oid, 0x13);
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->func_0010A650());
        arg0->m_step++;
        arg0->m_timer = 0;
        break;
    case 1: {
        int cur = arg0->m_timer;
        int start = arg0->m_unk44;
        int end = arg0->m_unk48;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            unsigned short uid;
            unsigned short hitType;
            unsigned int wepOid;
            float range;
            int hit = 0;
            func_001D1C80(&D_007812C0, arg0->m_oid, 0x66, &uid);
            func_001D1C80(&D_007812C0, arg0->m_oid, 0x67, &wepOid);
            func_001DC48C(D_007812C0.getUnqMan(), uid, 0x22, &hitType);
            func_001DC48C(D_007812C0.getUnqMan(), uid, 0x30, &range);
            unsigned int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
            if (D_006E9840.func_00118FEC() != 9 &&
                func_00169F94(wepOid, hitType, pcOid, range) != 0) {
                hit = 1;
                func_001FAC60(0xB, arg0->m_oid, 0, 0, arg0->m_unk3C, pcOid, 0);
            }
            unsigned int dogOid = D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0;
            if (D_006E9840.func_00119090() != 0xA &&
                D_006E9840.func_00119090() != 0xD &&
                func_00169F94(wepOid, hitType, dogOid, range) != 0) {
                hit = 1;
                func_001FAC60(0xB, arg0->m_oid, 0, 0, arg0->m_unk3C, dogOid, 0);
            }
            emyPlaySound(arg0->m_oid, (hit != 0) ? 0x10 : 0xF);
        }
        if (arg0->m_timer == arg0->m_unk48) {
            arg0->m_step = 20;
        }
        break;
    }
    case 20:
        if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_001FFFC0(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            func_00163EE4(&D_007B2140, arg0->m_oid, func_0010423C(8, 0x10));
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0:
        case 10:
            arg0->m_mtnNo = 0x13;
            arg0->m_flags |= 8;
            break;
        case 20:
            arg0->m_mtnNo = 0x12;
            arg0->m_flags |= 8;
            break;
        case 30:
            arg0->m_mtnNo = 0xF;
            arg0->m_flags |= 8;
            break;
        case 10000:
        case 10010:
        case 10020:
        case 10030:
            arg0->m_mtnNo = 0x31;
            arg0->m_flags |= 8;
            break;
        }
        arg0->m_step++;
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_0020014C(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0:
        case 10:
            arg0->m_mtnNo = 0x13;
            arg0->m_flags |= 8;
            break;
        case 20:
        case 10000:
        case 10020:
            arg0->m_mtnNo = 0x12;
            arg0->m_flags |= 8;
            break;
        case 30:
        case 10010:
        case 10030:
            arg0->m_mtnNo = 0x11;
            arg0->m_flags |= 8;
            break;
        case 70:
            arg0->m_mtnNo = 0x15;
            arg0->m_flags |= 8;
            break;
        }
        arg0->m_step++;
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_002002CC(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0:
            arg0->m_mtnNo = 0xE;
            arg0->m_flags |= 8;
            break;
        case 10:
            arg0->m_mtnNo = 0xD;
            arg0->m_flags |= 8;
            break;
        case 20:
            arg0->m_mtnNo = 0x15;
            arg0->m_flags |= 8;
            break;
        case 10000:
        case 10020:
            arg0->m_mtnNo = 0x15;
            arg0->m_flags |= 8;
            break;
        case 30:
        case 10010:
        case 10030:
            arg0->m_mtnNo = 0x16;
            arg0->m_flags |= 8;
            break;
        }
        arg0->m_step++;
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_00200444(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0:
        case 10:
            arg0->m_mtnNo = 0x19;
            arg0->m_flags |= 8;
            break;
        case 20:
            arg0->m_mtnNo = 0x1E;
            arg0->m_flags |= 8;
            break;
        case 30:
            arg0->m_mtnNo = 0x1F;
            arg0->m_flags |= 8;
            break;
        case 10000:
        case 10020:
            arg0->m_mtnNo = 0x1A;
            arg0->m_flags |= 8;
            break;
        case 10010:
        case 10030:
            arg0->m_mtnNo = 0x1B;
            arg0->m_flags |= 8;
            break;
        }
        arg0->m_step++;
        func_001F5BDC(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int func_002005B8(TskEnemyAct *arg0)
{
    if (func_001D19A8(&D_007812C0, arg0->m_oid) != 0) {
        if (func_001FBB04(arg0) != 0) {
            return 1;
        }
        goto block_4;
    }
    if (arg0->m_flags & 4) {
block_4:
        arg0->m_mtnNo = 0x19;
        arg0->m_flags = arg0->m_flags | 8;
        func_001F5BDC(arg0->m_oid, 0x19, 1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags = arg0->m_flags & ~4;
    }
    arg0->m_timer = arg0->m_timer + 1;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF2F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001FD424", D_002FF2F8);
