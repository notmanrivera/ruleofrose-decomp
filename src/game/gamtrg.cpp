#include "include_asm.h"
#include "vtable.h"
#include "sdk/vu0copy.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magscene_actor.h"
#include "unk/TskMtnMove.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"
#include "mag/magsystem.h"
#include "unk/0020ED9C.h"
#include "game/gamsnd.h"
#include "bed/bedmemory.h"
#include "unk/WrdSrv.h"
struct ScrMan;


struct GamTrgCopy64 {
    long64 m_data[0xB0 / 8];
};
STATIC_ASSERT(sizeof(GamTrgCopy64) == 0xB0, GamTrgCopy64_size);


struct GamTrgVec2 {
    float x, y;
} __attribute__((aligned(16)));






// The position and rotation that DogActor keeps (DogEntity::m_pos, m_rot),
// three floats each.
static inline void getActorPos(DogActor *theActor, float *theOut)
{
    theOut[0] = theActor->m_pos.m_x;
    theOut[1] = theActor->m_pos.m_y;
    theOut[2] = theActor->m_pos.m_z;
}
static inline void getActorRot(DogActor *theActor, float *theOut)
{
    theOut[0] = theActor->m_rot.m_x;
    theOut[1] = theActor->m_rot.m_y;
    theOut[2] = theActor->m_rot.m_z;
}

#ifdef TARGET_PC
extern int _vt$7ObjStat;
#endif

// trgRegister hands its own fourth argument on to gamMakeOid (the
// new id's stat, -1 for the current one).
extern "C" void trgActivate(GamTrgMan *, GamTrgElem);
#include "unk/001D1BEC.h"
extern "C" void trgClearTouched(GamTrgMan *);
extern "C" void trgStopAll(GamTrgMan *);
extern "C" void scrRunNamed(ScrMan *, unsigned int, int, int, int, int, int, const char *);
extern "C" int objSetSector(ObjStat *, SctCell *);
#include "game/gamstat.h"
extern "C" int oidIsCharacter(unsigned int);
extern "C" void sceneSetMotionSpeed(MagScene *, int, float);
extern "C" void taskPause(GamTaskMan *, int, int);
extern "C" int gamGetMapNo(GamMan *);
extern "C" void objGetValue(ObjStat *, int, void *);
extern "C" void objSetValue(ObjStat *, int, void *);
extern "C" void mapToScreen(GamMapObj *, int, const float *, float *);
extern "C" void *objPlayMotion(int, int, int, int, const char *, float, float);
extern "C" void sceneRemoveActor(MagScene *, int);
extern "C" void gamStopGlint(GamMan *, int);

extern int D_002D8F60;
extern GamTaskMan g_gamTaskMan;
extern BedMemory g_bedMemory;
extern const char D_002FD640[];

extern ACHRstat::GetterSlot g_objOidGetterSlot;
extern ACHRstat::GetterSlot s_getterUid;
extern ACHRstat::GetterSlot s_getterChrId;
extern ACHRstat::GetterSlot s_getterSectaId;
extern ACHRstat::GetterSlot s_getterPos;
extern ACHRstat::GetterSlot s_getterRot;
extern ACHRstat::GetterSlot s_getterStat;
extern ACHRstat::GetterSlot s_getterAreaNo;
extern ACHRstat::GetterSlot s_getterInuFunc;
extern ACHRstat::GetterSlot s_getterColPrm;
extern ACHRstat::GetterSlot s_getterNameEng;
extern ACHRstat::GetterSlot s_getterNameJpn;
extern ACHRstat::GetterSlot s_getterIconNo;
extern ACHRstat::GetterSlot s_getterChrIdHigh;
extern ACHRstat::GetterSlot s_getterChrIdLow;
extern ACHRstat::GetterSlot s_getterSmellUidFirst;
extern ACHRstat::GetterSlot s_getterSmellUidSecond;
extern ACHRstat::GetterSlot s_getterSmellUidThird;
extern ACHRstat::GetterSlot s_getterSmellRange;
extern ACHRstat::GetterSlot s_getterScale;
extern ACHRstat::GetterSlot s_getterMenuOffsetPos;
extern ACHRstat::GetterSlot s_getterMenuOffsetRot;
extern ACHRstat::GetterSlot s_getterNodeName;
extern ACHRstat::GetterSlot s_getterMoveType;
extern ACHRstat::GetterSlot s_getterOffsetRot;
extern ACHRstat::GetterSlot s_getterLp;
extern ACHRstat::GetterSlot s_getterMaxLp;
extern ACHRstat::GetterSlot s_getterSt;
extern ACHRstat::GetterSlot s_getterDef;
extern ACHRstat::GetterSlot s_getterAvoid;
extern ACHRstat::GetterSlot s_getterAgi;
extern ACHRstat::GetterSlot s_getterNeckRotRange;

