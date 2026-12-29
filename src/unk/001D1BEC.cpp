#include "sdk/math.h"
#include "unk/001D1BEC.h"
#include "game/gamman.h"
#include "game/gamtrg.h"

extern "C" {
float gamGetRadius(GamMan *, unsigned int, int *);   // unk/001D3B44.cpp
void objSetRot(ObjStat *, float *);
float objGetGroundHeight(ObjStat *);
void func_001D9F08(ACHRstat *);
void achrSetValue(ACHRstat *, int, void *);
void achrAddValue(ACHRstat *, int, int);
int objGetWork(ObjStat *, int);
void objSetWork(ObjStat *, int, int);
void objAddWork(ObjStat *, int, int);
void fchrSetValue(FCHRstat *, int, void *);   // game/gamtrg.cpp
}

static inline MagScene *getMagScene(MagSystem *sys) { return &sys->m_scene; }
static inline MagLifeNoise *getSceneNoiseObj(MagScene *scene) { return &scene->m_noise; }

// GamMan::detachActor keeps extern "C" under its GCC 2 mangled name: as a
// fifth member of GamMan (game/gamman.h) it made ee-gcc 2.96 compile the
// matched code in snd/rxmpeg.cpp differently (main 63c098ca). hasACHR,
// hasFCHR, getACHRstat and getObjStat below are real members.
extern "C" void detachActor__6GamManUiUi(GamMan *self, unsigned int childOid, unsigned int parentOid)
{
    if (gamExists(self, childOid) != 0) {
        g_magSystem.attachActor(gamGetChrID(&g_gamMan, childOid), -1, 0);
        if (((parentOid >> 0x1C) & 3) == 1) {
            self->getACHRstat(parentOid)->m_attachID = -1;
        }
    }
}

extern "C" int gamGetValue(GamMan *self, unsigned int oid, int key, void *outPtr)
{
    int exists = gamExists(self, oid);

    if (exists != 0) {
        switch ((oid >> 0x1C) & 3) {
        case 0:
            fchrGetValue(gamGetVFchr(self, oid), key, outPtr);
            break;
        case 1:
            achrGetValue(self->getACHRstat(oid), key, outPtr);
            break;
        case 2:
            fchrGetValue(self->getObjStat(oid), key, outPtr);
            break;
        }
        return 0;
    }
    return exists;
}

extern "C" int gamSetValue(GamMan *self, unsigned int oid, int key, void *inPtr)
{
    if (gamExists(self, oid) == 0) {
        return 0;
    }
    switch ((oid >> 0x1C) & 3) {
    case 0:
        fchrSetValue((FCHRstat *)gamGetVFchr(self, oid), key, inPtr);
        break;
    case 1:
        {
            ACHRstat *obj = self->getACHRstat(oid);
            achrSetValue(obj, key, inPtr);
            if (key == 0x18 && ((oid >> 0x17) & 0x1F) == 2) {
                gamStartCollisionGrow(self, obj, gamGetRadius(self, oid, 0), 0);
            }
        }
        break;
    case 2:
        fchrSetValue((FCHRstat *)self->getObjStat(oid), key, inPtr);
        break;
    }
    return 1;
}

extern "C" void gamSetScale(GamMan *self, unsigned int oid, float fparg0)
{
    gamExists(self, oid);
    switch ((oid >> 0x1C) & 3) {
    case 1:
    case 2:
        {
            DogActor *actor = &g_magSystem.m_scene.m_actor[gamGetChrID(self, oid)];
            actor->m_scale.m_z = fparg0;
            actor->m_scale.m_y = fparg0;
            actor->m_scale.m_x = fparg0;
            actor->m_dirty = 1;
        }
        break;
    }
}

extern "C" float gamGetGroundHeight(GamMan *self, unsigned int oid)
{
    switch ((oid >> 0x1C) & 3) {
    case 1:
        return objGetGroundHeight(self->getACHRstat(oid));
    case 2:
        return objGetGroundHeight(self->getObjStat(oid));
    default:
        return 0.0f;
    }
}

extern "C" void gamAddValue(GamMan *self, unsigned int oid, int key, int delta)
{
    if (((oid >> 0x1C) & 3) == 1) {
        return achrAddValue(self->getACHRstat(oid), key, delta);
    }
}

