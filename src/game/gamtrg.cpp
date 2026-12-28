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





extern MagScene D_006FBD80;
extern DogActor D_006FE6A0[];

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

extern unsigned int D_007A3DD8;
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

extern "C" void valueTableDtor(GamTrg0 *arg0, int arg1)
{
    heapFree(arg0->m_keys);
    heapFree(arg0->m_vals);
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void valueTableAdd(GamTrg0 *arg0, unsigned short arg1, unsigned short arg2)
{
    unsigned int i;

    for (i = 0; i < arg0->m_count; i++) {
        if (arg0->m_vals[i] == 0) {
            break;
        }
    }
    if (i < arg0->m_count) {
        arg0->m_vals[i] = arg2;
        arg0->m_keys[i] = arg1;
    }
}

extern "C" void valueTableRemove(GamTrg0 *arg0, int arg1)
{
    unsigned int i;

    for (i = 0; i < arg0->m_count; i++) {
        if (arg0->m_vals[i] == arg1) {
            break;
        }
    }
    if (i < arg0->m_count) {
        arg0->m_keys[i] = 0;
        arg0->m_vals[i] = 0;
        while (i < arg0->m_count - 1 && arg0->m_vals[i] == 0) {
            arg0->m_keys[i] = arg0->m_keys[i + 1];
            arg0->m_vals[i] = arg0->m_vals[i + 1];
            i++;
        }
        arg0->m_keys[i] = 0;
        arg0->m_vals[i] = 0;
    }
}

extern "C" int valueTableGet(GamTrg0 *arg0, int arg1)
{
    unsigned int i;
    int ret = arg0->m_defaultVal;

    for (i = 0; i < arg0->m_count; i++) {
        if (arg0->m_vals[i] == 0) {
            break;
        }
        if (arg1 == arg0->m_keys[i]) {
            ret = arg0->m_vals[i];
            break;
        }
    }
    return (i == arg0->m_count) ? 0 : ret;
}

extern "C" void objStatInit(ObjStat *arg0, int arg1, int arg2, int arg3, unsigned short arg4)
{
    SET_VTABLE(arg0, 0x258, &_vt$7ObjStat);
    arg0->m_pool.init();
    arg0->m_oid = arg2;
    arg0->m_uid = arg4;
    arg0->m_chrID = arg3;
    arg0->m_curStat = arg1;
    arg0->m_secta = 0;
    arg0->m_unk110 = 0;
    arg0->m_areaNo = 0;
    arg0->m_flgV = 0;
}

extern "C" void Xv_ObjStatDtor(ObjStat *arg0, int arg1) asm("_$_7ObjStat");
extern "C" void Xv_ObjStatDtor(ObjStat *arg0, int arg1)
{
    SET_VTABLE(arg0, 0x258, &_vt$7ObjStat);
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void objForgetSector(ObjStat *arg0)
{
    arg0->m_secta = 0;
    arg0->m_unk110 = 0;
    arg0->m_sectaKeep = 0;
}

extern "C" void objGetPos(ObjStat *arg0, float *arg1)
{
    int chrID = arg0->m_chrID;
    if (chrID == -1) {
        arg1[0] = arg0->m_posParam[0];
        arg1[1] = arg0->m_posParam[1];
        arg1[2] = arg0->m_posParam[2];
        return;
    }
    DogActor *actor = &D_006FE6A0[chrID];
    arg1[0] = actor->m_pos.m_x;
    arg1[1] = actor->m_pos.m_y;
    arg1[2] = actor->m_pos.m_z;
}

extern "C" void objGetRot(ObjStat *arg0, float *arg1)
{
    int chrID = arg0->m_chrID;
    if (chrID == -1) {
        arg1[0] = arg0->m_rotParam[0];
        arg1[1] = arg0->m_rotParam[1];
        arg1[2] = arg0->m_rotParam[2];
        return;
    }
    DogActor *actor = &D_006FE6A0[chrID];
    arg1[0] = actor->m_rot.m_x;
    arg1[1] = actor->m_rot.m_y;
    arg1[2] = actor->m_rot.m_z;
}

extern "C" int func_001D89BC()
{
    return 0;
}

extern "C" void objSetPos(ObjStat *arg0, float *arg1)
{
    arg0->m_posParam[0] = arg1[0];
    arg0->m_posParam[1] = arg1[1];
    arg0->m_posParam[2] = arg1[2];
    float *pos = arg0->m_posParam;
    int chrID = arg0->m_chrID;
    if (chrID != -1) {
        DogActor *actor = &D_006FE6A0[chrID];
        actor->m_pos.m_x = pos[0];
        actor->m_pos.m_y = pos[1];
        actor->m_pos.m_z = pos[2];
        actor->m_dirty = 1;
        SctCell *secta = arg0->m_secta;
        if (secta == 0 || (arg0->m_flg & 0x40)) {
            objSetSector(arg0, gamFindSector(&g_gamMan, pos, secta, (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2));
        }
    }
}

extern "C" void objSetRot(ObjStat *arg0, float *arg1)
{
    int chrID = arg0->m_chrID;
    arg0->m_rotParam[0] = arg1[0];
    arg0->m_rotParam[1] = arg1[1];
    arg0->m_rotParam[2] = arg1[2];
    if (chrID != -1) {
        g_magSystem.setActorRot(chrID, arg0->m_rotParam);
    }
}

extern "C" int objMoveTo(ObjStat *arg0, float *arg1)
{
    SctCell *a = gamFindSector(&g_gamMan, arg1, arg0->m_secta, (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2);
    if (a != 0) {
        objSetSector(arg0, a);
        arg1[1] = arg0->m_posParam[1];
        objSetPos(arg0, arg1);
        return 1;
    }
    return 0;
}

extern "C" int objCanStandAt(ObjStat *arg0, float *arg1)
{
    return gamFindSector(&g_gamMan, arg1, arg0->m_secta,
                           (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2) != 0;
}

extern "C" void objPutOnGround(ObjStat *arg0, float *arg1)
{
    SctCell *secta = gamFindSector(&g_gamMan, arg1, arg0->m_secta, (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2);
    objSetSector(arg0, secta);
    float y = gamGetGroundY(&g_gamMan, secta, arg1, 0);
    if (y != 100000.0f) {
        arg1[1] = y;
    }
    objSetPos(arg0, arg1);
}

extern "C" float objGetGroundHeight(ObjStat *arg0)
{
    SctCell *var_s2 = 0;

    if (arg0->m_secta == 0) {
        int r = oidIsCharacter((unsigned int)arg0->m_oid);
        gamUseSectorLayer(&g_gamMan, r);
        var_s2 = gamFindSectorAt(&g_gamMan, arg0->m_posParam, 0);
        gamUseSectorLayer(&g_gamMan, 0);
        if (var_s2 != 0) {
            objSetSector(arg0, var_s2);
        } else {
            return 0.0f;
        }
    }
    objGetPos(arg0, arg0->m_posParam);
    return gamGetGroundY(&g_gamMan, var_s2, arg0->m_posParam, 0);
}

extern "C" int objSetSector(ObjStat *arg0, SctCell *arg1)
{
    unsigned int flg = arg0->m_flg;
    if (flg & 0x40) {
        if (!(flg & 0x10000000)) {
            gamAddSolid(&g_gamMan, (int)arg1, arg0->m_oid);
        }
        arg0->m_secta = arg1;
        arg0->m_unk110 = arg1;
        if (arg1 != 0) {
            arg0->m_sectaKeep = arg1;
            arg0->m_keepPos[0] = arg0->m_posParam[0];
            arg0->m_keepPos[1] = arg0->m_posParam[1];
            arg0->m_keepPos[2] = arg0->m_posParam[2];
            arg0->m_keepPos[3] = arg0->m_posParam[3];
        }
        return 1;
    }
    arg0->m_secta = arg1;
    arg0->m_unk110 = arg1;
    return 0;
}

extern "C" void objUpdateSector(ObjStat *arg0)
{
    float *pos = arg0->m_posParam;
    int chrID = arg0->m_chrID;
    DogActor *actor;
    float x;
    float z;
    SctCell *secta;
    SctCell *newSecta;

    if ((chrID != -1) && ((actor = &D_006FE6A0[chrID], x = actor->m_pos.m_x, arg0->m_posParam[0] = x, pos[1] = actor->m_pos.m_y, pos[2] = actor->m_pos.m_z, secta = arg0->m_secta, (secta == 0)) || !(secta->m_rect[0] <= x) || !(x <= secta->m_rect[2]) || (z = arg0->m_posParam[2], !(secta->m_rect[1] <= z)) || !(z <= secta->m_rect[3]))) {
        newSecta = gamFindSector(&g_gamMan, pos, secta, (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2);
        if (newSecta != 0) {
            objSetSector(arg0, newSecta);
        }
    }
}

extern "C" void objFindSector(ObjStat *arg0)
{
    SctCell *secta = gamFindSector(&g_gamMan, arg0->m_posParam, arg0->m_secta, (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2);
    if (secta != 0) {
        arg0->m_unk110 = 0;
        objSetSector(arg0, secta);
    }
}

extern "C" void objUpdatePos(ObjStat *arg0, float *arg1)
{
    DogActor *actor = &D_006FE6A0[arg0->m_chrID];
    float *pos = arg0->m_posParam;
        pos[0] = actor->m_pos.m_x;
        pos[1] = actor->m_pos.m_y;
        pos[2] = actor->m_pos.m_z;
    vu0CopyVector(arg1, pos);
    SctCell *secta = arg0->m_secta;
    float x;
    float z;
    if ((secta == 0) || (x = pos[0], !(secta->m_rect[0] <= x)) || !(x <= secta->m_rect[2]) || (z = arg0->m_posParam[2], !(secta->m_rect[1] <= z)) || !(z <= secta->m_rect[3])) {
        SctCell *newSecta = gamFindSector(&g_gamMan, pos, secta, (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2);
        if (newSecta != 0) {
            objSetSector(arg0, newSecta);
        }
    }
}

extern "C" void objSetSectorNo(ObjStat *arg0, int arg1)
{
    float buf[4];

    objSetSector(arg0, gamGetSectorCenter(&g_gamMan, arg1, buf, 0));
    if (arg0->m_secta != 0) {
        objSetPos(arg0, buf);
    }
}

extern "C" void objGetValue(ObjStat *arg0, int arg1, void *arg2)
{
    switch (arg1) {
    case 1:
        *(int *)arg2 = arg0->m_oid;
        break;
    case 2:
        *(unsigned short *)arg2 = arg0->m_uid;
        break;
    case 3:
        *(int *)arg2 = arg0->m_chrID;
        break;
    case 4:
        *(int *)arg2 = arg0->getSectaID();
        break;
    case 5:
        objGetPos(arg0, (float *)arg2);
        break;
    case 6:
        objGetRot(arg0, (float *)arg2);
        break;
    case 7:
        *(int *)arg2 = arg0->m_curStat;
        break;
    case 8:
        *(int *)arg2 = arg0->m_areaNo;
        break;
    case 0xA:
        *(int *)arg2 = arg0->m_inuFunc;
        break;
    case 0x10:
        *(unsigned short *)arg2 = arg0->m_smellUid[0];
        break;
    case 0x11:
        *(unsigned short *)arg2 = arg0->m_smellUid[1];
        break;
    case 0x12:
        *(unsigned short *)arg2 = arg0->m_smellUid[2];
        break;
    case 0x13:
        *(float *)arg2 = arg0->m_smellRange;
        break;
    case 0x14:
        *(float *)arg2 = arg0->m_scale;
        break;
    case 0x18:
        arg0->getColPrm(arg2);
        break;
    case 0x1004:
        strncpy((char *)arg2, arg0->m_modelName, 0x10);
        break;
    case 0x1000:
        *(int *)arg2 = arg0->m_modelNo;
        break;
    case 0x1001:
        memcpy(arg2, arg0->m_unk180, 0x10);
        break;
    case 0x1002:
        *(unsigned short *)arg2 = arg0->m_unk124;
        break;
    case 0x1003:
        memcpy(arg2, arg0->m_keepPos, 0x20);
        break;
    case 0x1005:
        arg0->getColPrmKeep(arg2);
        break;
    }
}

extern "C" void objSetValue(ObjStat *arg0, int arg1, void *arg2)
{
    switch (arg1) {
    case 1:
        arg0->m_oid = *(int *)arg2;
        break;
    case 3:
        arg0->m_chrID = *(int *)arg2;
        break;
    case 2:
        arg0->m_uid = *(unsigned short *)arg2;
        break;
    case 5:
        objSetPos(arg0, (float *)arg2);
        break;
    case 6:
        objSetRot(arg0, (float *)arg2);
        break;
    case 7:
        arg0->m_curStat = *(int *)arg2;
        break;
    case 0x14:
        arg0->m_scale = *(float *)arg2;
        break;
    case 0x13:
        arg0->m_smellRange = *(float *)arg2;
        break;
    case 8:
        arg0->m_areaNo = *(int *)arg2;
        break;
    case 0x10:
        arg0->m_smellUid[0] = *(unsigned short *)arg2;
        break;
    case 0x11:
        arg0->m_smellUid[1] = *(unsigned short *)arg2;
        break;
    case 0x12:
        arg0->m_smellUid[2] = *(unsigned short *)arg2;
        break;
    case 0x1001:
        memcpy(arg0->m_unk180, arg2, 0x10);
        break;
    case 0x1002:
        arg0->m_unk124 = *(unsigned short *)arg2;
        break;
    case 0x1003:
        memcpy(arg0->m_keepPos, arg2, 0x20);
        break;
    case 0x1004:
        strncpy(arg0->m_modelName, (const char *)arg2, 0x10);
        break;
    case 0x1000:
        arg0->m_modelNo = *(int *)arg2;
        break;
    case 0x18:
        arg0->setColPrm(*(tagColParam *)arg2);
        break;
    }
}

extern "C" void gamRemoveSolid(GamMan *, unsigned int);
extern "C" void objSetHide(ObjStat *arg0, int arg1)
{
    int idx;

    if (arg1 != 0) {
        if (arg0->m_flg & 0x40) {
            gamRemoveSolid(&g_gamMan, arg0->m_oid);
        }
    } else {
        if (arg0->m_flg & 0x40) {
            objFindSector(arg0);
        }
    }
    idx = arg0->m_chrID;
    if (idx != -1) {
        setMagSceneActorHide(D_006FBD80, idx, arg1 != 0);
    }
}

extern "C" void objRemoveActor(ObjStat *arg0)
{
    if (arg0->m_chrID != -1) {
        sceneRemoveActor(g_magSystem.getScene(), arg0->m_chrID);
    }
    arg0->m_chrID = -1;
    if ((((unsigned int)arg0->m_oid >> 23) & 0x1F) == 5) {
        gamStopGlint(&g_gamMan, arg0->m_oid);
    }
}

extern "C" void objLeaveSector(ObjStat *arg0)
{
    arg0->m_secta = 0;
    arg0->m_unk110 = 0;
}

extern "C" int objSave(ObjStat *arg0, ObjStatSave *arg1)
{
    if (arg0->m_chrID != -1) {
        getActorPos(D_006FBD80.getActor(arg0->m_chrID), arg0->m_posParam);
        getActorRot(D_006FBD80.getActor(arg0->m_chrID), arg0->m_rotParam);
    }
    *arg1 = *(ObjStatSave *)&arg0->m_oid;
    return 0xB0;
}

extern "C" int objLoad(ObjStat *arg0, const ObjStatSave *arg1)
{
    *(ObjStatSave *)&arg0->m_oid = *arg1;
    arg0->m_sectaKeep = 0;
    arg0->m_unk110 = 0;
    arg0->m_secta = 0;
    return 0xB0;
}

extern "C" void achrInitByUid(ACHRstat *arg0, int arg1)
{
    unsigned short id = arg1;
    arg0->m_colPrm.m_unk00 = 2;
    arg0->m_colPrm.m_unk04 = 2;
    arg0->m_colPrmKeep = arg0->m_colPrm;
    arg0->m_secta = 0;
    arg0->m_unk110 = 0;
    arg0->m_lastMtn = -1;
    arg0->m_inuFunc = -1;
    arg0->m_walkMtn = 2;
    arg0->m_rotSpeed = arg0->m_walkMtnSpeed = 1.0f;
    arg0->m_backTurnAngle = 3.1415926f;
    arg0->m_turnMtnPos = -1;
    arg0->m_turnMtnNeg = -1;
    arg0->m_attachID = -1;
    arg0->m_unqInfo = 0;
    arg0->m_unqStat = 0;

    switch (id >> 9) {
    case 0: {
        GamUnqA0 *p = (GamUnqA0 *)unqGetRecord(g_gamMan.getUnqMan(), id);
        arg0->m_unqRecord = &p->m_common;
        if (p != 0) {
            arg0->m_unqInfo = &p->m_common;
            arg0->m_unqStat = &p->m_stat;
        }
        GamUnqA0 *q = (GamUnqA0 *)arg0->m_unqRecord;
        arg0->m_unk430 = 0x80;
        arg0->m_unk42E = 0x80;
        unsigned short lp = q->m_stat.m_maxLp;
        arg0->m_unk42A = lp;
        arg0->m_lp = lp;
        arg0->m_flg = q->m_flg;
        arg0->m_equipItemUid = 0;
        break;
    }
    case 2: {
        GamUnqA0 *p = (GamUnqA0 *)unqGetRecord(g_gamMan.getUnqMan(), id);
        arg0->m_unqRecord = &p->m_common;
        if (p != 0) {
            arg0->m_unqInfo = &p->m_common;
            arg0->m_unqStat = &p->m_stat;
        }
        GamUnqA0 *q = (GamUnqA0 *)arg0->m_unqRecord;
        arg0->m_lp = q->m_stat.m_maxLp;
        arg0->m_flg = q->m_flg;
        arg0->m_weaponUid = 0xA00;
        arg0->m_curStat = 0;
        break;
    }
    case 1:
    case 3: {
        GamUnqA0 *p = (GamUnqA0 *)unqGetRecord(g_gamMan.getUnqMan(), id);
        arg0->m_unqRecord = &p->m_common;
        if (p != 0) {
            arg0->m_unqInfo = &p->m_common;
            arg0->m_unqStat = &p->m_stat;
        }
        GamUnqA0 *q = (GamUnqA0 *)arg0->m_unqRecord;
        arg0->m_lp = q->m_stat.m_maxLp;
        arg0->m_flg = q->m_flg;
        break;
    }
    }

    if (arg0->m_unqInfo != 0) {
        arg0->m_smellUid[0] = arg0->m_unqInfo->m_smellUid1;
        arg0->m_smellUid[1] = arg0->m_unqInfo->m_smellUid2;
        arg0->m_smellUid[2] = arg0->m_unqInfo->m_smellUid3;
        arg0->m_smellRange = arg0->m_unqInfo->m_smellRange;
    }
    arg0->m_flg |= 0x200040;
}

extern "C" void achrInitGetters(ACHRstat *arg0)
{
    memset(arg0->m_unk280, 0, 0x109);
    arg0->m_getters[0] = g_objOidGetterSlot;
    arg0->m_getters[1] = s_getterUid;
    arg0->m_getters[2] = s_getterChrId;
    arg0->m_getters[3] = s_getterSectaId;
    arg0->m_getters[4] = s_getterPos;
    arg0->m_getters[5] = s_getterRot;
    arg0->m_getters[6] = s_getterStat;
    arg0->m_getters[7] = s_getterAreaNo;
    arg0->m_getters[9] = s_getterInuFunc;
    arg0->m_getters[23] = s_getterColPrm;
    arg0->m_getters[10] = s_getterNameEng;
    arg0->m_getters[11] = s_getterNameJpn;
    arg0->m_getters[12] = s_getterIconNo;
    arg0->m_getters[13] = s_getterChrIdHigh;
    arg0->m_getters[14] = s_getterChrIdLow;
    arg0->m_getters[15] = s_getterSmellUidFirst;
    arg0->m_getters[16] = s_getterSmellUidSecond;
    arg0->m_getters[17] = s_getterSmellUidThird;
    arg0->m_getters[18] = s_getterSmellRange;
    arg0->m_getters[19] = s_getterScale;
    arg0->m_getters[20] = s_getterMenuOffsetPos;
    arg0->m_getters[21] = s_getterMenuOffsetRot;
    arg0->m_getters[22] = s_getterNodeName;
    arg0->m_getters[24] = s_getterMoveType;
    arg0->m_getters[25] = s_getterOffsetRot;
    arg0->m_getters[26] = s_getterLp;
    arg0->m_getters[27] = s_getterMaxLp;
    arg0->m_getters[28] = s_getterSt;
    arg0->m_getters[29] = s_getterDef;
    arg0->m_getters[30] = s_getterAvoid;
    arg0->m_getters[31] = s_getterAgi;
    arg0->m_getters[32] = s_getterNeckRotRange;
}

extern "C" void achrRemove(ACHRstat *arg0)
{
    objRemoveActor(arg0);
    if (taskIsAlive(&g_gamTaskMan, arg0->m_avoidTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_avoidTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, arg0->m_colGrowTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_colGrowTaskID);
    }
}

extern "C" void func_001D9F08(ACHRstat *) {
}

extern "C" void achrStop(ACHRstat *arg0, int arg1)
{
    arg0->m_secta = 0;
    arg0->m_unk110 = 0;
    if (arg1 != 0) {
        arg0->m_sectaKeep = 0;
    }
    achrEndTasks(arg0);
}

extern "C" int achrIsMoveDone(ACHRstat *arg0)
{
    if (taskIsAlive(&g_gamTaskMan, arg0->m_mtnTaskID) != 0) {
        return ((TskMtnMove *)arg0->m_mtnTask)->isMotionDone();
    }
    return 0;
}

extern "C" float sceneGetMotionSpeed(MagScene *, int);
extern "C" int achrIsMotionDone(ACHRstat *arg0)
{
    int temp_s2 = D_006FBD80.getActor(arg0->m_chrID)->isMotionRunning() == 0;
    if (arg0->m_flg & 0x100) {
        if (sceneGetMotionSpeed(&D_006FBD80, arg0->m_chrID) < 0.0f) {
            if (sceneGetMotionSpeed(&D_006FBD80, arg0->m_chrID) >= -0.0000001f) {
                goto ret0;
            }
        } else {
            if (sceneGetMotionSpeed(&D_006FBD80, arg0->m_chrID) <= 0.0000001f) {
            ret0:
                return 0;
            }
        }
    }
    return temp_s2;
}

extern "C" int achrIsTurnDone(ACHRstat *arg0)
{
    return ~arg0->m_rotTaskID == 0;
}

extern "C" void func_001DA06C(void) {
}

extern "C" void func_001DA074(ACHRstat *theStat) {
}

extern "C" void achrEndTasks(ACHRstat *arg0)
{
    if (taskIsAlive(&g_gamTaskMan, arg0->m_mtnTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_mtnTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, arg0->m_moveTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_moveTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, arg0->m_actionTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_actionTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, arg0->m_rotTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_rotTaskID);
    }
    arg0->m_mtnTaskID = -1;
    arg0->m_moveTaskID = -1;
    arg0->m_actionTaskID = -1;
    arg0->m_rotTaskID = -1;
}

extern "C" void achrPauseTasks(ACHRstat *arg0, int arg1, int arg2)
{
    if (arg2 != 0) {
        taskPause(&g_gamTaskMan, arg0->m_mtnTaskID, arg1);
    }
    taskPause(&g_gamTaskMan, arg0->m_moveTaskID, arg1);
    taskPause(&g_gamTaskMan, arg0->m_actionTaskID, arg1);
    taskPause(&g_gamTaskMan, arg0->m_rotTaskID, arg1);
}

extern "C" void achrEndMoveTasks(ACHRstat *arg0)
{
    if (taskIsAlive(&g_gamTaskMan, arg0->m_moveTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_moveTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, arg0->m_actionTaskID) != 0) {
        taskKill(&g_gamTaskMan, arg0->m_actionTaskID);
    }
    arg0->m_moveTaskID = -1;
    arg0->m_actionTaskID = -1;
}

extern "C" void achrGetValue(ACHRstat *arg0, int arg1, void *arg2)
{
    if (arg1 < 0x22) {
        (arg0->*arg0->m_getterFns[arg1])(arg2);
    } else {
        switch (arg1) {
        case 0x1000:
        case 0x1001:
        case 0x1002:
        case 0x1003:
        case 0x1004:
        case 0x1005:
            objGetValue(arg0, arg1, arg2);
            break;
        case 0x1100:
            *(int *)arg2 = arg0->m_walkMtn;
            break;
        case 0x1101:
            *(int *)arg2 = arg0->m_turnMtnPos;
            break;
        case 0x1102:
            *(int *)arg2 = arg0->m_turnMtnNeg;
            break;
        case 0x1103:
            *(float *)arg2 = arg0->m_walkMtnSpeed;
            break;
        case 0x1104:
            *(float *)arg2 = arg0->m_rotSpeed;
            break;
        case 0x1105:
            *(float *)arg2 = arg0->m_backTurnAngle;
            break;
        case 0x1201:
            *(float *)arg2 = arg0->m_savedMtnSpeed;
            break;
        case 0x22:
            *(int *)arg2 = arg0->m_unk390[0];
            break;
        case 0x23:
            *(int *)arg2 = arg0->m_unk390[1];
            break;
        case 0x24:
            *(int *)arg2 = arg0->m_unk390[2];
            break;
        case 0x25:
            *(int *)arg2 = arg0->m_unk390[3];
            break;
        case 0x26:
            *(int *)arg2 = arg0->m_unk390[4];
            break;
        case 0x27:
            *(int *)arg2 = arg0->m_unk390[5];
            break;
        case 0x28:
            *(int *)arg2 = arg0->m_unk390[6];
            break;
        case 0x29:
            *(int *)arg2 = arg0->m_unk390[7];
            break;
        case 0x2A:
            *(int *)arg2 = arg0->m_unk390[8];
            break;
        case 0x2B:
            *(int *)arg2 = arg0->m_unk390[9];
            break;
        case 0x2C:
            *(int *)arg2 = arg0->m_unk390[10];
            break;
        case 0x2D:
            *(int *)arg2 = arg0->m_unk390[11];
            break;
        case 0x2E:
            *(int *)arg2 = arg0->m_unk390[12];
            break;
        case 0x2F:
            *(int *)arg2 = arg0->m_unk390[13];
            break;
        case 0x30:
            *(int *)arg2 = arg0->m_unk390[14];
            break;
        case 0x31:
            *(int *)arg2 = arg0->m_unk390[15];
            break;
        case 0x8:
            *(int *)arg2 = arg0->m_areaNo;
            break;
        case 0x9:
            break;
        case 0x32:
            *(unsigned short *)arg2 = arg0->m_equipItemUid;
            break;
        case 0x33:
            *(unsigned short *)arg2 = arg0->m_unk42A;
            break;
        case 0x34:
            *(unsigned short *)arg2 = arg0->m_basePos;
            break;
        case 0x35:
            *(unsigned short *)arg2 = arg0->m_unk42E;
            break;
        case 0x36:
            *(unsigned short *)arg2 = arg0->m_unk430;
            break;
        case 0x37:
            *(unsigned short *)arg2 = arg0->m_unk432;
            break;
        case 0x38:
            *(unsigned short *)arg2 = arg0->m_unk434;
            break;
        case 0x59:
            memcpy(arg2, &arg0->m_basePos, 0x10);
            break;
        case 0x5A:
            *(unsigned short *)arg2 = arg0->m_unk440;
            break;
        case 0x5B:
            *(float *)arg2 = arg0->m_unk444;
            break;
        case 0x5C:
            *(float *)arg2 = arg0->m_unk448;
            break;
        case 0x5D:
            *(unsigned short *)arg2 = arg0->m_unk44C;
            break;
        case 0x5E:
            *(unsigned short *)arg2 = arg0->m_reviveCount;
            break;
        case 0x5F:
            *(float *)arg2 = arg0->m_sightRange;
            break;
        case 0x60:
            *(unsigned short *)arg2 = arg0->m_unk454;
            break;
        case 0x61:
            *(unsigned short *)arg2 = arg0->m_unk456;
            break;
        case 0x62:
            *(unsigned short *)arg2 = arg0->m_unk458;
            break;
        case 0x63:
            *(unsigned short *)arg2 = arg0->m_unk45A;
            break;
        case 0x64:
            *(int *)arg2 = arg0->m_unk45C;
            break;
        case 0x66:
            *(unsigned short *)arg2 = arg0->m_weaponUid;
            break;
        case 0x67:
            *(int *)arg2 = arg0->m_weaponOid;
            break;
        case 0x68:
            *(unsigned short *)arg2 = arg0->m_atkSector;
            break;
        case 0x69:
            *(unsigned short *)arg2 = arg0->m_unk468;
            break;
        case 0x6A:
            *(unsigned short *)arg2 = arg0->m_maxComboHits;
            break;
        case 0x6B:
            *(unsigned short *)arg2 = arg0->m_unk46C;
            break;
        case 0x6C:
            *(unsigned short *)arg2 = arg0->m_unk46E;
            break;
        case 0x6D:
            *(unsigned short *)arg2 = arg0->m_unk470;
            break;
        case 0x6E:
            *(unsigned short *)arg2 = arg0->m_unk472;
            break;
        case 0x6F:
            *(unsigned short *)arg2 = arg0->m_unk474;
            break;
        }
    }
}

extern "C" void achrSetValue(ACHRstat *arg0, int arg1, void *arg2)
{
    switch (arg1) {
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
        objSetValue(arg0, arg1, arg2);
    case 0x32:
        arg0->m_equipItemUid = *(unsigned short *)arg2;
        break;
    case 0x33:
        arg0->m_unk42A = *(unsigned short *)arg2;
        break;
    case 0x34:
        arg0->m_basePos = *(unsigned short *)arg2;
        break;
    case 0x35:
        arg0->m_unk42E = *(unsigned short *)arg2;
        break;
    case 0x36:
        arg0->m_unk430 = *(unsigned short *)arg2;
        break;
    case 0x37:
        arg0->m_unk432 = *(unsigned short *)arg2;
        break;
    case 0x38:
        arg0->m_unk434 = *(unsigned short *)arg2;
        break;
    case 0x1A:
        arg0->m_offsetRot = *(float *)arg2;
        break;
    case 0x1B:
        arg0->m_lp = *(unsigned short *)arg2;
        break;
    case 0x8:
        arg0->m_areaNo = *(int *)arg2;
        break;
    case 0xA:
        arg0->m_inuFunc = *(int *)arg2;
        break;
    case 0x1201:
        arg0->m_savedMtnSpeed = *(float *)arg2;
        break;
    case 0x1100:
        arg0->m_walkMtn = *(int *)arg2;
        break;
    case 0x1101:
        arg0->m_turnMtnPos = *(int *)arg2;
        break;
    case 0x1102:
        arg0->m_turnMtnNeg = *(int *)arg2;
        break;
    case 0x1103:
        arg0->m_walkMtnSpeed = *(float *)arg2;
        break;
    case 0x1104:
        arg0->m_rotSpeed = *(float *)arg2;
        break;
    case 0x1105:
        arg0->m_backTurnAngle = *(float *)arg2;
        break;
    case 0x22:
        arg0->m_unk390[0] = *(int *)arg2;
        break;
    case 0x23:
        arg0->m_unk390[1] = *(int *)arg2;
        break;
    case 0x24:
        arg0->m_unk390[2] = *(int *)arg2;
        break;
    case 0x25:
        arg0->m_unk390[3] = *(int *)arg2;
        break;
    case 0x26:
        arg0->m_unk390[4] = *(int *)arg2;
        break;
    case 0x27:
        arg0->m_unk390[5] = *(int *)arg2;
        break;
    case 0x28:
        arg0->m_unk390[6] = *(int *)arg2;
        break;
    case 0x29:
        arg0->m_unk390[7] = *(int *)arg2;
        break;
    case 0x2A:
        arg0->m_unk390[8] = *(int *)arg2;
        break;
    case 0x2B:
        arg0->m_unk390[9] = *(int *)arg2;
        break;
    case 0x2C:
        arg0->m_unk390[10] = *(int *)arg2;
        break;
    case 0x2D:
        arg0->m_unk390[11] = *(int *)arg2;
        break;
    case 0x2E:
        arg0->m_unk390[12] = *(int *)arg2;
        break;
    case 0x2F:
        arg0->m_unk390[13] = *(int *)arg2;
        break;
    case 0x30:
        arg0->m_unk390[14] = *(int *)arg2;
        break;
    case 0x31:
        arg0->m_unk390[15] = *(int *)arg2;
        break;
    case 0x5A:
        arg0->m_unk440 = *(unsigned short *)arg2;
        break;
    case 0x59:
        memcpy(&arg0->m_basePos, arg2, 0x10);
        break;
    case 0x5B:
        arg0->m_unk444 = *(float *)arg2;
        break;
    case 0x5C:
        arg0->m_unk448 = *(float *)arg2;
        break;
    case 0x5D:
        arg0->m_unk44C = *(unsigned short *)arg2;
        break;
    case 0x5E:
        arg0->m_reviveCount = *(unsigned short *)arg2;
        break;
    case 0x5F:
        arg0->m_sightRange = *(float *)arg2;
        break;
    case 0x60:
        arg0->m_unk454 = *(unsigned short *)arg2;
        break;
    case 0x61:
        arg0->m_unk456 = *(unsigned short *)arg2;
        break;
    case 0x62:
        arg0->m_unk458 = *(unsigned short *)arg2;
        break;
    case 0x63:
        arg0->m_unk45A = *(unsigned short *)arg2;
        break;
    case 0x64:
        arg0->m_unk45C = *(unsigned short *)arg2;
        break;
    case 0x65:
        arg0->m_unk460 = *(float *)arg2;
        break;
    case 0x66:
        arg0->m_weaponUid = *(unsigned short *)arg2;
        break;
    case 0x67:
        arg0->m_weaponOid = *(int *)arg2;
        break;
    case 0x68:
        arg0->m_atkSector = *(unsigned short *)arg2;
        break;
    case 0x69:
        arg0->m_unk468 = *(unsigned short *)arg2;
        break;
    case 0x6A:
        arg0->m_maxComboHits = *(unsigned short *)arg2;
        break;
    case 0x6B:
        arg0->m_unk46C = *(unsigned short *)arg2;
        break;
    case 0x6C:
        arg0->m_unk46E = *(unsigned short *)arg2;
        break;
    case 0x6D:
        arg0->m_unk470 = *(unsigned short *)arg2;
        break;
    case 0x6E:
        arg0->m_unk472 = *(unsigned short *)arg2;
        break;
    case 0x6F:
        arg0->m_unk474 = *(unsigned short *)arg2;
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

extern "C" void achrAddValue(ACHRstat *arg0, int arg1, int arg2)
{
    sceVu0FVECTOR vec;

    switch (arg1) {
    case 0x5:
        objGetPos(arg0, vec);
        sceVu0AddVector(vec, vec, (float *)arg2);
        objSetPos(arg0, vec);
        break;
    case 0x6:
        objGetRot(arg0, vec);
        sceVu0AddVector(vec, vec, (float *)arg2);
        objSetRot(arg0, (float *)arg2);
        break;
    case 0x7:
        arg0->m_curStat = *(int *)arg2;
        break;
    case 0x14:
        arg0->m_scale += *(float *)arg2;
        break;
    case 0x1B:
        arg0->m_lp += *(unsigned short *)arg2;
        break;
    case 0x22:
        arg0->m_unk390[0] += *(int *)arg2;
        break;
    case 0x23:
        arg0->m_unk390[1] += *(int *)arg2;
        break;
    case 0x24:
        arg0->m_unk390[2] += *(int *)arg2;
        break;
    case 0x25:
        arg0->m_unk390[3] += *(int *)arg2;
        break;
    case 0x26:
        arg0->m_unk390[4] += *(int *)arg2;
        break;
    case 0x27:
        arg0->m_unk390[5] += *(int *)arg2;
        break;
    case 0x28:
        arg0->m_unk390[6] += *(int *)arg2;
        break;
    case 0x29:
        arg0->m_unk390[7] += *(int *)arg2;
        break;
    case 0x2A:
        arg0->m_unk390[8] += *(int *)arg2;
        break;
    case 0x2B:
        arg0->m_unk390[9] += *(int *)arg2;
        break;
    case 0x2C:
        arg0->m_unk390[10] += *(int *)arg2;
        break;
    case 0x2D:
        arg0->m_unk390[11] += *(int *)arg2;
        break;
    case 0x2E:
        arg0->m_unk390[12] += *(int *)arg2;
        break;
    case 0x2F:
        arg0->m_unk390[13] += *(int *)arg2;
        break;
    case 0x30:
        arg0->m_unk390[14] += *(int *)arg2;
        break;
    case 0x31:
        arg0->m_unk390[15] += *(int *)arg2;
        break;
    case 0x33:
        arg0->m_unk42A += *(unsigned short *)arg2;
        break;
    case 0x34:
        arg0->m_basePos += *(unsigned short *)arg2;
        break;
    case 0x35:
        arg0->m_unk42E += *(unsigned short *)arg2;
        break;
    case 0x36:
        arg0->m_unk430 += *(unsigned short *)arg2;
        break;
    case 0x37:
        arg0->m_unk432 += *(unsigned short *)arg2;
        break;
    case 0x38:
        arg0->m_unk434 += *(unsigned short *)arg2;
        break;
    case 0x4F:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[0] += *(unsigned short *)arg2;
        break;
    case 0x50:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[1] += *(unsigned short *)arg2;
        break;
    case 0x51:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[2] += *(unsigned short *)arg2;
        break;
    case 0x52:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[3] += *(unsigned short *)arg2;
        break;
    case 0x53:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[4] += *(unsigned short *)arg2;
        break;
    case 0x54:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[5] += *(unsigned short *)arg2;
        break;
    case 0x55:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[6] += *(unsigned short *)arg2;
        break;
    case 0x56:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[7] += *(unsigned short *)arg2;
        break;
    case 0x57:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[8] += *(unsigned short *)arg2;
        break;
    case 0x58:
        ((GamUnqC0_90 *)arg0->m_unqRecord)->m_emyAttrs[9] += *(unsigned short *)arg2;
        break;
    case 0x5A:
        arg0->m_unk440 += *(unsigned short *)arg2;
        break;
    case 0x5B:
        arg0->m_unk444 += *(float *)arg2;
        break;
    case 0x5C:
        arg0->m_unk448 += *(float *)arg2;
        break;
    case 0x5D:
        arg0->m_unk44C += *(unsigned short *)arg2;
        break;
    case 0x5E:
        arg0->m_reviveCount += *(unsigned short *)arg2;
        break;
    case 0x5F:
        arg0->m_sightRange += *(float *)arg2;
        break;
    case 0x62:
        arg0->m_unk458 += *(unsigned short *)arg2;
        break;
    case 0x63:
        arg0->m_unk45A += *(unsigned short *)arg2;
        break;
    case 0x64:
        arg0->m_unk45C += *(unsigned short *)arg2;
        break;
    case 0x65:
        arg0->m_unk460 += *(float *)arg2;
        break;
    case 0x68:
        arg0->m_atkSector += *(unsigned short *)arg2;
        break;
    case 0x69:
        arg0->m_unk468 += *(unsigned short *)arg2;
        break;
    case 0x6A:
        arg0->m_maxComboHits += *(unsigned short *)arg2;
        break;
    case 0x6B:
        arg0->m_unk46C += *(unsigned short *)arg2;
        break;
    case 0x6C:
        arg0->m_unk46E += *(unsigned short *)arg2;
        break;
    case 0x6D:
        arg0->m_unk470 += *(unsigned short *)arg2;
        break;
    case 0x6E:
        arg0->m_unk472 += *(unsigned short *)arg2;
        break;
    case 0x6F:
        arg0->m_unk474 += *(unsigned short *)arg2;
        break;
    }
}

extern "C" int objGetWork(ObjStat *arg0, int arg1)
{
    return arg0->m_work[arg1];
}

extern "C" void objSetWork(ObjStat *arg0, int arg1, int arg2)
{
    arg0->m_work[arg1] = arg2;
}

extern "C" void objAddWork(ObjStat *arg0, int arg1, int arg2)
{
    arg0->m_work[arg1] += arg2;
}

extern "C" void achrSetMotionSpeed(ACHRstat *arg0, float fparg0)
{
    arg0->m_walkMtnSpeed = fparg0;
    sceneSetMotionSpeed(g_magSystem.getScene(), arg0->m_chrID, fparg0);
}

extern "C" void fchrInitByUid(FCHRstat *arg0, int arg1)
{
    unsigned short id = arg1;
    arg0->m_colPrm.m_unk00 = 2;
    arg0->m_colPrm.m_unk04 = 2;
    arg0->m_colPrmKeep = arg0->m_colPrm;
    arg0->m_secta = 0;
    arg0->m_unk110 = 0;
    arg0->m_inuFunc = -1;
    arg0->m_lastMtn = -1;
    arg0->m_attachID = -1;
    arg0->m_flg = 0;
    arg0->m_unq = 0;

    switch (id >> 9) {
    case 6:
    case 7:
    case 8:
        break;
    case 4:
        arg0->m_flg = 0;
        break;
    case 5: {
        GamUnq200 *p = unqGetRecord(g_gamMan.getUnqMan(), id);
        arg0->m_scrBit = 0;
        arg0->m_unk288 = p;
        register void *sub PS2_REG("$5") = p->m_sub80;
        int flags = p->m_flg;
        arg0->m_unk290 = 1;
        arg0->m_flg = flags;
        arg0->m_unk284 = sub;
        arg0->m_unq = p;
        break;
    }
    case 9:
        arg0->m_doorId = -1;
        arg0->m_unk294 = -1;
        break;
    }

    if (arg0->m_unq != 0) {
        arg0->m_smellUid[0] = arg0->m_unq->m_common.m_smellUid1;
        arg0->m_smellUid[1] = arg0->m_unq->m_common.m_smellUid2;
        arg0->m_smellUid[2] = arg0->m_unq->m_common.m_smellUid3;
        arg0->m_smellRange = arg0->m_unq->m_common.m_smellRange;
    }
}

extern "C" void fchrGetValue(ObjStat *arg0, int arg1, void *arg2)
{
    FCHRstat *fchr = (FCHRstat *)arg0;

    switch (arg1) {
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
        objGetValue(arg0, arg1, arg2);
        break;
    case 0x1F:
        *(unsigned short *)arg2 = fchr->m_lp;
        break;
    case 0x20:
        *(int *)arg2 = fchr->m_doorId;
        break;
    case 0x21:
        *(unsigned short *)arg2 = fchr->m_unk290;
        break;
    case 0x40:
        *(int *)arg2 = fchr->m_scrBit;
        break;
    case 0x43:
        *(FCHRstatParam16 *)arg2 = fchr->m_placedPos;
        break;
    case 0x32:
        *(unsigned short *)arg2 = fchr->m_unk28C_u16;
        break;
    case 0x33:
        *(float *)arg2 = fchr->m_unk290_f;
        break;
    case 0x35:
    case 0x3A:
        *(int *)arg2 = fchr->m_unk298;
        break;
    case 0x36:
    case 0x41:
        *(int *)arg2 = fchr->m_doorId;
        break;
    case 0x37:
    case 0x3C:
        *(int *)arg2 = fchr->m_unk290_i;
        break;
    case 0x34:
    case 0x38:
    case 0x3F:
        *(int *)arg2 = fchr->m_unk294;
        break;
    default:
        break;
    }
}

extern "C" void fchrSetValue(FCHRstat *arg0, int arg1, void *arg2)
{
    switch (arg1) {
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
        objSetValue(arg0, arg1, arg2);
        break;
    case 0x1F:
        arg0->m_lp = *(unsigned short *)arg2;
        break;
    case 0x21:
        arg0->m_unk290 = *(unsigned short *)arg2;
        break;
    case 0x40:
        arg0->m_scrBit = *(int *)arg2;
        break;
    case 0x43:
        memcpy(&arg0->m_unk294, arg2, 0x10);
        break;
    case 0x32:
        arg0->m_unk28C_u16 = *(unsigned short *)arg2;
        break;
    case 0x33:
        arg0->m_unk290_f = *(float *)arg2;
        break;
    case 0x20:
    case 0x36:
    case 0x41:
        arg0->m_doorId = *(int *)arg2;
        break;
    case 0x35:
    case 0x3A:
        arg0->m_unk298 = *(int *)arg2;
        break;
    case 0x37:
    case 0x3C:
        arg0->m_unk290_i = *(int *)arg2;
        break;
    case 0x34:
    case 0x38:
    case 0x3F:
        arg0->m_unk294 = *(int *)arg2;
        break;
    default:
        break;
    }
}

extern "C" void fchrGetPos(ObjStat *arg0, float *arg1)
{
    int chrID = arg0->m_chrID;
    if (chrID == -1) {
        arg1[0] = arg0->m_posParam[0];
        arg1[1] = arg0->m_posParam[1];
        arg1[2] = arg0->m_posParam[2];
        return;
    }
    DogActor *actor = &D_006FE6A0[chrID];
    arg1[0] = actor->m_pos.m_x;
    arg1[1] = actor->m_pos.m_y;
    arg1[2] = actor->m_pos.m_z;
}

extern "C" void fchrGetRot(ObjStat *arg0, float *arg1)
{
    int chrID = arg0->m_chrID;
    if (chrID == -1) {
        arg1[0] = arg0->m_rotParam[0];
        arg1[1] = arg0->m_rotParam[1];
        arg1[2] = arg0->m_rotParam[2];
        return;
    }
    DogActor *actor = &D_006FE6A0[chrID];
    arg1[0] = actor->m_rot.m_x;
    arg1[1] = actor->m_rot.m_y;
    arg1[2] = actor->m_rot.m_z;
}

extern "C" void fchrSetPos(ObjStat *arg0, float *arg1)
{
    arg0->m_posParam[0] = arg1[0];
    arg0->m_posParam[1] = arg1[1];
    arg0->m_posParam[2] = arg1[2];
    float *pos = arg0->m_posParam;
    int chrID = arg0->m_chrID;
    if (chrID != -1) {
        DogActor *actor = &D_006FE6A0[chrID];
        actor->m_pos.m_x = pos[0];
        actor->m_pos.m_y = pos[1];
        actor->m_pos.m_z = pos[2];
        actor->m_dirty = 1;
    }
    SctCell *secta = arg0->m_secta;
    if ((secta == 0) || (arg0->m_flg & 0x40)) {
        objSetSector(arg0, gamFindSector(&g_gamMan, pos, secta, (((unsigned int)arg0->m_oid >> 0x17) & 0x1F) == 2));
    }
}

extern "C" void fchrSetRot(ObjStat *arg0, float *arg1)
{
    int chrID = arg0->m_chrID;
    arg0->m_rotParam[0] = arg1[0];
    arg0->m_rotParam[1] = arg1[1];
    arg0->m_rotParam[2] = arg1[2];
    if (chrID != -1) {
        g_magSystem.setActorRot(chrID, arg0->m_rotParam);
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", D_002FC6E8);

INCLUDE_RODATA("asm/nonmatchings/game/gamtrg", D_002FC700);

extern "C" int mapGetName(GamMapObj *arg0, unsigned int arg1, int arg2)
{
    WrdRoom *info;

    if (gamGetMapNo(&g_gamMan) != -1) {
        if (arg2 == -1) {
            info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
        } else {
            info = wrdGetRoom(&g_wrdSrv, arg2);
        }
        if (info != 0) {
            switch (arg1) {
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
    float var_f0;
    WrdRoom *info;

    info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
    var_f0 = 0.0f;
    if (info != 0) {
        var_f0 = info->m_origin[0];
    }
    return var_f0;
}

extern "C" float mapGetOriginZ(GamMapObj *)
{
    float var_f0;
    WrdRoom *info;

    info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
    var_f0 = 0.0f;
    if (info != 0) {
        var_f0 = info->m_origin[2];
    }
    return var_f0;
}

extern "C" void mapConvertPos(GamMapObj *arg0, unsigned int arg1, float *arg2, int arg3)
{
    WrdRoom *info;

    switch (arg1) {
    case 0:
        wrdWorldToRoom(&g_wrdSrv, arg2, (const float *)arg3, gamGetMapNo(&g_gamMan));
        return;
    case 1:
        wrdRoomToWorld(&g_wrdSrv, arg2, gamGetMapNo(&g_gamMan), (const float *)arg3);
        return;
    case 2:
        info = wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
        arg2[0] = info->m_origin[0];
        arg2[1] = 0.0f;
        arg2[2] = info->m_origin[2];
        return;
    case 3:
    case 4:
        return;
    }
}

static inline void getPcPos_1DBB38(GamMan *g, float *dst) { vu0CopyVector(dst, g->m_pcPos); }

extern "C" void mapGetPcScreenPos(GamMapObj *arg0, int arg1, float *arg2)
{
    float pos[4] __attribute__((aligned(16)));
    getPcPos_1DBB38(&g_gamMan, pos);
    mapToScreen(arg0, arg1, pos, arg2);
}

extern "C" void mapWorldToScreen(GamMapObj *arg0, int arg1, const float *arg2, float *arg3)
{
    float v[4] __attribute__((aligned(16)));
    float ofsX = mapGetOriginX(arg0);
    float ofsZ = mapGetOriginZ(arg0);
    vu0CopyVector(v, arg2);
    v[0] = (g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_W] * -(v[0] + ofsX)) / g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_WORLD_W] + g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_X];
    v[2] = (g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_H] * (v[2] + ofsZ)) / g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_WORLD_D] + g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_Y];
    vu0CopyVector(arg3, v);
}


extern "C" void mapToScreen(GamMapObj *arg0, int arg1, const float *arg2, float *arg3)
{
    float v[4] __attribute__((aligned(16)));
    vu0CopyVector(v, arg2);
    v[0] = (g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_W] * -v[0]) / g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_WORLD_W] + g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_X];
    v[2] = (g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_H] * v[2]) / g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_WORLD_D] + g_mapScaleTable[arg1 * MAPSCALE_NUM + MAPSCALE_MAP_Y];
    vu0CopyVector(arg3, v);
}


extern "C" void mapReadInfo(GamMapObj *arg0, void *)
{
    WrdRoom *info =
        wrdGetRoom(&g_wrdSrv, gamGetMapNo(&g_gamMan));
    if (info == 0) {
        arg0->m_floorNo = 0;
        return;
    }
    arg0->m_floorNo = info->m_floorPlace[0];
    arg0->m_placeNo = info->m_floorPlace[1];
}

extern "C" void func_001DBD4C(void) {
}

extern "C" int mapGetPlace(GamMapObj *arg0)
{
    if (!g_gamMan.chkSysFlg2(0x40000)) {
        return arg0->m_placeNo;
    }
    return g_gamMan.m_diffPlace;
}

static inline bool chkGameFlag(unsigned int flags, unsigned int mask)
{
    return (flags & mask) != 0;
}

extern "C" int mapGetFloor(GamMapObj *arg0)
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
            ret = arg0->m_floorNo;
        }
    }
    if (arg0->m_floorNo == 4) {
        return 4;
    }
    return ret;
}

#include "unk/MagLifeWindowDebug.h"
static inline void pcPosOf(GamMan *g, float *dst) { vu0CopyVector(dst, g->m_pcPos); }
static inline void pcRotOf(GamMan *g, float *dst) { vu0CopyVector(dst, g->m_pcRot); }
extern "C" int mapGetMarkers(GamMapObj *arg0, int arg1, GamMapMarker *arg2)
{
    int ret = 0;
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));

    if (!g_gamMan.chkSysFlg2(0x40000)) {
        int s1 = gamGetPlaceNo(&g_gamMan);
        arg2->m_kind = 1;
        pcPosOf(&g_gamMan, v0);
        pcRotOf(&g_gamMan, v1);
        mapWorldToScreen(arg0, s1, v0, arg2->m_pos);
        arg2->m_yaw = v1[1];
        arg2++;
        arg2->m_kind = 2;
        bwnGetPos(v0);
        bwnGetRot(v1);
        mapWorldToScreen(arg0, s1, v0, arg2->m_pos);
        arg2->m_yaw = v1[1];
        ret = 2;
    }
    return ret;
}