extern "C" void valueTableDtor(GamValueTable *self, int flags)
{
    heapFree(self->m_keys);
    heapFree(self->m_vals);
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void valueTableAdd(GamValueTable *self, unsigned short key, unsigned short entryVal)
{
    unsigned int i;

    for (i = 0; i < self->m_count; i++) {
        if (self->m_vals[i] == 0) {
            break;
        }
    }
    if (i < self->m_count) {
        self->m_vals[i] = entryVal;
        self->m_keys[i] = key;
    }
}

extern "C" void valueTableRemove(GamValueTable *self, int entryVal)
{
    unsigned int i;

    for (i = 0; i < self->m_count; i++) {
        if (self->m_vals[i] == entryVal) {
            break;
        }
    }
    if (i < self->m_count) {
        self->m_keys[i] = 0;
        self->m_vals[i] = 0;
        while (i < self->m_count - 1 && self->m_vals[i] == 0) {
            self->m_keys[i] = self->m_keys[i + 1];
            self->m_vals[i] = self->m_vals[i + 1];
            i++;
        }
        self->m_keys[i] = 0;
        self->m_vals[i] = 0;
    }
}

extern "C" int valueTableGet(GamValueTable *self, int key)
{
    unsigned int i;
    int ret = self->m_defaultVal;

    for (i = 0; i < self->m_count; i++) {
        if (self->m_vals[i] == 0) {
            break;
        }
        if (key == self->m_keys[i]) {
            ret = self->m_vals[i];
            break;
        }
    }
    return (i == self->m_count) ? 0 : ret;
}

extern "C" void objStatInit(ObjStat *self, int curStat, int oid, int chrId, unsigned short uid, int)
{
    SET_VTABLE(self, 0x258, &_vt$7ObjStat);
    self->m_pool.init();
    self->m_oid = oid;
    self->m_uid = uid;
    self->m_chrID = chrId;
    self->m_curStat = curStat;
    self->m_secta = 0;
    self->m_unk110 = 0;
    self->m_areaNo = 0;
    self->m_flgV = 0;
}

extern "C" void Xv_ObjStatDtor(ObjStat *self, int flags) asm("_$_7ObjStat");
extern "C" void Xv_ObjStatDtor(ObjStat *self, int flags)
{
    SET_VTABLE(self, 0x258, &_vt$7ObjStat);
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void objForgetSector(ObjStat *self)
{
    self->m_secta = 0;
    self->m_unk110 = 0;
    self->m_sectaKeep = 0;
}

extern "C" void objGetPos(ObjStat *self, float *outPos)
{
    int chrID = self->m_chrID;
    if (chrID == -1) {
        outPos[0] = self->m_posParam[0];
        outPos[1] = self->m_posParam[1];
        outPos[2] = self->m_posParam[2];
        return;
    }
    DogActor *actor = &g_magSystem.m_scene.m_actor[chrID];
    outPos[0] = actor->m_pos.m_x;
    outPos[1] = actor->m_pos.m_y;
    outPos[2] = actor->m_pos.m_z;
}

extern "C" void objGetRot(ObjStat *self, float *outRot)
{
    int chrID = self->m_chrID;
    if (chrID == -1) {
        outRot[0] = self->m_rotParam[0];
        outRot[1] = self->m_rotParam[1];
        outRot[2] = self->m_rotParam[2];
        return;
    }
    DogActor *actor = &g_magSystem.m_scene.m_actor[chrID];
    outRot[0] = actor->m_rot.m_x;
    outRot[1] = actor->m_rot.m_y;
    outRot[2] = actor->m_rot.m_z;
}

extern "C" int func_001D89BC()
{
    return 0;
}

extern "C" void objSetPos(ObjStat *self, float *inPos)
{
    self->m_posParam[0] = inPos[0];
    self->m_posParam[1] = inPos[1];
    self->m_posParam[2] = inPos[2];
    float *pos = self->m_posParam;
    int chrID = self->m_chrID;
    if (chrID != -1) {
        DogActor *actor = &g_magSystem.m_scene.m_actor[chrID];
        actor->m_pos.m_x = pos[0];
        actor->m_pos.m_y = pos[1];
        actor->m_pos.m_z = pos[2];
        actor->m_dirty = 1;
        SctCell *secta = self->m_secta;
        if (secta == 0 || (self->m_flg & 0x40)) {
            objSetSector(self, gamFindSector(&g_gamMan, pos, secta, (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2));
        }
    }
}

extern "C" void objSetRot(ObjStat *self, float *rot)
{
    int chrID = self->m_chrID;
    self->m_rotParam[0] = rot[0];
    self->m_rotParam[1] = rot[1];
    self->m_rotParam[2] = rot[2];
    if (chrID != -1) {
        g_magSystem.setActorRot(chrID, self->m_rotParam);
    }
}

extern "C" int objMoveTo(ObjStat *self, float *pos)
{
    SctCell *secta = gamFindSector(&g_gamMan, pos, self->m_secta, (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2);
    if (secta != 0) {
        objSetSector(self, secta);
        pos[1] = self->m_posParam[1];
        objSetPos(self, pos);
        return 1;
    }
    return 0;
}

extern "C" int objCanStandAt(ObjStat *self, float *pos)
{
    return gamFindSector(&g_gamMan, pos, self->m_secta,
                           (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2) != 0;
}

extern "C" void objPutOnGround(ObjStat *self, float *pos)
{
    SctCell *secta = gamFindSector(&g_gamMan, pos, self->m_secta, (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2);
    objSetSector(self, secta);
    float y = gamGetGroundY(&g_gamMan, secta, pos, 0);
    if (y != 100000.0f) {
        pos[1] = y;
    }
    objSetPos(self, pos);
}

extern "C" float objGetGroundHeight(ObjStat *self)
{
    SctCell *secta = 0;

    if (self->m_secta == 0) {
        int isChar = oidIsCharacter((unsigned int)self->m_oid);
        gamUseSectorLayer(&g_gamMan, isChar);
        secta = gamFindSectorAt(&g_gamMan, self->m_posParam, 0);
        gamUseSectorLayer(&g_gamMan, 0);
        if (secta != 0) {
            objSetSector(self, secta);
        } else {
            return 0.0f;
        }
    }
    objGetPos(self, self->m_posParam);
    return gamGetGroundY(&g_gamMan, secta, self->m_posParam, 0);
}

extern "C" int objSetSector(ObjStat *self, SctCell *secta)
{
    unsigned int flg = self->m_flg;
    if (flg & 0x40) {
        if (!(flg & 0x10000000)) {
            gamAddSolid(&g_gamMan, (int)secta, self->m_oid);
        }
        self->m_secta = secta;
        self->m_unk110 = secta;
        if (secta != 0) {
            self->m_sectaKeep = secta;
            self->m_keepPos[0] = self->m_posParam[0];
            self->m_keepPos[1] = self->m_posParam[1];
            self->m_keepPos[2] = self->m_posParam[2];
            self->m_keepPos[3] = self->m_posParam[3];
        }
        return 1;
    }
    self->m_secta = secta;
    self->m_unk110 = secta;
    return 0;
}

extern "C" void objUpdateSector(ObjStat *self)
{
    float *pos = self->m_posParam;
    int chrID = self->m_chrID;
    DogActor *actor;
    float x;
    float z;
    SctCell *secta;
    SctCell *newSecta;

    if ((chrID != -1) && ((actor = &g_magSystem.m_scene.m_actor[chrID], x = actor->m_pos.m_x, self->m_posParam[0] = x, pos[1] = actor->m_pos.m_y, pos[2] = actor->m_pos.m_z, secta = self->m_secta, (secta == 0)) || !(secta->m_rect[0] <= x) || !(x <= secta->m_rect[2]) || (z = self->m_posParam[2], !(secta->m_rect[1] <= z)) || !(z <= secta->m_rect[3]))) {
        newSecta = gamFindSector(&g_gamMan, pos, secta, (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2);
        if (newSecta != 0) {
            objSetSector(self, newSecta);
        }
    }
}

extern "C" void objFindSector(ObjStat *self)
{
    SctCell *secta = gamFindSector(&g_gamMan, self->m_posParam, self->m_secta, (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2);
    if (secta != 0) {
        self->m_unk110 = 0;
        objSetSector(self, secta);
    }
}

extern "C" void objUpdatePos(ObjStat *self, float *outPos)
{
    DogActor *actor = &g_magSystem.m_scene.m_actor[self->m_chrID];
    float *pos = self->m_posParam;
        pos[0] = actor->m_pos.m_x;
        pos[1] = actor->m_pos.m_y;
        pos[2] = actor->m_pos.m_z;
    vu0CopyVector(outPos, pos);
    SctCell *secta = self->m_secta;
    float x;
    float z;
    if ((secta == 0) || (x = pos[0], !(secta->m_rect[0] <= x)) || !(x <= secta->m_rect[2]) || (z = self->m_posParam[2], !(secta->m_rect[1] <= z)) || !(z <= secta->m_rect[3])) {
        SctCell *newSecta = gamFindSector(&g_gamMan, pos, secta, (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2);
        if (newSecta != 0) {
            objSetSector(self, newSecta);
        }
    }
}

extern "C" void objSetSectorNo(ObjStat *self, int sectorNo)
{
    float buf[4];

    objSetSector(self, gamGetSectorCenter(&g_gamMan, sectorNo, buf, 0));
    if (self->m_secta != 0) {
        objSetPos(self, buf);
    }
}

extern "C" void objGetValue(ObjStat *self, int key, void *out)
{
    switch (key) {
    case 1:
        *(int *)out = self->m_oid;
        break;
    case 2:
        *(unsigned short *)out = self->m_uid;
        break;
    case 3:
        *(int *)out = self->m_chrID;
        break;
    case 4:
        *(int *)out = self->getSectaID();
        break;
    case 5:
        objGetPos(self, (float *)out);
        break;
    case 6:
        objGetRot(self, (float *)out);
        break;
    case 7:
        *(int *)out = self->m_curStat;
        break;
    case 8:
        *(int *)out = self->m_areaNo;
        break;
    case 0xA:
        *(int *)out = self->m_inuFunc;
        break;
    case 0x10:
        *(unsigned short *)out = self->m_smellUid[0];
        break;
    case 0x11:
        *(unsigned short *)out = self->m_smellUid[1];
        break;
    case 0x12:
        *(unsigned short *)out = self->m_smellUid[2];
        break;
    case 0x13:
        *(float *)out = self->m_smellRange;
        break;
    case 0x14:
        *(float *)out = self->m_scale;
        break;
    case 0x18:
        self->getColPrm(out);
        break;
    case 0x1004:
        strncpy((char *)out, self->m_modelName, 0x10);
        break;
    case 0x1000:
        *(int *)out = self->m_modelNo;
        break;
    case 0x1001:
        memcpy(out, self->m_unk180, 0x10);
        break;
    case 0x1002:
        *(unsigned short *)out = self->m_unk124;
        break;
    case 0x1003:
        memcpy(out, self->m_keepPos, 0x20);
        break;
    case 0x1005:
        self->getColPrmKeep(out);
        break;
    }
}

extern "C" void objSetValue(ObjStat *self, int key, void *src)
{
    switch (key) {
    case 1:
        self->m_oid = *(int *)src;
        break;
    case 3:
        self->m_chrID = *(int *)src;
        break;
    case 2:
        self->m_uid = *(unsigned short *)src;
        break;
    case 5:
        objSetPos(self, (float *)src);
        break;
    case 6:
        objSetRot(self, (float *)src);
        break;
    case 7:
        self->m_curStat = *(int *)src;
        break;
    case 0x14:
        self->m_scale = *(float *)src;
        break;
    case 0x13:
        self->m_smellRange = *(float *)src;
        break;
    case 8:
        self->m_areaNo = *(int *)src;
        break;
    case 0x10:
        self->m_smellUid[0] = *(unsigned short *)src;
        break;
    case 0x11:
        self->m_smellUid[1] = *(unsigned short *)src;
        break;
    case 0x12:
        self->m_smellUid[2] = *(unsigned short *)src;
        break;
    case 0x1001:
        memcpy(self->m_unk180, src, 0x10);
        break;
    case 0x1002:
        self->m_unk124 = *(unsigned short *)src;
        break;
    case 0x1003:
        memcpy(self->m_keepPos, src, 0x20);
        break;
    case 0x1004:
        strncpy(self->m_modelName, (const char *)src, 0x10);
        break;
    case 0x1000:
        self->m_modelNo = *(int *)src;
        break;
    case 0x18:
        self->setColPrm(*(tagColParam *)src);
        break;
    }
}

extern "C" void gamRemoveSolid(GamMan *, unsigned int);
extern "C" void objSetHide(ObjStat *self, int hide)
{
    int idx;

    if (hide != 0) {
        if (self->m_flg & 0x40) {
            gamRemoveSolid(&g_gamMan, self->m_oid);
        }
    } else {
        if (self->m_flg & 0x40) {
            objFindSector(self);
        }
    }
    idx = self->m_chrID;
    if (idx != -1) {
        setMagSceneActorHide(g_magSystem.m_scene, idx, hide != 0);
    }
}

extern "C" void objRemoveActor(ObjStat *self)
{
    if (self->m_chrID != -1) {
        sceneRemoveActor(g_magSystem.getScene(), self->m_chrID);
    }
    self->m_chrID = -1;
    if ((((unsigned int)self->m_oid >> 23) & 0x1F) == 5) {
        gamStopGlint(&g_gamMan, self->m_oid);
    }
}

extern "C" void objLeaveSector(ObjStat *self)
{
    self->m_secta = 0;
    self->m_unk110 = 0;
}

extern "C" int objSave(ObjStat *self, ObjStatSave *outSave)
{
    if (self->m_chrID != -1) {
        getActorPos(g_magSystem.m_scene.getActor(self->m_chrID), self->m_posParam);
        getActorRot(g_magSystem.m_scene.getActor(self->m_chrID), self->m_rotParam);
    }
    *outSave = *(ObjStatSave *)&self->m_oid;
    return 0xB0;
}

extern "C" int objLoad(ObjStat *self, const ObjStatSave *save)
{
    *(ObjStatSave *)&self->m_oid = *save;
    self->m_sectaKeep = 0;
    self->m_unk110 = 0;
    self->m_secta = 0;
    return 0xB0;
}

extern "C" void achrInitByUid(ACHRstat *self, int uid)
{
    unsigned short id = uid;
    self->m_colPrm.m_colType = 2;
    self->m_colPrm.m_colCount = 2;
    self->m_colPrmKeep = self->m_colPrm;
    self->m_secta = 0;
    self->m_unk110 = 0;
    self->m_lastMtn = -1;
    self->m_inuFunc = -1;
    self->m_walkMtn = 2;
    self->m_rotSpeed = self->m_walkMtnSpeed = 1.0f;
    self->m_backTurnAngle = 3.1415926f;
    self->m_turnMtnPos = -1;
    self->m_turnMtnNeg = -1;
    self->m_attachID = -1;
    self->m_unqInfo = 0;
    self->m_unqStat = 0;

    switch (id >> 9) {
    case 0: {
        GamUnqChara *unqRec = (GamUnqChara *)unqGetRecord(g_gamMan.getUnqMan(), id);
        self->m_unqRecord = &unqRec->m_common;
        if (unqRec != 0) {
            self->m_unqInfo = &unqRec->m_common;
            self->m_unqStat = &unqRec->m_stat;
        }
        GamUnqChara *rec = (GamUnqChara *)self->m_unqRecord;
        self->m_unk430 = 0x80;
        self->m_unk42E = 0x80;
        unsigned short maxLp = rec->m_stat.m_maxLp;
        self->m_unk42A = maxLp;
        self->m_lp = maxLp;
        self->m_flg = rec->m_flg;
        self->m_equipItemUid = 0;
        break;
    }
    case 2: {
        GamUnqChara *unqRec = (GamUnqChara *)unqGetRecord(g_gamMan.getUnqMan(), id);
        self->m_unqRecord = &unqRec->m_common;
        if (unqRec != 0) {
            self->m_unqInfo = &unqRec->m_common;
            self->m_unqStat = &unqRec->m_stat;
        }
        GamUnqChara *rec = (GamUnqChara *)self->m_unqRecord;
        self->m_lp = rec->m_stat.m_maxLp;
        self->m_flg = rec->m_flg;
        self->m_weaponUid = 0xA00;
        self->m_curStat = 0;
        break;
    }
    case 1:
    case 3: {
        GamUnqChara *unqRec = (GamUnqChara *)unqGetRecord(g_gamMan.getUnqMan(), id);
        self->m_unqRecord = &unqRec->m_common;
        if (unqRec != 0) {
            self->m_unqInfo = &unqRec->m_common;
            self->m_unqStat = &unqRec->m_stat;
        }
        GamUnqChara *rec = (GamUnqChara *)self->m_unqRecord;
        self->m_lp = rec->m_stat.m_maxLp;
        self->m_flg = rec->m_flg;
        break;
    }
    }

    if (self->m_unqInfo != 0) {
        self->m_smellUid[0] = self->m_unqInfo->m_smellUid1;
        self->m_smellUid[1] = self->m_unqInfo->m_smellUid2;
        self->m_smellUid[2] = self->m_unqInfo->m_smellUid3;
        self->m_smellRange = self->m_unqInfo->m_smellRange;
    }
    self->m_flg |= 0x200040;
}

extern "C" void achrInitGetters(ACHRstat *self)
{
    memset(self->m_unk280, 0, 0x109);
    self->m_getters[0] = g_objOidGetterSlot;
    self->m_getters[1] = s_getterUid;
    self->m_getters[2] = s_getterChrId;
    self->m_getters[3] = s_getterSectaId;
    self->m_getters[4] = s_getterPos;
    self->m_getters[5] = s_getterRot;
    self->m_getters[6] = s_getterStat;
    self->m_getters[7] = s_getterAreaNo;
    self->m_getters[9] = s_getterInuFunc;
    self->m_getters[23] = s_getterColPrm;
    self->m_getters[10] = s_getterNameEng;
    self->m_getters[11] = s_getterNameJpn;
    self->m_getters[12] = s_getterIconNo;
    self->m_getters[13] = s_getterChrIdHigh;
    self->m_getters[14] = s_getterChrIdLow;
    self->m_getters[15] = s_getterSmellUidFirst;
    self->m_getters[16] = s_getterSmellUidSecond;
    self->m_getters[17] = s_getterSmellUidThird;
    self->m_getters[18] = s_getterSmellRange;
    self->m_getters[19] = s_getterScale;
    self->m_getters[20] = s_getterMenuOffsetPos;
    self->m_getters[21] = s_getterMenuOffsetRot;
    self->m_getters[22] = s_getterNodeName;
    self->m_getters[24] = s_getterMoveType;
    self->m_getters[25] = s_getterOffsetRot;
    self->m_getters[26] = s_getterLp;
    self->m_getters[27] = s_getterMaxLp;
    self->m_getters[28] = s_getterSt;
    self->m_getters[29] = s_getterDef;
    self->m_getters[30] = s_getterAvoid;
    self->m_getters[31] = s_getterAgi;
    self->m_getters[32] = s_getterNeckRotRange;
}

extern "C" void achrRemove(ACHRstat *self)
{
    objRemoveActor(self);
    if (taskIsAlive(&g_gamTaskMan, self->m_avoidTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_avoidTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, self->m_colGrowTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_colGrowTaskID);
    }
}

extern "C" void func_001D9F08(ACHRstat *) {
}

extern "C" void achrStop(ACHRstat *self, int clearKeep)
{
    self->m_secta = 0;
    self->m_unk110 = 0;
    if (clearKeep != 0) {
        self->m_sectaKeep = 0;
    }
    achrEndTasks(self);
}

extern "C" int achrIsMoveDone(ACHRstat *self)
{
    if (taskIsAlive(&g_gamTaskMan, self->m_mtnTaskID) != 0) {
        return ((TskMtnMove *)self->m_mtnTask)->isMotionDone();
    }
    return 0;
}

extern "C" float sceneGetMotionSpeed(MagScene *, int);
extern "C" int achrIsMotionDone(ACHRstat *self)
{
    int stopped = g_magSystem.m_scene.getActor(self->m_chrID)->isMotionRunning() == 0;
    if (self->m_flg & 0x100) {
        if (sceneGetMotionSpeed(&g_magSystem.m_scene, self->m_chrID) < 0.0f) {
            if (sceneGetMotionSpeed(&g_magSystem.m_scene, self->m_chrID) >= -0.0000001f) {
                goto ret0;
            }
        } else {
            if (sceneGetMotionSpeed(&g_magSystem.m_scene, self->m_chrID) <= 0.0000001f) {
            ret0:
                return 0;
            }
        }
    }
    return stopped;
}

extern "C" int achrIsTurnDone(ACHRstat *self)
{
    return ~self->m_rotTaskID == 0;
}

extern "C" void func_001DA06C(void) {
}

extern "C" void func_001DA074(ACHRstat *theStat) {
}

extern "C" void achrEndTasks(ACHRstat *self)
{
    if (taskIsAlive(&g_gamTaskMan, self->m_mtnTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_mtnTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, self->m_moveTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_moveTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, self->m_actionTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_actionTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, self->m_rotTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_rotTaskID);
    }
    self->m_mtnTaskID = -1;
    self->m_moveTaskID = -1;
    self->m_actionTaskID = -1;
    self->m_rotTaskID = -1;
}

extern "C" void achrPauseTasks(ACHRstat *self, int pause, int includeMtn)
{
    if (includeMtn != 0) {
        taskPause(&g_gamTaskMan, self->m_mtnTaskID, pause);
    }
    taskPause(&g_gamTaskMan, self->m_moveTaskID, pause);
    taskPause(&g_gamTaskMan, self->m_actionTaskID, pause);
    taskPause(&g_gamTaskMan, self->m_rotTaskID, pause);
}

extern "C" void achrEndMoveTasks(ACHRstat *self)
{
    if (taskIsAlive(&g_gamTaskMan, self->m_moveTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_moveTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, self->m_actionTaskID) != 0) {
        taskKill(&g_gamTaskMan, self->m_actionTaskID);
    }
    self->m_moveTaskID = -1;
    self->m_actionTaskID = -1;
}

extern "C" void achrGetValue(ACHRstat *self, int key, void *out)
{
    if (key < 0x22) {
        (self->*self->m_getterFns[key])(out);
    } else {
        switch (key) {
        case 0x1000:
        case 0x1001:
        case 0x1002:
        case 0x1003:
        case 0x1004:
        case 0x1005:
            objGetValue(self, key, out);
            break;
        case 0x1100:
            *(int *)out = self->m_walkMtn;
            break;
        case 0x1101:
            *(int *)out = self->m_turnMtnPos;
            break;
        case 0x1102:
            *(int *)out = self->m_turnMtnNeg;
            break;
        case 0x1103:
            *(float *)out = self->m_walkMtnSpeed;
            break;
        case 0x1104:
            *(float *)out = self->m_rotSpeed;
            break;
        case 0x1105:
            *(float *)out = self->m_backTurnAngle;
            break;
        case 0x1201:
            *(float *)out = self->m_savedMtnSpeed;
            break;
        case 0x22:
            *(int *)out = self->m_unk390[0];
            break;
        case 0x23:
            *(int *)out = self->m_unk390[1];
            break;
        case 0x24:
            *(int *)out = self->m_unk390[2];
            break;
        case 0x25:
            *(int *)out = self->m_unk390[3];
            break;
        case 0x26:
            *(int *)out = self->m_unk390[4];
            break;
        case 0x27:
            *(int *)out = self->m_unk390[5];
            break;
        case 0x28:
            *(int *)out = self->m_unk390[6];
            break;
        case 0x29:
            *(int *)out = self->m_unk390[7];
            break;
        case 0x2A:
            *(int *)out = self->m_unk390[8];
            break;
        case 0x2B:
            *(int *)out = self->m_unk390[9];
            break;
        case 0x2C:
            *(int *)out = self->m_unk390[10];
            break;
        case 0x2D:
            *(int *)out = self->m_unk390[11];
            break;
        case 0x2E:
            *(int *)out = self->m_unk390[12];
            break;
        case 0x2F:
            *(int *)out = self->m_unk390[13];
            break;
        case 0x30:
            *(int *)out = self->m_unk390[14];
            break;
        case 0x31:
            *(int *)out = self->m_unk390[15];
            break;
        case 0x8:
            *(int *)out = self->m_areaNo;
            break;
        case 0x9:
            break;
        case 0x32:
            *(unsigned short *)out = self->m_equipItemUid;
            break;
        case 0x33:
            *(unsigned short *)out = self->m_unk42A;
            break;
        case 0x34:
            *(unsigned short *)out = self->m_basePos;
            break;
        case 0x35:
            *(unsigned short *)out = self->m_unk42E;
            break;
        case 0x36:
            *(unsigned short *)out = self->m_unk430;
            break;
        case 0x37:
            *(unsigned short *)out = self->m_unk432;
            break;
        case 0x38:
            *(unsigned short *)out = self->m_unk434;
            break;
        case 0x59:
            memcpy(out, &self->m_basePos, 0x10);
            break;
        case 0x5A:
            *(unsigned short *)out = self->m_voiceKind;
            break;
        case 0x5B:
            *(float *)out = self->m_unk444;
            break;
        case 0x5C:
            *(float *)out = self->m_unk448;
            break;
        case 0x5D:
            *(unsigned short *)out = self->m_unk44C;
            break;
        case 0x5E:
            *(unsigned short *)out = self->m_reviveCount;
            break;
        case 0x5F:
            *(float *)out = self->m_sightRange;
            break;
        case 0x60:
            *(unsigned short *)out = self->m_unk454;
            break;
        case 0x61:
            *(unsigned short *)out = self->m_unk456;
            break;
        case 0x62:
            *(unsigned short *)out = self->m_unk458;
            break;
        case 0x63:
            *(unsigned short *)out = self->m_unk45A;
            break;
        case 0x64:
            *(int *)out = self->m_unk45C;
            break;
        case 0x66:
            *(unsigned short *)out = self->m_weaponUid;
            break;
        case 0x67:
            *(int *)out = self->m_weaponOid;
            break;
        case 0x68:
            *(unsigned short *)out = self->m_atkSector;
            break;
        case 0x69:
            *(unsigned short *)out = self->m_unk468;
            break;
        case 0x6A:
            *(unsigned short *)out = self->m_maxComboHits;
            break;
        case 0x6B:
            *(unsigned short *)out = self->m_unk46C;
            break;
        case 0x6C:
            *(unsigned short *)out = self->m_unk46E;
            break;
        case 0x6D:
            *(unsigned short *)out = self->m_unk470;
            break;
        case 0x6E:
            *(unsigned short *)out = self->m_unk472;
            break;
        case 0x6F:
            *(unsigned short *)out = self->m_unk474;
            break;
        }
    }
}

extern "C" void achrSetValue(ACHRstat *self, int key, void *src)
{
    switch (key) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x1000:
    case 0x1001:
    case 0x1002:
    case 0x1003:
    case 0x1004:
        objSetValue(self, key, src);
    case 0x32:
        self->m_equipItemUid = *(unsigned short *)src;
        break;
    case 0x33:
        self->m_unk42A = *(unsigned short *)src;
        break;
    case 0x34:
        self->m_basePos = *(unsigned short *)src;
        break;
    case 0x35:
        self->m_unk42E = *(unsigned short *)src;
        break;
    case 0x36:
        self->m_unk430 = *(unsigned short *)src;
        break;
    case 0x37:
        self->m_unk432 = *(unsigned short *)src;
        break;
    case 0x38:
        self->m_unk434 = *(unsigned short *)src;
        break;
    case 0x1A:
        self->m_offsetRot = *(float *)src;
        break;
    case 0x1B:
        self->m_lp = *(unsigned short *)src;
        break;
    case 0x8:
        self->m_areaNo = *(int *)src;
        break;
    case 0xA:
        self->m_inuFunc = *(int *)src;
        break;
    case 0x1201:
        self->m_savedMtnSpeed = *(float *)src;
        break;
    case 0x1100:
        self->m_walkMtn = *(int *)src;
        break;
    case 0x1101:
        self->m_turnMtnPos = *(int *)src;
        break;
    case 0x1102:
        self->m_turnMtnNeg = *(int *)src;
        break;
    case 0x1103:
        self->m_walkMtnSpeed = *(float *)src;
        break;
    case 0x1104:
        self->m_rotSpeed = *(float *)src;
        break;
    case 0x1105:
        self->m_backTurnAngle = *(float *)src;
        break;
    case 0x22:
        self->m_unk390[0] = *(int *)src;
        break;
    case 0x23:
        self->m_unk390[1] = *(int *)src;
        break;
    case 0x24:
        self->m_unk390[2] = *(int *)src;
        break;
    case 0x25:
        self->m_unk390[3] = *(int *)src;
        break;
    case 0x26:
        self->m_unk390[4] = *(int *)src;
        break;
    case 0x27:
        self->m_unk390[5] = *(int *)src;
        break;
    case 0x28:
        self->m_unk390[6] = *(int *)src;
        break;
    case 0x29:
        self->m_unk390[7] = *(int *)src;
        break;
    case 0x2A:
        self->m_unk390[8] = *(int *)src;
        break;
    case 0x2B:
        self->m_unk390[9] = *(int *)src;
        break;
    case 0x2C:
        self->m_unk390[10] = *(int *)src;
        break;
    case 0x2D:
        self->m_unk390[11] = *(int *)src;
        break;
    case 0x2E:
        self->m_unk390[12] = *(int *)src;
        break;
    case 0x2F:
        self->m_unk390[13] = *(int *)src;
        break;
    case 0x30:
        self->m_unk390[14] = *(int *)src;
        break;
    case 0x31:
        self->m_unk390[15] = *(int *)src;
        break;
    case 0x5A:
        self->m_voiceKind = *(unsigned short *)src;
        break;
    case 0x59:
        memcpy(&self->m_basePos, src, 0x10);
        break;
    case 0x5B:
        self->m_unk444 = *(float *)src;
        break;
    case 0x5C:
        self->m_unk448 = *(float *)src;
        break;
    case 0x5D:
        self->m_unk44C = *(unsigned short *)src;
        break;
    case 0x5E:
        self->m_reviveCount = *(unsigned short *)src;
        break;
    case 0x5F:
        self->m_sightRange = *(float *)src;
        break;
    case 0x60:
        self->m_unk454 = *(unsigned short *)src;
        break;
    case 0x61:
        self->m_unk456 = *(unsigned short *)src;
        break;
    case 0x62:
        self->m_unk458 = *(unsigned short *)src;
        break;
    case 0x63:
        self->m_unk45A = *(unsigned short *)src;
        break;
    case 0x64:
        self->m_unk45C = *(unsigned short *)src;
        break;
    case 0x65:
        self->m_unk460 = *(float *)src;
        break;
    case 0x66:
        self->m_weaponUid = *(unsigned short *)src;
        break;
    case 0x67:
        self->m_weaponOid = *(int *)src;
        break;
    case 0x68:
        self->m_atkSector = *(unsigned short *)src;
        break;
    case 0x69:
        self->m_unk468 = *(unsigned short *)src;
        break;
    case 0x6A:
        self->m_maxComboHits = *(unsigned short *)src;
        break;
    case 0x6B:
        self->m_unk46C = *(unsigned short *)src;
        break;
    case 0x6C:
        self->m_unk46E = *(unsigned short *)src;
        break;
    case 0x6D:
        self->m_unk470 = *(unsigned short *)src;
        break;
    case 0x6E:
        self->m_unk472 = *(unsigned short *)src;
        break;
    case 0x6F:
        self->m_unk474 = *(unsigned short *)src;
        break;
    }
}

// g_objOidGetterSlot (0x2FC418): the end of game/gamstat's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterUid);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterChrId);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterSectaId);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterPos);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterRot);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterStat);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterAreaNo);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterInuFunc);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterColPrm);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterNameEng);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterNameJpn);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterIconNo);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterChrIdHigh);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterChrIdLow);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterSmellUidFirst);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterSmellUidSecond);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterSmellUidThird);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterSmellRange);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterScale);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterMenuOffsetPos);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterMenuOffsetRot);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterNodeName);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterMoveType);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterOffsetRot);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterLp);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterMaxLp);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterSt);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterDef);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterAvoid);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterAgi);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", s_getterNeckRotRange);

extern "C" void achrAddValue(ACHRstat *self, int key, int src)
{
    sceVu0FVECTOR vec;

    switch (key) {
    case 0x5:
        objGetPos(self, vec);
        sceVu0AddVector(vec, vec, (float *)src);
        objSetPos(self, vec);
        break;
    case 0x6:
        objGetRot(self, vec);
        sceVu0AddVector(vec, vec, (float *)src);
        objSetRot(self, (float *)src);
        break;
    case 0x7:
        self->m_curStat = *(int *)src;
        break;
    case 0x14:
        self->m_scale += *(float *)src;
        break;
    case 0x1B:
        self->m_lp += *(unsigned short *)src;
        break;
    case 0x22:
        self->m_unk390[0] += *(int *)src;
        break;
    case 0x23:
        self->m_unk390[1] += *(int *)src;
        break;
    case 0x24:
        self->m_unk390[2] += *(int *)src;
        break;
    case 0x25:
        self->m_unk390[3] += *(int *)src;
        break;
    case 0x26:
        self->m_unk390[4] += *(int *)src;
        break;
    case 0x27:
        self->m_unk390[5] += *(int *)src;
        break;
    case 0x28:
        self->m_unk390[6] += *(int *)src;
        break;
    case 0x29:
        self->m_unk390[7] += *(int *)src;
        break;
    case 0x2A:
        self->m_unk390[8] += *(int *)src;
        break;
    case 0x2B:
        self->m_unk390[9] += *(int *)src;
        break;
    case 0x2C:
        self->m_unk390[10] += *(int *)src;
        break;
    case 0x2D:
        self->m_unk390[11] += *(int *)src;
        break;
    case 0x2E:
        self->m_unk390[12] += *(int *)src;
        break;
    case 0x2F:
        self->m_unk390[13] += *(int *)src;
        break;
    case 0x30:
        self->m_unk390[14] += *(int *)src;
        break;
    case 0x31:
        self->m_unk390[15] += *(int *)src;
        break;
    case 0x33:
        self->m_unk42A += *(unsigned short *)src;
        break;
    case 0x34:
        self->m_basePos += *(unsigned short *)src;
        break;
    case 0x35:
        self->m_unk42E += *(unsigned short *)src;
        break;
    case 0x36:
        self->m_unk430 += *(unsigned short *)src;
        break;
    case 0x37:
        self->m_unk432 += *(unsigned short *)src;
        break;
    case 0x38:
        self->m_unk434 += *(unsigned short *)src;
        break;
    case 0x4F:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[0] += *(unsigned short *)src;
        break;
    case 0x50:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[1] += *(unsigned short *)src;
        break;
    case 0x51:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[2] += *(unsigned short *)src;
        break;
    case 0x52:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[3] += *(unsigned short *)src;
        break;
    case 0x53:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[4] += *(unsigned short *)src;
        break;
    case 0x54:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[5] += *(unsigned short *)src;
        break;
    case 0x55:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[6] += *(unsigned short *)src;
        break;
    case 0x56:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[7] += *(unsigned short *)src;
        break;
    case 0x57:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[8] += *(unsigned short *)src;
        break;
    case 0x58:
        ((GamUnqEnemy *)self->m_unqRecord)->m_emyAttrs[9] += *(unsigned short *)src;
        break;
    case 0x5A:
        self->m_voiceKind += *(unsigned short *)src;
        break;
    case 0x5B:
        self->m_unk444 += *(float *)src;
        break;
    case 0x5C:
        self->m_unk448 += *(float *)src;
        break;
    case 0x5D:
        self->m_unk44C += *(unsigned short *)src;
        break;
    case 0x5E:
        self->m_reviveCount += *(unsigned short *)src;
        break;
    case 0x5F:
        self->m_sightRange += *(float *)src;
        break;
    case 0x62:
        self->m_unk458 += *(unsigned short *)src;
        break;
    case 0x63:
        self->m_unk45A += *(unsigned short *)src;
        break;
    case 0x64:
        self->m_unk45C += *(unsigned short *)src;
        break;
    case 0x65:
        self->m_unk460 += *(float *)src;
        break;
    case 0x68:
        self->m_atkSector += *(unsigned short *)src;
        break;
    case 0x69:
        self->m_unk468 += *(unsigned short *)src;
        break;
    case 0x6A:
        self->m_maxComboHits += *(unsigned short *)src;
        break;
    case 0x6B:
        self->m_unk46C += *(unsigned short *)src;
        break;
    case 0x6C:
        self->m_unk46E += *(unsigned short *)src;
        break;
    case 0x6D:
        self->m_unk470 += *(unsigned short *)src;
        break;
    case 0x6E:
        self->m_unk472 += *(unsigned short *)src;
        break;
    case 0x6F:
        self->m_unk474 += *(unsigned short *)src;
        break;
    }
}

extern "C" int objGetWork(ObjStat *self, int slot)
{
    return self->m_work[slot];
}

extern "C" void objSetWork(ObjStat *self, int slot, int workVal)
{
    self->m_work[slot] = workVal;
}

extern "C" void objAddWork(ObjStat *self, int slot, int delta)
{
    self->m_work[slot] += delta;
}

extern "C" void achrSetMotionSpeed(ACHRstat *self, float fparg0)
{
    self->m_walkMtnSpeed = fparg0;
    sceneSetMotionSpeed(g_magSystem.getScene(), self->m_chrID, fparg0);
}

extern "C" void fchrInitByUid(FCHRstat *self, int uid)
{
    unsigned short id = uid;
    self->m_colPrm.m_colType = 2;
    self->m_colPrm.m_colCount = 2;
    self->m_colPrmKeep = self->m_colPrm;
    self->m_secta = 0;
    self->m_unk110 = 0;
    self->m_inuFunc = -1;
    self->m_lastMtn = -1;
    self->m_attachID = -1;
    self->m_flg = 0;
    self->m_unq = 0;

    switch (id >> 9) {
    case 6:
    case 7:
    case 8:
        break;
    case 4:
        self->m_flg = 0;
        break;
    case 5: {
        GamUnqItem *rec = unqGetRecord(g_gamMan.getUnqMan(), id);
        self->m_scrBit = 0;
        self->m_unk288 = rec;
        register void *sub PS2_REG("$5") = rec->m_sub80;
        int flags = rec->m_flg;
        self->m_unk290 = 1;
        self->m_flg = flags;
        self->m_unk284 = sub;
        self->m_unq = rec;
        break;
    }
    case 9:
        self->m_doorId = -1;
        self->m_unk294 = -1;
        break;
    }

    if (self->m_unq != 0) {
        self->m_smellUid[0] = self->m_unq->m_common.m_smellUid1;
        self->m_smellUid[1] = self->m_unq->m_common.m_smellUid2;
        self->m_smellUid[2] = self->m_unq->m_common.m_smellUid3;
        self->m_smellRange = self->m_unq->m_common.m_smellRange;
    }
}

extern "C" void fchrGetValue(ObjStat *obj, int key, void *out)
{
    FCHRstat *fchr = (FCHRstat *)obj;

    switch (key) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 0xA:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x1000:
    case 0x1001:
    case 0x1002:
    case 0x1003:
    case 0x1004:
    case 0x1005:
        objGetValue(obj, key, out);
        break;
    case 0x1F:
        *(unsigned short *)out = fchr->m_lp;
        break;
    case 0x20:
        *(int *)out = fchr->m_doorId;
        break;
    case 0x21:
        *(unsigned short *)out = fchr->m_unk290;
        break;
    case 0x40:
        *(int *)out = fchr->m_scrBit;
        break;
    case 0x43:
        *(FCHRstatParam *)out = fchr->m_placedPos;
        break;
    case 0x32:
        *(unsigned short *)out = fchr->m_unk28C_u16;
        break;
    case 0x33:
        *(float *)out = fchr->m_unk290_f;
        break;
    case 0x35:
    case 0x3A:
        *(int *)out = fchr->m_unk298;
        break;
    case 0x36:
    case 0x41:
        *(int *)out = fchr->m_doorId;
        break;
    case 0x37:
    case 0x3C:
        *(int *)out = fchr->m_unk290_i;
        break;
    case 0x34:
    case 0x38:
    case 0x3F:
        *(int *)out = fchr->m_unk294;
        break;
    default:
        break;
    }
}

extern "C" void fchrSetValue(FCHRstat *self, int key, void *src)
{
    switch (key) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 0xA:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x1000:
    case 0x1001:
    case 0x1002:
    case 0x1003:
    case 0x1004:
        objSetValue(self, key, src);
        break;
    case 0x1F:
        self->m_lp = *(unsigned short *)src;
        break;
    case 0x21:
        self->m_unk290 = *(unsigned short *)src;
        break;
    case 0x40:
        self->m_scrBit = *(int *)src;
        break;
    case 0x43:
        memcpy(&self->m_unk294, src, 0x10);
        break;
    case 0x32:
        self->m_unk28C_u16 = *(unsigned short *)src;
        break;
    case 0x33:
        self->m_unk290_f = *(float *)src;
        break;
    case 0x20:
    case 0x36:
    case 0x41:
        self->m_doorId = *(int *)src;
        break;
    case 0x35:
    case 0x3A:
        self->m_unk298 = *(int *)src;
        break;
    case 0x37:
    case 0x3C:
        self->m_unk290_i = *(int *)src;
        break;
    case 0x34:
    case 0x38:
    case 0x3F:
        self->m_unk294 = *(int *)src;
        break;
    default:
        break;
    }
}

extern "C" void fchrGetPos(ObjStat *self, float *outPos)
{
    int chrID = self->m_chrID;
    if (chrID == -1) {
        outPos[0] = self->m_posParam[0];
        outPos[1] = self->m_posParam[1];
        outPos[2] = self->m_posParam[2];
        return;
    }
    DogActor *actor = &g_magSystem.m_scene.m_actor[chrID];
    outPos[0] = actor->m_pos.m_x;
    outPos[1] = actor->m_pos.m_y;
    outPos[2] = actor->m_pos.m_z;
}

extern "C" void fchrGetRot(ObjStat *self, float *outRot)
{
    int chrID = self->m_chrID;
    if (chrID == -1) {
        outRot[0] = self->m_rotParam[0];
        outRot[1] = self->m_rotParam[1];
        outRot[2] = self->m_rotParam[2];
        return;
    }
    DogActor *actor = &g_magSystem.m_scene.m_actor[chrID];
    outRot[0] = actor->m_rot.m_x;
    outRot[1] = actor->m_rot.m_y;
    outRot[2] = actor->m_rot.m_z;
}

extern "C" void fchrSetPos(ObjStat *self, float *inPos)
{
    self->m_posParam[0] = inPos[0];
    self->m_posParam[1] = inPos[1];
    self->m_posParam[2] = inPos[2];
    float *pos = self->m_posParam;
    int chrID = self->m_chrID;
    if (chrID != -1) {
        DogActor *actor = &g_magSystem.m_scene.m_actor[chrID];
        actor->m_pos.m_x = pos[0];
        actor->m_pos.m_y = pos[1];
        actor->m_pos.m_z = pos[2];
        actor->m_dirty = 1;
    }
    SctCell *secta = self->m_secta;
    if ((secta == 0) || (self->m_flg & 0x40)) {
        objSetSector(self, gamFindSector(&g_gamMan, pos, secta, (((unsigned int)self->m_oid >> 0x17) & 0x1F) == 2));
    }
}

extern "C" void fchrSetRot(ObjStat *self, float *rot)
{
    int chrID = self->m_chrID;
    self->m_rotParam[0] = rot[0];
    self->m_rotParam[1] = rot[1];
    self->m_rotParam[2] = rot[2];
    if (chrID != -1) {
        g_magSystem.setActorRot(chrID, self->m_rotParam);
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", D_002FC6E8);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", D_002FC700);

extern "C" int mapGetName(GamMapObj *self, unsigned int kind, int mapNo)
{
    WrdRoom *info;

    if (gamGetMapNo(&g_gamMan) != -1) {
        if (mapNo == -1) {
            info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
        } else {
            info = wrdGetRoom(&g_wrdSrv, mapNo);
        }
        if (info != 0) {
            switch (kind) {
            case 0:
                return (int)info->m_strings[0];
            case 2:
                return (int)info->m_strings[2];
            case 3:
                return (int)info->m_strings[3];
            case 1:
            case 4:
                return (int)info->m_strings[1];
            }
        }
    }
    return D_002D8F60;
}

extern "C" float mapGetOriginX(GamMapObj *)
{
    float originX;
    WrdRoom *info;

    info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
    originX = 0.0f;
    if (info != 0) {
        originX = info->m_origin[0];
    }
    return originX;
}

extern "C" float mapGetOriginZ(GamMapObj *)
{
    float originZ;
    WrdRoom *info;

    info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
    originZ = 0.0f;
    if (info != 0) {
        originZ = info->m_origin[2];
    }
    return originZ;
}

extern "C" void mapConvertPos(GamMapObj *self, unsigned int mode, float *outPos, int inPos)
{
    WrdRoom *info;

    switch (mode) {
    case 0:
        wrdWorldToRoom(&g_wrdSrv, outPos, (const float *)inPos, gamGetMapNo(&g_gamMan));
        return;
    case 1:
        wrdRoomToWorld(&g_wrdSrv, outPos, gamGetMapNo(&g_gamMan), (const float *)inPos);
        return;
    case 2:
        info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
        outPos[0] = info->m_origin[0];
        outPos[1] = 0.0f;
        outPos[2] = info->m_origin[2];
        return;
    case 3:
    case 4:
        return;
    }
}

static inline void getPcPos_1DBB38(GamMan *gam, float *dst) { vu0CopyVector(dst, gam->m_pcPos); }

extern "C" void mapGetPcScreenPos(GamMapObj *self, int mode, float *outPos)
{
    float pos[4] __attribute__((aligned(16)));
    getPcPos_1DBB38(&g_gamMan, pos);
    mapToScreen(self, mode, pos, outPos);
}

extern "C" void mapWorldToScreen(GamMapObj *self, int mode, const float *inPos, float *outPos)
{
    float scaledPos[4] __attribute__((aligned(16)));
    float ofsX = mapGetOriginX(self);
    float ofsZ = mapGetOriginZ(self);
    vu0CopyVector(scaledPos, inPos);
    scaledPos[0] = (g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_W] * -(scaledPos[0] + ofsX)) / g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_WORLD_W] + g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_X];
    scaledPos[2] = (g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_H] * (scaledPos[2] + ofsZ)) / g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_WORLD_D] + g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_Y];
    vu0CopyVector(outPos, scaledPos);
}


extern "C" void mapToScreen(GamMapObj *self, int mode, const float *inPos, float *outPos)
{
    float scaledPos[4] __attribute__((aligned(16)));
    vu0CopyVector(scaledPos, inPos);
    scaledPos[0] = (g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_W] * -scaledPos[0]) / g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_WORLD_W] + g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_X];
    scaledPos[2] = (g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_H] * scaledPos[2]) / g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_WORLD_D] + g_mapScaleTable[mode * MAPSCALE_NUM + MAPSCALE_MAP_Y];
    vu0CopyVector(outPos, scaledPos);
}