extern "C" void gamSetUidFlag(GamMan *self, unsigned int uidArg, int flagMask, int setFlag)
{
    unsigned int uid = uidArg & 0xFFFF;
    int kind = (int)(uid >> 9);

    unqSetFlag(self->getUnqMan(), uid, flagMask);
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        {
            GamList<ACHRstat *>::iterator it;
            GamList<ACHRstat *>::iterator last;
            it = self->m_achrList.begin();
            last = self->m_achrList.end();
            while (it != last) {
                ACHRstat *item = *it;
                if (item->m_uid == uid) {
                    if (setFlag != 0) {
                        item->m_flg |= flagMask;
                    } else {
                        item->m_flg &= ~flagMask;
                    }
                }
                ++it;
            }
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        {
            GamList<FCHRstat *>::iterator it;
            GamList<FCHRstat *>::iterator last;
            it = self->m_fchrList.begin();
            last = self->m_fchrList.end();
            while (it != last) {
                FCHRstat *item = *it;
                if (item->m_uid == uid) {
                    if (setFlag != 0) {
                        item->m_flg |= flagMask;
                    } else {
                        item->m_flg &= ~flagMask;
                    }
                }
                ++it;
            }
        }
        break;
    }
}

extern "C" int gamGetWork(GamMan *self, unsigned int oid, int workIdx)
{
    if (gamExists(self, oid) == 0) {
        return -1;
    }
    switch ((oid >> 0x1C) & 3) {
    case 0:
        return objGetWork(gamGetVFchr(self, oid), workIdx);
    case 1:
        return objGetWork(self->getACHRstat(oid), workIdx);
    case 2:
        return objGetWork(self->getObjStat(oid), workIdx);
    }
    return 0;
}