extern "C" void func_001DBEF0(void) {
}

extern "C" void unqInit(GamUnqMan *arg0, GamTrgUnqHeader *arg1)
{
    arg0->m_raw = arg1;
    int *off = arg1->m_off;
    char *base = arg1->m_tables;
    int off0 = arg1->m_off[0];
    arg0->m_a0 = (GamUnqA0 *)base;
    arg0->m_a1 = (GamUnqA0 *)(base + (off[1] - off0));
    arg0->m_a2 = (GamUnqC0_90 *)(base + (off[2] - off0));
    arg0->m_a3 = (GamUnqE0 *)(base + (off[3] - off0));
    arg0->m_a4 = (GamUnqC0_B0 *)(base + (off[4] - off0));
    arg0->m_a5 = (GamUnq200 *)(base + (off[5] - off0));
    arg0->m_a6 = (GamUnqC0_B0 *)(base + (off[6] - off0));
    arg0->m_a7 = (GamUnqC0_B0 *)(base + (off[7] - off0));
    arg0->m_a8 = (GamUnqC0_B0 *)(base + (off[8] - off0));
    arg0->m_a9 = (GamUnqC0_B0 *)(base + (off[9] - off0));
}

extern const float g_mapScaleTable[26] ALIGNED(8) = {
38400,6400,3072,512,24,514,6400,6400,512,512,128,354,6400,6400,512,512,155,185,0,0,0,0,0,0,0,0};

