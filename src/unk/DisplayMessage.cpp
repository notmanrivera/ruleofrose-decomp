#include "include_asm.h"
#include "unk/DisplayMessage.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"
// Translated mechanically from m2c drafts: only what matches byte for byte.

int g_pushedOidCount = 0;
int g_pushedOids[32] = { 0 };
// Trailing 4-byte zero word at 0x002D8FF0 in DisplayMessage's .data chunk (before task/tsk_bg_load at 0x002D8FF4).
int D_002D8FF0 = 0;

extern "C" void func_001F59AC(void) {
}

static inline void *init_mtn1(void *taskMem, int idx, int mtnNo, int loopCnt, int blendFrames, int oid, float mtnSpeed, float yaw)
{
    mtnMoveInit(taskMem, idx, mtnNo, loopCnt, blendFrames, oid, mtnSpeed, yaw);
    return taskMem;
}
extern "C" void *objPlayMotionTurned(int oid, int mtnNo, int loopCnt, int blendFrames, const char *mtnName, float fparg0, float fparg1)
{
    void *taskMem;
    if (((oid >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)oid);
        int *taskSlot = &obj->m_mtnTaskID;
        int idx = obj->m_chrID;
        if (mtnName != 0) {
            mtnNo = g_magSystem.m_scene.m_actor[idx].getMotionNoByFullName(mtnName);
        }
        if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
            if (fparg1 >= 32769.0f) {
                fparg1 = g_magSystem.m_scene.m_actor[idx].getCurRotY();
                float rot[4];
                rot[0] = 0.0f;
                rot[1] = fparg1;
                rot[2] = 0.0f;
                rot[3] = 0.0f;
                g_magSystem.setActorRot(idx, rot);
            }
            taskKill(&g_gamTaskMan, *taskSlot);
            *taskSlot = -1;
        }
        obj->m_lastMtn = mtnNo;
        taskMem = init_mtn1(::operator new(0xC0), idx, mtnNo, loopCnt, blendFrames, oid, fparg0, fparg1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)taskMem, 0, taskSlot, 0x11);
        return taskMem;
    }
    taskMem = init_mtn1(::operator new(0xC0), -1, mtnNo, loopCnt, blendFrames, oid, fparg0, 32769.0f);
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)taskMem, 0, 0, 1);
    return taskMem;
}

static inline void *init_mtn2(void *taskMem, int idx, int mtnNo, int loopCnt, int blendFrames, unsigned int oid, float mtnSpeed)
{
    mtnMove2Init(taskMem, idx, mtnNo, loopCnt, blendFrames, oid, mtnSpeed);
    return taskMem;
}
// Callers pass a yaw as a seventh argument, as for objPlayMotionTurned; this
// variant starts the move task (size 0x100) and never reads it.
extern "C" void *objPlayMotion(int oid, int mtnNo, int loopCnt, int blendFrames, const char *mtnName, float fparg0, float fparg1)
{
    void *taskMem;
    if (((oid >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)oid);
        int *taskSlot = &obj->m_mtnTaskID;
        int idx = obj->m_chrID;
        if (mtnName != 0) {
            mtnNo = g_magSystem.m_scene.m_actor[idx].getMotionNoByFullName(mtnName);
        }
        if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
            taskKill(&g_gamTaskMan, *taskSlot);
            *taskSlot = -1;
        }
        obj->m_lastMtn = mtnNo;
        taskMem = init_mtn2(::operator new(0x100), idx, mtnNo, loopCnt, blendFrames, (unsigned int)oid, fparg0);
        register GamTaskMan *taskMan PS2_REG("$4") = &g_gamTaskMan;
        taskAdd(taskMan, 1, -1, 1, 0, (CmnITask *)taskMem, 0, taskSlot, 0x11);
        return taskMem;
    }
    taskMem = init_mtn2(::operator new(0x100), -1, mtnNo, loopCnt, blendFrames, (unsigned int)oid, fparg0);
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)taskMem, 0, 0, 1);
    return taskMem;
}

