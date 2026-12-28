#include "include_asm.h"
#include "unk/TskEnemyMove.h"
#include "unk/EffMan.h"
#include "unk/DisplayMessage.h"

// The places an enemy tries to step to: angle, distance and step (the first
// three entries of each), and what a lost part of its body needs. Defined
// after enemyLoseLimb, where the game's file has them.
extern const float kBackYaw[4];
extern const float kBackDist[4];
extern const int kBackStep[4];
extern const float kFrontYaw[4];
extern const float kFrontDist[4];
extern const int kFrontStep[4];
extern const float kDownDir[4];
extern const unsigned int kPartsUid[3][5];

extern "C" int attackBody(TskEnemyAct *arg0)
{
    DogActor *actor = &D_006FE6A0[arg0->m_chrID];
    switch (arg0->m_step) {
    case 0:
        emyPlaySound(arg0->m_oid, 0xB);
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        arg0->m_step = 1;
        arg0->m_timer = 0;
        break;
    case 1: {
        int cur = arg0->m_timer;
        int start = arg0->m_hitStart;
        int end = arg0->m_hitEnd;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            int hit = 0;
            unsigned int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
            if (D_006E9840.getPcState() != 9 &&
                emyWeaponHits(arg0->m_oid, 1U, pcOid, arg0->m_hitRange) != 0) {
                hit = 1;
                damageHit(0xB, arg0->m_oid, 0, 0, arg0->m_atkKind, pcOid, 0);
            }
            unsigned int dogOid = D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0;
            if (D_006E9840.getBwnState() != 0xA &&
                D_006E9840.getBwnState() != 0xD &&
                emyWeaponHits(arg0->m_oid, 1U, dogOid, arg0->m_hitRange) != 0) {
                hit = 1;
                damageHit(0xB, arg0->m_oid, 0, 0, arg0->m_atkKind, dogOid, 0);
            }
            if (hit != 0) {
                emyPlaySound(arg0->m_oid, 1);
            }
        }
        if (arg0->m_timer == arg0->m_hitEnd) {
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
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int attackWeapon(TskEnemyAct *arg0)
{
    DogActor *actor = &D_006FE6A0[arg0->m_chrID];
    switch (arg0->m_step) {
    case 0:
        emyPlaySound(arg0->m_oid, 0xB);
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        arg0->m_step++;
        arg0->m_timer = 0;
        break;
    case 1: {
        int cur = arg0->m_timer;
        int start = arg0->m_hitStart;
        int end = arg0->m_hitEnd;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            unsigned short uid;
            unsigned short hitType;
            unsigned int wepOid;
            float range;
            int hit = 0;
            gamGetValue(&D_007812C0, arg0->m_oid, 0x66, &uid);
            gamGetValue(&D_007812C0, arg0->m_oid, 0x67, &wepOid);
            unqGetValue(D_007812C0.getUnqMan(), uid, 0x22, &hitType);
            unqGetValue(D_007812C0.getUnqMan(), uid, 0x30, &range);
            unsigned int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
            if (D_006E9840.getPcState() != 9 &&
                emyWeaponHits(wepOid, hitType, pcOid, range) != 0) {
                hit = 1;
                damageHit(0xB, arg0->m_oid, 0, 0, arg0->m_atkKind, pcOid, 0);
            }
            unsigned int dogOid = D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0;
            if (D_006E9840.getBwnState() != 0xA &&
                D_006E9840.getBwnState() != 0xD &&
                emyWeaponHits(wepOid, hitType, dogOid, range) != 0) {
                hit = 1;
                damageHit(0xB, arg0->m_oid, 0, 0, arg0->m_atkKind, dogOid, 0);
            }
            if (hit != 0) {
                emyPlaySound(arg0->m_oid, 3);
            }
        }
        if (arg0->m_timer == arg0->m_hitEnd) {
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
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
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

extern "C" int attackThrow(TskEnemyAct *arg0)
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        arg0->m_step++;
        arg0->m_timer = 0;
        break;
    case 1:
        if (arg0->m_timer >= arg0->m_hitStart) {
            int index = gamGetChrID(&D_007812C0, arg0->m_itemOid);
            D_006E9840.attachActor(index, -1, 0);
            gamGetRot(&D_007812C0, arg0->m_oid, rot);
            int bone = D_006FBD80.getActor(arg0->m_chrID)->getNodeIndexByName("p_hn_r");
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            D_006FBD80.getActor(arg0->m_chrID)->vfunc17(mtx, bone);
            pos[0] = mtx[3][0] + offset[0];
            pos[1] = mtx[3][1] + offset[1];
            pos[2] = mtx[3][2] + offset[2];
            gamGetRot(&D_007812C0, arg0->m_oid, rot);
            gamSetPos(&D_007812C0, arg0->m_itemOid, pos);
            float vx = sinf(rot[1]) * arg0->m_sprayPos[0];
            float vz = cosf(rot[1]) * arg0->m_sprayPos[0];
            float len = sqrtf(vx * vx + vz * vz);
            memset(&temp, 0, sizeof(temp));
            temp.m_v[0] = vx;
            float vy = len * cosf(arg0->m_throwAngle);
            temp.m_v[2] = vz;
            temp.m_v[4] = 1.0f;
            temp.m_v[1] = vy;
            motion = temp;
            gamSetRot(&D_007812C0, arg0->m_itemOid, rot);
            sceneChangeMotion(&D_006FBD80, index, 1, 0, 0, 0, 0.016666695f);
            CmnITask *task = (CmnITask *)operator new(0x80);
            movePhysicCtor(task, arg0->m_itemOid, &motion);
            taskAdd(&D_007A3D80, 1, -1, 1, 0, task, 0, 0, 1);
            arg0->m_step = 20;
        }
        break;
    case 10:
        if (arg0->m_timer == 30) {
            return 1;
        }
        break;
    case 20:
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damagePickFallBack(TskEnemyAct *arg0)
{
    float pos0[4];
    float pos1[4];
    float baseYaw = D_006FE6A0[arg0->m_chrID].getCurRotY();
    objGetPos(arg0->m_obj, pos0);
    for (int i = 0; i < 3; i++) {
        float yaw = baseYaw - kBackYaw[i];
        if (yaw < -3.14159265358979323846) {
            yaw += 2.0 * 3.14159265358979323846;
        }
        if (yaw > 3.14159265358979323846) {
            yaw -= 2.0 * 3.14159265358979323846;
        }
        float dist = kBackDist[i];
        pos1[0] = pos0[0] + sinf(yaw) * dist;
        pos1[2] = pos0[2] + cosf(yaw) * dist;
        pos1[1] = 0.0f;
        if (gamFindSectorAt(&D_007812C0, pos1, 0) != 0 &&
            gamFindHit(&D_007812C0, pos1, arg0->m_oid, 0, 0, 0) == 0) {
            return kBackStep[i];
        }
    }
    arg0->m_flags |= 8;
    return arg0->m_step;
}

extern "C" int damagePickFallForward(TskEnemyAct *arg0)
{
    float pos0[4];
    float pos1[4];
    float baseYaw = D_006FE6A0[arg0->m_chrID].getCurRotY();
    objGetPos(arg0->m_obj, pos0);
    for (int i = 0; i < 3; i++) {
        float yaw = baseYaw - kFrontYaw[i];
        if (yaw < -3.14159265358979323846) {
            yaw += 2.0 * 3.14159265358979323846;
        }
        if (yaw > 3.14159265358979323846) {
            yaw -= 2.0 * 3.14159265358979323846;
        }
        float dist = kFrontDist[i];
        pos1[0] = pos0[0] + sinf(yaw) * dist;
        pos1[2] = pos0[2] + cosf(yaw) * dist;
        pos1[1] = 0.0f;
        if (gamFindSectorAt(&D_007812C0, pos1, 0) != 0 &&
            gamFindHit(&D_007812C0, pos1, arg0->m_oid, 0, 0, 0) == 0) {
            return kFrontStep[i];
        }
    }
    arg0->m_flags |= 8;
    return arg0->m_step;
}

static inline int chkFlag3EC(const ACHRstat *obj, int mask)
{
    return (obj->m_damageFlg[0] & mask) ? 1 : 0;
}

extern "C" int damageReact0(TskEnemyAct *arg0)
{
    float rot[4];

    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (arg0->m_flags & 4) {
block_6:
        switch (arg0->m_step) {
        case 0: {
            arg0->m_mtnNo = 0x27;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 3), 0);
            int prob = 80;
            int f = arg0->m_obj->m_damageFlg[0];
            if (!(f & 0x800)) {
                prob = (f & 0x400) ? 40 : 10;
            }
            if (utlRandRange(0, 99) < prob) {
                arg0->m_step = damagePickFallBack(arg0) - 1;
            } else {
                arg0->m_flags |= 8;
            }
            break;
        }
        case 10:
            arg0->m_mtnNo = 0x27;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 3), 0);
            if (utlRandRange(0, 99) < 10) {
                arg0->m_step = damagePickFallForward(arg0) - 1;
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
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 5), 0);
            break;
        case 21:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_obj->m_flg &= ~0x400;
            arg0->m_mtnNo = 0x2B;
            break;
        case 22:
            arg0->m_mtnNo = utlRandRange(0, 2) + 0x2B;
            break;
        case 23:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_obj->m_flg |= 0x400;
            arg0->m_mtnNo = 0x2A;
            arg0->m_flags |= 8;
            break;
        case 30:
            arg0->m_mtnNo = 0x2F;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 5), 0);
            break;
        case 31:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_obj->m_flg &= ~0x400;
            arg0->m_mtnNo = 0x31;
            break;
        case 32:
            arg0->m_mtnNo = utlRandRange(0, 2) + 0x31;
            break;
        case 33:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_obj->m_flg |= 0x400;
            arg0->m_mtnNo = 0x30;
            arg0->m_flags |= 8;
            break;
        case 60:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_mtnNo = 0x2E;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 4), 0);
            break;
        case 61:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_mtnNo = 0x30;
            arg0->m_flags |= 8;
            break;
        case 70:
            if (chkFlag3EC(arg0->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&D_007B2140, arg0->m_oid);
            }
            func_00163ACC(&D_007B2140, arg0->m_oid, 1);
            arg0->m_mtnNo = 0x28;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 4), 0);
            break;
        case 71:
            func_00163ACC(&D_007B2140, arg0->m_oid, 0);
            arg0->m_mtnNo = 0x2A;
            arg0->m_flags |= 8;
            break;
        case 80:
            arg0->m_mtnNo = 0x2E;
            arg0->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 4), 0);
            break;
        case 10000:
        case 10010:
            arg0->m_mtnNo = 0x27;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 6), 0);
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
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        case 10030:
            arg0->m_mtnNo = 0x2F;
            arg0->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        case 10060:
        case 10080:
            arg0->m_mtnNo = 0x2E;
            arg0->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        case 10070:
            arg0->m_mtnNo = 0x28;
            arg0->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&D_007B2140, arg0->m_oid, 6), 0);
            break;
        }
        arg0->m_step++;
        if (arg0->m_obj->m_mtnTaskID == -1) {
            objGetRot(arg0->m_obj, rot);
        } else {
            rot[1] = 32769.0f;
        }
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, rot[1]);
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