extern "C" GamUnq200 *unqGetRecord(GamUnqMan *arg0, unsigned short arg1)
{
    int idx = arg1 & 0x1FF;
    switch (arg1 >> 9) {
    case 0:
        return (GamUnq200 *)&arg0->m_a0[idx];
    case 1:
        return (GamUnq200 *)&arg0->m_a1[idx];
    case 2:
        return (GamUnq200 *)&arg0->m_a2[idx];
    case 3:
        return (GamUnq200 *)&arg0->m_a3[idx];
    case 4:
        return (GamUnq200 *)&arg0->m_a4[idx];
    case 5:
        return (GamUnq200 *)&arg0->m_a5[idx];
    case 6:
        return (GamUnq200 *)&arg0->m_a6[idx];
    case 7:
        return (GamUnq200 *)&arg0->m_a7[idx];
    case 8:
        return (GamUnq200 *)&arg0->m_a8[idx];
    case 9:
        return (GamUnq200 *)&arg0->m_a9[idx];
    default:
        return 0;
    }
}

extern "C" void unqSetValue(GamUnqMan *arg0, unsigned short arg1, int arg2, void *arg3)
{
    int idx = arg1 & 0x1FF;

    switch (arg1 >> 9) {
    case 0: {
        GamUnqA0 *p = &arg0->m_a0[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        }
        break;
    }
    case 1: {
        GamUnqA0 *p = &arg0->m_a1[idx];
        switch (arg2) {
        case 0x1C:
            p->m_stat.m_maxLp = *(unsigned short *)arg3;
            return;
        case 0x10:
            p->m_common.m_smellUid1 = *(unsigned short *)arg3;
            return;
        case 0x11:
            p->m_common.m_smellUid2 = *(unsigned short *)arg3;
            return;
        case 0x12:
            p->m_common.m_smellUid3 = *(unsigned short *)arg3;
            return;
        }
        break;
    }
    case 2: {
        GamUnqC0_90 *p = &arg0->m_a2[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x4F:
            p->m_emyAttrs[0] = *(unsigned short *)arg3;
            return;
        case 0x50:
            p->m_emyAttrs[1] = *(unsigned short *)arg3;
            return;
        case 0x51:
            p->m_emyAttrs[2] = *(unsigned short *)arg3;
            return;
        case 0x52:
            p->m_emyAttrs[3] = *(unsigned short *)arg3;
            return;
        case 0x53:
            p->m_emyAttrs[4] = *(unsigned short *)arg3;
            return;
        case 0x54:
            p->m_emyAttrs[5] = *(unsigned short *)arg3;
            return;
        case 0x55:
            p->m_emyAttrs[6] = *(unsigned short *)arg3;
            return;
        case 0x56:
            p->m_emyAttrs[7] = *(unsigned short *)arg3;
            return;
        case 0x57:
            p->m_emyAttrs[8] = *(unsigned short *)arg3;
            return;
        case 0x58:
            p->m_emyAttrs[9] = *(unsigned short *)arg3;
            return;
        case 0x70:
            p->m_emyAttrs[10] = *(unsigned short *)arg3;
            return;
        case 0x71:
            p->m_emyAttrs[11] = *(unsigned short *)arg3;
            return;
        case 0x72:
            p->m_emyAttrs[12] = *(unsigned short *)arg3;
            return;
        }
        break;
    }
    case 3: {
        GamUnqE0 *p = &arg0->m_a3[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x75:
            p->m_unkD4[0] = *(unsigned short *)arg3;
            return;
        case 0x76:
            p->m_unkD4[1] = *(unsigned short *)arg3;
            return;
        }
        break;
    }
    case 4: {
        GamUnqC0_B0 *p = &arg0->m_a4[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x1D:
            p->m_sub80[0x12] = *(unsigned short *)arg3;
            return;
        case 0x1E:
            p->m_sub80[0x13] = *(unsigned short *)arg3;
            return;
        }
        break;
    }
    case 5: {
        GamUnq200 *p = &arg0->m_a5[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x1D:
            p->m_sub80[0x12] = *(unsigned short *)arg3;
            return;
        case 0x1E:
            p->m_sub80[0x13] = *(unsigned short *)arg3;
            return;
        case 0x31:
            p->m_unk1D8[0] = *(unsigned short *)arg3;
            return;
        case 0x42:
            p->m_boardId = *(int *)arg3;
            return;
        }
        break;
    }
    case 6: {
        GamUnqC0_B0 *p = &arg0->m_a6[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x1D:
            p->m_sub80[0x12] = *(unsigned short *)arg3;
            return;
        case 0x1E:
            p->m_sub80[0x13] = *(unsigned short *)arg3;
            return;
        }
        break;
    }
    case 7: {
        GamUnqC0_B0 *p = &arg0->m_a7[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x1D:
            p->m_sub80[0x12] = *(unsigned short *)arg3;
            return;
        case 0x1E:
            p->m_sub80[0x13] = *(unsigned short *)arg3;
            return;
        }
        break;
    }
    case 8: {
        GamUnqC0_B0 *p = &arg0->m_a8[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x1D:
            p->m_sub80[0x12] = *(unsigned short *)arg3;
            return;
        case 0x1E:
            p->m_sub80[0x13] = *(unsigned short *)arg3;
            return;
        case 0x39:
            p->m_itemAttrs[0] = *(unsigned short *)arg3;
            return;
        }
        break;
    }
    case 9: {
        GamUnqC0_B0 *p = &arg0->m_a9[idx];
        switch (arg2) {
        case 0x10:
            *(unsigned short *)arg3 = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)arg3 = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)arg3 = p->m_common.m_smellUid3;
            return;
        case 0x1D:
            *(unsigned short *)arg3 = p->m_sub80[0x12];
            return;
        case 0x1E:
            *(unsigned short *)arg3 = p->m_sub80[0x13];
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
        GamUnqA0 *p = &theMan->m_a0[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = p->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = p->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = p->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)p->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        }
        break;
    }
    case 1: {
        GamUnqA0 *p = &theMan->m_a1[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = p->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = p->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = p->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)p->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        }
        break;
    }
    case 2: {
        GamUnqC0_90 *p = &theMan->m_a2[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = p->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = p->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = p->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)p->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        case 0x4F:
            *(unsigned short *)theValue = p->m_emyAttrs[0];
            return;
        case 0x50:
            *(unsigned short *)theValue = p->m_emyAttrs[1];
            return;
        case 0x51:
            *(unsigned short *)theValue = p->m_emyAttrs[2];
            return;
        case 0x52:
            *(unsigned short *)theValue = p->m_emyAttrs[3];
            return;
        case 0x53:
            *(unsigned short *)theValue = p->m_emyAttrs[4];
            return;
        case 0x54:
            *(unsigned short *)theValue = p->m_emyAttrs[5];
            return;
        case 0x55:
            *(unsigned short *)theValue = p->m_emyAttrs[6];
            return;
        case 0x56:
            *(unsigned short *)theValue = p->m_emyAttrs[7];
            return;
        case 0x57:
            *(unsigned short *)theValue = p->m_emyAttrs[8];
            return;
        case 0x58:
            *(unsigned short *)theValue = p->m_emyAttrs[9];
            return;
        case 0x70:
            *(unsigned short *)theValue = p->m_emyAttrs[10];
            return;
        case 0x71:
            *(unsigned short *)theValue = p->m_emyAttrs[11];
            return;
        case 0x72:
            *(unsigned short *)theValue = p->m_emyAttrs[12];
            return;
        }
        break;
    }
    case 3: {
        GamUnqE0 *p = &theMan->m_a3[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x1C:
            *(unsigned short *)theValue = p->m_stat.m_maxLp;
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_stat.m_st;
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_stat.m_def;
            return;
        case 0x1F:
            *(unsigned short *)theValue = p->m_stat.m_avoid;
            return;
        case 0x20:
            *(unsigned short *)theValue = p->m_stat.m_agi;
            return;
        case 0x21:
            *(float *)theValue = (float)p->m_stat.m_neckRotRange * 3.14159265358979323846 / 180.0;
            return;
        case 0x73:
            do { strncpy((char *)theValue, p->m_unkB4, 0x20); } while (0);
            return;
        case 0x74:
            do { strncpy((char *)theValue, p->m_unk94, 0x20); } while (0);
            return;
        case 0x75:
            *(unsigned short *)theValue = p->m_unkD4[0];
            return;
        case 0x76:
            *(unsigned short *)theValue = p->m_unkD4[1];
            return;
        }
        break;
    }
    case 4: {
        GamUnqC0_B0 *p = &theMan->m_a4[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = p->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&p->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_sub80[19];
            return;
        }
        break;
    }
    case 5: {
        if (theMan->m_a5 == 0) return;
        GamUnq200 *p = &theMan->m_a5[idx];
        if (p == 0) return;
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x13:
            *(float *)theValue = p->m_common.m_smellRange;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = p->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&p->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_sub80[19];
            return;
        case 0x22:
            *(unsigned short *)theValue = p->m_itemAttrs[0];
            return;
        case 0x23:
            *(unsigned short *)theValue = p->m_itemAttrs[1];
            return;
        case 0x24:
            *(unsigned short *)theValue = p->m_itemAttrs[2];
            return;
        case 0x25:
            *(const char **)theValue = p->m_text;
            return;
        case 0x2F:
            *(unsigned short *)theValue = p->m_unk1BA;
            return;
        case 0x26:
            *(unsigned short *)theValue = p->m_unk1BC;
            return;
        case 0x27:
            *(unsigned short *)theValue = p->m_attackType;
            return;
        case 0x28:
            *(unsigned short *)theValue = p->m_atkAttr;
            return;
        case 0x29:
            *(unsigned short *)theValue = p->m_unk1C2;
            return;
        case 0x2A:
            *(int *)theValue = p->m_atkBonus;
            return;
        case 0x2B:
            *(float *)theValue = p->m_atkMul;
            return;
        case 0x2C:
            *(unsigned short *)theValue = p->m_unk1CC;
            return;
        case 0x2D:
            *(unsigned short *)theValue = p->m_healPct;
            return;
        case 0x2E:
            *(unsigned short *)theValue = p->m_unk1D0;
            return;
        case 0x30:
            *(float *)theValue = p->m_atkRange;
            return;
        case 0x31:
            *(unsigned short *)theValue = p->m_unk1D8[0];
            return;
        case 0x42:
            *(int *)theValue = p->m_boardId;
            return;
        }
        break;
    }
    case 6: {
        GamUnqC0_B0 *p = &theMan->m_a6[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = p->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&p->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_sub80[19];
            return;
        }
        break;
    }
    case 7: {
        GamUnqC0_B0 *p = &theMan->m_a7[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            do { strncpy((char *)theValue, p->m_common.m_nameEng, 0x20); } while (0);
            return;
        case 0xC:
            do { strncpy((char *)theValue, p->m_common.m_nameJpn, 0x20); } while (0);
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = p->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&p->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_sub80[19];
            return;
        }
        break;
    }
    case 8: {
        GamUnqC0_B0 *p = &theMan->m_a8[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            do { strncpy((char *)theValue, p->m_common.m_nameEng, 0x20); } while (0);
            return;
        case 0xC:
            do { strncpy((char *)theValue, p->m_common.m_nameJpn, 0x20); } while (0);
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = p->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&p->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_sub80[19];
            return;
        case 0x39:
            *(unsigned short *)theValue = p->m_itemAttrs[0];
            return;
        }
        break;
    }
    case 9: {
        GamUnqC0_B0 *p = &theMan->m_a9[idx];
        switch (theKind) {
        case 0x2:
            *(unsigned short *)theValue = p->m_common.m_unk40;
            return;
        case 0xB:
            *(const char **)theValue = p->m_common.m_nameEng;
            return;
        case 0xC:
            *(const char **)theValue = p->m_common.m_nameJpn;
            return;
        case 0xD:
            *(unsigned short *)theValue = p->m_common.m_iconNo;
            return;
        case 0xE:
            *(unsigned short *)theValue = p->m_common.m_chrIdHigh;
            return;
        case 0xF:
            *(unsigned short *)theValue = p->m_common.m_chrIdLow;
            return;
        case 0x10:
            *(unsigned short *)theValue = p->m_common.m_smellUid1;
            return;
        case 0x11:
            *(unsigned short *)theValue = p->m_common.m_smellUid2;
            return;
        case 0x12:
            *(unsigned short *)theValue = p->m_common.m_smellUid3;
            return;
        case 0x15:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetPos);
            return;
        case 0x16:
            vu0CopyVector((float *)theValue, p->m_common.m_menuOffsetRot);
            return;
        case 0x17:
            do { strncpy((char *)theValue, p->m_common.m_nodeName, 8); } while (0);
            return;
        case 0x19:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[0], 8); } while (0);
            return;
        case 0x1A:
            do { strncpy((char *)theValue, (const char *)&p->m_sub80[4], 8); } while (0);
            return;
        case 0x1B:
            *(unsigned short *)theValue = p->m_sub80[16];
            return;
        case 0x1C:
            vu0CopyVector((float *)theValue, (const float *)&p->m_sub80[8]);
            return;
        case 0x1D:
            *(unsigned short *)theValue = p->m_sub80[18];
            return;
        case 0x1E:
            *(unsigned short *)theValue = p->m_sub80[19];
            return;
        case 0x3B:
            *(unsigned short *)theValue = p->m_itemAttrs[0];
            return;
        }
        break;
    }
    }
}









