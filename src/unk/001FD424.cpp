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

extern "C" int attackBody(TskEnemyAct *self)
{
    DogActor *actor = &g_magSystem.m_scene.m_actor[self->m_chrID];
    switch (self->m_step) {
    case 0:
        emyPlaySound(self->m_oid, 0xB);
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        self->m_step = 1;
        self->m_timer = 0;
        break;
    case 1: {
        int cur = self->m_timer;
        int start = self->m_hitStart;
        int end = self->m_hitEnd;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            int hit = 0;
            unsigned int pcOid = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0;
            if (g_magSystem.getPcState() != 9 &&
                emyWeaponHits(self->m_oid, 1U, pcOid, self->m_hitRange) != 0) {
                hit = 1;
                damageHit(0xB, self->m_oid, 0, 0, self->m_atkKind, pcOid, 0);
            }
            unsigned int dogOid = g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0;
            if (g_magSystem.getBwnState() != 0xA &&
                g_magSystem.getBwnState() != 0xD &&
                emyWeaponHits(self->m_oid, 1U, dogOid, self->m_hitRange) != 0) {
                hit = 1;
                damageHit(0xB, self->m_oid, 0, 0, self->m_atkKind, dogOid, 0);
            }
            if (hit != 0) {
                emyPlaySound(self->m_oid, 1);
            }
        }
        if (self->m_timer == self->m_hitEnd) {
            self->m_step = 3;
        }
        break;
    }
    case 2:
        if (self->m_timer == 30) {
            return 1;
        }
        break;
    case 3:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    self->m_timer++;
    return 0;
}

extern "C" int attackWeapon(TskEnemyAct *self)
{
    DogActor *actor = &g_magSystem.m_scene.m_actor[self->m_chrID];
    switch (self->m_step) {
    case 0:
        emyPlaySound(self->m_oid, 0xB);
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        self->m_step++;
        self->m_timer = 0;
        break;
    case 1: {
        int cur = self->m_timer;
        int start = self->m_hitStart;
        int end = self->m_hitEnd;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            unsigned short uid;
            unsigned short hitType;
            unsigned int wepOid;
            float range;
            int hit = 0;
            gamGetValue(&g_gamMan, self->m_oid, 0x66, &uid);
            gamGetValue(&g_gamMan, self->m_oid, 0x67, &wepOid);
            unqGetValue(g_gamMan.getUnqMan(), uid, 0x22, &hitType);
            unqGetValue(g_gamMan.getUnqMan(), uid, 0x30, &range);
            unsigned int pcOid = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0;
            if (g_magSystem.getPcState() != 9 &&
                emyWeaponHits(wepOid, hitType, pcOid, range) != 0) {
                hit = 1;
                damageHit(0xB, self->m_oid, 0, 0, self->m_atkKind, pcOid, 0);
            }
            unsigned int dogOid = g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0;
            if (g_magSystem.getBwnState() != 0xA &&
                g_magSystem.getBwnState() != 0xD &&
                emyWeaponHits(wepOid, hitType, dogOid, range) != 0) {
                hit = 1;
                damageHit(0xB, self->m_oid, 0, 0, self->m_atkKind, dogOid, 0);
            }
            if (hit != 0) {
                emyPlaySound(self->m_oid, 3);
            }
        }
        if (self->m_timer == self->m_hitEnd) {
            self->m_step = 20;
        }
        break;
    }
    case 10:
        if (self->m_timer == 30) {
            return 1;
        }
        break;
    case 20:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    self->m_timer++;
    return 0;
}

struct TskEnemyThrowParam {
    float m_v[8];
};