extern "C" void mapReadInfo(GamMapObj *self, void *)
{
    WrdRoom *info =
        wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
    if (info == 0) {
        self->m_floorNo = 0;
        return;
    }
    self->m_floorNo = info->m_floorPlace[0];
    self->m_placeNo = info->m_floorPlace[1];
}

extern "C" void func_001DBD4C(void) {
}

extern "C" int mapGetPlace(GamMapObj *self)
{
    if (!g_gamMan.chkSysFlg2(0x40000)) {
        return self->m_placeNo;
    }
    return g_gamMan.m_diffPlace;
}

static inline bool chkGameFlag(unsigned int flags, unsigned int mask)
{
    return (flags & mask) != 0;
}

extern "C" int mapGetFloor(GamMapObj *self)
{
    int ret;

    if (g_gamMan.chkSysFlg2(0x40000)) {
        ret = 1;
    } else {
        unsigned int flags = g_magGameBits->m_words[6];
        if (chkGameFlag(flags, 1)) {
            ret = 1;
        } else if (chkGameFlag(flags, 2)) {
            ret = 2;
        } else if (chkGameFlag(flags, 4)) {
            ret = 3;
        } else {
            ret = self->m_floorNo;
        }
    }
    if (self->m_floorNo == 4) {
        return 4;
    }
    return ret;
}