extern "C" void unqSetFlag(GamUnqMan *arg0, unsigned short arg1, unsigned int arg2)
{
    int idx = arg1 & 0x1FF;

    switch (arg1 >> 9) {
    case 0: { GamUnqA0 *p = arg0->m_a0; p += idx; p->m_flg |= arg2; return; }
    case 1: { GamUnqA0 *p = arg0->m_a1; p += idx; p->m_flg |= arg2; return; }
    case 2: { GamUnqC0_90 *p = arg0->m_a2; p += idx; p->m_flg |= arg2; return; }
    case 3: { GamUnqE0 *p = arg0->m_a3; p += idx; p->m_flg |= arg2; return; }
    case 4: { GamUnqC0_B0 *p = arg0->m_a4; p += idx; p->m_flg |= arg2; return; }
    case 5: { GamUnq200 *p = arg0->m_a5; p += idx; p->m_flg |= arg2; return; }
    case 6: { GamUnqC0_B0 *p = arg0->m_a6; p += idx; p->m_flg |= arg2; return; }
    case 7: { GamUnqC0_B0 *p = arg0->m_a7; p += idx; p->m_flg |= arg2; return; }
    case 8: { GamUnqC0_B0 *p = arg0->m_a8; p += idx; p->m_flg |= arg2; return; }
    case 9: { GamUnqC0_B0 *p = arg0->m_a9; p += idx; p->m_flg |= arg2; return; }
    }
}