extern "C" void enemyDropWeapon(ACHRstat *arg0, unsigned int arg1, int arg2, unsigned short arg3, int arg4)
{
    float mtx[4][4];
    float offset[4];
    unsigned int itemOid;
    unsigned short uid;
    float pos[4];
    TskEnemyDropParam dropParam;

    achrGetValue(arg0, 0x67, &itemOid);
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
        if (emyManGetKind(&D_007B2140, arg1) == 2) {
            uid = gamGetUid(&D_007812C0, itemOid);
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
            gamSetPos(&D_007812C0, itemOid, pos);
            gamClearObjFlag(&D_007812C0, itemOid, 0x04000000);
            D_006E9840.attachActor(gamGetChrID(&D_007812C0, itemOid), -1, 0);
            static const TskEnemyDropParam initParam = { 2.0f, -15.0f, 2.0f, 0, 0 };
            dropParam = initParam;
            taskAdd(&D_007A3D80, 1, -1, 1, 0, new TskMovePhysic(itemOid, &dropParam), 0, 0, 1);
            uid = 0xA00;
            achrSetValue(arg0, 0x66, &uid);
            itemOid = 0;
            achrSetValue(arg0, 0x67, &itemOid);
        }
    }
}

// The arguments of a blood spray (EffBloodSpray2Arg) or of a blood stain
// (EffBloodStay2Arg), in the 0x80 bytes every effect's arguments get.
struct TskEnemyBloodSprayParam : public EffBloodSpray2Arg {
    int m_pad[24];
};