#include "unk/MagLifeWindowDebug.h"
static inline void pcPosOf(GamMan *gam, float *dst) { vu0CopyVector(dst, gam->m_pcPos); }
static inline void pcRotOf(GamMan *gam, float *dst) { vu0CopyVector(dst, gam->m_pcRot); }
extern "C" int mapGetMarkers(GamMapObj *self, int floor, GamMapMarker *markers)
{
    int ret = 0;
    float actorPos[4] __attribute__((aligned(16)));
    float actorRot[4] __attribute__((aligned(16)));

    if (!g_gamMan.chkSysFlg2(0x40000)) {
        int placeNo = gamGetPlaceNo(&g_gamMan);
        markers->m_kind = 1;
        pcPosOf(&g_gamMan, actorPos);
        pcRotOf(&g_gamMan, actorRot);
        mapWorldToScreen(self, placeNo, actorPos, markers->m_pos);
        markers->m_yaw = actorRot[1];
        markers++;
        markers->m_kind = 2;
        bwnGetPos(actorPos);
        bwnGetRot(actorRot);
        mapWorldToScreen(self, placeNo, actorPos, markers->m_pos);
        markers->m_yaw = actorRot[1];
        ret = 2;
    }
    return ret;
}

extern "C" void func_001DBEF0(void) {
}