extern "C" void unqClearFlag(GamUnqMan *arg0, unsigned short arg1, unsigned int arg2)
{
    int idx = arg1 & 0x1FF;

    switch (arg1 >> 9) {
    case 0: { GamUnqA0 *p = arg0->m_a0; p += idx; p->m_flg &= ~arg2; return; }
    case 1: { GamUnqA0 *p = arg0->m_a1; p += idx; p->m_flg &= ~arg2; return; }
    case 2: { GamUnqC0_90 *p = arg0->m_a2; p += idx; p->m_flg &= ~arg2; return; }
    case 3: { GamUnqE0 *p = arg0->m_a3; p += idx; p->m_flg &= ~arg2; return; }
    case 4: { GamUnqC0_B0 *p = arg0->m_a4; p += idx; p->m_flg &= ~arg2; return; }
    case 5: { GamUnq200 *p = arg0->m_a5; p += idx; p->m_flg &= ~arg2; return; }
    case 6: { GamUnqC0_B0 *p = arg0->m_a6; p += idx; p->m_flg &= ~arg2; return; }
    case 7: { GamUnqC0_B0 *p = arg0->m_a7; p += idx; p->m_flg &= ~arg2; return; }
    case 8: { GamUnqC0_B0 *p = arg0->m_a8; p += idx; p->m_flg &= ~arg2; return; }
    case 9: { GamUnqC0_B0 *p = arg0->m_a9; p += idx; p->m_flg &= ~arg2; return; }
    }
}

