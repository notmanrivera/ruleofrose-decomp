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

static inline void *init_mtn1(void *p, int idx, int a1, int a2, int a3, int a0, float f0, float f1)
{
    mtnMoveInit(p, idx, a1, a2, a3, a0, f0, f1);
    return p;
}
extern "C" void *objPlayMotionTurned(int arg0, int arg1, int arg2, int arg3, const char *arg4, float fparg0, float fparg1)
{
    void *ret;
    if (((arg0 >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)arg0);
        int *p = &obj->m_mtnTaskID;
        int idx = obj->m_chrID;
        if (arg4 != 0) {
            arg1 = D_006FE6A0[idx].getMotionNoByFullName(arg4);
        }
        if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
            if (fparg1 >= 32769.0f) {
                fparg1 = D_006FE6A0[idx].getCurRotY();
                float rot[4];
                rot[0] = 0.0f;
                rot[1] = fparg1;
                rot[2] = 0.0f;
                rot[3] = 0.0f;
                g_magSystem.setActorRot(idx, rot);
            }
            taskKill(&g_gamTaskMan, *p);
            *p = -1;
        }
        obj->m_lastMtn = arg1;
        ret = init_mtn1(::operator new(0xC0), idx, arg1, arg2, arg3, arg0, fparg0, fparg1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)ret, 0, p, 0x11);
        return ret;
    }
    ret = init_mtn1(::operator new(0xC0), -1, arg1, arg2, arg3, arg0, fparg0, 32769.0f);
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)ret, 0, 0, 1);
    return ret;
}

static inline void *init_mtn2(void *p, int idx, int a1, int a2, int a3, unsigned int a0, float f0)
{
    mtnMove2Init(p, idx, a1, a2, a3, a0, f0);
    return p;
}
// Callers pass a yaw as a seventh argument, as for objPlayMotionTurned; this
// variant starts the move task (size 0x100) and never reads it.
extern "C" void *objPlayMotion(int arg0, int arg1, int arg2, int arg3, const char *arg4, float fparg0, float fparg1)
{
    void *ret;
    if (((arg0 >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)arg0);
        int *p = &obj->m_mtnTaskID;
        int idx = obj->m_chrID;
        if (arg4 != 0) {
            arg1 = D_006FE6A0[idx].getMotionNoByFullName(arg4);
        }
        if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
            taskKill(&g_gamTaskMan, *p);
            *p = -1;
        }
        obj->m_lastMtn = arg1;
        ret = init_mtn2(::operator new(0x100), idx, arg1, arg2, arg3, (unsigned int)arg0, fparg0);
        register GamTaskMan *tm PS2_REG("$4") = &g_gamTaskMan;
        taskAdd(tm, 1, -1, 1, 0, (CmnITask *)ret, 0, p, 0x11);
        return ret;
    }
    ret = init_mtn2(::operator new(0x100), -1, arg1, arg2, arg3, (unsigned int)arg0, fparg0);
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)ret, 0, 0, 1);
    return ret;
}

extern "C" int objPlayMotionByName(int arg0, const char *arg1, int arg2, int arg3, float fparg0, float fparg1)
{
    int temp_v0;
    int temp_v0_2;

    temp_v0 = gamGetChrID(&g_gamMan, (unsigned int)arg0);
    if (temp_v0 != -1) {
        temp_v0_2 = D_006FE6A0[temp_v0].getMotionIDByName(arg1);
        objPlayMotionMove(arg0, (temp_v0_2 >= 0) ? temp_v0_2 : 0, arg2, arg3, fparg0, fparg1);
    }
    return 0;
}

extern "C" void *objPlayMotionMove(int arg0, int arg1, int arg2, int arg3, float fparg0, float fparg1)
{
    int no = gamGetChrID(&g_gamMan, (unsigned int)arg0);
    if (((arg0 >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)arg0);
        int *p = &obj->m_mtnTaskID;
        if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
            if (fparg1 >= 32769.0f) {
                fparg1 = D_006FE6A0[no].getCurRotY();
                float rot[4];
                memset(rot, 0, sizeof(rot));
                rot[1] = fparg1;
                g_magSystem.setActorRot(no, rot);
            }
            taskKill(&g_gamTaskMan, *p);
            *p = -1;
        }
        obj->m_lastMtn = arg1;
        void *ret = ::operator new(0xC0);
        mtnMoveInit(ret, no, arg1, arg2, arg3, arg0, fparg0, fparg1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)ret, 0, p, 0x11);
        return ret;
    }
    int off = offsetof(MagSystem, m_scene);
    sceneChangeMotion((MagScene *)((char *)&g_magSystem + off), no, arg1, arg2, arg3, arg0, fparg0);
    return 0;
}