extern "C" void unqInit(GamUnqMan *self, GamTrgUnqHeader *hdr)
{
    self->m_raw = hdr;
    int *off = hdr->m_off;
    char *base = hdr->m_tables;
    int off0 = hdr->m_off[0];
    self->m_a0 = (GamUnqChara *)base;
    self->m_a1 = (GamUnqChara *)(base + (off[1] - off0));
    self->m_a2 = (GamUnqEnemy *)(base + (off[2] - off0));
    self->m_a3 = (GamUnqActorEx *)(base + (off[3] - off0));
    self->m_a4 = (GamUnqFieldObj *)(base + (off[4] - off0));
    self->m_a5 = (GamUnqItem *)(base + (off[5] - off0));
    self->m_a6 = (GamUnqFieldObj *)(base + (off[6] - off0));
    self->m_a7 = (GamUnqFieldObj *)(base + (off[7] - off0));
    self->m_a8 = (GamUnqFieldObj *)(base + (off[8] - off0));
    self->m_a9 = (GamUnqFieldObj *)(base + (off[9] - off0));
}

extern const float g_mapScaleTable[26] ALIGNED(8) = {
38400,6400,3072,512,24,514,6400,6400,512,512,128,354,6400,6400,512,512,155,185,0,0,0,0,0,0,0,0};

extern "C" GamUnqItem *unqGetRecord(GamUnqMan *self, unsigned short uid)
{
    int idx = uid & 0x1FF;
    switch (uid >> 9) {
    case 0:
        return (GamUnqItem *)&self->m_a0[idx];
    case 1:
        return (GamUnqItem *)&self->m_a1[idx];
    case 2:
        return (GamUnqItem *)&self->m_a2[idx];
    case 3:
        return (GamUnqItem *)&self->m_a3[idx];
    case 4:
        return (GamUnqItem *)&self->m_a4[idx];
    case 5:
        return (GamUnqItem *)&self->m_a5[idx];
    case 6:
        return (GamUnqItem *)&self->m_a6[idx];
    case 7:
        return (GamUnqItem *)&self->m_a7[idx];
    case 8:
        return (GamUnqItem *)&self->m_a8[idx];
    case 9:
        return (GamUnqItem *)&self->m_a9[idx];
    default:
        return 0;
    }
}

extern "C" void unqSetValue(GamUnqMan *self, unsigned short uid, int key, void *src)
{
    int idx = uid & 0x1FF;

    switch (uid >> 9) {
    case 0: {
        GamUnqChara *rec = &self->m_a0[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        }
        break;
    }
    case 1: {
        GamUnqChara *rec = &self->m_a1[idx];
        switch (key) {
        case 0x1C:
            rec->m_stat.m_maxLp = *(unsigned short *)src;
            return;
        case 0x10:
            rec->m_common.m_smellUid1 = *(unsigned short *)src;
            return;
        case 0x11:
            rec->m_common.m_smellUid2 = *(unsigned short *)src;
            return;
        case 0x12:
            rec->m_common.m_smellUid3 = *(unsigned short *)src;
            return;
        }
        break;
    }
    case 2: {
        GamUnqEnemy *rec = &self->m_a2[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x4F:
            rec->m_emyAttrs[0] = *(unsigned short *)src;
            return;
        case 0x50:
            rec->m_emyAttrs[1] = *(unsigned short *)src;
            return;
        case 0x51:
            rec->m_emyAttrs[2] = *(unsigned short *)src;
            return;
        case 0x52:
            rec->m_emyAttrs[3] = *(unsigned short *)src;
            return;
        case 0x53:
            rec->m_emyAttrs[4] = *(unsigned short *)src;
            return;
        case 0x54:
            rec->m_emyAttrs[5] = *(unsigned short *)src;
            return;
        case 0x55:
            rec->m_emyAttrs[6] = *(unsigned short *)src;
            return;
        case 0x56:
            rec->m_emyAttrs[7] = *(unsigned short *)src;
            return;
        case 0x57:
            rec->m_emyAttrs[8] = *(unsigned short *)src;
            return;
        case 0x58:
            rec->m_emyAttrs[9] = *(unsigned short *)src;
            return;
        case 0x70:
            rec->m_emyAttrs[10] = *(unsigned short *)src;
            return;
        case 0x71:
            rec->m_emyAttrs[11] = *(unsigned short *)src;
            return;
        case 0x72:
            rec->m_emyAttrs[12] = *(unsigned short *)src;
            return;
        }
        break;
    }
    case 3: {
        GamUnqActorEx *rec = &self->m_a3[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x75:
            rec->m_unkD4[0] = *(unsigned short *)src;
            return;
        case 0x76:
            rec->m_unkD4[1] = *(unsigned short *)src;
            return;
        }
        break;
    }
    case 4: {
        GamUnqFieldObj *rec = &self->m_a4[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x1D:
            rec->m_sub80[0x12] = *(unsigned short *)src;
            return;
        case 0x1E:
            rec->m_sub80[0x13] = *(unsigned short *)src;
            return;
        }
        break;
    }
    case 5: {
        GamUnqItem *rec = &self->m_a5[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x1D:
            rec->m_sub80[0x12] = *(unsigned short *)src;
            return;
        case 0x1E:
            rec->m_sub80[0x13] = *(unsigned short *)src;
            return;
        case 0x31:
            rec->m_unk1D8[0] = *(unsigned short *)src;
            return;
        case 0x42:
            rec->m_boardId = *(int *)src;
            return;
        }
        break;
    }
    case 6: {
        GamUnqFieldObj *rec = &self->m_a6[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x1D:
            rec->m_sub80[0x12] = *(unsigned short *)src;
            return;
        case 0x1E:
            rec->m_sub80[0x13] = *(unsigned short *)src;
            return;
        }
        break;
    }
    case 7: {
        GamUnqFieldObj *rec = &self->m_a7[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x1D:
            rec->m_sub80[0x12] = *(unsigned short *)src;
            return;
        case 0x1E:
            rec->m_sub80[0x13] = *(unsigned short *)src;
            return;
        }
        break;
    }
    case 8: {
        GamUnqFieldObj *rec = &self->m_a8[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x1D:
            rec->m_sub80[0x12] = *(unsigned short *)src;
            return;
        case 0x1E:
            rec->m_sub80[0x13] = *(unsigned short *)src;
            return;
        case 0x39:
            rec->m_itemAttrs[0] = *(unsigned short *)src;
            return;
        }
        break;
    }
    case 9: {
        GamUnqFieldObj *rec = &self->m_a9[idx];
        switch (key) {
        case 0x10:
            *(unsigned short *)src = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)src = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)src = rec->m_common.m_smellUid3;
            return;
        case 0x1D:
            *(unsigned short *)src = rec->m_sub80[0x12];
            return;
        case 0x1E:
            *(unsigned short *)src = rec->m_sub80[0x13];
            return;
        }
        break;
    }
    }
}

extern "C" void unqGetValue(GamUnqMan *theMan, int theUid, int theKind, void *theValue)
{
    unsigned short uid = theUid;
    int idx = uid & 0x1FF;

    switch (uid >> 9) {
    case 0: {
        GamUnqChara *rec = &theMan->m_a0[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = rec->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = rec->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = rec->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)rec->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        }
        break;
    }
    case 1: {
        GamUnqChara *rec = &theMan->m_a1[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = rec->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = rec->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = rec->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)rec->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        }
        break;
    }
    case 2: {
        GamUnqEnemy *rec = &theMan->m_a2[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = rec->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = rec->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = rec->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)rec->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        case 0x4F:
            *(unsigned short *)theValue = rec->m_emyAttrs[0];
            return;
        case 0x50:
            *(unsigned short *)theValue = rec->m_emyAttrs[1];
            return;
        case 0x51:
            *(unsigned short *)theValue = rec->m_emyAttrs[2];
            return;
        case 0x52:
            *(unsigned short *)theValue = rec->m_emyAttrs[3];
            return;
        case 0x53:
            *(unsigned short *)theValue = rec->m_emyAttrs[4];
            return;
        case 0x54:
            *(unsigned short *)theValue = rec->m_emyAttrs[5];
            return;
        case 0x55:
            *(unsigned short *)theValue = rec->m_emyAttrs[6];
            return;
        case 0x56:
            *(unsigned short *)theValue = rec->m_emyAttrs[7];
            return;
        case 0x57:
            *(unsigned short *)theValue = rec->m_emyAttrs[8];
            return;
        case 0x58:
            *(unsigned short *)theValue = rec->m_emyAttrs[9];
            return;
        case 0x70:
            *(unsigned short *)theValue = rec->m_emyAttrs[10];
            return;
        case 0x71:
            *(unsigned short *)theValue = rec->m_emyAttrs[11];
            return;
        case 0x72:
            *(unsigned short *)theValue = rec->m_emyAttrs[12];
            return;
        }
        break;
    }
    case 3: {
        GamUnqActorEx *rec = &theMan->m_a3[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = rec->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = rec->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = rec->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)rec->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        case 0x73:
            do { strncpy((char *)theValue, rec->m_unkB4, 0x20); } while (0);
            return;
        case 0x74:
            do { strncpy((char *)theValue, rec->m_unk94, 0x20); } while (0);
            return;
        case 0x75:
            *(unsigned short *)theValue = rec->m_unkD4[0];
            return;
        case 0x76:
            *(unsigned short *)theValue = rec->m_unkD4[1];
            return;
        }
        break;
    }
    case 4: {
        GamUnqFieldObj *rec = &theMan->m_a4[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = rec->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&rec->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_sub80[19];
            return;
        }
        break;
    }
    case 5: {
        if (theMan->m_a5 == 0) return;
        GamUnqItem *rec = &theMan->m_a5[idx];
        if (rec == 0) return;
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x13:
            *(float *)theValue = rec->m_common.m_smellRange;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = rec->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&rec->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_sub80[19];
            return;
        case 0x22:
            *(unsigned short *)theValue = rec->m_itemAttrs[0];
            return;
        case 0x23:
            *(unsigned short *)theValue = rec->m_itemAttrs[1];
            return;
        case 0x24:
            *(unsigned short *)theValue = rec->m_itemAttrs[2];
            return;
        case 0x25:
            *(const char **)theValue = rec->m_text;
            return;
        case 0x2F:
            *(unsigned short *)theValue = rec->m_unk1BA;
            return;
        case 0x26:
            *(unsigned short *)theValue = rec->m_unk1BC;
            return;
        case 0x27:
            *(unsigned short *)theValue = rec->m_attackType;
            return;
        case 0x28:
            *(unsigned short *)theValue = rec->m_atkAttr;
            return;
        case 0x29:
            *(unsigned short *)theValue = rec->m_unk1C2;
            return;
        case 0x2A:
            *(int *)theValue = rec->m_atkBonus;
            return;
        case 0x2B:
            *(float *)theValue = rec->m_atkMul;
            return;
        case 0x2C:
            *(unsigned short *)theValue = rec->m_unk1CC;
            return;
        case 0x2D:
            *(unsigned short *)theValue = rec->m_healPct;
            return;
        case 0x2E:
            *(unsigned short *)theValue = rec->m_unk1D0;
            return;
        case 0x30:
            *(float *)theValue = rec->m_atkRange;
            return;
        case 0x31:
            *(unsigned short *)theValue = rec->m_unk1D8[0];
            return;
        case 0x42:
            *(int *)theValue = rec->m_boardId;
            return;
        }
        break;
    }
    case 6: {
        GamUnqFieldObj *rec = &theMan->m_a6[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = rec->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&rec->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_sub80[19];
            return;
        }
        break;
    }
    case 7: {
        GamUnqFieldObj *rec = &theMan->m_a7[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            do { strncpy((char *)theValue, rec->m_common.m_nameEng, 0x20); } while (0);
            return;
        case 0xC:
            do { strncpy((char *)theValue, rec->m_common.m_nameJpn, 0x20); } while (0);
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = rec->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&rec->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_sub80[19];
            return;
        }
        break;
    }
    case 8: {
        GamUnqFieldObj *rec = &theMan->m_a8[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            do { strncpy((char *)theValue, rec->m_common.m_nameEng, 0x20); } while (0);
            return;
        case 0xC:
            do { strncpy((char *)theValue, rec->m_common.m_nameJpn, 0x20); } while (0);
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = rec->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&rec->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_sub80[19];
            return;
        case 0x39:
            *(unsigned short *)theValue = rec->m_itemAttrs[0];
            return;
        }
        break;
    }
    case 9: {
        GamUnqFieldObj *rec = &theMan->m_a9[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = rec->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = rec->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = rec->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = rec->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = rec->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = rec->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = rec->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = rec->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = rec->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, rec->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, rec->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&rec->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = rec->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&rec->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = rec->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = rec->m_sub80[19];
            return;
        case 0x3B:
            *(unsigned short *)theValue = rec->m_itemAttrs[0];
            return;
        }
        break;
    }
    }
}