extern "C" int attackThrow(TskEnemyAct *self)
{
    float rot[4];
    float pos[4];
    float mtx[4][4];
    float offset[4];
    TskEnemyThrowParam motion;
    TskEnemyThrowParam temp;
    DogActor *actor = g_magSystem.m_scene.getActor(self->m_chrID);
    switch (self->m_step) {
    case 0:
        emyPlaySound(self->m_oid, 0xB);
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        self->m_step++;
        self->m_timer = 0;
        break;
    case 1:
        if (self->m_timer >= self->m_hitStart) {
            int index = gamGetChrID(&g_gamMan, self->m_itemOid);
            g_magSystem.attachActor(index, -1, 0);
            gamGetRot(&g_gamMan, self->m_oid, rot);
            int bone = g_magSystem.m_scene.getActor(self->m_chrID)->getNodeIndexByName("p_hn_r");
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            g_magSystem.m_scene.getActor(self->m_chrID)->vfunc17(mtx, bone);
            pos[0] = mtx[3][0] + offset[0];
            pos[1] = mtx[3][1] + offset[1];
            pos[2] = mtx[3][2] + offset[2];
            gamGetRot(&g_gamMan, self->m_oid, rot);
            gamSetPos(&g_gamMan, self->m_itemOid, pos);
            float velX = sinf(rot[1]) * self->m_sprayPos[0];
            float velZ = cosf(rot[1]) * self->m_sprayPos[0];
            float len = sqrtf(velX * velX + velZ * velZ);
            memset(&temp, 0, sizeof(temp));
            temp.m_v[0] = velX;
            float velY = len * cosf(self->m_throwAngle);
            temp.m_v[2] = velZ;
            temp.m_v[4] = 1.0f;
            temp.m_v[1] = velY;
            motion = temp;
            gamSetRot(&g_gamMan, self->m_itemOid, rot);
            sceneChangeMotion(&g_magSystem.m_scene, index, 1, 0, 0, 0, 0.016666695f);
            CmnITask *task = new TskMovePhysic(self->m_itemOid, &motion);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, 0, 1);
            self->m_step = 20;
        }
        break;
    case 10:
        if (self->m_timer == 30) {
            return 1;
        }
        break;
    case 20:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damagePickFallBack(TskEnemyAct *self)
{
    float pos0[4];
    float pos1[4];
    float baseYaw = g_magSystem.m_scene.m_actor[self->m_chrID].getCurRotY();
    objGetPos(self->m_obj, pos0);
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
        if (gamFindSectorAt(&g_gamMan, pos1, 0) != 0 &&
            gamFindHit(&g_gamMan, pos1, self->m_oid, 0, 0, 0) == 0) {
            return kBackStep[i];
        }
    }
    self->m_flags |= 8;
    return self->m_step;
}

extern "C" int damagePickFallForward(TskEnemyAct *self)
{
    float pos0[4];
    float pos1[4];
    float baseYaw = g_magSystem.m_scene.m_actor[self->m_chrID].getCurRotY();
    objGetPos(self->m_obj, pos0);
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
        if (gamFindSectorAt(&g_gamMan, pos1, 0) != 0 &&
            gamFindHit(&g_gamMan, pos1, self->m_oid, 0, 0, 0) == 0) {
            return kFrontStep[i];
        }
    }
    self->m_flags |= 8;
    return self->m_step;
}

static inline int chkFlag3EC(const ACHRstat *obj, int mask)
{
    return (obj->m_damageFlg[0] & mask) ? 1 : 0;
}