extern "C" unsigned int unqGetFlags(GamUnqMan *arg0, unsigned short arg1)
{
    int idx = arg1 & 0x1FF;

    switch (arg1 >> 9) {
    case 0: { GamUnqA0 *p = arg0->m_a0; p += idx; return p->m_flg; }
    case 1: { GamUnqA0 *p = arg0->m_a1; p += idx; return p->m_flg; }
    case 2: { GamUnqC0_90 *p = arg0->m_a2; p += idx; return p->m_flg; }
    case 3: { GamUnqE0 *p = arg0->m_a3; p += idx; return p->m_flg; }
    case 4: { GamUnqC0_B0 *p = arg0->m_a4; p += idx; return p->m_flg; }
    case 5: { GamUnq200 *p = arg0->m_a5; p += idx; return p->m_flg; }
    case 6: { GamUnqC0_B0 *p = arg0->m_a6; p += idx; return p->m_flg; }
    case 7: { GamUnqC0_B0 *p = arg0->m_a7; p += idx; return p->m_flg; }
    case 8: { GamUnqC0_B0 *p = arg0->m_a8; p += idx; return p->m_flg; }
    case 9: { GamUnqC0_B0 *p = arg0->m_a9; p += idx; return p->m_flg; }
    }
    return 0;
}