extern "C" void unqSetFlag(GamUnqMan *self, unsigned short uid, unsigned int flag)
{
    int idx = uid & 0x1FF;

    switch (uid >> 9) {
    case 0: { GamUnqChara *rec = self->m_a0; rec += idx; rec->m_flg |= flag; return; }
    case 1: { GamUnqChara *rec = self->m_a1; rec += idx; rec->m_flg |= flag; return; }
    case 2: { GamUnqEnemy *rec = self->m_a2; rec += idx; rec->m_flg |= flag; return; }
    case 3: { GamUnqActorEx *rec = self->m_a3; rec += idx; rec->m_flg |= flag; return; }
    case 4: { GamUnqFieldObj *rec = self->m_a4; rec += idx; rec->m_flg |= flag; return; }
    case 5: { GamUnqItem *rec = self->m_a5; rec += idx; rec->m_flg |= flag; return; }
    case 6: { GamUnqFieldObj *rec = self->m_a6; rec += idx; rec->m_flg |= flag; return; }
    case 7: { GamUnqFieldObj *rec = self->m_a7; rec += idx; rec->m_flg |= flag; return; }
    case 8: { GamUnqFieldObj *rec = self->m_a8; rec += idx; rec->m_flg |= flag; return; }
    case 9: { GamUnqFieldObj *rec = self->m_a9; rec += idx; rec->m_flg |= flag; return; }
    }
}

extern "C" void unqClearFlag(GamUnqMan *self, unsigned short uid, unsigned int flag)
{
    int idx = uid & 0x1FF;

    switch (uid >> 9) {
    case 0: { GamUnqChara *rec = self->m_a0; rec += idx; rec->m_flg &= ~flag; return; }
    case 1: { GamUnqChara *rec = self->m_a1; rec += idx; rec->m_flg &= ~flag; return; }
    case 2: { GamUnqEnemy *rec = self->m_a2; rec += idx; rec->m_flg &= ~flag; return; }
    case 3: { GamUnqActorEx *rec = self->m_a3; rec += idx; rec->m_flg &= ~flag; return; }
    case 4: { GamUnqFieldObj *rec = self->m_a4; rec += idx; rec->m_flg &= ~flag; return; }
    case 5: { GamUnqItem *rec = self->m_a5; rec += idx; rec->m_flg &= ~flag; return; }
    case 6: { GamUnqFieldObj *rec = self->m_a6; rec += idx; rec->m_flg &= ~flag; return; }
    case 7: { GamUnqFieldObj *rec = self->m_a7; rec += idx; rec->m_flg &= ~flag; return; }
    case 8: { GamUnqFieldObj *rec = self->m_a8; rec += idx; rec->m_flg &= ~flag; return; }
    case 9: { GamUnqFieldObj *rec = self->m_a9; rec += idx; rec->m_flg &= ~flag; return; }
    }
}

extern "C" unsigned int unqGetFlags(GamUnqMan *self, unsigned short uid)
{
    int idx = uid & 0x1FF;

    switch (uid >> 9) {
    case 0: { GamUnqChara *rec = self->m_a0; rec += idx; return rec->m_flg; }
    case 1: { GamUnqChara *rec = self->m_a1; rec += idx; return rec->m_flg; }
    case 2: { GamUnqEnemy *rec = self->m_a2; rec += idx; return rec->m_flg; }
    case 3: { GamUnqActorEx *rec = self->m_a3; rec += idx; return rec->m_flg; }
    case 4: { GamUnqFieldObj *rec = self->m_a4; rec += idx; return rec->m_flg; }
    case 5: { GamUnqItem *rec = self->m_a5; rec += idx; return rec->m_flg; }
    case 6: { GamUnqFieldObj *rec = self->m_a6; rec += idx; return rec->m_flg; }
    case 7: { GamUnqFieldObj *rec = self->m_a7; rec += idx; return rec->m_flg; }
    case 8: { GamUnqFieldObj *rec = self->m_a8; rec += idx; return rec->m_flg; }
    case 9: { GamUnqFieldObj *rec = self->m_a9; rec += idx; return rec->m_flg; }
    }
    return 0;
}

extern "C" int unqCheckFlag(GamUnqMan *self, unsigned short uid, unsigned int flag)
{
    int idx = uid & 0x1FF;

    switch (uid >> 9) {
    case 0: { GamUnqChara *rec = self->m_a0; rec += idx; return (rec->m_flg & flag) != 0; }
    case 1: { GamUnqChara *rec = self->m_a1; rec += idx; return (rec->m_flg & flag) != 0; }
    case 2: { GamUnqEnemy *rec = self->m_a2; rec += idx; return (rec->m_flg & flag) != 0; }
    case 3: { GamUnqActorEx *rec = self->m_a3; rec += idx; return (rec->m_flg & flag) != 0; }
    case 4: { GamUnqFieldObj *rec = self->m_a4; rec += idx; return (rec->m_flg & flag) != 0; }
    case 5: { GamUnqItem *rec = self->m_a5; rec += idx; return (rec->m_flg & flag) != 0; }
    case 6: { GamUnqFieldObj *rec = self->m_a6; rec += idx; return (rec->m_flg & flag) != 0; }
    case 7: { GamUnqFieldObj *rec = self->m_a7; rec += idx; return (rec->m_flg & flag) != 0; }
    case 8: { GamUnqFieldObj *rec = self->m_a8; rec += idx; return (rec->m_flg & flag) != 0; }
    case 9: { GamUnqFieldObj *rec = self->m_a9; rec += idx; return (rec->m_flg & flag) != 0; }
    }
    return 0;
}

extern "C" void unqSetFlag94(GamUnqMan *self, unsigned short uid, int arg2, int flag)
{
    unsigned int hi = uid >> 9;
    unsigned int idx = uid & 0x1FF;
    if (hi == 2) {
        GamUnqEnemy *rec = self->m_a2;
        rec += idx;
        rec->m_flg94 |= flag;
    }
}

extern "C" void unqClearFlag94(GamUnqMan *self, unsigned short uid, int arg2, int flag)
{
    unsigned int hi = uid >> 9;
    unsigned int idx = uid & 0x1FF;
    if (hi == 2) {
        GamUnqEnemy *rec = self->m_a2;
        rec += idx;
        rec->m_flg94 &= ~flag;
    }
}

extern "C" int unqCheckFlag94(GamUnqMan *self, unsigned short uid, int arg2, int flag)
{
    unsigned int hi;
    unsigned int idx;

    hi = uid >> 9;
    idx = uid & 0x1FF;
    if (hi == 2) {
        GamUnqEnemy *rec = self->m_a2 + idx;
        return (rec->m_flg94 & flag) != 0;
    }
    return 0;
}

extern "C" void func_001DD1D8(void) {
}

extern "C" void func_001DD1E0(void) {
}

extern "C" void trgManInit(GamTrgMan *self)
{
    self->m_list0.init();
    self->m_list1.init();
    self->m_list2.init();
    self->m_prevTrgNode = 0;
}

extern "C" void trgManDtor(GamTrgMan *self, int flags)
{
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void trgInit(GamTrgMan *self)
{
    GamDynPool<GamTrgFtb> *pool = new GamDynPool<GamTrgFtb>(64);
    self->m_ftbPool = pool;
    if (pool->size() != 0) {
        pool->clear();
    }
}

// Keep the allocation source string on the boundary after the ten-entry switch table.
extern const char trgSourceFile[] ALIGNED(16) = "game/gamtrg.cpp";

extern "C" GamTrgCopy64 *trgCopy(GamTrgMan *self, const GamTrgCopy64 *src)
{
    GamTrgCopy64 *copy = (GamTrgCopy64 *)g_bedMemory.alloc(0xB0, trgSourceFile, 0x62, 0, 1);
    *copy = *src;
    return copy;
}

extern "C" void trgRegister(GamTrgMan *self, GamTrgElem *elem, int makeId, int oidIdx)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    if (elem->m_flg70 != 0) {
        elem->m_flg |= 0x400000;
    }
    if (makeId != 0) {
        elem->m_id = gamMakeOid(&g_gamMan, 0, 0xD, oidIdx);
    }
    it = self->m_list0.begin();
    last = self->m_list0.end();
    while (it != last) {
        if ((*it).m_id == elem->m_id) {
            return;
        }
        ++it;
    }
    self->m_list0.push_back(*elem);
    if (elem->m_flg & 0x01000000) {
        trgActivate(self, *elem);
    }
}

extern "C" void trgDropRegistered(GamTrgMan *self, int kind)
{
    // Frees the triggers of the first list, then the ftb entries, by kind
    // (the top two bits of m_id / m_key): 2 keeps kind 1, 3 frees only
    // kind 3, anything else frees all. trgDropActive does the same to the
    // second list.
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    it = self->m_list0.begin();
    last = self->m_list0.end();
    while (it != last) {
        switch (kind) {
        case 0:
        case 1:
        default:
            break;
        case 2:
            if (((unsigned int)(*it).m_id >> 30) == 1) {
                ++it;
                continue;
            }
            break;
        case 3:
            if (((unsigned int)(*it).m_id >> 30) != 3) {
                ++it;
                continue;
            }
            break;
        }
        it = self->m_list0.erase(it);
    }
    GamList<GamTrgFtb>::iterator ftb;
    GamList<GamTrgFtb>::iterator ftbLast;
    ftb = self->m_ftbPool->begin();
    ftbLast = self->m_ftbPool->end();
    while (ftb != ftbLast) {
        switch (kind) {
        case 0:
        case 1:
        default:
            break;
        case 2:
            if (((unsigned int)(*ftb).m_data.m_key >> 30) == 1) {
                ++ftb;
                continue;
            }
            break;
        case 3:
            if (((unsigned int)(*ftb).m_data.m_key >> 30) != 3) {
                ++ftb;
                continue;
            }
            break;
        }
        ftb = self->m_ftbPool->erase(ftb);
    }
}

extern "C" void trgDropAll(GamTrgMan *self)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    it = self->m_list0.begin();
    last = self->m_list0.end();
    if (self->m_list1.size() != 0) {
        self->m_list1.clear();
    }
    if (!self->m_ftbPool->empty()) {
        self->m_ftbPool->clear();
    }
    while (it != last) {
        it = self->m_list0.erase(it);
    }
}

#include "ror.h"
extern "C" void trgStopAll(GamTrgMan *self)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    if (self->m_list1.size() != 0) {
        it = self->m_list1.begin();
        last = self->m_list1.end();
        while (it != last) {
            it = self->m_list1.erase(it);
        }
    }
    trgClearTouched(self);
}

extern "C" void trgClearTouched(GamTrgMan *self)
{
    self->m_touchedCount = 0;
}

extern "C" void trgDropActive(GamTrgMan *self, int kind)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    if (self->m_list1.size() != 0) {
        it = self->m_list1.begin();
        last = self->m_list1.end();
        while (it != last) {
            switch (kind) {
            case 0:
            case 1:
            default:
                break;
            case 2:
                if (((unsigned int)(*it).m_id >> 30) == 1) {
                    ++it;
                    continue;
                }
                break;
            case 3:
                if (((unsigned int)(*it).m_id >> 30) != 3) {
                    ++it;
                    continue;
                }
                break;
            }
            it = self->m_list1.erase(it);
        }
    }
    trgClearTouched(self);
}

extern "C" int trgFindDropped(GamTrgMan *self, float *pos, unsigned short targetUid)
{
    GamDynPool<ObjStat *> list(8);
    gamListFchrNear(&g_gamMan, (GamVec3 *)pos, &list, 5, 0x8000, 0x04000001, 50.0f);
    if (list.size() != 0) {
        GamDynPool<ObjStat *>::iterator last = list.end();
        int count = 0;
        GamDynPool<ObjStat *>::iterator it = list.begin();
        while (it != last) {
            unsigned short uid = (*it)->m_uid;
            if (uid != 0xFFFF) {
                if (uid == targetUid) {
                    return (*it)->m_oid;
                }
                if (count++ >= 8) {
                    break;
                }
            }
            ++it;
        }
    }
    return 0;
}

template <class T>
static inline bool isSameIt(const T &lhs, const T &rhs)
{
    return lhs.m_node == rhs.m_node;
}

static inline void stepPrevTrg(int &nodeRef)
{
    nodeRef = (int)((GamList<GamTrgElem>::Node *)nodeRef)->m_prev;
}

extern "C" void trgActivate(GamTrgMan *self, GamTrgElem elem)
{
    if (elem.m_flg & 4) {
        elem.m_nextTime = (unsigned int)g_gamTaskMan.m_base.m_stepCount + elem.m_interval;
    }
    if (elem.m_flg & 0x82C00) {
        if (gamExists(&g_gamMan, elem.m_actorOid) == 0) {
            return;
        }
        elem.m_chr1 = gamGetChrID(&g_gamMan, elem.m_actorOid);
        elem.m_chr2 = gamGetChrID(&g_gamMan, elem.m_oid2);
    }
    if (elem.m_flg & 0x5000) {
        if (gamExists(&g_gamMan, elem.m_actorOid) == 0) {
            elem.m_chr1 = -1;
        } else {
            elem.m_chr1 = gamGetChrID(&g_gamMan, elem.m_actorOid);
        }
    }
    if (elem.m_flg & 0x80002) {
        elem.m_flg |= 0x800000;
    }
    if (elem.m_flg & 0x20) {
        GamList<GamTrgFtb>::iterator it;
        GamList<GamTrgFtb>::iterator last;
        it = self->m_ftbPool->begin();
        last = self->m_ftbPool->end();
        while (it != last) {
            if ((*it).m_data.m_key == elem.m_ftbKey) {
                break;
            }
            ++it;
        }
        if (isSameIt(it, last)) {
            elem.m_ftb = 0;
        } else {
            elem.m_ftb = &(*it);
        }
    }
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    unsigned short pri = elem.m_prio;
    it = self->m_list1.begin();
    last = self->m_list1.end();
    while (it != last) {
        if (pri < (unsigned short)(*it).m_prio) {
            break;
        }
        ++it;
    }
    if (isSameIt(it, last)) {
        self->m_list1.push_back(elem);
    } else {
        self->m_list1.insert(it, elem);
    }
    self->m_prevTrgNode = (int)self->m_list1.end().m_node;
    stepPrevTrg(self->m_prevTrgNode);
}