// Starts motion arg1 on the character arg0 names and returns its task. The
// callers also pass a second float and an int, which it does not read.
extern "C" void *objPlayMotionRate(int arg0, int arg1, int arg2, int arg3, float fparg0, float theUnused, int theUnused2)
{
    int temp_fp = (arg0 >> 0x1C) & 3;
    if (temp_fp == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat((unsigned int)arg0);
        if (obj != 0) {
            int *p = &obj->m_mtnTaskID;
            obj->m_lastMtn = arg1;
            int tmp = obj->m_chrID;
            if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
                taskKill(&g_gamTaskMan, *p);
            }
            void *ret = ::operator new(0x100);
            mtnMove2Init(ret, tmp, arg1, arg2, arg3, (unsigned int)arg0, fparg0);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)ret, 0, p, temp_fp);
            return ret;
        }
        return obj;
    }
    return 0;
}

extern "C" void objSetMotionYaw(unsigned int arg0, float fparg0)
{
    if (((arg0 >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat(arg0);
        if (obj != 0) {
            int *p = &obj->m_mtnTaskID;
            if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
                ((TskMtnMove *)taskFind(&g_gamTaskMan, *p))->m_yaw = fparg0;
            }
        }
    }
}

extern "C" void objStopMotion(unsigned int arg0)
{
    if (gamExists(&g_gamMan, arg0) != 0 && ((arg0 >> 0x1C) & 3) == 1) {
        ACHRstat *obj = g_gamMan.getACHRstat(arg0);
        int *p = &obj->m_mtnTaskID;
        if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
            taskKill(&g_gamTaskMan, *p);
            *p = -1;
        }
    }
}

extern "C" void objPlayMotionPlain(unsigned int arg0, int arg1, int arg2, int arg3, float fparg0, float unused, const char *arg4)
{
    chrPlayMotion(gamGetChrID(&g_gamMan, arg0), arg1, arg2, arg3, arg0, fparg0, arg4);
}

extern "C" void chrPlayMotion(int arg0, int arg1, int arg2, int arg3, unsigned int arg4, float fparg0, const char *arg5)
{
    float rot[4];
    if (!(fparg0 >= 0.0001f) || !(fparg0 <= 100.0f)) {
        fparg0 = 0.016666666f;
        arg2 = 1;
    }
    if (arg2 < -1 || !((float)arg2 <= 300.0f)) {
        arg2 = 1;
    }
    if (arg5 != 0) {
        arg1 = D_006FBD80.getActor(arg0)->getMotionNoByFullName(arg5);
    }
    if (((arg4 >> 0x1C) & 3) == 1) {
        MagSystem *sys = &g_magSystem;
        ACHRstat *obj = g_gamMan.getACHRstat(arg4);
        int *p = &obj->m_mtnTaskID;
        DogActor *actor = D_006FBD80.getActor(arg0);
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
        sceneChangeMotion(&D_006FBD80, arg0, arg1, arg2, arg3, arg4, fparg0);
        if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
            float ry = ((TskMtnMove *)taskFind(&g_gamTaskMan, *p))->m_yaw;
            rot[0] = 0.0f;
            rot[1] = ry;
            rot[2] = 0.0f;
            rot[3] = 0.0f;
        }
        sys->setActorRot(arg0, rot);
        if (taskIsAlive(&g_gamTaskMan, *p) != 0) {
            taskKill(&g_gamTaskMan, *p);
            *p = -1;
        }
        obj->m_lastMtn = arg1;
    } else {
        MagSystem *sys = &g_magSystem;
        DogActor *actor = D_006FBD80.getActor(arg0);
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
        sceneChangeMotion(&D_006FBD80, arg0, arg1, (arg2 != 0) ? arg2 : 1, arg3, arg4, fparg0);
        rot[0] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 0.0f;
        sys->setActorRot(arg0, rot);
    }
}

extern "C" void func_001F6570(void) {
}

extern "C" unsigned int gamMakeByUid(unsigned short arg0, float *thePos, float *theRot)
{
    unsigned short sp0;
    const char *sp4;
    int ret;
    GamMan *p = &g_gamMan;

    unqGetValue((GamUnqMan *)p->m_unq, arg0, 0xF, &sp0);
    unqGetValue((GamUnqMan *)p->m_unq, arg0, 0xB, &sp4);
    gamGetCharaPackName(&g_gamMan, sp0 >> 0xA);
    if (sp0 != 0xFFFF) {
        ret = gamLoadCharaByName(&g_gamMan, sp0, sp4, 5, 0, 0xFFFF, 0, -1);
    } else {
        ret = 0;
        gamMakeObject(&g_gamMan, -1, 0, arg0, 0, 0);
    }
    if (thePos != 0) {
        gamSetPos(&g_gamMan, ret, thePos);
    }
    if (theRot != 0) {
        gamSetRot(&g_gamMan, ret, theRot);
    }
    return ret;
}