extern "C" int damageReact0(TskEnemyAct *self)
{
    float rot[4];

    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0: {
            self->m_mtnNo = 0x27;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 3), 0);
            int prob = 80;
            int damageFlags = self->m_obj->m_damageFlg[0];
            if (!(damageFlags & 0x800)) {
                prob = (damageFlags & 0x400) ? 40 : 10;
            }
            if (utlRandRange(0, 99) < prob) {
                self->m_step = damagePickFallBack(self) - 1;
            } else {
                self->m_flags |= 8;
            }
            break;
        }
        case 10:
            self->m_mtnNo = 0x27;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 3), 0);
            if (utlRandRange(0, 99) < 10) {
                self->m_step = damagePickFallForward(self) - 1;
            } else {
                self->m_flags |= 8;
            }
            break;
        case 5000:
            self->m_mtnNo = 0x49;
            self->m_flags |= 8;
            break;
        case 5001:
            self->m_mtnNo = 6;
            self->m_flags |= 8;
            break;
        case 5002:
            self->m_mtnNo = 0x4A;
            self->m_flags |= 8;
            break;
        case 5003:
            self->m_mtnNo = 0x4B;
            self->m_flags |= 8;
            break;
        case 20:
            self->m_mtnNo = 0x29;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 5), 0);
            break;
        case 21:
            if (chkFlag3EC(self->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&g_emyManager, self->m_oid);
            }
            emyManSetNoBite(&g_emyManager, self->m_oid, 1);
            self->m_obj->m_flg &= ~0x400;
            self->m_mtnNo = 0x2B;
            break;
        case 22:
            self->m_mtnNo = utlRandRange(0, 2) + 0x2B;
            break;
        case 23:
            emyManSetNoBite(&g_emyManager, self->m_oid, 0);
            self->m_obj->m_flg |= 0x400;
            self->m_mtnNo = 0x2A;
            self->m_flags |= 8;
            break;
        case 30:
            self->m_mtnNo = 0x2F;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 5), 0);
            break;
        case 31:
            if (chkFlag3EC(self->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&g_emyManager, self->m_oid);
            }
            emyManSetNoBite(&g_emyManager, self->m_oid, 1);
            self->m_obj->m_flg &= ~0x400;
            self->m_mtnNo = 0x31;
            break;
        case 32:
            self->m_mtnNo = utlRandRange(0, 2) + 0x31;
            break;
        case 33:
            emyManSetNoBite(&g_emyManager, self->m_oid, 0);
            self->m_obj->m_flg |= 0x400;
            self->m_mtnNo = 0x30;
            self->m_flags |= 8;
            break;
        case 60:
            if (chkFlag3EC(self->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&g_emyManager, self->m_oid);
            }
            emyManSetNoBite(&g_emyManager, self->m_oid, 1);
            self->m_mtnNo = 0x2E;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 4), 0);
            break;
        case 61:
            emyManSetNoBite(&g_emyManager, self->m_oid, 0);
            self->m_mtnNo = 0x30;
            self->m_flags |= 8;
            break;
        case 70:
            if (chkFlag3EC(self->m_obj, 0x400000) && utlRandRange(0, 99) < 50) {
                emyManDropWeapon(&g_emyManager, self->m_oid);
            }
            emyManSetNoBite(&g_emyManager, self->m_oid, 1);
            self->m_mtnNo = 0x28;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 4), 0);
            break;
        case 71:
            emyManSetNoBite(&g_emyManager, self->m_oid, 0);
            self->m_mtnNo = 0x2A;
            self->m_flags |= 8;
            break;
        case 80:
            self->m_mtnNo = 0x2E;
            self->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 4), 0);
            break;
        case 10000:
        case 10010:
            self->m_mtnNo = 0x27;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 6), 0);
            break;
        case 10001:
            self->m_mtnNo = 0x29;
            self->m_flags |= 8;
            break;
        case 10011:
            self->m_mtnNo = 0x2F;
            self->m_flags |= 8;
            break;
        case 10020:
            self->m_mtnNo = 0x29;
            self->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 6), 0);
            break;
        case 10030:
            self->m_mtnNo = 0x2F;
            self->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 6), 0);
            break;
        case 10060:
        case 10080:
            self->m_mtnNo = 0x2E;
            self->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 6), 0);
            break;
        case 10070:
            self->m_mtnNo = 0x28;
            self->m_flags |= 8;
            taskAddFrameFunc(emyManGetPainSound(&g_emyManager, self->m_oid, 6), 0);
            break;
        }
        self->m_step++;
        if (self->m_obj->m_mtnTaskID == -1) {
            objGetRot(self->m_obj, rot);
        } else {
            rot[1] = 32769.0f;
        }
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

struct TskEnemyDropParam {
    float m_x;
    float m_y;
    float m_z;
    int m_unk0C;
    int m_unk10;
};