extern "C" int objPlayMotionByName(int oid, const char *mtnName, int loopCnt, int blendFrames, float fparg0, float fparg1)
{
    int chrId;
    int mtnNo;

    chrId = gamGetChrID(&g_gamMan, (unsigned int)oid);
    if (chrId != -1) {
        mtnNo = g_magSystem.m_scene.m_actor[chrId].getMotionIDByName(mtnName);
        objPlayMotionMove(oid, (mtnNo >= 0) ? mtnNo : 0, loopCnt, blendFrames, fparg0, fparg1);
    }
    return 0;
}

extern "C" void *objPlayMotionMove(int oid, int mtnNo, int loopCnt, int blendFrames, float fparg0, float fparg1)
{
    int chrId = gamGetChrID(&g_gamMan, (unsigned int)oid);
    if (((oid >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)oid);
        int *taskSlot = &obj->m_mtnTaskID;
        if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
            if (fparg1 >= 32769.0f) {
                fparg1 = g_magSystem.m_scene.m_actor[chrId].getCurRotY();
                float rot[4];
                memset(rot, 0, sizeof(rot));
                rot[1] = fparg1;
                g_magSystem.setActorRot(chrId, rot);
            }
            taskKill(&g_gamTaskMan, *taskSlot);
            *taskSlot = -1;
        }
        obj->m_lastMtn = mtnNo;
        void *taskMem = ::operator new(0xC0);
        mtnMoveInit(taskMem, chrId, mtnNo, loopCnt, blendFrames, oid, fparg0, fparg1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)taskMem, 0, taskSlot, 0x11);
        return taskMem;
    }
    int off = offsetof(MagSystem, m_scene);
    sceneChangeMotion((MagScene *)((char *)&g_magSystem + off), chrId, mtnNo, loopCnt, blendFrames, oid, fparg0);
    return 0;
}

// Starts motion arg1 on the character arg0 names and returns its task. The
// callers also pass a second float and an int, which it does not read.
extern "C" void *objPlayMotionRate(int oid, int mtnNo, int loopCnt, int blendFrames, float fparg0, float theUnused, int theUnused2)
{
    int objType = (oid >> 0x1C) & 3;
    if (objType == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)oid);
        if (obj != 0) {
            int *taskSlot = &obj->m_mtnTaskID;
            obj->m_lastMtn = mtnNo;
            int chrId = obj->m_chrID;
            if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
                taskKill(&g_gamTaskMan, *taskSlot);
            }
            void *taskMem = ::operator new(0x100);
            mtnMove2Init(taskMem, chrId, mtnNo, loopCnt, blendFrames, (unsigned int)oid, fparg0);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)taskMem, 0, taskSlot, objType);
            return taskMem;
        }
        return obj;
    }
    return 0;
}