struct TskEnemyBloodStayParam : public EffBloodStay2Arg {
    int m_pad[24];
};

static inline int enemyTypeOf(int oid)
{
    switch (emyManGetKind(&D_007B2140, oid)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    }
    return 0;
}

// The enemy loses the part of its body arg2 names (1 head, 2 and 4 arms, 8 and
// 0x10 legs): blood sprays from there, the part becomes an object of its own
// and falls.
extern "C" void enemyLoseLimb(TskEnemyAct *arg0, ACHRstat *arg1, int arg2)
{
    float pos[4];
    float rot[4];
    TskEnemyBloodSprayParam efx;
    int chrID = arg1->m_chrID;
    int bone = -1;
    unsigned short uid = 0;
    int enemyType = enemyTypeOf(arg0->m_oid);

    switch (arg2) {
    case 1:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 Neck");
        uid = kPartsUid[enemyType][0];
        break;
    case 2:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 R UpperArm");
        uid = kPartsUid[enemyType][1];
        break;
    case 4:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 L UpperArm");
        uid = kPartsUid[enemyType][2];
        break;
    case 8:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 R Thigh");
        uid = kPartsUid[enemyType][3];
        break;
    case 16:
        bone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01 L Thigh");
        uid = kPartsUid[enemyType][4];
        break;
    }

    objGetPos(arg1, pos);
    objGetRot(arg1, rot);
    enemyDropWeapon(arg1, arg0->m_oid, chrID, uid, arg0->m_flags);

    arg0->m_actor = D_006FBD80.getActor(chrID);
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
    arg0->m_boneIdx = bone;

    efx.m_kind = 2;
    efx.m_unk04 = 4;
    efx.m_delay = 0;
    efx.m_pos = arg0->m_sprayPos;
    efx.m_dir = arg0->m_sprayDir;
    efx.m_scale = 1.0f;
    efx.m_duration = 0x2D;
    effSpawn(D_006FBD80.getEffMan(), &efx);

    if (arg1->hasDamageFlag(8)) {
        if (arg1->hasDamageFlag(0x10)) {
            if (arg2 == 8 || arg2 == 0x10) {
                TskEnemyBloodStayParam efx2;    // filled in, but never used
                float mtx2[4][4];
                efx2.m_unk04 = 4;
                efx2.m_kind = 4;
                efx2.m_delay = 0;
                int rootBone = D_006FBD80.getActor(chrID)->getNodeIndexByName("Bip01");
                D_006FBD80.getActor(chrID)->vfunc17(mtx2, rootBone);
                efx2.m_10 = mtx2[3];
                efx2.m_14 = kDownDir;
                efx2.m_18 = utlRandFloat(5.0f, 15.0f);
                efx2.m_1C = utlRandFloat(280.0f, 350.0f);
            }
        }
    }

    {
        float offset[4];
        float mtx[4][4];
        DogActor *actor = D_006FBD80.getActor(chrID);
        actor->setNodeScale(bone, 0.0f);
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        actor->vfunc17(mtx, bone);
        pos[0] = mtx[3][0] + offset[0];
        pos[1] = mtx[3][1] + offset[1];
        pos[2] = mtx[3][2] + offset[2];
        unsigned int partOid = gamMakeByUid(uid, pos, rot);
        TskEnemyDropParam dropParam = { 1.0f, -10.0f, 1.0f, 0, 0 };
        taskAdd(&D_007A3D80, 1, -1, 1, 0, new TskMovePhysic(partOid, &dropParam), 0, 0, 1);
    }
}