extern "C" void enemyDropWeapon(ACHRstat *obj, unsigned int ownerOid, int chrId, unsigned short partUid, int actFlags)
{
    float mtx[4][4];
    float offset[4];
    unsigned int itemOid;
    unsigned short uid;
    float pos[4];
    TskEnemyDropParam dropParam;

    achrGetValue(obj, 0x67, &itemOid);
    if (itemOid != 0) {
        int flags = obj->m_damageFlg[0];
        int drop = 0;
        if (flags & 8) {
            if (flags & 0x10) {
                drop = 1;
            }
        }
        if (actFlags & 0x100) {
            drop = 1;
        }
        if (emyManGetKind(&g_emyManager, ownerOid) == 2) {
            uid = gamGetUid(&g_gamMan, itemOid);
            if (uid == 0xA2E && (partUid == 0xBC3 || partUid == 0xBC1)) {
                drop = 1;
            }
        }
        if (partUid == 0xBC3 || drop != 0) {
            DogActor *actor = &g_magSystem.m_scene.m_actor[chrId];
            int bone = actor->getNodeIndexByName("p_hn_r");
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = 0.0f;
            actor->vfunc17(mtx, bone);
            pos[0] = mtx[3][0] + offset[0];
            pos[1] = mtx[3][1] + offset[1];
            pos[2] = mtx[3][2] + offset[2];
            gamSetPos(&g_gamMan, itemOid, pos);
            gamClearObjFlag(&g_gamMan, itemOid, 0x04000000);
            g_magSystem.attachActor(gamGetChrID(&g_gamMan, itemOid), -1, 0);
            static const TskEnemyDropParam initParam = { 2.0f, -15.0f, 2.0f, 0, 0 };
            dropParam = initParam;
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, new TskMovePhysic(itemOid, &dropParam), 0, 0, 1);
            uid = 0xA00;
            achrSetValue(obj, 0x66, &uid);
            itemOid = 0;
            achrSetValue(obj, 0x67, &itemOid);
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
    switch (emyManGetKind(&g_emyManager, oid)) {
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
extern "C" void enemyLoseLimb(TskEnemyAct *self, ACHRstat *obj, int limbMask)
{
    float pos[4];
    float rot[4];
    TskEnemyBloodSprayParam efx;
    int chrID = obj->m_chrID;
    int bone = -1;
    unsigned short uid = 0;
    int enemyType = enemyTypeOf(self->m_oid);

    switch (limbMask) {
    case 1:
        bone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01 Neck");
        uid = kPartsUid[enemyType][0];
        break;
    case 2:
        bone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01 R UpperArm");
        uid = kPartsUid[enemyType][1];
        break;
    case 4:
        bone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01 L UpperArm");
        uid = kPartsUid[enemyType][2];
        break;
    case 8:
        bone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01 R Thigh");
        uid = kPartsUid[enemyType][3];
        break;
    case 16:
        bone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01 L Thigh");
        uid = kPartsUid[enemyType][4];
        break;
    }

    objGetPos(obj, pos);
    objGetRot(obj, rot);
    enemyDropWeapon(obj, self->m_oid, chrID, uid, self->m_flags);

    self->m_actor = g_magSystem.m_scene.getActor(chrID);
    switch (limbMask) {
    case 1:
    case 2:
    case 4:
        break;
    case 8:
        bone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01 R Thigh");
        break;
    case 16:
        bone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01 L Thigh");
        break;
    }
    self->m_boneIdx = bone;

    efx.m_kind = 2;
    efx.m_unk04 = 4;
    efx.m_delay = 0;
    efx.m_pos = self->m_sprayPos;
    efx.m_dir = self->m_sprayDir;
    efx.m_scale = 1.0f;
    efx.m_duration = 0x2D;
    effSpawn(g_magSystem.m_scene.getEffMan(), &efx);

    if (obj->hasDamageFlag(8)) {
        if (obj->hasDamageFlag(0x10)) {
            if (limbMask == 8 || limbMask == 0x10) {
                TskEnemyBloodStayParam efx2;    // filled in, but never used
                float mtx2[4][4];
                efx2.m_unk04 = 4;
                efx2.m_kind = 4;
                efx2.m_delay = 0;
                int rootBone = g_magSystem.m_scene.getActor(chrID)->getNodeIndexByName("Bip01");
                g_magSystem.m_scene.getActor(chrID)->vfunc17(mtx2, rootBone);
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
        DogActor *actor = g_magSystem.m_scene.getActor(chrID);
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
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, new TskMovePhysic(partOid, &dropParam), 0, 0, 1);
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

extern "C" void enemyBloodAtNode(TskEnemyAct *self)
{
    struct {
        float m[4][4];
    } stack;

    self->m_actor->vfunc17(stack.m, self->m_boneIdx);
    self->m_sprayPos[0] = stack.m[3][0];
    self->m_sprayPos[1] = stack.m[3][1];
    self->m_sprayPos[2] = stack.m[3][2];
    self->m_sprayPos[3] = stack.m[3][3];
    self->m_sprayDir[0] = stack.m[2][0];
    self->m_sprayDir[1] = stack.m[2][1];
    self->m_sprayDir[2] = stack.m[2][2];
    self->m_sprayDir[3] = stack.m[2][3];
}

extern "C" int damageReact1(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0:
        case 20:
        case 10000:
        case 10020:
            self->m_mtnNo = 0x20;
            self->m_flags |= 8;
            break;
        case 10:
        case 30:
        case 10010:
        case 10030:
            self->m_mtnNo = 0x1D;
            self->m_flags |= 8;
            break;
        case 60:
        case 10060:
            self->m_mtnNo = 0x1F;
            self->m_flags |= 8;
            break;
        case 70:
        case 10070:
            self->m_mtnNo = 0x1C;
            self->m_flags |= 8;
            break;
        }
        self->m_step++;
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

static inline void getActorRot(const DogActor *actor, float *out)
{
    out[0] = actor->m_rot.m_x;
    out[1] = actor->m_rot.m_y;
    out[2] = actor->m_rot.m_z;
}

extern "C" int attackClaw(TskEnemyAct *self)
{
    switch (self->m_step) {
    case 0: {
        float rot[3];
        unsigned int oid = self->m_oid;
        int mtnNo = self->m_mtnNo;
        getActorRot(&g_magSystem.m_scene.m_actor[self->m_chrID], rot);
        objPlayMotion(oid, mtnNo, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        self->m_timer = 0;
        self->m_step = 1;
        break;
    }
    case 1:
        if (self->m_timer >= self->m_hitStart) {
            self->m_step = 2;
        }
        break;
    case 2:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) == 0) {
            if (self->m_timer <= self->m_hitEnd) {
                const char *nodeName = "b_fg_l";
                if (nodeName != 0) {
                    if (objIsNearNode(self->m_oid, self->m_targetOid, nodeName, self->m_hitRange) != 0 ||
                        objIsNearNode(self->m_oid, self->m_targetOid, "b_fg_r", self->m_hitRange) != 0) {
                        damageHit(0xBU, self->m_oid, 0, 0, self->m_atkKind, self->m_targetOid, 0);
                        self->m_step = 4;
                    }
                }
            }
        } else {
            self->m_step = 4;
        }
        break;
    case 3:
        if (self->m_timer == 0x1E) {
            return 1;
        }
        break;
    case 4:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    self->m_timer++;
    return 0;
}

extern "C" int attackVomit(TskEnemyAct *self)
{
    switch (self->m_step) {
    case 0: {
        float rot[3];
        unsigned int oid = self->m_oid;
        int mtnNo = self->m_mtnNo;
        getActorRot(&g_magSystem.m_scene.m_actor[self->m_chrID], rot);
        objPlayMotion(oid, mtnNo, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        self->m_timer = 0;
        self->m_step = 1;
        break;
    }
    case 1:
        if (self->m_timer >= self->m_hitStart) {
            self->m_step = 2;
        }
        break;
    case 2:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) == 0) {
            if (self->m_timer <= self->m_hitEnd) {
                if (objIsNearNode(self->m_oid, self->m_targetOid, "p_gero", self->m_hitRange) != 0 ||
                    objIsNearNode(self->m_oid, self->m_targetOid, "p_gero1", self->m_hitRange) != 0) {
                    damageHit(0xBU, self->m_oid, 0, 0, self->m_atkKind, self->m_targetOid, 0);
                }
            }
        } else {
            self->m_step = 4;
        }
        break;
    case 3:
        if (self->m_timer == 0x1E) {
            return 1;
        }
        break;
    case 4:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    self->m_timer++;
    return 0;
}

extern "C" int attackVomit2(TskEnemyAct *self)
{
    switch (self->m_step) {
    case 0: {
        float rot[3];
        unsigned int oid = self->m_oid;
        int mtnNo = self->m_mtnNo;
        getActorRot(&g_magSystem.m_scene.m_actor[self->m_chrID], rot);
        objPlayMotion(oid, mtnNo, -1, 0, 0, 1.0f / 60.0f, rot[1]);
        self->m_timer = 0;
        self->m_step = 1;
        break;
    }
    case 1:
        if (self->m_timer >= self->m_hitStart) {
            self->m_step = 2;
        }
        break;
    case 2:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) == 0) {
            if (self->m_timer <= self->m_hitEnd) {
                if (objIsNearNode(self->m_oid, self->m_targetOid, "p_gero", self->m_hitRange) != 0 ||
                    objIsNearNode(self->m_oid, self->m_targetOid, "p_gero1", self->m_hitRange) != 0) {
                    damageHit(0xBU, self->m_oid, 0, 0, self->m_atkKind, self->m_targetOid, 0);
                }
            }
        } else {
            self->m_step = 4;
        }
        break;
    case 3:
        if (self->m_timer == 0x1E) {
            return 1;
        }
        break;
    case 4:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
            return 1;
        }
        break;
    case 0x3E7:
        return 1;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damageReact9(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0:
            self->m_mtnNo = 8;
            self->m_flags |= 8;
            break;
        case 10:
            self->m_mtnNo = 7;
            self->m_flags |= 8;
            break;
        case 20:
        case 10000:
        case 10020:
            self->m_mtnNo = 0xF;
            self->m_flags |= 8;
            break;
        case 30:
        case 10010:
        case 10030:
            self->m_mtnNo = 0xE;
            self->m_flags |= 8;
            break;
        case 40:
        case 10040:
            self->m_mtnNo = 0x10;
            self->m_flags |= 8;
            break;
        case 50:
        case 10050:
            self->m_mtnNo = 0x11;
            self->m_flags |= 8;
            break;
        }
        self->m_step++;
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damageReact2(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0:
        case 10:
            self->m_mtnNo = 0x19;
            self->m_flags |= 8;
            break;
        case 20:
            self->m_mtnNo = 0x1C;
            self->m_flags |= 8;
            break;
        case 30:
            self->m_mtnNo = 0x1F;
            self->m_flags |= 8;
            break;
        }
        self->m_step++;
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

extern "C" int attackWeapon2(TskEnemyAct *self)
{
    DogActor *actor = &g_magSystem.m_scene.m_actor[self->m_chrID];
    switch (self->m_step) {
    case 0:
        emyPlaySound(self->m_oid, 0x13);
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, actor->getCurRotY());
        self->m_step++;
        self->m_timer = 0;
        break;
    case 1: {
        int cur = self->m_timer;
        int start = self->m_hitStart;
        int end = self->m_hitEnd;
        if ((float)(unsigned int)(cur >= start && cur <= end) != 0.0f) {
            unsigned short uid;
            unsigned short hitType;
            unsigned int wepOid;
            float range;
            int hit = 0;
            gamGetValue(&g_gamMan, self->m_oid, 0x66, &uid);
            gamGetValue(&g_gamMan, self->m_oid, 0x67, &wepOid);
            unqGetValue(g_gamMan.getUnqMan(), uid, 0x22, &hitType);
            unqGetValue(g_gamMan.getUnqMan(), uid, 0x30, &range);
            unsigned int pcOid = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0;
            if (g_magSystem.getPcState() != 9 &&
                emyWeaponHits(wepOid, hitType, pcOid, range) != 0) {
                hit = 1;
                damageHit(0xB, self->m_oid, 0, 0, self->m_atkKind, pcOid, 0);
            }
            unsigned int dogOid = g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0;
            if (g_magSystem.getBwnState() != 0xA &&
                g_magSystem.getBwnState() != 0xD &&
                emyWeaponHits(wepOid, hitType, dogOid, range) != 0) {
                hit = 1;
                damageHit(0xB, self->m_oid, 0, 0, self->m_atkKind, dogOid, 0);
            }
            emyPlaySound(self->m_oid, (hit != 0) ? 0x10 : 0xF);
        }
        if (self->m_timer == self->m_hitEnd) {
            self->m_step = 20;
        }
        break;
    }
    case 20:
        if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
            return 1;
        }
        break;
    case 999:
        return 1;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damageReact7(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            emyManCutHoldTimer(&g_emyManager, self->m_oid, utlRandRange(8, 0x10));
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0:
        case 10:
            self->m_mtnNo = 0x13;
            self->m_flags |= 8;
            break;
        case 20:
            self->m_mtnNo = 0x12;
            self->m_flags |= 8;
            break;
        case 30:
            self->m_mtnNo = 0xF;
            self->m_flags |= 8;
            break;
        case 10000:
        case 10010:
        case 10020:
        case 10030:
            self->m_mtnNo = 0x31;
            self->m_flags |= 8;
            break;
        }
        self->m_step++;
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damageReact8(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0:
        case 10:
            self->m_mtnNo = 0x13;
            self->m_flags |= 8;
            break;
        case 20:
        case 10000:
        case 10020:
            self->m_mtnNo = 0x12;
            self->m_flags |= 8;
            break;
        case 30:
        case 10010:
        case 10030:
            self->m_mtnNo = 0x11;
            self->m_flags |= 8;
            break;
        case 70:
            self->m_mtnNo = 0x15;
            self->m_flags |= 8;
            break;
        }
        self->m_step++;
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damageReact10(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0:
            self->m_mtnNo = 0xE;
            self->m_flags |= 8;
            break;
        case 10:
            self->m_mtnNo = 0xD;
            self->m_flags |= 8;
            break;
        case 20:
            self->m_mtnNo = 0x15;
            self->m_flags |= 8;
            break;
        case 10000:
        case 10020:
            self->m_mtnNo = 0x15;
            self->m_flags |= 8;
            break;
        case 30:
        case 10010:
        case 10030:
            self->m_mtnNo = 0x16;
            self->m_flags |= 8;
            break;
        }
        self->m_step++;
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damageReact5(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_6;
    }
    if (self->m_flags & 4) {
block_6:
        switch (self->m_step) {
        case 0:
        case 10:
            self->m_mtnNo = 0x19;
            self->m_flags |= 8;
            break;
        case 20:
            self->m_mtnNo = 0x1E;
            self->m_flags |= 8;
            break;
        case 30:
            self->m_mtnNo = 0x1F;
            self->m_flags |= 8;
            break;
        case 10000:
        case 10020:
            self->m_mtnNo = 0x1A;
            self->m_flags |= 8;
            break;
        case 10010:
        case 10030:
            self->m_mtnNo = 0x1B;
            self->m_flags |= 8;
            break;
        }
        self->m_step++;
        objPlayMotion(self->m_oid, self->m_mtnNo, -1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags &= ~4;
    }
    self->m_timer++;
    return 0;
}

extern "C" int damageReact6(TskEnemyAct *self)
{
    if (gamIsMotionDone(&g_gamMan, self->m_oid) != 0) {
        if (damageFinish(self) != 0) {
            return 1;
        }
        goto block_4;
    }
    if (self->m_flags & 4) {
block_4:
        self->m_mtnNo = 0x19;
        self->m_flags = self->m_flags | 8;
        objPlayMotion(self->m_oid, 0x19, 1, 0, 0, 1.0f / 60.0f, 32769.0f);
        self->m_flags = self->m_flags & ~4;
    }
    self->m_timer = self->m_timer + 1;
    return 0;
}

