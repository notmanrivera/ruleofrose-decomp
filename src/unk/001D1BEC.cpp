#include "sdk/math.h"
#include "unk/001D1BEC.h"
#include "game/gamman.h"
#include "game/gamtrg.h"

extern "C" {
float func_001D4A3C(GamMan *, unsigned int, int *);   // unk/001D3B44.cpp
void func_001D8A8C(ObjStat *, float *);
float func_001D8C50(ObjStat *);
void func_001D9F08(ACHRstat *);
void func_001DA740(ACHRstat *, int, void *);
void func_001DAC8C(ACHRstat *, int, int);
int func_001DB17C(ObjStat *, int);
void func_001DB18C(ObjStat *, int, int);
void func_001DB19C(ObjStat *, int, int);
void func_001DB520(FCHRstat *, int, void *);   // game/gamtrg.cpp
}

static inline MagScene *getMagScene(MagSystem *sys) { return &sys->m_scene; }
static inline MagLifeNoise *getSceneNoiseObj(MagScene *scene) { return &scene->m_noise; }

// GamMan::detachActor keeps extern "C" under its GCC 2 mangled name: as a
// fifth member of GamMan (game/gamman.h) it made ee-gcc 2.96 compile the
// matched code in snd/rxmpeg.cpp differently (main 63c098ca). hasACHR,
// hasFCHR, getACHRstat and getObjStat below are real members.
extern "C" void detachActor__6GamManUiUi(GamMan *arg0, unsigned int arg1, unsigned int arg2)
{
    if (func_001D046C(arg0, arg1) != 0) {
        D_006E9840.attachActor(func_001CBE38(&D_007812C0, arg1), -1, 0);
        if (((arg2 >> 0x1C) & 3) == 1) {
            arg0->getACHRstat(arg2)->m_attachID = -1;
        }
    }
}

extern "C" int func_001D1C80(GamMan *arg0, unsigned int arg1, int arg2, void *arg3)
{
    int var_v0 = func_001D046C(arg0, arg1);

    if (var_v0 != 0) {
        switch ((arg1 >> 0x1C) & 3) {
        case 0:
            func_001DB31C(func_001D2D00(arg0, arg1), arg2, arg3);
            break;
        case 1:
            func_001DA228(arg0->getACHRstat(arg1), arg2, arg3);
            break;
        case 2:
            func_001DB31C(arg0->getObjStat(arg1), arg2, arg3);
            break;
        }
        return 0;
    }
    return var_v0;
}

extern "C" int func_001D1D5C(GamMan *arg0, unsigned int arg1, int arg2, void *arg3)
{
    if (func_001D046C(arg0, arg1) == 0) {
        return 0;
    }
    switch ((arg1 >> 0x1C) & 3) {
    case 0:
        func_001DB520((FCHRstat *)func_001D2D00(arg0, arg1), arg2, arg3);
        break;
    case 1:
        {
            ACHRstat *obj = arg0->getACHRstat(arg1);
            func_001DA740(obj, arg2, arg3);
            if (arg2 == 0x18 && ((arg1 >> 0x17) & 0x1F) == 2) {
                func_001D0EFC(arg0, obj, func_001D4A3C(arg0, arg1, 0), 0);
            }
        }
        break;
    case 2:
        func_001DB520((FCHRstat *)arg0->getObjStat(arg1), arg2, arg3);
        break;
    }
    return 1;
}

extern "C" void func_001D1E88(GamMan *arg0, unsigned int arg1, float fparg0)
{
    func_001D046C(arg0, arg1);
    switch ((arg1 >> 0x1C) & 3) {
    case 1:
    case 2:
        {
            DogActor *actor = &D_006FE6A0[func_001CBE38(arg0, arg1)];
            actor->m_scale.m_z = fparg0;
            actor->m_scale.m_y = fparg0;
            actor->m_scale.m_x = fparg0;
            actor->m_dirty = 1;
        }
        break;
    }
}

extern "C" float func_001D1F14(GamMan *arg0, unsigned int arg1)
{
    switch ((arg1 >> 0x1C) & 3) {
    case 1:
        return func_001D8C50(arg0->getACHRstat(arg1));
    case 2:
        return func_001D8C50(arg0->getObjStat(arg1));
    default:
        return 0.0f;
    }
}