extern "C" int unqCheckFlag(GamUnqMan *arg0, unsigned short arg1, unsigned int arg2)
{
    int idx = arg1 & 0x1FF;

    switch (arg1 >> 9) {
    case 0: { GamUnqA0 *p = arg0->m_a0; p += idx; return (p->m_flg & arg2) != 0; }
    case 1: { GamUnqA0 *p = arg0->m_a1; p += idx; return (p->m_flg & arg2) != 0; }
    case 2: { GamUnqC0_90 *p = arg0->m_a2; p += idx; return (p->m_flg & arg2) != 0; }
    case 3: { GamUnqE0 *p = arg0->m_a3; p += idx; return (p->m_flg & arg2) != 0; }
    case 4: { GamUnqC0_B0 *p = arg0->m_a4; p += idx; return (p->m_flg & arg2) != 0; }
    case 5: { GamUnq200 *p = arg0->m_a5; p += idx; return (p->m_flg & arg2) != 0; }
    case 6: { GamUnqC0_B0 *p = arg0->m_a6; p += idx; return (p->m_flg & arg2) != 0; }
    case 7: { GamUnqC0_B0 *p = arg0->m_a7; p += idx; return (p->m_flg & arg2) != 0; }
    case 8: { GamUnqC0_B0 *p = arg0->m_a8; p += idx; return (p->m_flg & arg2) != 0; }
    case 9: { GamUnqC0_B0 *p = arg0->m_a9; p += idx; return (p->m_flg & arg2) != 0; }
    }
    return 0;
}

extern "C" void unqSetFlag94(GamUnqMan *arg0, unsigned short arg1, int arg2, int arg3)
{
    unsigned int hi = arg1 >> 9;
    unsigned int idx = arg1 & 0x1FF;
    if (hi == 2) {
        GamUnqC0_90 *p = arg0->m_a2;
        p += idx;
        p->m_flg94 |= arg3;
    }
}

extern "C" void unqClearFlag94(GamUnqMan *arg0, unsigned short arg1, int arg2, int arg3)
{
    unsigned int hi = arg1 >> 9;
    unsigned int idx = arg1 & 0x1FF;
    if (hi == 2) {
        GamUnqC0_90 *p = arg0->m_a2;
        p += idx;
        p->m_flg94 &= ~arg3;
    }
}

extern "C" int unqCheckFlag94(GamUnqMan *arg0, unsigned short arg1, int arg2, int arg3)
{
    unsigned int hi;
    unsigned int idx;

    hi = arg1 >> 9;
    idx = arg1 & 0x1FF;
    if (hi == 2) {
        GamUnqC0_90 *p = arg0->m_a2 + idx;
        return (p->m_flg94 & arg3) != 0;
    }
    return 0;
}

extern "C" void func_001DD1D8(void) {
}

extern "C" void func_001DD1E0(void) {
}

extern "C" void trgManInit(GamTrgMan *arg0)
{
    arg0->m_list0.init();
    arg0->m_list1.init();
    arg0->m_list2.init();
    arg0->m_prevTrgNode = 0;
}

extern "C" void trgManDtor(GamTrgMan *arg0, int arg1)
{
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void trgInit(GamTrgMan *arg0)
{
    GamDynPool<GamTrgFtb> *p = new GamDynPool<GamTrgFtb>(64);
    arg0->m_ftbPool = p;
    if (p->size() != 0) {
        p->clear();
    }
}

// Keep the allocation source string on the boundary after the ten-entry switch table.
extern const char trgSourceFile[] ALIGNED(16) = "game/gamtrg.cpp";

extern "C" GamTrgCopy64 *trgCopy(GamTrgMan *arg0, const GamTrgCopy64 *arg1)
{
    GamTrgCopy64 *p = (GamTrgCopy64 *)g_bedMemory.alloc(0xB0, trgSourceFile, 0x62, 0, 1);
    *p = *arg1;
    return p;
}

extern "C" void trgRegister(GamTrgMan *arg0, GamTrgElem *arg1, int arg2, int arg3)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    if (arg1->m_flg70 != 0) {
        arg1->m_flg |= 0x400000;
    }
    if (arg2 != 0) {
        arg1->m_id = gamMakeOid(&g_gamMan, 0, 0xD, arg3);
    }
    it = arg0->m_list0.begin();
    last = arg0->m_list0.end();
    while (it != last) {
        if ((*it).m_id == arg1->m_id) {
            return;
        }
        ++it;
    }
    arg0->m_list0.push_back(*arg1);
    if (arg1->m_flg & 0x01000000) {
        trgActivate(arg0, *arg1);
    }
}

extern "C" void trgDropRegistered(GamTrgMan *arg0, int arg1)
{
    // Frees the triggers of the first list, then the ftb entries, by kind
    // (the top two bits of m_id / m_key): 2 keeps kind 1, 3 frees only
    // kind 3, anything else frees all. trgDropActive does the same to the
    // second list.
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    it = arg0->m_list0.begin();
    last = arg0->m_list0.end();
    while (it != last) {
        switch (arg1) {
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
        it = arg0->m_list0.erase(it);
    }
    GamList<GamTrgFtb>::iterator ftb;
    GamList<GamTrgFtb>::iterator ftbLast;
    ftb = arg0->m_ftbPool->begin();
    ftbLast = arg0->m_ftbPool->end();
    while (ftb != ftbLast) {
        switch (arg1) {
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
        ftb = arg0->m_ftbPool->erase(ftb);
    }
}

extern "C" void trgDropAll(GamTrgMan *arg0)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    it = arg0->m_list0.begin();
    last = arg0->m_list0.end();
    if (arg0->m_list1.size() != 0) {
        arg0->m_list1.clear();
    }
    if (!arg0->m_ftbPool->empty()) {
        arg0->m_ftbPool->clear();
    }
    while (it != last) {
        it = arg0->m_list0.erase(it);
    }
}

#include "ror.h"
extern "C" void trgStopAll(GamTrgMan *arg0)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    if (arg0->m_list1.size() != 0) {
        it = arg0->m_list1.begin();
        last = arg0->m_list1.end();
        while (it != last) {
            it = arg0->m_list1.erase(it);
        }
    }
    trgClearTouched(arg0);
}

extern "C" void trgClearTouched(GamTrgMan *arg0)
{
    arg0->m_touchedCount = 0;
}

extern "C" void trgDropActive(GamTrgMan *arg0, int arg1)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    if (arg0->m_list1.size() != 0) {
        it = arg0->m_list1.begin();
        last = arg0->m_list1.end();
        while (it != last) {
            switch (arg1) {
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
            it = arg0->m_list1.erase(it);
        }
    }
    trgClearTouched(arg0);
}