extern const float kBackYaw[4] = { 3.1415926f, -1.5707963f, 1.5707963f, 0.0f };
extern const float kBackDist[4] = { 60.631f, 49.607f, 49.607f, 0.0f };
extern const int kBackStep[4] = { 5001, 5002, 5003, 0 };
extern const float kFrontYaw[4] = { 0.0f, 1.5707963f, -1.5707963f, 0.0f };
extern const float kFrontDist[4] = { 43.291f, 49.607f, 49.607f, 0.0f };
extern const int kFrontStep[4] = { 5000, 5003, 5002, 0 };
extern const float kDownDir[4] = { 0.0f, -1.0f, 0.0f, 0.0f };
extern const unsigned int kPartsUid[3][5] = {
    { 0x0BBF, 0x0BC3, 0x0BC1, 0x0BC2, 0x0BC0 },
    { 0x0BD3, 0x0BD7, 0x0BD5, 0x0BD6, 0x0BD4 },
    { 0x0BCE, 0x0BD2, 0x0BD0, 0x0BD1, 0x0BCF },
};

extern "C" void enemyBloodAtNode(TskEnemyAct *arg0)
{
    struct {
        float m[4][4];
    } stack;

    arg0->m_actor->vfunc17(stack.m, arg0->m_boneIdx);
    arg0->m_sprayPos[0] = stack.m[3][0];
    arg0->m_sprayPos[1] = stack.m[3][1];
    arg0->m_sprayPos[2] = stack.m[3][2];
    arg0->m_sprayPos[3] = stack.m[3][3];
    arg0->m_sprayDir[0] = stack.m[2][0];
    arg0->m_sprayDir[1] = stack.m[2][1];
    arg0->m_sprayDir[2] = stack.m[2][2];
    arg0->m_sprayDir[3] = stack.m[2][3];
}