extern "C" void func_001D1F74(GamMan *arg0, unsigned int arg1, int arg2, int arg3)
{
    if (((arg1 >> 0x1C) & 3) == 1) {
        return func_001DAC8C(arg0->getACHRstat(arg1), arg2, arg3);
    }
}

extern "C" void func_001D1FD8(GamMan *arg0, unsigned int arg1, int arg2, int arg3)
{
    unsigned int uid = arg1 & 0xFFFF;
    int kind = (int)(uid >> 9);

    func_001DCD38(arg0->getUnqMan(), uid, arg2);
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        {
            GamList<ACHRstat *>::iterator it;
            GamList<ACHRstat *>::iterator last;
            it = arg0->m_achrList.begin();
            last = arg0->m_achrList.end();
            while (it != last) {
                ACHRstat *item = *it;
                if (item->m_uid == uid) {
                    if (arg3 != 0) {
                        item->m_flg |= arg2;
                    } else {
                        item->m_flg &= ~arg2;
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
            it = arg0->m_fchrList.begin();
            last = arg0->m_fchrList.end();
            while (it != last) {
                FCHRstat *item = *it;
                if (item->m_uid == uid) {
                    if (arg3 != 0) {
                        item->m_flg |= arg2;
                    } else {
                        item->m_flg &= ~arg2;
                    }
                }
                ++it;
            }
        }
        break;
    }
}

extern "C" int func_001D217C(GamMan *arg0, unsigned int arg1, int arg2)
{
    if (func_001D046C(arg0, arg1) == 0) {
        return -1;
    }
    switch ((arg1 >> 0x1C) & 3) {
    case 0:
        return func_001DB17C(func_001D2D00(arg0, arg1), arg2);
    case 1:
        return func_001DB17C(arg0->getACHRstat(arg1), arg2);
    case 2:
        return func_001DB17C(arg0->getObjStat(arg1), arg2);
    }
    return 0;
}

extern "C" int func_001D2270(GamMan *arg0, unsigned int arg1, int arg2, int arg3)
{
    if (func_001D046C(arg0, arg1) != 0) {
        switch ((arg1 >> 0x1C) & 3) {
        case 0:
            func_001DB18C(func_001D2D00(arg0, arg1), arg2, arg3);
            break;
        case 1:
            func_001DB18C(arg0->getACHRstat(arg1), arg2, arg3);
            break;
        case 2:
            func_001DB18C(arg0->getObjStat(arg1), arg2, arg3);
            break;
        }
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

extern "C" int func_001D2334(GamMan *arg0, unsigned int arg1, int arg2, int arg3)
{
    if (func_001D046C(arg0, arg1) != 0) {
        switch ((arg1 >> 0x1C) & 3) {
        case 0:
            func_001DB19C(func_001D2D00(arg0, arg1), arg2, arg3);
            break;
        case 1:
            func_001DB19C(arg0->getACHRstat(arg1), arg2, arg3);
            break;
        case 2:
            func_001DB19C(arg0->getObjStat(arg1), arg2, arg3);
            break;
        }
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

extern "C" void func_001D23F8(GamMan *arg0, unsigned int arg1, int arg2)
{
    if (arg2 != 0) {
        func_001D10D0(arg0, arg1, 1);
        return;
    }
    func_001D1410(arg0, arg1, 1);
}

extern "C" void func_001D2428(GamMan *arg0, unsigned int arg1, int arg2)
{
    int *temp_v0;

    switch ((arg1 >> 0x1C) & 3) {
    case 1:
    case 2:
        temp_v0 = &D_00724EA0[func_001CBE38(arg0, arg1)];
        *temp_v0 = (*temp_v0 & ~0x60) | ((arg2 & 3) << 5);
        break;
    }
}

extern "C" void func_001D2494(GamMan *arg0, int arg1)
{
    switch (arg1) {
    case 0:
        getMagScene(&D_006E9840)->func_0013FB3C(7, 0);
        if (arg0->m_sysFlg & 0x04000000) {
            getMagScene(&D_006E9840)->func_0013FB3C(6, 1);
            arg0->m_sysFlg |= 0x10000000;
        }
        arg0->m_sysFlg |= 0x08000000;
        break;
    case 1:
        if (arg0->m_sysFlg & 0x04000000) {
            getMagScene(&D_006E9840)->func_0013FB3C(6, 1);
            arg0->m_sysFlg |= 0x10000000;
        }
        break;
    case 2:
        getMagScene(&D_006E9840)->func_0013FB3C(7, 0);
        arg0->m_sysFlg |= 0x08000000;
        break;
    }
}

extern "C" void func_001D25E4(GamMan *arg0, int arg1)
{
    switch (arg1) {
    case 0:
        if (arg0->m_sysFlg & 0x08000000) {
            getMagScene(&D_006E9840)->func_0013FB3C(arg1, 7);
        }
        if (arg0->m_sysFlg & 0x10000000) {
            return getMagScene(&D_006E9840)->func_0013FB3C(1, 6);
        }
        return;
    case 1:
        if (arg0->m_sysFlg & 0x10000000) {
            return getMagScene(&D_006E9840)->func_0013FB3C(arg1, 6);
        }
        break;
    case 2:
        if (arg0->m_sysFlg & 0x08000000) {
            getMagScene(&D_006E9840)->func_0013FB3C(0, 7);
        }
        break;
    }
}

extern "C" void func_001D2724(GamMan *arg0, unsigned int arg1, int arg2)
{
    switch (arg1) {
    case 0:
        arg0->m_sysFlg |= 0x02000000;
        break;
    case 1:
        arg0->m_sysFlg |= 0x04000000;
        break;
    case 6:
        arg0->m_sysFlg |= 0x08000000;
        break;
    case 7:
        arg0->m_sysFlg |= 0x10000000;
        break;
    }
    getMagScene(&D_006E9840)->func_0013FB3C(arg1, arg2);
}

static inline float wrapAngle(float a)
{
    if (a < -3.14159265358979323846) {
        a += 6.28318530717958647692;
    }
    if (a > 3.14159265358979323846) {
        a -= 6.28318530717958647692;
    }
    return a;
}

extern "C" void func_001D27DC(GamMan *arg0, unsigned int arg1, GamVec3 *arg2)
{
    GamVec3 rot;
    float x = arg2->x;
    float y = arg2->y;
    float z = arg2->z;

    if (((arg1 >> 0x1C) & 3) == 1) {
        ACHRstat *obj = arg0->getACHRstat(arg1);
        func_001D8964(obj, &rot.x);
        rot.x += x;
        rot.y += y;
        rot.z += z;
        rot.x = wrapAngle(rot.x);
        rot.y = wrapAngle(rot.y);
        rot.z = wrapAngle(rot.z);
        func_001D8A8C(obj, &rot.x);
    }
}

extern "C" void func_001D2A14(GamMan *arg0, unsigned int arg1, GamVec3 *arg2)
{
    GamVec3 stack;
    float x = arg2->x;
    float y = arg2->y;
    float z = arg2->z;
    ACHRstat *temp_v0;

    if (((arg1 >> 0x1C) & 3) == 1) {
        temp_v0 = arg0->getACHRstat(arg1);
        func_001D890C(temp_v0, &stack.x);
        stack.x += x;
        stack.y += y;
        stack.z += z;
        func_001D89C4(temp_v0, &stack.x);
    }
}

int GamMan::hasACHR(unsigned int arg1)
{
    unsigned int idx = arg1 & 0x1FF;
    if (idx >= 0x80) {
        return 0;
    }
    return m_achrTbl[idx] != 0;
}

int GamMan::hasFCHR(unsigned int arg1)
{
    unsigned int idx = arg1 & 0x1FF;
    if (idx < 1 || idx >= 0x280) {
        return 0;
    }
    return m_fchrTbl[idx] != 0;
}

extern "C" int func_001D2B10(GamMan *arg0, int arg1)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;

    it = arg0->m_vfchrList.begin();
    last = arg0->m_vfchrList.end();

    while (it != last) {
        if ((*it)->m_oid == arg1) {
            return 1;
        }
        ++it;
    }
    return 0;
}

ACHRstat *GamMan::getACHRstat(unsigned int arg1)
{
    return m_achrTbl[arg1 & 0x1FF];
}

ObjStat *GamMan::getObjStat(unsigned int arg1)
{
    ObjStat *var_v0;

    if ((((arg1 >> 0x17) & 0x1F) != 5) || (var_v0 = func_001D2D00(this, arg1), (var_v0 == 0))) {
        var_v0 = m_fchrTbl[arg1 & 0x1FF];
    }
    return var_v0;
}

extern "C" FCHRstat *func_001D2C0C(GamMan *arg0, int arg1)
{
    int val;
    GamList<FCHRstat *>::iterator it;
    GamList<FCHRstat *>::iterator last;

    it = arg0->m_fchrList.begin();
    last = arg0->m_fchrList.end();

    while (it != last) {
        unsigned int oid = (*it)->m_oid;
        if (((oid >> 0x17) & 0x1F) == 9) {
            func_001D1C80(arg0, oid, 0x41, &val);
            if (val == arg1) {
                return *it;
            }
        }
        ++it;
    }
    return 0;
}

extern "C" ObjStat *func_001D2D00(GamMan *arg0, unsigned int arg1)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;

    it = arg0->m_vfchrList.begin();
    last = arg0->m_vfchrList.end();

    while (it != last) {
        ObjStat *item = *it;
        if ((unsigned int)item->m_oid == arg1) {
            return item;
        }
        ++it;
    }
    return 0;
}

extern "C" int func_001D2D7C(GamMan *arg0, int arg1, int arg2)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int out;

    it = arg0->m_vfchrList.begin();
    last = arg0->m_vfchrList.end();

    while (it != last) {
        func_001DB31C(*it, arg1, &out);
        if (arg2 == out) {
            return 1;
        }
        ++it;
    }
    return 0;
}

extern "C" int func_001D2E2C(GamMan *arg0, GamList<ACHRstat *> *arg1, int arg2, unsigned int arg3, unsigned int arg4)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    int count;

    if (arg1 == 0) {
        if (arg2 == -1) {
            return arg0->getAchrListPtr()->size();
        }
    } else if (arg1->size() != 0) {
        if (arg1->size() != 0) {
            arg1->clear();
        }
    }

    count = 0;
    it = arg0->getAchrListPtr()->begin();
    last = arg0->getAchrListPtr()->end();
    while (it != last) {
        if (arg2 != -1 && arg2 != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (arg3 != 0 && !(*it)->checkFlg(arg3)) {
            ++it;
        } else if (arg4 != 0 && (*it)->checkFlg(arg4)) {
            ++it;
        } else {
            if (arg1 != 0) {
                arg1->push_back(*it);
            }
            count++;
            ++it;
        }
    }
    return count;
}

extern "C" void func_001D2FF0(GamMan *arg0, GamVec3 *arg1, GamList<ACHRstat *> *arg2, int arg3, unsigned int arg4, unsigned int arg5, float arg6)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    GamVec3 pos;

    if (arg2 != 0 && arg2->size() != 0) {
        if (arg2->size() != 0) {
            arg2->clear();
        }
    }

    it = arg0->getAchrListPtr()->begin();
    last = arg0->getAchrListPtr()->end();
    while (it != last) {
        if (arg3 != -1 && arg3 != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (arg4 != 0 && !(*it)->checkFlg(arg4)) {
            ++it;
        } else if (arg5 != 0 && (*it)->checkFlg(arg5)) {
            ++it;
        } else {
            func_001D890C(*it, &pos.x);
            float dx = arg1->x - pos.x;
            if (dx < 0.0f) {
                dx = -dx;
            }
            float dz = arg1->z - pos.z;
            if (dz < 0.0f) {
                dz = -dz;
            }
            if (dx < arg6 && dz < arg6) {
                float dist = sqrtf(dx * dx + dz * dz);
                if (dist < arg6) {
                    (*it)->setTmp(dist);
                    arg2->push_back(*it);
                }
            }
            ++it;
        }
    }
}

extern "C" int func_001D327C(GamMan *arg0, GamList<ObjStat *> *arg1, int arg2, unsigned int arg3, unsigned int arg4)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int count;

    if (arg1 == 0 && arg2 == -1 && arg3 == 0) {
        return arg0->getFchrListPtr()->size();
    }
    if (arg1 != 0 && arg1->size() != 0) {
        if (arg1->size() != 0) {
            arg1->clear();
        }
    }

    count = 0;
    it = ((GamList<ObjStat *> *)arg0->getFchrListPtr())->begin();
    last = ((GamList<ObjStat *> *)arg0->getFchrListPtr())->end();
    while (it != last) {
        if (arg2 != -1 && arg2 != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (arg3 != 0 && !(*it)->checkFlg(arg3)) {
            ++it;
        } else if (arg4 != 0 && (*it)->checkFlg(arg4)) {
            ++it;
        } else {
            if (arg1 != 0) {
                arg1->push_back(*it);
            }
            count++;
            ++it;
        }
    }

    it = arg0->getAVFchrListPtr()->begin();
    last = arg0->getAVFchrListPtr()->end();
    while (it != last) {
        if (arg2 != -1 && arg2 != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (arg3 != 0 && !(*it)->checkFlg(arg3)) {
            ++it;
        } else if (arg4 != 0 && (*it)->checkFlg(arg4)) {
            ++it;
        } else {
            if (arg1 != 0) {
                arg1->push_back(*it);
            }
            count++;
            ++it;
        }
    }
    return count;
}

extern "C" void func_001D3588(GamMan *arg0)
{
    arg0->m_sysFlg |= 0x40000;
}

extern "C" void func_001D35AC(GamMan *arg0, GamVec3 *arg1, GamList<ObjStat *> *arg2, int arg3, unsigned int arg4, unsigned int arg5, float arg6)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    GamVec3 pos;

    if (arg2->size() != 0) {
        if (arg2->size() != 0) {
            arg2->clear();
        }
    }

    it = ((GamList<ObjStat *> *)arg0->getFchrListPtr())->begin();
    last = ((GamList<ObjStat *> *)arg0->getFchrListPtr())->end();
    while (it != last) {
        if (arg3 != -1 && arg3 != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (arg4 != 0 && !(*it)->checkFlg(arg4)) {
            ++it;
        } else if (arg5 != 0 && (*it)->checkFlg(arg5)) {
            ++it;
        } else {
            func_001DB71C(*it, &pos.x);
            float dx = arg1->x - pos.x;
            if (dx < 0.0f) {
                dx = -dx;
            }
            float dz = arg1->z - pos.z;
            if (dz < 0.0f) {
                dz = -dz;
            }
            if (dx < arg6 && dz < arg6) {
                float dist = sqrtf(dx * dx + dz * dz);
                if (dist < arg6) {
                    (*it)->setTmp(dist);
                    arg2->push_back(*it);
                }
            }
            ++it;
        }
    }

    it = arg0->getAVFchrListPtr()->begin();
    last = arg0->getAVFchrListPtr()->end();
    while (it != last) {
        if (arg3 != -1 && arg3 != (int)(((unsigned int)(*it)->getOID() >> 23) & 0x1F)) {
            ++it;
        } else if (arg4 != 0 && !(*it)->checkFlg(arg4)) {
            ++it;
        } else if (arg5 != 0 && (*it)->checkFlg(arg5)) {
            ++it;
        } else {
            func_001DB71C(*it, &pos.x);
            float dx = arg1->x - pos.x;
            if (dx < 0.0f) {
                dx = -dx;
            }
            float dz = arg1->z - pos.z;
            if (dz < 0.0f) {
                dz = -dz;
            }
            if (dx < arg6 && dz < arg6) {
                float dist = sqrtf(dx * dx + dz * dz);
                if (dist < arg6) {
                    (*it)->setTmp(dist);
                    arg2->push_back(*it);
                }
            }
            ++it;
        }
    }
}

extern "C" void func_001D3A14(GamMan *arg0, unsigned int arg1)
{
    func_001D9F08(arg0->getACHRstat(arg1));
}

extern "C" void func_001D3A38(GamMan *arg0, int arg1)
{
    if (!(arg0->m_sysFlg & 0x40)) {
        int val = arg0->m_noiseScale;
        MagLifeNoise *p = getSceneNoiseObj(&D_006FBD80);
        arg0->m_noiseLevel = arg1;
        func_00130DE0(p, (int)(((float)(arg1 * val) / 255.0f) * 2.0f));
    }
}

extern "C" void func_001D3AC8(GamMan *arg0, int arg1)
{
    int temp_v0;

    if (arg1 != 0) {
        temp_v0 = arg0->m_noiseSaved;
        if (temp_v0 != -1) {
            func_001D3A38(arg0, temp_v0);
            arg0->m_noiseSaved = -1;
        }
    } else {
        arg0->m_noiseSaved = arg0->m_noiseLevel;
        func_001D3A38(arg0, arg1);
    }
}