extern "C" void trgRestart(GamTrgMan *self)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    trgStopAll(self);
    if (self->m_list0.size() != 0) {
        it = self->m_list0.begin();
        last = self->m_list0.end();
        while (it != last) {
            if ((*it).m_flg & 0x01000000) {
                trgActivate(self, *it);
            }
            ++it;
        }
    }
}

extern "C" void trgDeactivate(GamTrgMan *self, int id)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    it = self->m_list1.begin();
    last = self->m_list1.end();
    while (it != last) {
        if ((*it).m_id == id) {
            self->m_list1.erase(it);
            break;
        }
        ++it;
    }
}

extern "C" void trgAddFlag(GamTrgMan *self, int key, unsigned int flag)
{
    GamList<GamTrgFtb>::iterator it;
    GamList<GamTrgFtb>::iterator last;
    GamTrgFtb elem;

    if (flag & 0x80000000) {
        flag |= 0x80000000;
    }
    it = self->m_ftbPool->begin();
    last = self->m_ftbPool->end();
    while (it != last) {
        if ((*it).m_data.m_key == key) {
            int i = 1;
            do {
                if ((*it).m_data.m_flags.m_vals[i] == (int)flag) {
                    return;
                }
                if ((*it).m_data.m_flags.m_vals[i] == 0) {
                    (*it).m_data.m_flags.m_vals[i] = (int)flag;
                    return;
                }
            } while (i++ < 8);
        }
        ++it;
    }
    memset(&elem.m_data, 0, sizeof(elem.m_data));
    elem.m_data.m_key = key;
    elem.m_data.m_flags.m_vals[0] = (int)flag;
    self->m_ftbPool->push_back(elem);
}

extern "C" bool trgIsInPolygon(GamTrgMan *self, const float *pos, const GamTrgVec2 *const *poly)
{
    int count = 0;
    while (poly[1] != 0) {
        const GamTrgVec2 *vert0 = poly[0];
        const GamTrgVec2 *vert1 = poly[1];
        GamTrgVec2 edge, delta1, delta2;
        if (vert0->y == vert1->y && vert0->y == pos[2]) {
            if (vert0->x < vert1->x && vert0->x < pos[0]) {
                count++;
            } else if (vert1->x < vert0->x && vert1->x < pos[0]) {
                count++;
            }
        } else if (vert0->y < vert1->y && vert0->y <= pos[2] && pos[2] < vert1->y) {
            edge.x = vert1->x - vert0->x;
            edge.y = vert1->y - vert0->y;
            delta1.x = pos[0] - vert0->x;
            delta1.y = pos[2] - vert0->y;
            if ((edge.x * delta1.y - edge.y * delta1.x) > 0.0f) {
                count++;
            }
        } else if (vert1->y < vert0->y && vert1->y < pos[2] && pos[2] <= vert0->y) {
            edge.x = vert0->x - vert1->x;
            edge.y = vert0->y - vert1->y;
            delta2.x = pos[0] - vert1->x;
            delta2.y = pos[2] - vert1->y;
            if ((edge.x * delta2.y - edge.y * delta2.x) > 0.0f) {
                count++;
            }
        }
        poly++;
    }
    if (count & 1) {
        return true;
    }
    return false;
}

extern "C" void pcPlayLastMotion(GamTrgMan *)
{
    int oid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;
    objPlayMotion(oid, g_gamMan.m_pcLastMot, -1, 0, 0, 0.016666666f, 32769.0f);
}

extern "C" void trgCallAtPc(GamTrgMan *self)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    float pos[4];
    int oid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;

    gamGetPos(&g_gamMan, oid, pos);
    if (self->m_list1.size() != 0) {
        it = self->m_list1.begin();
        last = self->m_list1.end();
        while (it != last) {
            if (((*it).m_flg & 0x04000001) == 0x04000001 &&
                (*it).m_minX <= pos[0] && pos[0] <= (*it).m_maxX &&
                (*it).m_minZ <= pos[2] && pos[2] <= (*it).m_maxZ &&
                (*it).m_scrId != 0 && (*it).m_scrFunc != 0) {
                scrRunNamed(&g_scrMan, (*it).m_scrId, (*it).m_scrFunc, (*it).m_actorOid, 2, 0, (*it).m_id, D_002FD640);
                return;
            }
            ++it;
        }
    }
}

extern "C" void trgMarkAtPc(GamTrgMan *self)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    float pos[4];
    int oid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;
    gamGetPos(&g_gamMan, oid, pos);
    if (self->m_list1.size() != 0) {
        it = self->m_list1.begin();
        last = self->m_list1.end();
        while (it != last) {
            if (((*it).m_flg & 1) && ((*it).m_flg70 & 2) &&
                (*it).m_minX <= pos[0] && pos[0] <= (*it).m_maxX &&
                (*it).m_minZ <= pos[2] && pos[2] <= (*it).m_maxZ &&
                (*it).m_scrId != 0 && (*it).m_scrFunc != 0) {
                trgFlagOp(self, 2, (*it).m_id, 0x10000000);
                return;
            }
            ++it;
        }
    }
}