extern "C" void objSetMotionYaw(unsigned int oid, float fparg0)
{
    if (((oid >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat(oid);
        if (obj != 0) {
            int *taskSlot = &obj->m_mtnTaskID;
            if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
                ((TskMtnMove *)taskFind(&g_gamTaskMan, *taskSlot))->m_yaw = fparg0;
            }
        }
    }
}

extern "C" void objStopMotion(unsigned int oid)
{
    if (gamExists(&g_gamMan, oid) != 0 && ((oid >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat(oid);
        int *taskSlot = &obj->m_mtnTaskID;
        if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
            taskKill(&g_gamTaskMan, *taskSlot);
            *taskSlot = -1;
        }
    }
}

extern "C" void objPlayMotionPlain(unsigned int oid, int mtnNo, int loopCnt, int blendFrames, float fparg0, float unused, const char *mtnName)
{
    chrPlayMotion(gamGetChrID(&g_gamMan, oid), mtnNo, loopCnt, blendFrames, oid, fparg0, mtnName);
}

extern "C" void chrPlayMotion(int chrId, int mtnNo, int loopCnt, int blendFrames, unsigned int oid, float fparg0, const char *mtnName)
{
    float rot[4];
    if (!(fparg0 >= 0.0001f) || !(fparg0 <= 100.0f)) {
        fparg0 = 0.016666666f;
        loopCnt = 1;
    }
    if (loopCnt < -1 || !((float)loopCnt <= 300.0f)) {
        loopCnt = 1;
    }
    if (mtnName != 0) {
        mtnNo = D_006FBD80.getActor(chrId)->getMotionNoByFullName(mtnName);
    }
    if (((oid >> 0x1C) & 3) == 1) {
        MagSystem *sys = &g_magSystem;
        ACHRstat *obj = g_gamMan.getACHRstat(oid);
        int *taskSlot = &obj->m_mtnTaskID;
        DogActor *actor = D_006FBD80.getActor(chrId);
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
        sceneChangeMotion(&D_006FBD80, chrId, mtnNo, loopCnt, blendFrames, oid, fparg0);
        if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
            float curYaw = ((TskMtnMove *)taskFind(&g_gamTaskMan, *taskSlot))->m_yaw;
            rot[0] = 0.0f;
            rot[1] = curYaw;
            rot[2] = 0.0f;
            rot[3] = 0.0f;
        }
        sys->setActorRot(chrId, rot);
        if (taskIsAlive(&g_gamTaskMan, *taskSlot) != 0) {
            taskKill(&g_gamTaskMan, *taskSlot);
            *taskSlot = -1;
        }
        obj->m_lastMtn = mtnNo;
    } else {
        MagSystem *sys = &g_magSystem;
        DogActor *actor = D_006FBD80.getActor(chrId);
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
        sceneChangeMotion(&D_006FBD80, chrId, mtnNo, (loopCnt != 0) ? loopCnt : 1, blendFrames, oid, fparg0);
        rot[0] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 0.0f;
        sys->setActorRot(chrId, rot);
    }
}

extern "C" void func_001F6570(void) {
}

extern "C" unsigned int gamMakeByUid(unsigned short uid, float *thePos, float *theRot)
{
    unsigned short chrKind;
    const char *chrName;
    int oid;
    GamMan *gamMan = &g_gamMan;

    unqGetValue((GamUnqMan *)gamMan->m_unq, uid, 0xF, &chrKind);
    unqGetValue((GamUnqMan *)gamMan->m_unq, uid, 0xB, &chrName);
    gamGetCharaPackName(&g_gamMan, chrKind >> 0xA);
    if (chrKind != 0xFFFF) {
        oid = gamLoadCharaByName(&g_gamMan, chrKind, chrName, 5, 0, 0xFFFF, 0, -1);
    } else {
        oid = 0;
        gamMakeObject(&g_gamMan, -1, 0, uid, 0, 0);
    }
    if (thePos != 0) {
        gamSetPos(&g_gamMan, oid, thePos);
    }
    if (theRot != 0) {
        gamSetRot(&g_gamMan, oid, theRot);
    }
    return oid;
}

extern "C" int gamMakeByClass(unsigned short modelId, int objClass, float *thePos, float *theRot)
{
    int type = -1;
    int model;

    if (modelId != 0xFFFF) {
        model = g_magSystem.loadModel(modelId, -1);
    } else {
        model = -1;
    }
    switch (objClass) {
    case 0:
    case 1:
    case 2:
    case 3:
        type = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        type = 2;
        break;
    }
    int oid = gamMakeOid(&g_gamMan, type, objClass, -1);
    gamMakeObject(&g_gamMan, model, oid, (unsigned short)objClass, 0, 0);
    if (thePos != 0) {
        gamSetPos(&g_gamMan, oid, thePos);
    }
    if (theRot != 0) {
        gamSetRot(&g_gamMan, oid, theRot);
    }
    return oid;
}

extern "C" int gamMakePlace(float *thePos, float *theRot, short placeNo, float fparg0)
{
    int oid = gamMakeOid(&g_gamMan, 2, 6, -1);
    gamMakeObject(&g_gamMan, -1, oid, 0xFFFF, 0, 0);
    if (thePos != 0) {
        gamSetPos(&g_gamMan, oid, thePos);
    }
    if (theRot != 0) {
        gamSetRot(&g_gamMan, oid, theRot);
    }
    gamSetValue(&g_gamMan, oid, 0x32, &placeNo);
    gamSetValue(&g_gamMan, oid, 0x33, &fparg0);
    return oid;
}

extern "C" int oidIsCharacter(unsigned int oid)
{
    return ((oid >> 0x17) & 0x1F) == 2;
}

extern "C" void objClearPushed()
{
    memset(g_pushedOids, 0, 0x20);
    g_pushedOidCount = 0;
}

extern "C" void objPushAside(unsigned int pusherOid, unsigned int targetOid)
{
    float dir[4] __attribute__((aligned(16)));
    float pos0[4] __attribute__((aligned(16)));
    float pos1[4] __attribute__((aligned(16)));
    float pos2[4] __attribute__((aligned(16)));
    float pos3[4] __attribute__((aligned(16)));

    if (gamExists(&g_gamMan, targetOid) == 0) {
        return;
    }
    if (g_pushedOidCount > 0) {
        int i;
        for (i = 0; i < 0x20; i++) {
            if (g_pushedOids[i] == (int)pusherOid) {
                return;
            }
        }
    }
    ACHRstat *obj = g_gamMan.getACHRstat(targetOid);
    gamGetPos(&g_gamMan, pusherOid, pos0);
    objGetPos(obj, pos1);
    float ang = vecToYaw(pos1[0] - pos0[0], pos1[2] - pos0[2]);
    dir[0] = sinf(ang);
    dir[1] = 0.0f;
    float cosYaw = cosf(ang);
    float absSin = dir[0];
    dir[2] = cosYaw;
    if (absSin < 0.0f) {
        absSin = -absSin;
    }
    if (((cosYaw < 0.0f) ? (absSin - cosYaw) : (absSin + cosYaw)) <= 0.19999999f) {
        float randX = -1.0f;
        if (rand() & 1) {
            randX = 1.0f;
        }
        dir[0] = randX;
        float randZ = -1.0f;
        if (rand() & 1) {
            randZ = 1.0f;
        }
        dir[2] = randZ;
    }
    sceVu0AddVector(pos2, pos1, dir);
    dir[0] *= 10.0f;
    dir[2] *= 10.0f;
    sceVu0AddVector(pos3, pos1, dir);
    if (gamFindHit(&g_gamMan, pos3, targetOid, 0, 1, 0) == 0 && objMoveTo(obj, pos2) != 0) {
        g_pushedOids[g_pushedOidCount++] = (int)pusherOid;
    }
}

void vecMoveByYaw(float *thePos, float theAngle, float theDist)
{
    thePos[0] = thePos[0] + (sinf(theAngle) * theDist);
    thePos[2] = thePos[2] + (cosf(theAngle) * theDist);
}

extern "C" int stepsForTurn(float fparg0, float fparg1)
{
    int stepCount = (int)(fparg0 / (fparg1 * 0.05232999846339226f));
    if (stepCount < 0.0f) {
        stepCount = -stepCount;
    }
    return stepCount;
}

extern "C" int stepsForWay(float fparg0, float fparg1)
{
    int stepCount = (int)(fparg0 / (fparg1 * 0.02778f));
    if (stepCount < 0.0f) {
        stepCount = -stepCount;
    }
    return stepCount;
}

extern "C" float speedForSteps(int steps, float fparg0)
{
    float moveSpeed;

    moveSpeed = 0.0f;
    if (steps != 0) {
        moveSpeed = (fparg0 / (float) steps) / 0.02777999872341752f;
    }
    return moveSpeed;
}

extern "C" float func_001F6C54()
{
    char buf[0x50];
    (void)&buf;
    return 0.0f;
}

extern "C" void __14DisplayMessage(DisplayMessage *self)
{
    self->m_vtable = &_vt$14DisplayMessage;
    self->m_curLineIdx = -1;
    self->m_lineNum = 0;
    self->m_timer = 0;
}

DisplayMessage::~DisplayMessage()
{
    m_vtable = &_vt$14DisplayMessage;
}