extern "C" int gamMakeByClass(unsigned short arg0, int arg1, float *thePos, float *theRot)
{
    int type = -1;
    int model;

    if (arg0 != 0xFFFF) {
        model = g_magSystem.loadModel(arg0, -1);
    } else {
        model = -1;
    }
    switch (arg1) {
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
    int r = gamMakeOid(&g_gamMan, type, arg1, -1);
    gamMakeObject(&g_gamMan, model, r, (unsigned short)arg1, 0, 0);
    if (thePos != 0) {
        gamSetPos(&g_gamMan, r, thePos);
    }
    if (theRot != 0) {
        gamSetRot(&g_gamMan, r, theRot);
    }
    return r;
}

extern "C" int gamMakePlace(float *thePos, float *theRot, short arg2, float fparg0)
{
    int r = gamMakeOid(&g_gamMan, 2, 6, -1);
    gamMakeObject(&g_gamMan, -1, r, 0xFFFF, 0, 0);
    if (thePos != 0) {
        gamSetPos(&g_gamMan, r, thePos);
    }
    if (theRot != 0) {
        gamSetRot(&g_gamMan, r, theRot);
    }
    gamSetValue(&g_gamMan, r, 0x32, &arg2);
    gamSetValue(&g_gamMan, r, 0x33, &fparg0);
    return r;
}

extern "C" int oidIsCharacter(unsigned int arg0)
{
    return ((arg0 >> 0x17) & 0x1F) == 2;
}

extern "C" void objClearPushed()
{
    memset(g_pushedOids, 0, 0x20);
    g_pushedOidCount = 0;
}

extern "C" void objPushAside(unsigned int arg0, unsigned int arg1)
{
    float dir[4] __attribute__((aligned(16)));
    float pos0[4] __attribute__((aligned(16)));
    float pos1[4] __attribute__((aligned(16)));
    float pos2[4] __attribute__((aligned(16)));
    float pos3[4] __attribute__((aligned(16)));

    if (gamExists(&g_gamMan, arg1) == 0) {
        return;
    }
    if (g_pushedOidCount > 0) {
        int i;
        for (i = 0; i < 0x20; i++) {
            if (g_pushedOids[i] == (int)arg0) {
                return;
            }
        }
    }
    ACHRstat *obj = g_gamMan.getACHRstat(arg1);
    gamGetPos(&g_gamMan, arg0, pos0);
    objGetPos(obj, pos1);
    float ang = vecToYaw(pos1[0] - pos0[0], pos1[2] - pos0[2]);
    dir[0] = sinf(ang);
    dir[1] = 0.0f;
    float c = cosf(ang);
    float as = dir[0];
    dir[2] = c;
    if (as < 0.0f) {
        as = -as;
    }
    if (((c < 0.0f) ? (as - c) : (as + c)) <= 0.19999999f) {
        float vx = -1.0f;
        if (rand() & 1) {
            vx = 1.0f;
        }
        dir[0] = vx;
        float vz = -1.0f;
        if (rand() & 1) {
            vz = 1.0f;
        }
        dir[2] = vz;
    }
    sceVu0AddVector(pos2, pos1, dir);
    dir[0] *= 10.0f;
    dir[2] *= 10.0f;
    sceVu0AddVector(pos3, pos1, dir);
    if (gamFindHit(&g_gamMan, pos3, arg1, 0, 1, 0) == 0 && objMoveTo(obj, pos2) != 0) {
        g_pushedOids[g_pushedOidCount++] = (int)arg0;
    }
}

void vecMoveByYaw(float *thePos, float theAngle, float theDist)
{
    thePos[0] = thePos[0] + (sinf(theAngle) * theDist);
    thePos[2] = thePos[2] + (cosf(theAngle) * theDist);
}

extern "C" int stepsForTurn(float fparg0, float fparg1)
{
    int n = (int)(fparg0 / (fparg1 * 0.05232999846339226f));
    if (n < 0.0f) {
        n = -n;
    }
    return n;
}

extern "C" int stepsForWay(float fparg0, float fparg1)
{
    int n = (int)(fparg0 / (fparg1 * 0.02778f));
    if (n < 0.0f) {
        n = -n;
    }
    return n;
}

extern "C" float speedForSteps(int arg0, float fparg0)
{
    float var_f0;

    var_f0 = 0.0f;
    if (arg0 != 0) {
        var_f0 = (fparg0 / (float) arg0) / 0.02777999872341752f;
    }
    return var_f0;
}

extern "C" float func_001F6C54()
{
    char buf[0x50];
    (void)&buf;
    return 0.0f;
}

extern "C" void __14DisplayMessage(DisplayMessage *arg0)
{
    arg0->m_vtable = &_vt$14DisplayMessage;
    arg0->m_curLineIdx = -1;
    arg0->m_lineNum = 0;
    arg0->m_timer = 0;
}

DisplayMessage::~DisplayMessage()
{
    m_vtable = &_vt$14DisplayMessage;
}