#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" int trgCheckButton(GamTrgMan *self, GamList<GamTrgElem>::iterator elem, unsigned int *outFlags)
{
    if (!g_gamMan.chkSysFlg(4)) {
        return 0;
    }
    MagSystem *magSys = &g_magSystem;
    int mode = magSys->getPcState();
    if (mode < 5 || mode > 7) {
        return 0;
    }
    if (taskIsAlive(&g_gamTaskMan, g_gamMan.m_itemUseTaskID) != 0) {
        return 0;
    }
    BedPad *pad = magSys->m_pad_ref[0].m_pad;
    bool only = pad->m_trigger == 1 << BEDPAD_BIT_CROSS;
#ifdef ROR_ENHANCE
    if (ror_enhance_looking()) only = true;
#endif
    if (!only) {
        return 0;
    }
    if (((pad->m_press >> BEDPAD_BIT_SQUARE) & 1) || ((pad->m_press >> BEDPAD_BIT_TRIANGLE) & 1) ||
        ((pad->m_press >> BEDPAD_BIT_CIRCLE) & 1) || ((pad->m_press >> BEDPAD_BIT_START) & 1)) {
        goto none;
    }
    *outFlags |= 0x10;
    return 1;
none:
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", D_002FD640);

#include "ror.h"
#include "sdk/math.h"
extern "C" float vecToYaw(float, float);
struct HfmCmdArg;
extern "C" int cmdGetBwnFound(HfmCmdArg *);
extern "C" int func_001445C8();
extern "C" int func_001445D0();
extern "C" void frameFuncCtor(TskFrameFunc *, int, void *, int);
extern "C" void gamHoldPcMotion(GamMan *);
extern "C" void gamControlOn(GamMan *, int);
extern float g_trgHitAngle;

// theAngle brought into -pi..pi.
static inline float normAngle(float theAngle)
{
    if (theAngle < -3.14159265358979323846) {
        theAngle += 2 * 3.14159265358979323846;
    }
    if (theAngle > 3.14159265358979323846) {
        theAngle -= 2 * 3.14159265358979323846;
    }
    return theAngle;
}

static inline unsigned int *scrVars(ScrMan *theMan)
{
    return reinterpret_cast<unsigned int *>(theMan->m_varBufA);
}

static inline unsigned int *scrFlags(ScrMan *theMan)
{
    return reinterpret_cast<unsigned int *>(theMan->m_varBufB);
}

static inline bool chkScrFlag(unsigned int *theFlags, int theNo)
{
    return (theFlags[theNo >> 5] & (1 << (theNo & 0x1F))) != 0;
}

// A trigger the player was not in before (0x80000000 without 0x10000000).
#define TRG_ENTER(theMask) \
    if ((flg & (theMask)) == 0x80000000) { \
        result |= 0x80000000; \
    }

extern "C" void trgStep(GamTrgMan *self, float *pcPos, float *pcRot)
{
    unsigned int result = 0;
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    unsigned int got = 0;
    unsigned int flg70;
    int count = 0;
    GamList<GamTrgElem>::iterator act;
    GamList<GamTrgElem>::iterator actLast;
    float pos1[4];
    float pos2[4];
    const GamTrgVec2 *quad[6];

    if (self->m_list2.size() != 0) {
        self->m_list2.clear();
    }
    if (self->m_list1.size() != 0) {
        it = self->m_list1.begin();
        last = self->m_list1.end();
        for (; it != last; ++it) {
            result = 0x3000000;
            unsigned int flg = (*it).m_flg;
#ifdef ROR_ENHANCE
            if (ror_enhance_touch(flg)) continue;
#endif
            float dx, dy, dz;
            if (flg & 3) {
                if (g_gamMan.chkSysFlg2(0x8000000)) {
                    continue;
                }
                unsigned int old = result;
                if ((*it).m_minX <= pcPos[0] && pcPos[0] <= (*it).m_maxX &&
                    (*it).m_minZ <= pcPos[2] && pcPos[2] <= (*it).m_maxZ) {
                    if (flg & 1) {
                        result |= 1;
                        if ((flg & 0x4010000) == 0x4000000) {
                            count++;
                        }
                        TRG_ENTER(0x90000000)
                    }
                    (*it).m_flg &= ~0x800000;
                } else {
                    if (flg & 2) {
                        result |= 2;
                        TRG_ENTER(0x80800000)
                    }
                    (*it).m_flg &= ~0x10000000;
                }
                if (old == result) {
                    continue;
                }
            }
            if (flg & 0x100) {
                if (g_gamMan.chkSysFlg2(0x8000000)) {
                    continue;
                }
                if ((*it).m_minX <= pcPos[0] && pcPos[0] <= (*it).m_maxX &&
                    (*it).m_minZ <= pcPos[2] && pcPos[2] <= (*it).m_maxZ &&
                    (*it).m_y - 200.0f <= pcPos[1] && pcPos[1] <= (*it).m_y + 200.0f) {
                    result |= 0x100;
                    TRG_ENTER(0x90000000)
                } else if ((flg & 0x90000000) == 0x90000000) {
                    (*it).m_flg &= ~0x10000000;
                }
            }
            if (flg & 0x1000) {
                if (g_gamMan.chkSysFlg2(0x8000000)) {
                    continue;
                }
                if ((*it).m_chr1 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_actorOid) == 0) {
                        continue;
                    }
                    (*it).m_chr1 = gamGetChrID(&g_gamMan, (*it).m_actorOid);
                    if ((*it).m_chr1 == -1) {
                        continue;
                    }
                }
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr1), pos1);
                float range = (*it).m_range;
                dx = (pcPos[0] < pos1[0]) ? pos1[0] - pcPos[0] : pcPos[0] - pos1[0];
                dy = pos1[1] - pcPos[1];
                if (dy < 0.0f ? dy <= -150.0f : dy >= 150.0f) {
                    continue;
                }
                if (!(dx <= range)) {
                    continue;
                }
                dz = (pos1[2] > pcPos[2]) ? pos1[2] - pcPos[2] : pcPos[2] - pos1[2];
                if (!(dz <= range)) {
                    continue;
                }
                if (!(sqrtf(dx * dx + dz * dz) < range)) {
                    continue;
                }
                result |= 0x1000;
            }
            if (flg & 0x400) {
                if (g_gamMan.chkSysFlg2(0x8000000)) {
                    continue;
                }
                if ((*it).m_chr1 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_actorOid) == 0) {
                        continue;
                    }
                    (*it).m_chr1 = gamGetChrID(&g_gamMan, (*it).m_actorOid);
                    if ((*it).m_chr1 == -1) {
                        continue;
                    }
                }
                if ((*it).m_chr2 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_oid2) == 0) {
                        continue;
                    }
                    (*it).m_chr2 = gamGetChrID(&g_gamMan, (*it).m_oid2);
                    if ((*it).m_chr2 == -1) {
                        continue;
                    }
                }
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr1), pos1);
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr2), pos2);
                float range = (*it).m_range;
                dx = (pos2[0] < pos1[0]) ? pos1[0] - pos2[0] : pos2[0] - pos1[0];
                dy = pos2[1] - pos1[1];
                if (dy < 0.0f ? dy <= -150.0f : dy >= 150.0f) {
                    continue;
                }
                if (!(dx <= range)) {
                    continue;
                }
                dz = (pos1[2] > pos2[2]) ? pos1[2] - pos2[2] : pos2[2] - pos1[2];
                if (!(dz <= range)) {
                    continue;
                }
                if (!(sqrtf(dx * dx + dz * dz) < range)) {
                    continue;
                }
                result |= 0x400;
            }
            if (flg & 0x80800) {
                if ((*it).m_chr1 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_actorOid) == 0) {
                        continue;
                    }
                    (*it).m_chr1 = gamGetChrID(&g_gamMan, (*it).m_actorOid);
                    if ((*it).m_chr1 == -1) {
                        continue;
                    }
                }
                if ((*it).m_chr2 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_oid2) == 0) {
                        continue;
                    }
                    (*it).m_chr2 = gamGetChrID(&g_gamMan, (*it).m_oid2);
                    if ((*it).m_chr2 == -1) {
                        continue;
                    }
                }
                int near = 0;
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr1), pos1);
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr2), pos2);
                float range = (*it).m_range;
                dx = (pos2[0] < pos1[0]) ? pos1[0] - pos2[0] : pos2[0] - pos1[0];
                if (dx <= range) {
                    dz = (pos1[2] > pos2[2]) ? pos1[2] - pos2[2] : pos2[2] - pos1[2];
                    if (dz <= range && sqrtf(dx * dx + dz * dz) < range) {
                        near = 1;
                    }
                }
                dy = pos2[1] - pos1[1];
                if (dy < 0.0f ? dy <= -150.0f : dy >= 150.0f) {
                    near = 0;
                }
                if (near) {
                    if (flg & 0x800) {
                        result |= 0x800;
                        TRG_ENTER(0x90000000)
                    }
                    (*it).m_flg &= ~0x800000;
                } else {
                    if (flg & 0x80000) {
                        result |= 0x80000;
                        TRG_ENTER(0x80800000)
                    }
                    (*it).m_flg &= ~0x10000000;
                }
            }
            if (flg & 8) {
                float ang = (*it).m_rot;
                float range = (*it).m_rotRange;
                if (!(normAngle(ang - pcRot[1]) < 0.0f ? -normAngle(ang - pcRot[1]) < range : normAngle(ang - pcRot[1]) < range)) {
                    continue;
                }
                g_trgHitAngle = ang;
                result |= 8;
            }
            if (flg & 0x2000) {
                if (g_gamMan.chkSysFlg2(0x8000000)) {
                    continue;
                }
                if ((*it).m_chr1 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_actorOid) == 0) {
                        continue;
                    }
                    (*it).m_chr1 = gamGetChrID(&g_gamMan, (*it).m_actorOid);
                    if ((*it).m_chr1 == -1) {
                        continue;
                    }
                }
                if ((*it).m_chr2 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_oid2) == 0) {
                        continue;
                    }
                    (*it).m_chr2 = gamGetChrID(&g_gamMan, (*it).m_oid2);
                    if ((*it).m_chr2 == -1) {
                        continue;
                    }
                }
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr1), pos1);
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr2), pos2);
                float ang = vecToYaw(pos2[0] - pos1[0], pos2[2] - pos1[2]);
                float range = (*it).m_rotRange;
                if (!(normAngle(ang - pcRot[1]) < 0.0f ? -normAngle(ang - pcRot[1]) < range : normAngle(ang - pcRot[1]) < range)) {
                    continue;
                }
                g_trgHitAngle = ang;
                result |= 0x2000;
            }
            if (flg & 0x4000) {
                if (g_gamMan.chkSysFlg2(0x8000000)) {
                    continue;
                }
                if ((*it).m_chr1 == -1) {
                    if (gamExists(&g_gamMan, (*it).m_actorOid) == 0) {
                        continue;
                    }
                    (*it).m_chr1 = gamGetChrID(&g_gamMan, (*it).m_actorOid);
                    if ((*it).m_chr1 == -1) {
                        continue;
                    }
                }
                getActorPos(g_magSystem.m_scene.getActor((*it).m_chr1), pos1);
                float ang = vecToYaw(pos1[0] - pcPos[0], pos1[2] - pcPos[2]);
                float range = (*it).m_rotRange;
                if (!(normAngle(ang - pcRot[1]) < 0.0f ? -normAngle(ang - pcRot[1]) < range : normAngle(ang - pcRot[1]) < range)) {
                    continue;
                }
                g_trgHitAngle = ang;
                result |= 0x4000;
            }
            if (flg & 0x10) {
                trgCheckButton(self, it, &result);
            }
            if (flg & 4) {
                if ((unsigned int)g_gamTaskMan.m_base.m_stepCount < (*it).m_nextTime) {
                    continue;
                }
                (*it).m_nextTime = (*it).m_interval + (unsigned int)g_gamTaskMan.m_base.m_stepCount;
                result |= 4;
            }
            if (flg & 0x20) {
                GamTrgFtb *ftb = (*it).m_ftb;
                if (ftb == 0) {
                    continue;
                }
                const GamTrgFlagList *list;
                int i;
                for (i = 0; i < 8; i++) {
                    int ofs = i * sizeof(int);
                    list = &ftb->m_data.m_flags;
                    if (list->m_vals[i] == 0) {
                        break;
                    }
                    int flagNo = list->m_vals[i];
                    if (flagNo < 0) {
                        list = &ftb->m_data.m_flags;
                        if (scrFlags(&g_scrMan)[(flagNo & 0xFFFF) >> 5] & (1 << (flagNo & 0x1F))) {
                            break;
                        }
                    } else {
                        list = &ftb->m_data.m_flags;
                        if (!(scrFlags(&g_scrMan)[(unsigned int)flagNo >> 5] & (1 << (flagNo & 0x1F)))) {
                            break;
                        }
                    }
                }
                if (i < 8 && ftb->m_data.m_flags.m_vals[i] != 0) {
                    continue;
                }
                result |= 0x20;
            }
            if (flg & 0x8000) {
                int hi, lo, scrVal;
                switch ((*it).m_scrOp) {
                case 0:
                    if ((*it).m_scrVal != scrVars(&g_scrMan)[(*it).m_scrVar]) {
                        continue;
                    }
                    break;
                case 1:
                    if ((*it).m_scrVal == scrVars(&g_scrMan)[(*it).m_scrVar]) {
                        continue;
                    }
                    break;
                case 2:
                    if (!((*it).m_scrVal < scrVars(&g_scrMan)[(*it).m_scrVar])) {
                        continue;
                    }
                    break;
                case 3:
                    if (!((*it).m_scrVal > scrVars(&g_scrMan)[(*it).m_scrVar])) {
                        continue;
                    }
                    break;
                case 4:
                    if (!((*it).m_scrVal <= scrVars(&g_scrMan)[(*it).m_scrVar])) {
                        continue;
                    }
                    break;
                case 5:
                    if (!((*it).m_scrVal >= scrVars(&g_scrMan)[(*it).m_scrVar])) {
                        continue;
                    }
                    break;
                case 6: {
                    lo = (*it).m_scrRange[0];
                    hi = (*it).m_scrRange[1];
                    scrVal = (int)scrVars(&g_scrMan)[(*it).m_scrVar];
                    if (scrVal < lo || hi < scrVal) {
                        continue;
                    }
                    break;
                }
                case 7: {
                    lo = (*it).m_scrRange[0];
                    hi = (*it).m_scrRange[1];
                    scrVal = (int)scrVars(&g_scrMan)[(*it).m_scrVar];
                    if (scrVal >= lo && hi >= scrVal) {
                        continue;
                    }
                    break;
                }
                }
                result |= 0x8000;
            }
            if (flg & 0x10000) {
                if (!chkScrFlag(g_magGameBits->m_words, (*it).m_scrFlag & 0xFFFF)) {
                    continue;
                }
                result |= 0x10000;
            }
            if (flg & 0x40) {
                if (!g_gamMan.chkSysFlg(0x2000)) {
                    continue;
                }
                int uid = (*it).m_uid;
                if (uid != 0xFFFF && g_gamSysWork->m_useItemUid != uid) {
                    continue;
                }
                result |= 0x40;
            }
            if (flg & 0x80) {
                if (!g_gamMan.chkSysFlg2(0x80)) {
                    continue;
                }
                int uid = (*it).m_uid;
                if (uid != 0xFFFF && g_gamSysWork->m_evtArg != uid) {
                    continue;
                }
                result |= 0x80;
            }
            if (flg & 0x200) {
                int oid = trgFindDropped(self, pcPos, (*it).m_uid);
                if (oid == 0) {
                    continue;
                }
#ifdef ROR_ENHANCE
                if (!ror_enhance_looking())
#endif
                gamRemoveObject(&g_gamMan, oid);
                result |= 0x200;
            }
            if (flg & 0x40000) {
                if (g_gamMan.chkSysFlg2(0x8000000)) {
                    continue;
                }
                quad[0] = (const GamTrgVec2 *)&(*it).m_minX;
                quad[1] = (const GamTrgVec2 *)&(*it).m_maxX;
                quad[2] = (const GamTrgVec2 *)(*it).m_corner2;
                quad[3] = (const GamTrgVec2 *)(*it).m_corner3;
                quad[4] = (const GamTrgVec2 *)&(*it).m_minX;
                quad[5] = 0;
                if (!trgIsInPolygon(self, pcPos, quad)) {
                    if ((flg & 0x90000000) == 0x90000000) {
                        (*it).m_flg &= ~0x10000000;
                    }
                    continue;
                }
                TRG_ENTER(0x90000000)
                result |= 0x40000;
            }
            if (flg & 0x400000) {
                flg70 = (*it).m_flg70;
                if (flg70 & 0x40000) {
                    int room = cmdGetBwnFound(0) & 0xFFFF;
                    if (room == 0) {
                        continue;
                    }
                    if ((*it).m_room != room) {
                        continue;
                    }
                    got |= 0x40000;
                }
                if (flg70 & 0x80000) {
                    continue;
                }
                if (flg70 & 0x100000) {
                    int room = func_001445C8();
                    if ((*it).m_room != room) {
                        continue;
                    }
                    got |= 0x100000;
                }
                if (flg70 & 0x200000) {
                    int room = func_001445C8();
                    int sub = func_001445D0();
                    if ((*it).m_room != room) {
                        continue;
                    }
                    if ((*it).m_subRoom != sub) {
                        continue;
                    }
                    got |= 0x200000;
                }
                if (flg70 & 4) {
                    if (g_gamMan.chkSysFlg2(0x8000000)) {
                        continue;
                    }
                    if (!((*it).m_y - 200.0f <= pcPos[1] && pcPos[1] <= (*it).m_y + 200.0f)) {
                        continue;
                    }
                    got |= 4;
                }
            }
            if ((flg & 0xC31FFFFF) != result) {
                continue;
            }
            if ((flg & 0x400000) && (flg70 & ~2) != got) {
                continue;
            }
#ifdef ROR_ENHANCE
            if (ror_enhance_looking()) {
                if (!((flg & 0x4000000) && g_gamMan.chkSysFlg(0x10000))) {
                    ror_enhance_answers();
                }
                continue;
            }
#endif
            if (flg & 0x40000000) {
                self->m_list1.erase(it);
                (*it).m_flg &= ~0x1000000;
            }
            if ((flg & 0x4000000) && g_gamMan.chkSysFlg(0x10000)) {
                continue;
            }
            if (flg & 1) {
                int rot = *(int *)&g_trgHitAngle;
                g_gamSysWork->m_unk20 = rot;
            }
            self->m_prevTrgNode = (int)it.m_node;
            self->m_list2.push_back(*it);
        }
    }

#ifdef ROR_ENHANCE
    if (ror_enhance_looking()) return;
#endif
    if (self->m_list2.size() != 0) {
        act = self->m_list2.begin();
        actLast = self->m_list2.end();
        int done = 0;
        for (; act != actLast && !done; ++act) {
            if (((*act).m_flg & 0x4000000) && count >= 2 && self->m_touchedCount != 0) {
                continue;
            }
            if (!((*act).m_flg & 0x8000000) && !((*act).m_flg & 0x4000000) && g_gamMan.chkSysFlg(0x8000)) {
                continue;
            }
            if (g_gamMan.gamIsMenuOpen() != 0) {
                continue;
            }
            if ((*act).m_scrFunc == 0) {
                continue;
            }
            unsigned int bit26 = 0x4000000;
            unsigned int bit27 = 0x8000000;
            if ((*act).m_flg & 0x40901) {
                trgFlagOp(self, 2, (*act).m_id, 0x10000000);
            }
            if ((*act).m_flg & 0x80002) {
                trgFlagOp(self, 2, (*act).m_id, 0x800000);
            }
            if (!((*act).m_flg & bit27)) {
                trgFlagOp(self, 2, (*act).m_id, 0x20000000);
                gamControlOn(&g_gamMan, 0x8000);
                done = 1;
#ifdef ROR_ENHANCE
                ror_enhance_leave((*act).m_id, (*act).m_scrFunc);
#endif
            }
            if ((*act).m_flg & 0x40) {
                g_gamMan.unsetSysFlg2(0x80000);
            }
            if ((*act).m_flg & 0x280) {
                gamHoldPcMotion(&g_gamMan);
            }
            if (!((*act).m_flg & bit26)) {
                g_gamMan.setSysFlg2(0x400800);
                int prio = g_gamTaskMan.m_base.m_stepCount + 0x10;
                TskFrameFunc *task = (TskFrameFunc *)::operator new(sizeof(TskFrameFunc));
                frameFuncCtor(task, 0x16, 0, 0);
                taskAdd(&g_gamTaskMan, 1, prio, 1, 0, task, 0, 0, 1);
            }
            scrRunNamed(&g_scrMan, (*act).m_scrId, (*act).m_scrFunc, (*act).m_actorOid, 2, 0, (*act).m_id, D_002FD640);
            self->m_touchedCount = count;
        }
    }
#ifdef ROR_ENHANCE
    ror_enhance_touch_again(self, pcPos, pcRot);
    ror_enhance_look(self, pcPos, pcRot);
#endif
}