extern "C" int gamSetWork(GamMan *self, unsigned int oid, int workIdx, int workVal)
{
    if (gamExists(self, oid) != 0) {
        switch ((oid >> 0x1C) & 3) {
        case 0:
            objSetWork(gamGetVFchr(self, oid), workIdx, workVal);
            break;
        case 1:
            objSetWork(self->getACHRstat(oid), workIdx, workVal);
            break;
        case 2:
            objSetWork(self->getObjStat(oid), workIdx, workVal);
            break;
        }
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

extern "C" int gamAddWork(GamMan *self, unsigned int oid, int workIdx, int delta)
{
    if (gamExists(self, oid) != 0) {
        switch ((oid >> 0x1C) & 3) {
        case 0:
            objAddWork(gamGetVFchr(self, oid), workIdx, delta);
            break;
        case 1:
            objAddWork(self->getACHRstat(oid), workIdx, delta);
            break;
        case 2:
            objAddWork(self->getObjStat(oid), workIdx, delta);
            break;
        }
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

extern "C" void gamSetHidden(GamMan *self, unsigned int oid, int hidden)
{
    if (hidden != 0) {
        gamSetObjFlag(self, oid, 1);
        return;
    }
    gamClearObjFlag(self, oid, 1);
}

extern "C" void gamSetActorBits(GamMan *self, unsigned int oid, int bits)
{
    int *bitsPtr;

    switch ((oid >> 0x1C) & 3) {
    case 1:
    case 2:
        bitsPtr = &g_magSystem.m_scene.m_actorFlags[gamGetChrID(self, oid)];
        *bitsPtr = (*bitsPtr & ~0x60) | ((bits & 3) << 5);
        break;
    }
}

extern "C" void gamKeepLights(GamMan *self, int lightMode)
{
    switch (lightMode) {
    case 0:
        getMagScene(&g_magSystem)->copyLightSet(7, 0);
        if (self->m_sysFlg & 0x04000000) {
            getMagScene(&g_magSystem)->copyLightSet(6, 1);
            self->m_sysFlg |= 0x10000000;
        }
        self->m_sysFlg |= 0x08000000;
        break;
    case 1:
        if (self->m_sysFlg & 0x04000000) {
            getMagScene(&g_magSystem)->copyLightSet(6, 1);
            self->m_sysFlg |= 0x10000000;
        }
        break;
    case 2:
        getMagScene(&g_magSystem)->copyLightSet(7, 0);
        self->m_sysFlg |= 0x08000000;
        break;
    }
}

extern "C" void gamRestoreLights(GamMan *self, int lightMode)
{
    switch (lightMode) {
    case 0:
        if (self->m_sysFlg & 0x08000000) {
            getMagScene(&g_magSystem)->copyLightSet(lightMode, 7);
        }
        if (self->m_sysFlg & 0x10000000) {
            return getMagScene(&g_magSystem)->copyLightSet(1, 6);
        }
        return;
    case 1:
        if (self->m_sysFlg & 0x10000000) {
            return getMagScene(&g_magSystem)->copyLightSet(lightMode, 6);
        }
        break;
    case 2:
        if (self->m_sysFlg & 0x08000000) {
            getMagScene(&g_magSystem)->copyLightSet(0, 7);
        }
        break;
    }
}

extern "C" void gamCopyLights(GamMan *self, unsigned int dstIdx, int srcIdx)
{
    switch (dstIdx) {
    case 0:
        self->m_sysFlg |= 0x02000000;
        break;
    case 1:
        self->m_sysFlg |= 0x04000000;
        break;
    case 6:
        self->m_sysFlg |= 0x08000000;
        break;
    case 7:
        self->m_sysFlg |= 0x10000000;
        break;
    }
    getMagScene(&g_magSystem)->copyLightSet(dstIdx, srcIdx);
}

static inline float wrapAngle(float angle)
{
    if (angle < -3.14159265358979323846) {
        angle += 6.28318530717958647692;
    }
    if (angle > 3.14159265358979323846) {
        angle -= 6.28318530717958647692;
    }
    return angle;
}

extern "C" void gamAddRot(GamMan *self, unsigned int oid, GamVec3 *delta)
{
    GamVec3 rot;
    float x = delta->x;
    float y = delta->y;
    float z = delta->z;

    if (((oid >> 0x1C) & 3) == 1) {
        ACHRstat *obj = self->getACHRstat(oid);
        objGetRot(obj, &rot.x);
        rot.x += x;
        rot.y += y;
        rot.z += z;
        rot.x = wrapAngle(rot.x);
        rot.y = wrapAngle(rot.y);
        rot.z = wrapAngle(rot.z);
        objSetRot(obj, &rot.x);
    }
}

extern "C" void gamAddPos(GamMan *self, unsigned int oid, GamVec3 *delta)
{
    GamVec3 stack;
    float x = delta->x;
    float y = delta->y;
    float z = delta->z;
    ACHRstat *obj;

    if (((oid >> 0x1C) & 3) == 1) {
        obj = self->getACHRstat(oid);
        objGetPos(obj, &stack.x);
        stack.x += x;
        stack.y += y;
        stack.z += z;
        objSetPos(obj, &stack.x);
    }
}

int GamMan::hasACHR(unsigned int oid)
{
    unsigned int idx = oid & 0x1FF;
    if (idx >= 0x80) {
        return 0;
    }
    return m_achrTbl[idx] != 0;
}

int GamMan::hasFCHR(unsigned int oid)
{
    unsigned int idx = oid & 0x1FF;
    if (idx < 1 || idx >= 0x280) {
        return 0;
    }
    return m_fchrTbl[idx] != 0;
}

extern "C" int gamHasVFchr(GamMan *self, int oid)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;

    it = self->m_vfchrList.begin();
    last = self->m_vfchrList.end();

    while (it != last) {
        if ((*it)->m_oid == oid) {
            return 1;
        }
        ++it;
    }
    return 0;
}

ACHRstat *GamMan::getACHRstat(unsigned int oid)
{
    return m_achrTbl[oid & 0x1FF];
}

ObjStat *GamMan::getObjStat(unsigned int oid)
{
    ObjStat *objStat;

    if ((((oid >> 0x17) & 0x1F) != 5) || (objStat = gamGetVFchr(this, oid), (objStat == 0))) {
        objStat = m_fchrTbl[oid & 0x1FF];
    }
    return objStat;
}

extern "C" FCHRstat *gamFindDoor(GamMan *self, int targetId)
{
    int doorId;
    GamList<FCHRstat *>::iterator it;
    GamList<FCHRstat *>::iterator last;

    it = self->m_fchrList.begin();
    last = self->m_fchrList.end();

    while (it != last) {
        unsigned int oid = (*it)->m_oid;
        if (((oid >> 0x17) & 0x1F) == 9) {
            gamGetValue(self, oid, 0x41, &doorId);
            if (doorId == targetId) {
                return *it;
            }
        }
        ++it;
    }
    return 0;
}

extern "C" ObjStat *gamGetVFchr(GamMan *self, unsigned int oid)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;

    it = self->m_vfchrList.begin();
    last = self->m_vfchrList.end();

    while (it != last) {
        ObjStat *item = *it;
        if ((unsigned int)item->m_oid == oid) {
            return item;
        }
        ++it;
    }
    return 0;
}

extern "C" int gamHasVFchrValue(GamMan *self, int key, int targetVal)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int out;

    it = self->m_vfchrList.begin();
    last = self->m_vfchrList.end();

    while (it != last) {
        fchrGetValue(*it, key, &out);
        if (targetVal == out) {
            return 1;
        }
        ++it;
    }
    return 0;
}

extern "C" int gamListAchr(GamMan *self, GamList<ACHRstat *> *outList, int kindFilter, unsigned int reqFlags, unsigned int exclFlags)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    int count;

    if (outList == 0) {
        if (kindFilter == -1) {
            return self->getAchrListPtr()->size();
        }
    } else if (outList->size() != 0) {
        if (outList->size() != 0) {
            outList->clear();
        }
    }

    count = 0;
    it = self->getAchrListPtr()->begin();
    last = self->getAchrListPtr()->end();
    while (it != last) {
        if (kindFilter != -1 && kindFilter != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (reqFlags != 0 && !(*it)->checkFlg(reqFlags)) {
            ++it;
        } else if (exclFlags != 0 && (*it)->checkFlg(exclFlags)) {
            ++it;
        } else {
            if (outList != 0) {
                outList->push_back(*it);
            }
            count++;
            ++it;
        }
    }
    return count;
}

extern "C" void gamListAchrNear(GamMan *self, GamVec3 *center, GamList<ACHRstat *> *outList, int kindFilter, unsigned int reqFlags, unsigned int exclFlags, float maxRange)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    GamVec3 pos;

    if (outList != 0 && outList->size() != 0) {
        if (outList->size() != 0) {
            outList->clear();
        }
    }

    it = self->getAchrListPtr()->begin();
    last = self->getAchrListPtr()->end();
    while (it != last) {
        if (kindFilter != -1 && kindFilter != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (reqFlags != 0 && !(*it)->checkFlg(reqFlags)) {
            ++it;
        } else if (exclFlags != 0 && (*it)->checkFlg(exclFlags)) {
            ++it;
        } else {
            objGetPos(*it, &pos.x);
            float deltaX = center->x - pos.x;
            if (deltaX < 0.0f) {
                deltaX = -deltaX;
            }
            float deltaZ = center->z - pos.z;
            if (deltaZ < 0.0f) {
                deltaZ = -deltaZ;
            }
            if (deltaX < maxRange && deltaZ < maxRange) {
                float dist = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
                if (dist < maxRange) {
                    (*it)->setTmp(dist);
                    outList->push_back(*it);
                }
            }
            ++it;
        }
    }
}

extern "C" int gamListFchr(GamMan *self, GamList<ObjStat *> *outList, int kindFilter, unsigned int reqFlags, unsigned int exclFlags)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int count;

    if (outList == 0 && kindFilter == -1 && reqFlags == 0) {
        return self->getFchrListPtr()->size();
    }
    if (outList != 0 && outList->size() != 0) {
        if (outList->size() != 0) {
            outList->clear();
        }
    }

    count = 0;
    it = ((GamList<ObjStat *> *)self->getFchrListPtr())->begin();
    last = ((GamList<ObjStat *> *)self->getFchrListPtr())->end();
    while (it != last) {
        if (kindFilter != -1 && kindFilter != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (reqFlags != 0 && !(*it)->checkFlg(reqFlags)) {
            ++it;
        } else if (exclFlags != 0 && (*it)->checkFlg(exclFlags)) {
            ++it;
        } else {
            if (outList != 0) {
                outList->push_back(*it);
            }
            count++;
            ++it;
        }
    }

    it = self->getAVFchrListPtr()->begin();
    last = self->getAVFchrListPtr()->end();
    while (it != last) {
        if (kindFilter != -1 && kindFilter != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (reqFlags != 0 && !(*it)->checkFlg(reqFlags)) {
            ++it;
        } else if (exclFlags != 0 && (*it)->checkFlg(exclFlags)) {
            ++it;
        } else {
            if (outList != 0) {
                outList->push_back(*it);
            }
            count++;
            ++it;
        }
    }
    return count;
}

extern "C" void gamSetSysFlg40000(GamMan *self)
{
    self->m_sysFlg |= 0x40000;
}

extern "C" void gamListFchrNear(GamMan *self, GamVec3 *center, GamList<ObjStat *> *outList, int kindFilter, unsigned int reqFlags, unsigned int exclFlags, float maxRange)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    GamVec3 pos;

    if (outList->size() != 0) {
        if (outList->size() != 0) {
            outList->clear();
        }
    }

    it = ((GamList<ObjStat *> *)self->getFchrListPtr())->begin();
    last = ((GamList<ObjStat *> *)self->getFchrListPtr())->end();
    while (it != last) {
        if (kindFilter != -1 && kindFilter != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (reqFlags != 0 && !(*it)->checkFlg(reqFlags)) {
            ++it;
        } else if (exclFlags != 0 && (*it)->checkFlg(exclFlags)) {
            ++it;
        } else {
            fchrGetPos(*it, &pos.x);
            float deltaX = center->x - pos.x;
            if (deltaX < 0.0f) {
                deltaX = -deltaX;
            }
            float deltaZ = center->z - pos.z;
            if (deltaZ < 0.0f) {
                deltaZ = -deltaZ;
            }
            if (deltaX < maxRange && deltaZ < maxRange) {
                float dist = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
                if (dist < maxRange) {
                    (*it)->setTmp(dist);
                    outList->push_back(*it);
                }
            }
            ++it;
        }
    }

    it = self->getAVFchrListPtr()->begin();
    last = self->getAVFchrListPtr()->end();
    while (it != last) {
        if (kindFilter != -1 && kindFilter != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (reqFlags != 0 && !(*it)->checkFlg(reqFlags)) {
            ++it;
        } else if (exclFlags != 0 && (*it)->checkFlg(exclFlags)) {
            ++it;
        } else {
            fchrGetPos(*it, &pos.x);
            float deltaX = center->x - pos.x;
            if (deltaX < 0.0f) {
                deltaX = -deltaX;
            }
            float deltaZ = center->z - pos.z;
            if (deltaZ < 0.0f) {
                deltaZ = -deltaZ;
            }
            if (deltaX < maxRange && deltaZ < maxRange) {
                float dist = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
                if (dist < maxRange) {
                    (*it)->setTmp(dist);
                    outList->push_back(*it);
                }
            }
            ++it;
        }
    }
}

extern "C" void func_001D3A14(GamMan *self, unsigned int oid)
{
    func_001D9F08(self->getACHRstat(oid));
}

extern "C" void gamSetNoise(GamMan *self, int level)
{
    if (!(self->m_sysFlg & 0x40)) {
        int noiseScale = self->m_noiseScale;
        MagLifeNoise *noiseObj = getSceneNoiseObj(&g_magSystem.m_scene);
        self->m_noiseLevel = level;
        noiseSetLevel(noiseObj, (int)(((float)(level * noiseScale) / 255.0f) * 2.0f));
    }
}

extern "C" void gamHoldNoise(GamMan *self, int restoreFlag)
{
    int savedLevel;

    if (restoreFlag != 0) {
        savedLevel = self->m_noiseSaved;
        if (savedLevel != -1) {
            gamSetNoise(self, savedLevel);
            self->m_noiseSaved = -1;
        }
    } else {
        self->m_noiseSaved = self->m_noiseLevel;
        gamSetNoise(self, restoreFlag);
    }
}