extern "C" int trgFindDropped(GamTrgMan *arg0, float *arg1, unsigned short arg2)
{
    GamDynPool<ObjStat *> list(8);
    gamListFchrNear(&g_gamMan, (GamVec3 *)arg1, &list, 5, 0x8000, 0x04000001, 50.0f);
    if (list.size() != 0) {
        GamDynPool<ObjStat *>::iterator last = list.end();
        int count = 0;
        GamDynPool<ObjStat *>::iterator it = list.begin();
        while (it != last) {
            unsigned short uid = (*it)->m_uid;
            if (uid != 0xFFFF) {
                if (uid == arg2) {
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
static inline bool isSameIt(const T &a, const T &b)
{
    return a.m_node == b.m_node;
}

static inline void stepPrevTrg(int &nodeRef)
{
    nodeRef = (int)((GamList<GamTrgElem>::Node *)nodeRef)->m_prev;
}

extern "C" void trgActivate(GamTrgMan *arg0, GamTrgElem arg1)
{
    if (arg1.m_flg & 4) {
        arg1.m_nextTime = D_007A3DD8 + arg1.m_interval;
    }
    if (arg1.m_flg & 0x82C00) {
        if (gamExists(&g_gamMan, arg1.m_actorOid) == 0) {
            return;
        }
        arg1.m_chr1 = gamGetChrID(&g_gamMan, arg1.m_actorOid);
        arg1.m_chr2 = gamGetChrID(&g_gamMan, arg1.m_oid2);
    }
    if (arg1.m_flg & 0x5000) {
        if (gamExists(&g_gamMan, arg1.m_actorOid) == 0) {
            arg1.m_chr1 = -1;
        } else {
            arg1.m_chr1 = gamGetChrID(&g_gamMan, arg1.m_actorOid);
        }
    }
    if (arg1.m_flg & 0x80002) {
        arg1.m_flg |= 0x800000;
    }
    if (arg1.m_flg & 0x20) {
        GamList<GamTrgFtb>::iterator it;
        GamList<GamTrgFtb>::iterator last;
        it = arg0->m_ftbPool->begin();
        last = arg0->m_ftbPool->end();
        while (it != last) {
            if ((*it).m_data.m_key == arg1.m_ftbKey) {
                break;
            }
            ++it;
        }
        if (isSameIt(it, last)) {
            arg1.m_ftb = 0;
        } else {
            arg1.m_ftb = &(*it);
        }
    }
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    unsigned short pri = arg1.m_prio;
    it = arg0->m_list1.begin();
    last = arg0->m_list1.end();
    while (it != last) {
        if (pri < (unsigned short)(*it).m_prio) {
            break;
        }
        ++it;
    }
    if (isSameIt(it, last)) {
        arg0->m_list1.push_back(arg1);
    } else {
        arg0->m_list1.insert(it, arg1);
    }
    arg0->m_prevTrgNode = (int)arg0->m_list1.end().m_node;
    stepPrevTrg(arg0->m_prevTrgNode);
}

extern "C" void trgRestart(GamTrgMan *arg0)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    trgStopAll(arg0);
    if (arg0->m_list0.size() != 0) {
        it = arg0->m_list0.begin();
        last = arg0->m_list0.end();
        while (it != last) {
            if ((*it).m_flg & 0x01000000) {
                trgActivate(arg0, *it);
            }
            ++it;
        }
    }
}

extern "C" void trgDeactivate(GamTrgMan *arg0, int arg1)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    it = arg0->m_list1.begin();
    last = arg0->m_list1.end();
    while (it != last) {
        if ((*it).m_id == arg1) {
            arg0->m_list1.erase(it);
            break;
        }
        ++it;
    }
}

extern "C" void trgAddFlag(GamTrgMan *arg0, int arg1, unsigned int arg2)
{
    GamList<GamTrgFtb>::iterator it;
    GamList<GamTrgFtb>::iterator last;
    GamTrgFtb elem;

    if (arg2 & 0x80000000) {
        arg2 |= 0x80000000;
    }
    it = arg0->m_ftbPool->begin();
    last = arg0->m_ftbPool->end();
    while (it != last) {
        if ((*it).m_data.m_key == arg1) {
            int i = 1;
            do {
                if ((*it).m_data.m_flags.m_vals[i] == (int)arg2) {
                    return;
                }
                if ((*it).m_data.m_flags.m_vals[i] == 0) {
                    (*it).m_data.m_flags.m_vals[i] = (int)arg2;
                    return;
                }
            } while (i++ < 8);
        }
        ++it;
    }
    memset(&elem.m_data, 0, sizeof(elem.m_data));
    elem.m_data.m_key = arg1;
    elem.m_data.m_flags.m_vals[0] = (int)arg2;
    arg0->m_ftbPool->push_back(elem);
}

extern "C" bool trgIsInPolygon(GamTrgMan *arg0, const float *arg1, const GamTrgVec2 *const *arg2)
{
    int count = 0;
    while (arg2[1] != 0) {
        const GamTrgVec2 *p0 = arg2[0];
        const GamTrgVec2 *p1 = arg2[1];
        GamTrgVec2 v0, v1, v2;
        if (p0->y == p1->y && p0->y == arg1[2]) {
            if (p0->x < p1->x && p0->x < arg1[0]) {
                count++;
            } else if (p1->x < p0->x && p1->x < arg1[0]) {
                count++;
            }
        } else if (p0->y < p1->y && p0->y <= arg1[2] && arg1[2] < p1->y) {
            v0.x = p1->x - p0->x;
            v0.y = p1->y - p0->y;
            v1.x = arg1[0] - p0->x;
            v1.y = arg1[2] - p0->y;
            if ((v0.x * v1.y - v0.y * v1.x) > 0.0f) {
                count++;
            }
        } else if (p1->y < p0->y && p1->y < arg1[2] && arg1[2] <= p0->y) {
            v0.x = p0->x - p1->x;
            v0.y = p0->y - p1->y;
            v2.x = arg1[0] - p1->x;
            v2.y = arg1[2] - p1->y;
            if ((v0.x * v2.y - v0.y * v2.x) > 0.0f) {
                count++;
            }
        }
        arg2++;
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

extern "C" void trgCallAtPc(GamTrgMan *arg0)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    float pos[4];
    int oid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;

    gamGetPos(&g_gamMan, oid, pos);
    if (arg0->m_list1.size() != 0) {
        it = arg0->m_list1.begin();
        last = arg0->m_list1.end();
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

extern "C" void trgMarkAtPc(GamTrgMan *arg0)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    float pos[4];
    int oid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;
    gamGetPos(&g_gamMan, oid, pos);
    if (arg0->m_list1.size() != 0) {
        it = arg0->m_list1.begin();
        last = arg0->m_list1.end();
        while (it != last) {
            if (((*it).m_flg & 1) && ((*it).m_flg70 & 2) &&
                (*it).m_minX <= pos[0] && pos[0] <= (*it).m_maxX &&
                (*it).m_minZ <= pos[2] && pos[2] <= (*it).m_maxZ &&
                (*it).m_scrId != 0 && (*it).m_scrFunc != 0) {
                trgFlagOp(arg0, 2, (*it).m_id, 0x10000000);
                return;
            }
            ++it;
        }
    }
}

#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" int trgCheckButton(GamTrgMan *arg0, GamList<GamTrgElem>::iterator arg1, unsigned int *arg2)
{
    if (!g_gamMan.chkSysFlg(4)) {
        return 0;
    }
    MagSystem *ms = &g_magSystem;
    int mode = ms->getPcState();
    if (mode < 5 || mode > 7) {
        return 0;
    }
    if (taskIsAlive(&g_gamTaskMan, g_gamMan.m_itemUseTaskID) != 0) {
        return 0;
    }
    BedPad *pad = ms->m_pad_ref[0].m_pad;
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
    *arg2 |= 0x10;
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

extern "C" void trgStep(GamTrgMan *arg0, float *arg1, float *arg2)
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

    if (arg0->m_list2.size() != 0) {
        arg0->m_list2.clear();
    }
    if (arg0->m_list1.size() != 0) {
        it = arg0->m_list1.begin();
        last = arg0->m_list1.end();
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
                if ((*it).m_minX <= arg1[0] && arg1[0] <= (*it).m_maxX &&
                    (*it).m_minZ <= arg1[2] && arg1[2] <= (*it).m_maxZ) {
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
                if ((*it).m_minX <= arg1[0] && arg1[0] <= (*it).m_maxX &&
                    (*it).m_minZ <= arg1[2] && arg1[2] <= (*it).m_maxZ &&
                    (*it).m_y - 200.0f <= arg1[1] && arg1[1] <= (*it).m_y + 200.0f) {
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
                getActorPos(D_006FBD80.getActor((*it).m_chr1), pos1);
                float range = (*it).m_range;
                dx = (arg1[0] < pos1[0]) ? pos1[0] - arg1[0] : arg1[0] - pos1[0];
                dy = pos1[1] - arg1[1];
                if (dy < 0.0f ? dy <= -150.0f : dy >= 150.0f) {
                    continue;
                }
                if (!(dx <= range)) {
                    continue;
                }
                dz = (pos1[2] > arg1[2]) ? pos1[2] - arg1[2] : arg1[2] - pos1[2];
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
                getActorPos(D_006FBD80.getActor((*it).m_chr1), pos1);
                getActorPos(D_006FBD80.getActor((*it).m_chr2), pos2);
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
                getActorPos(D_006FBD80.getActor((*it).m_chr1), pos1);
                getActorPos(D_006FBD80.getActor((*it).m_chr2), pos2);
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
                if (!(normAngle(ang - arg2[1]) < 0.0f ? -normAngle(ang - arg2[1]) < range : normAngle(ang - arg2[1]) < range)) {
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
                getActorPos(D_006FBD80.getActor((*it).m_chr1), pos1);
                getActorPos(D_006FBD80.getActor((*it).m_chr2), pos2);
                float ang = vecToYaw(pos2[0] - pos1[0], pos2[2] - pos1[2]);
                float range = (*it).m_rotRange;
                if (!(normAngle(ang - arg2[1]) < 0.0f ? -normAngle(ang - arg2[1]) < range : normAngle(ang - arg2[1]) < range)) {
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
                getActorPos(D_006FBD80.getActor((*it).m_chr1), pos1);
                float ang = vecToYaw(pos1[0] - arg1[0], pos1[2] - arg1[2]);
                float range = (*it).m_rotRange;
                if (!(normAngle(ang - arg2[1]) < 0.0f ? -normAngle(ang - arg2[1]) < range : normAngle(ang - arg2[1]) < range)) {
                    continue;
                }
                g_trgHitAngle = ang;
                result |= 0x4000;
            }
            if (flg & 0x10) {
                trgCheckButton(arg0, it, &result);
            }
            if (flg & 4) {
                if (D_007A3DD8 < (*it).m_nextTime) {
                    continue;
                }
                (*it).m_nextTime = (*it).m_interval + D_007A3DD8;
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
                    int n = list->m_vals[i];
                    if (n < 0) {
                        list = &ftb->m_data.m_flags;
                        if (scrFlags(&g_scrMan)[(n & 0xFFFF) >> 5] & (1 << (n & 0x1F))) {
                            break;
                        }
                    } else {
                        list = &ftb->m_data.m_flags;
                        if (!(scrFlags(&g_scrMan)[(unsigned int)n >> 5] & (1 << (n & 0x1F)))) {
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
                int hi, lo, v;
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
                    v = (int)scrVars(&g_scrMan)[(*it).m_scrVar];
                    if (v < lo || hi < v) {
                        continue;
                    }
                    break;
                }
                case 7: {
                    lo = (*it).m_scrRange[0];
                    hi = (*it).m_scrRange[1];
                    v = (int)scrVars(&g_scrMan)[(*it).m_scrVar];
                    if (v >= lo && hi >= v) {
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
                int oid = trgFindDropped(arg0, arg1, (*it).m_uid);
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
                if (!trgIsInPolygon(arg0, arg1, quad)) {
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
                    if (!((*it).m_y - 200.0f <= arg1[1] && arg1[1] <= (*it).m_y + 200.0f)) {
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
                arg0->m_list1.erase(it);
                (*it).m_flg &= ~0x1000000;
            }
            if ((flg & 0x4000000) && g_gamMan.chkSysFlg(0x10000)) {
                continue;
            }
            if (flg & 1) {
                int rot = *(int *)&g_trgHitAngle;
                g_gamSysWork->m_unk20 = rot;
            }
            arg0->m_prevTrgNode = (int)it.m_node;
            arg0->m_list2.push_back(*it);
        }
    }

#ifdef ROR_ENHANCE
    if (ror_enhance_looking()) return;
#endif
    if (arg0->m_list2.size() != 0) {
        act = arg0->m_list2.begin();
        actLast = arg0->m_list2.end();
        int done = 0;
        for (; act != actLast && !done; ++act) {
            if (((*act).m_flg & 0x4000000) && count >= 2 && arg0->m_touchedCount != 0) {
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
                trgFlagOp(arg0, 2, (*act).m_id, 0x10000000);
            }
            if ((*act).m_flg & 0x80002) {
                trgFlagOp(arg0, 2, (*act).m_id, 0x800000);
            }
            if (!((*act).m_flg & bit27)) {
                trgFlagOp(arg0, 2, (*act).m_id, 0x20000000);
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
            arg0->m_touchedCount = count;
        }
    }
#ifdef ROR_ENHANCE
    ror_enhance_touch_again(arg0, arg1, arg2);
    ror_enhance_look(arg0, arg1, arg2);
#endif
}