extern "C" int damageReact1(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

static inline void getActorRot(const DogActor *a, float *out)
{
    out[0] = a->m_rot.m_x;
    out[1] = a->m_rot.m_y;
    out[2] = a->m_rot.m_z;
}

extern "C" int attackClaw(TskEnemyAct *arg0)
{
    switch (arg0->m_step) {
    case 0: {
        float rot[3];
        unsigned int a0 = arg0->m_oid;
        int a1 = arg0->m_mtnNo;
        getActorRot(&D_006FE6A0[arg0->m_chrID], rot);
        objPlayMotion(a0, a1, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        arg0->m_timer = 0;
        arg0->m_step = 1;
        break;
    }
    case 1:
        if (arg0->m_timer >= arg0->m_hitStart) {
            arg0->m_step = 2;
        }
        break;
    case 2:
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) == 0) {
            if (arg0->m_timer <= arg0->m_hitEnd) {
                const char *s = "b_fg_l";
                if (s != 0) {
                    if (objIsNearNode(arg0->m_oid, arg0->m_targetOid, s, arg0->m_hitRange) != 0 ||
                        objIsNearNode(arg0->m_oid, arg0->m_targetOid, "b_fg_r", arg0->m_hitRange) != 0) {
                        damageHit(0xBU, arg0->m_oid, 0, 0, arg0->m_atkKind, arg0->m_targetOid, 0);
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
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int attackVomit(TskEnemyAct *arg0)
{
    switch (arg0->m_step) {
    case 0: {
        float rot[3];
        unsigned int a0 = arg0->m_oid;
        int a1 = arg0->m_mtnNo;
        getActorRot(&D_006FE6A0[arg0->m_chrID], rot);
        objPlayMotion(a0, a1, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        arg0->m_timer = 0;
        arg0->m_step = 1;
        break;
    }
    case 1:
        if (arg0->m_timer >= arg0->m_hitStart) {
            arg0->m_step = 2;
        }
        break;
    case 2:
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) == 0) {
            if (arg0->m_timer <= arg0->m_hitEnd) {
                if (objIsNearNode(arg0->m_oid, arg0->m_targetOid, "p_gero", arg0->m_hitRange) != 0 ||
                    objIsNearNode(arg0->m_oid, arg0->m_targetOid, "p_gero1", arg0->m_hitRange) != 0) {
                    damageHit(0xBU, arg0->m_oid, 0, 0, arg0->m_atkKind, arg0->m_targetOid, 0);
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
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int attackVomit2(TskEnemyAct *arg0)
{
    switch (arg0->m_step) {
    case 0: {
        float rot[3];
        unsigned int a0 = arg0->m_oid;
        int a1 = arg0->m_mtnNo;
        getActorRot(&D_006FE6A0[arg0->m_chrID], rot);
        objPlayMotion(a0, a1, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        arg0->m_timer = 0;
        arg0->m_step = 1;
        break;
    }
    case 1:
        if (arg0->m_timer >= arg0->m_hitStart) {
            arg0->m_step = 2;
        }
        break;
    case 2:
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) == 0) {
            if (arg0->m_timer <= arg0->m_hitEnd) {
                if (objIsNearNode(arg0->m_oid, arg0->m_targetOid, "p_gero", arg0->m_hitRange) != 0 ||
                    objIsNearNode(arg0->m_oid, arg0->m_targetOid, "p_gero1", arg0->m_hitRange) != 0) {
                    damageHit(0xBU, arg0->m_oid, 0, 0, arg0->m_atkKind, arg0->m_targetOid, 0);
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
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damageReact9(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damageReact2(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int attackWeapon2(TskEnemyAct *arg0)
{
    DogActor *actor = &D_006FE6A0[arg0->m_chrID];
    switch (arg0->m_step) {
    case 0:
        emyPlaySound(arg0->m_oid, 0x13);
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        arg0->m_step++;
        arg0->m_timer = 0;
        break;
    case 1: {
        int cur = arg0->m_timer;
        int start = arg0->m_hitStart;
        int end = arg0->m_hitEnd;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            unsigned short uid;
            unsigned short hitType;
            unsigned int wepOid;
            float range;
            int hit = 0;
            gamGetValue(&D_007812C0, arg0->m_oid, 0x66, &uid);
            gamGetValue(&D_007812C0, arg0->m_oid, 0x67, &wepOid);
            unqGetValue(D_007812C0.getUnqMan(), uid, 0x22, &hitType);
            unqGetValue(D_007812C0.getUnqMan(), uid, 0x30, &range);
            unsigned int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
            if (D_006E9840.getPcState() != 9 &&
                emyWeaponHits(wepOid, hitType, pcOid, range) != 0) {
                hit = 1;
                damageHit(0xB, arg0->m_oid, 0, 0, arg0->m_atkKind, pcOid, 0);
            }
            unsigned int dogOid = D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0;
            if (D_006E9840.getBwnState() != 0xA &&
                D_006E9840.getBwnState() != 0xD &&
                emyWeaponHits(wepOid, hitType, dogOid, range) != 0) {
                hit = 1;
                damageHit(0xB, arg0->m_oid, 0, 0, arg0->m_atkKind, dogOid, 0);
            }
            emyPlaySound(arg0->m_oid, (hit != 0) ? 0x10 : 0xF);
        }
        if (arg0->m_timer == arg0->m_hitEnd) {
            arg0->m_step = 20;
        }
        break;
    }
    case 20:
        if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damageReact7(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
            emyManCutHoldTimer(&D_007B2140, arg0->m_oid, utlRandRange(8, 0x10));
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damageReact8(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damageReact10(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damageReact5(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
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
        objPlayMotion(arg0->m_oid, arg0->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags &= ~4;
    }
    arg0->m_timer++;
    return 0;
}

extern "C" int damageReact6(TskEnemyAct *arg0)
{
    if (gamIsMotionDone(&D_007812C0, arg0->m_oid) != 0) {
        if (damageFinish(arg0) != 0) {
            return 1;
        }
        goto block_4;
    }
    if (arg0->m_flags & 4) {
block_4:
        arg0->m_mtnNo = 0x19;
        arg0->m_flags = arg0->m_flags | 8;
        objPlayMotion(arg0->m_oid, 0x19, 1, 0, 0, 1.0f / 60.0f, 32769.0f);
        arg0->m_flags = arg0->m_flags & ~4;
    }
    arg0->m_timer = arg0->m_timer + 1;
    return 0;
}

