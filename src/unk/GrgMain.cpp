#include "include_asm.h"
#include "emy/emy.h"
#include "unk/GrgMain.h"
#include "sdk/math.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "unk/0020ED9C.h"
#include "unk/00166AD0.h"
#include "mag/magscene.h"
#include "game/gamflags.h"
#include "unk/001D1BEC.h"
#include "unk/TskMsgMan.h"
extern const signed char s_grgDoorOrderTable[][64];
extern const float s_grgDoorTargets[][8][4];
extern "C" int grgIsInArea(GrgMain *);
extern "C" int func_001544C8(GrgMain *);
extern "C" int grgCheckLost(GrgMain *);
extern "C" int grgCheckFound(GrgMain *);
extern "C" int grgCheckNear(GrgMain *);
struct GrgOutDisappear;
extern const float s_grgSpawnPosRot[][8][4];
extern "C" int grgAreaIndex(GrgOutDisappear *);
struct GrgOutWalk;
extern const float s_grgPatrolWaypoints[][4][4];
extern const signed char s_grgAreaDoorLimits[][3];
extern "C" int grgWalkPickNext(GrgOutWalk *);
extern "C" int grgWalkToPlace(GrgOutWalk *);
extern "C" int grgWalkToDoor(GrgOutWalk *);
extern "C" int grgWalkStand(GrgOutWalk *);

struct GrgAreaInfo {
    int m_id;
    int m_unk04[5];
    float m_posZ;
    int m_unk1C;
};

struct GrgOutCatch : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct GrgOutBitten : EmyOut {
    int m_unk38;                        // +0x38
    int m_holdTimer;                        // +0x3C

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(GrgOutBitten) == 0x40, GrgOutBitten_size);

struct GrgOutDisappear : EmyOut {
    int m_unk38;                        // +0x38
    int m_reappearTimer;                        // +0x3C
    int m_reappearDelay;                        // +0x40
    int m_areaId;                        // +0x44
    int m_spawnIdx;                        // +0x48

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(GrgOutDisappear) == 0x4C, GrgOutDisappear_size);

struct GrgOutEvent : EmyOut {
    void enter();
    int exec();
};

struct GrgOutWalk : EmyOut {
    signed char m_placeIdx;                // +0x38
    signed char m_standLoops;                // +0x39
    short m_areaIdx;                      // +0x3A
    int m_doorOid;                        // +0x3C

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(GrgOutWalk) == 0x40, GrgOutWalk_size);

struct GrgOutTest : EmyOut {
    void enter();
    int exec();
};

extern int _vt$7GrgMain;
extern int _vt$11GrgOutCatch;
extern int _vt$10GrgOutWalk;
extern int _vt$12GrgOutBitten;
extern int _vt$15GrgOutDisappear;
extern int _vt$11GrgOutEvent;
extern int _vt$10GrgOutTest;

extern "C" int utlRandRange(int, int);
extern "C" int getPcState__9MagSystem(void *);
extern "C" SctCell *gamFindSectorAt(GamMan *, float *, int);
extern "C" int grgIsInPcArea(GrgMain *);
extern "C" int grgPickDelay(GrgOutDisappear *);
extern "C" short grgWalkAreaIndex(GrgOutWalk *);
extern "C" void achrSetValue(ACHRstat *, int, void *);
extern "C" float atan2f(float, float);

extern MagScene D_006FBD80;
extern GamTaskMan g_gamTaskMan;

static inline int GrgAnimDone(GamMan *world, EmyOut *obj)
{
    int r = gamIsMotionDone(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

static inline int GrgMoveDone(EmyOut *obj)
{
    int r = taskIsAlive(&g_gamTaskMan, ((ACHRstat *)obj->m_objStat)->m_moveTaskID);
    int done = 0;
    if (r == 0) {
        done = 1;
        obj->m_owner->m_actionDone = done;
    }
    return done;
}

static inline MagScene *GrgGetScene(MagSystem *sys)
{
    return &sys->m_scene;
}

static inline float GrgWrapAngle(float a)
{
    if (a < -3.14159265358979323846) {
        a += 6.28318530717958647692;
    }
    if (a > 3.14159265358979323846) {
        a -= 6.28318530717958647692;
    }
    return a;
}

extern "C" void grgMainInit(GrgMain *self)
{
    int val = -1;
    EmyOut *out;

    self->m_isLost = 1;
    self->m_doorCount = 0;
    self->m_inArea = 0;
    self->m_isNear = 0;
    achrSetValue((ACHRstat *)self->m_objStat, 8, &val);
    self->m_stateModes[0] = 1;
    self->m_stateModes[1] = 1;
    self->m_stateModes[2] = 2;
    self->m_stateModes[3] = 5;
    self->m_stateModes[4] = 1;
    self->m_stateModes[5] = 1;
    self->m_stateModes[6] = 1;
    self->m_stateModes[7] = 0xD;
    self->m_stateModes[8] = 1;
    self->m_stateModes[9] = 0x15;
    self->m_stateModes[10] = 0x13;
    self->m_stateFlags[0] = 1;
    self->m_stateFlags[1] = 1;
    self->m_stateFlags[2] = 0;
    self->m_stateFlags[3] = 1;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[5] = 0;
    self->m_stateFlags[6] = 0;
    self->m_startReq = 0;
    self->m_isLost = 1;
    self->m_inArea = 0;
    self->m_isNear = 0;
    self->m_doorCount = 0;
    self->m_unk23C = 0;
    self->m_searchType = 1;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11GrgOutCatch;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10GrgOutWalk;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12GrgOutBitten;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x5C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15GrgOutDisappear;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11GrgOutEvent;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10GrgOutTest;
    self->m_outs[6] = out;
}

GrgMain::~GrgMain()
{
    m_vtbl = &_vt$7GrgMain;
}

extern "C" void think__7GrgMain(GrgMain *self)
{
    if (self->m_thinkEnable == 0 || self->m_actionDone == 0 || self->m_nextState != -1) {
        return;
    }
    if (self->m_condFlags[8] != 0 && self->m_startReq != 0) {
        self->m_startReq = 0;
        self->m_nextState = 8;
    }
    if (self->m_condFlags[7] != 0 && func_001544C8(self) != 0) {
        self->m_nextState = 7;
    }
    int r = grgCheckNear(self);
    if (self->m_isNear != 0) {
        self->m_isNear = r;
        if (self->m_isNear == 0 && self->m_condFlags[6] != 0) {
            self->m_nextState = 6;
        }
    } else {
        self->m_isNear = r;
        if (self->m_isNear != 0 && self->m_condFlags[5] != 0) {
            self->m_nextState = 5;
        }
    }
    if (grgIsInArea(self) == 0) {
        if (self->m_inArea != 0 && self->m_condFlags[4] != 0) {
            self->m_inArea = 0;
            self->m_nextState = 4;
        }
    } else if (self->m_inArea == 0) {
        self->m_inArea = 1;
    }
    if (self->m_condFlags[1] != 0 && grgCheckLost(self) != 0) {
        self->m_nextState = 1;
    }
    if (self->m_condFlags[0] != 0 && grgCheckFound(self) != 0) {
        ((ACHRstat *)self->m_objStat)->m_flg &= ~0x10000000;
        ((ACHRstat *)self->m_objStat)->m_flg &= ~0x80;
        self->m_nextState = 0;
    }
}

void GrgMain::updateState()
{
    GrgMain *self = this;
    int next;
    int res;

    self->m_stateChanged = 0;
    next = self->m_nextState;
    if (next != -1) {
        self->m_flags30 = 0;
        res = brainTake(self->m_brain, next);
        self->m_isNear = 0;
        if (res != 0) {
            self->m_curState = res;
            self->m_stateChanged = 1;
            return;
        }
        self->m_brain->m_state = self->m_curState;
    }
}

void GrgMain::execState()
{
    GrgMain *self = this;
    int val;
    int pos[4];
    int neg1;
    EmyOut *curOut;
    EmyVtblEntry *vt;

    achrGetValue((ACHRstat *)self->m_objStat, 8, &val);
    ((GamSysWork *)g_scrMan.m_varBufA)->m_grgArea = val;
    objGetPos((ObjStat *)self->m_objStat, (float *)pos);
    neg1 = -1;
    ((GamSysWork *)g_scrMan.m_varBufA)->m_unk154 = neg1;
    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exit;
        ((void (*)(void *))vt->m_pfn)((char *)curOut + vt->m_delta);
        vt = (EmyVtblEntry *)&((EmyMainVtbl *)self->m_vtbl)->m_vfunc2;
        ((void (*)(void *))vt->m_pfn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exec;
    self->m_nextState = ((int (*)(void *))vt->m_pfn)((char *)curOut + vt->m_delta);
}

int GrgMain::enterState()
{
    GrgMain *self = this;
    int v;
    EmyOut *obj;
    EmyVtblEntry *vt;
    register const _tagEnemyTransition *tbl PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 7) {
                obj = self->m_outs[v];
                self->m_curOut = obj;
                vt = (EmyVtblEntry *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
                ((void (*)(void *))vt->m_pfn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    tbl = self->m_stateTable;
    count = tbl->m_count;
    v2 = self->m_curState;
    base = tbl->m_table + (v2 * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int grgIsInPcArea(GrgMain *self)
{
    int a;
    int b;

    if (g_gamMan.getPCPtr() == 0) {
        return 0;
    }
    gamQuery(&g_gamMan, 5, &a);
    achrGetValue((ACHRstat *)self->m_objStat, 8, &b);
    return a == b;
}

extern "C" int grgIsInArea(GrgMain *self)
{
    int a;
    int b;

    gamQuery(&g_gamMan, 5, &a);
    achrGetValue((ACHRstat *)self->m_objStat, 8, &b);
    return a == b;
}

extern "C" int func_001544C8(GrgMain *self)
{
    (void)self;
    return 0;
}

extern "C" int grgCheckLost(GrgMain *self)
{
    int a;
    int b;

    if (self->m_isLost != 0) {
        return 0;
    }
    gamQuery(&g_gamMan, 5, &a);
    if (a == 0x81) {
        self->m_isLost = 1;
        return 1;
    }
    if (self->m_doorCount >= 0x10) {
        achrGetValue((ACHRstat *)self->m_objStat, 8, &b);
        if (b != a) {
            if (getPcState__9MagSystem(&g_magSystem) != 10) {
                self->m_isLost = 1;
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int grgCheckFound(GrgMain *self)
{
    int a;
    int b;
    float dist;
    unsigned int obj;

    if (self->m_isLost == 0) {
        return 0;
    }
    if (self->m_searchType == 2 || self->m_searchType == 3) {
        return 0;
    }
    gamQuery(&g_gamMan, 5, &a);
    achrGetValue((ACHRstat *)self->m_objStat, 8, &b);
    if (a == b) {
        if (self->m_searchType == 1) {
            achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &dist);
            obj = (g_gamMan.getPCPtr() != 0) ? g_gamMan.getPCPtr()->getOID() : 0;
            if (emyIsNearAhead(dist, 3.1415926218032837f, 1, obj, (ACHRstat *)self->m_objStat) != 0) {
                self->m_isLost = 0;
                return 1;
            }
        } else {
            self->m_isLost = 0;
            return 1;
        }
    }
    return 0;
}

extern "C" int grgCheckNear(GrgMain *self)
{
    float dist;
    unsigned int obj0;
    unsigned int obj1;
    int r0;
    int r1;

    if (grgIsInPcArea(self) == 0) {
        return 0;
    }
    achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &dist);
    obj0 = (g_gamMan.getPCPtr() != 0) ? g_gamMan.getPCPtr()->getOID() : 0;
    r0 = emyIsNearAhead(dist, 3.1415926218032837f, 1, obj0, (ACHRstat *)self->m_objStat);
    obj1 = (g_gamMan.getDogPtr() != 0) ? g_gamMan.getDogPtr()->getOID() : 0;
    r1 = emyIsNearAhead(dist, 3.1415926218032837f, 1, obj1, (ACHRstat *)self->m_objStat);
    return (r0 != 0) | (r1 != 0);
}

extern "C" int grgIsNear(EmyMain *self)
{
    return grgCheckNear((GrgMain *)self);
}

extern "C" void grgStart(GrgMain *self)
{
    ACHRstat *stat0;
    ACHRstat *stat1;

    stat0 = (ACHRstat *)self->m_objStat;
    stat0->m_flg &= 0xEFFFFFFF;
    stat1 = (ACHRstat *)self->m_objStat;
    stat1->m_flg &= ~0x80;
    self->m_startReq = 1;
}

void GrgOutCatch::enter()
{
    GrgOutCatch *self = this;
    g_gamSysWork->m_unk14C = 1;
    gamSetHidden(&g_gamMan, self->m_id, 0);
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int GrgOutCatch::exec()
{
    GrgOutCatch *self = this;
    ACHRstat *pc = g_gamMan.getPCPtr();
    int ret = -1;
    switch (self->m_step) {
    case 0:
        switch (emyOutCheckReach(self, self->m_targetOid, 0, 80.0f, 3.1415926218032837f)) {
        case 0:
            break;
        case 1: {
            float selfPos[4];
            float pcPos[4];
            objGetPos((ObjStat *)pc, pcPos);
            objGetPos((ObjStat *)self->m_objStat, selfPos);
            SctCell *sect = gamFindSectorAt(&g_gamMan, selfPos, 0);
            if (sect == 0) {
                return 0xA;
            }
            int anim;
            if (sect->m_flags & 0x20000) {
                anim = (selfPos[1] > pcPos[1]) ? 0xB : 0xC;
            } else {
                anim = 0xD;
            }
            if (emyIsNearAhead(50.0f, 0.7853981405496597f, 0, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
                emyPlayMotion(self, anim, 0);
                ret = 9;
                self->m_step = 1;
            } else {
                emyPlayMotion(self, 0xE, 0);
                self->m_step = 3;
            }
            break;
        }
        case 2:
            ret = 0xA;
            break;
        }
        break;
    case 1:
        if (GrgAnimDone(&g_gamMan, self)) {
            emyPlayMotion(self, 0xF, 0x100);
            self->m_step = 2;
        }
        break;
    case 2:
        break;
    case 3:
        if (GrgAnimDone(&g_gamMan, self)) {
            emyOutMoveTo(self, self->m_targetOid, 10.0f);
            self->m_step = 0;
        }
        break;
    }
    return ret;
}

void GrgOutCatch::exit()
{
    emyOutReset(this);
}

void GrgOutBitten::enter()
{
    GrgOutBitten *self = this;
    int rnd;

    g_gamSysWork->m_unk14C = 1;
    rnd = utlRandRange(0x3C, 0xB4);
    self->m_unk38 = 1;
    self->m_holdTimer = rnd;
    emyPlayMotion(self, 0x13, 0x100);
    self->m_step = 0;
}

int GrgOutBitten::exec()
{
    GrgOutBitten *self = this;
    int ret = -1;

    switch (self->m_step) {
        case 0:
            if (--self->m_holdTimer != 0) {
                return -1;
            }
            emyPlayMotion(self, self->m_unk38 == 0 ? 0x16 : 0x14, 0);
            self->m_step = 1;
            break;
        case 1: {
            int res = gamIsMotionDone(&g_gamMan, self->m_id);
            if (res != 0) {
                ret = 9;
            }
            if (res != 0) {
                self->m_owner->m_actionDone = 1;
            }
            break;
        }
    }
    return ret;
}

void GrgOutBitten::exit()
{
    emyOutReset(this);
}

void GrgOutDisappear::enter()
{
    GrgOutDisappear *self = this;
    int res;

    g_gamSysWork->m_unk14C = 1;
    gamSetHidden(&g_gamMan, self->m_id, 1);
    self->m_reappearTimer = 0;
    gamQuery(&g_gamMan, 5, &self->m_areaId);
    self->m_spawnIdx = 0;
    res = grgPickDelay(self);
    self->m_step = 0;
    self->m_reappearDelay = res;
}

int GrgOutDisappear::exec()
{
    GrgOutDisappear *self = this;
    int area[4];
    float pos[4];
    float rot[4];

    int step = self->m_step;
    switch (step) {
    case 0:
        self->m_reappearTimer++;
        gamQuery(&g_gamMan, 5, area);
        if (self->m_spawnIdx != step || area[0] != self->m_areaId) {
            self->m_spawnIdx = 0;
            self->m_reappearDelay = grgPickDelay(self);
        }
        if (self->m_reappearTimer > self->m_reappearDelay) {
            int a = grgAreaIndex(self);
            int idx;
            pos[3] = 0.0f;
            pos[0] = s_grgSpawnPosRot[a][(self->m_spawnIdx)][0];
            pos[1] = s_grgSpawnPosRot[a][(self->m_spawnIdx)][1];
            pos[2] = s_grgSpawnPosRot[a][(self->m_spawnIdx)][2];
            achrSetValue((ACHRstat *)self->m_objStat, 5, pos);
            rot[0] = rot[2] = rot[3] = 0.0f;
            rot[1] = s_grgSpawnPosRot[a][0][3];
            achrSetValue((ACHRstat *)self->m_objStat, 6, rot);
            gamSetHidden(&g_gamMan, self->m_id, 0);
            self->m_step = 1;
        }
        break;
    case 1:
        if (GrgAnimDone(&g_gamMan, self)) {
            ((GrgMain *)self->m_owner)->m_doorCount++;
            return 9;
        }
        break;
    }
    return -1;
}

// D_002EFBC8..D_002EFC48: the end of unk/NorOutAttack's .rodata now (config/splits_manual.tsv)

extern "C" int grgAreaIndex(GrgOutDisappear *self)
{
    GrgAreaInfo info;
    (void)self;

    gamQuery(&g_gamMan, 5, &info);
    switch (info.m_id) {
        case 0x88:
            return 3;
        case 0x87:
            return 4;
        case 0x89:
            if (info.m_posZ < 255.0f) {
                return 5;
            }
            return 6;
        case 0x8A:
            return 7;
        case 0x86:
            return 1;
        case 0x85:
            return 2;
        case 0x8B:
            return 8;
        case 0x84:
            return 0;
        default:
            return 0;
    }
}

extern "C" int grgPickDelay(GrgOutDisappear *self)
{
    float target[4];
    float pos[4];
    int area = grgAreaIndex(self);
    int idx = self->m_spawnIdx;
    target[3] = 0.0f;
    target[0] = s_grgSpawnPosRot[area][idx][0];
    target[1] = s_grgSpawnPosRot[area][idx][1];
    target[2] = s_grgSpawnPosRot[area][idx][2];
    objGetPos((ObjStat *)self->m_objStat, pos);
    float dx = target[0] - pos[0];
    float dz = target[2] - pos[2];
    float half = sqrtf(dx * dx + dz * dz) * 0.5f;
    return utlRandRange((int)(half * 0.7f), (int)(half * 1.3f));
}

void GrgOutDisappear::exit()
{
    GrgOutDisappear *self = this;
    emyOutReset(this);
    gamSetHidden(&g_gamMan, self->m_id, 0);
}

void GrgOutEvent::enter()
{
    GrgOutEvent *self = this;
    g_gamSysWork->m_unk14C = 0;
    gamSetHidden(&g_gamMan, self->m_id, 1);
}

int GrgOutEvent::exec()
{
    return -1;
}

void GrgOutWalk::enter()
{
    GrgOutWalk *self = this;
    short val;

    g_gamSysWork->m_unk14C = 1;
    val = grgWalkAreaIndex(self);
    self->m_placeIdx = 0;
    self->m_areaIdx = val;
    grgWalkToPlace(self);
    self->m_step = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002EFC80);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", s_grgSpawnPosRot);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F0118);

int GrgOutWalk::exec()
{
    GrgOutWalk *self = this;
    float targetRot[4];
    float pos[4];
    float target[4];
    float rot[4];
    int ret = -1;

    switch (self->m_step) {
    case 0:
        if (GrgMoveDone(self) != 0) {
            self->m_step = grgWalkPickNext(self);
        }
        break;
    case 1:
        if (GrgMoveDone(self) != 0) {
            fchrGetPos(g_gamMan.getObjStat(self->m_doorOid), target);
            objGetPos((ObjStat *)self->m_objStat, pos);
            float yaw = atan2f(target[0] - pos[0], target[2] - pos[2]);
            rot[1] = D_006FBD80.getActor(gamGetChrID(&g_gamMan, self->m_id))->getCurRotY();
            float diff = GrgWrapAngle(yaw - rot[1]);
            int dir = (diff < 0.0f) ? 3 : 4;
            objTurnByMotion(self->m_id, dir, 0, 1, (diff < 0.0f) ? -diff : diff, 1.0f, 32769.0f);
            self->m_step = 2;
        }
        break;
    case 2:
        if (GrgMoveDone(self) != 0) {
            targetRot[1] = D_006FBD80.getActor(gamGetChrID(&g_gamMan, self->m_doorOid))->getCurRotY();
            rot[1] = D_006FBD80.getActor(gamGetChrID(&g_gamMan, self->m_id))->getCurRotY();
            float diff = GrgWrapAngle(targetRot[1] - rot[1]);
            int anim;
            if (diff > -1.5707963267948966 && diff < 1.5707963267948966) {
                anim = 0x21;
            } else {
                anim = 0x23;
            }
            emyPlayMotion(self, anim, 0);
            int chrNo = gamGetChrID(&g_gamMan, self->m_doorOid);
            scenePlayMotion(GrgGetScene(&g_magSystem), chrNo, 1, 0, 0, self->m_doorOid, 0.016666694f);
            self->m_step = 3;
        }
        break;
    case 3:
        if (GrgAnimDone(&g_gamMan, self)) {
            ret = 3;
            gamSetHidden(&g_gamMan, self->m_id, 1);
            self->m_step = 6;
        }
        break;
    case 4:
        if (GrgAnimDone(&g_gamMan, self)) {
            if (--self->m_standLoops != 0) {
                emyPlayMotion(self, utlRandRange(0x2A, 0x2B), 0);
            } else {
                emyPlayMotion(self, 0x29, 0);
                self->m_step = 5;
            }
        }
        break;
    case 5:
        if (GrgAnimDone(&g_gamMan, self)) {
            self->m_step = grgWalkPickNext(self);
        }
        break;
    case 6:
        break;
    }
    return ret;
}

extern "C" int grgWalkPickNext(GrgOutWalk *self)
{
    int r = utlRandRange(0, s_grgAreaDoorLimits[(unsigned short)self->m_areaIdx][2]);
    unsigned short idx = (unsigned short)self->m_areaIdx;
    if (r < s_grgAreaDoorLimits[idx][0]) {
        if (grgWalkToPlace(self) != 0) {
            return 0;
        }
        return grgWalkStand(self);
    }
    if (r < s_grgAreaDoorLimits[idx][1]) {
        if (grgWalkToDoor(self) != 0) {
            return 1;
        }
        if (grgWalkToPlace(self) != 0) {
            return 0;
        }
        return grgWalkStand(self);
    }
    return grgWalkStand(self);
}

extern "C" short grgWalkAreaIndex(GrgOutWalk *self)
{
    int id;
    float pos[4];

    achrGetValue((ACHRstat *)self->m_objStat, 8, &id);
    objGetPos((ObjStat *)self->m_objStat, pos);
    switch (id) {
        case 0x88:
            return 3;
        case 0x87:
            return 4;
        case 0x89:
            if (pos[2] < 260.0f) {
                return 5;
            }
            return 6;
        case 0x8A:
            return 7;
        case 0x86:
            return 1;
        case 0x85:
            return 2;
        case 0x8B:
            return 8;
        case 0x84:
            return 0;
        default:
            return 0;
    }
}

extern "C" int grgWalkToPlace(GrgOutWalk *self)
{
    float target[4];
    float pos[4];
    int r = utlRandRange(0, 2);
    if ((signed char)r >= self->m_placeIdx) {
        r++;
    }
    self->m_placeIdx = r;
    target[0] = s_grgPatrolWaypoints[(unsigned short)self->m_areaIdx][r][0];
    target[1] = s_grgPatrolWaypoints[(unsigned short)self->m_areaIdx][r][1];
    target[2] = s_grgPatrolWaypoints[(unsigned short)self->m_areaIdx][r][2];
    target[3] = s_grgPatrolWaypoints[(unsigned short)self->m_areaIdx][r][3];
    objGetPos((ObjStat *)self->m_objStat, pos);
    if (emyHasPath(target, pos) == 0) {
        return 0;
    }
    ACHRstat *obj = (ACHRstat *)self->m_objStat;
    int *taskId = &obj->m_moveTaskID;
    int a = 2;
    int b = 3;
    int c = 4;
    float d = 1.0f;
    float e = 1.0f;
    achrSetValue(obj, 0x1100, &a);
    achrSetValue(obj, 0x1102, &b);
    achrSetValue(obj, 0x1101, &c);
    achrSetValue(obj, 0x1103, &d);
    achrSetValue(obj, 0x1104, &e);
    if (taskIsAlive(&g_gamTaskMan, *taskId) != 0) {
        taskKill(&g_gamTaskMan, *taskId);
        *taskId = -1;
    }
    TskMoveTypeGen *task = new TskMoveTypeGen(self->m_id, 0xD, (int)target, 0, 1.0f, 1.0f / 60.0f);
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, taskId, 0x11);
    return 1;
}

extern "C" int grgWalkToDoor(GrgOutWalk *self)
{
    float target[4];
    GamVec3 pos;
    GamDynPool<ObjStat *> list(0x40);
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;
    int count;
    int limit;

    gamListFchrNear(&g_gamMan, &pos, &list, 9, 0, 0, 1000.0f);
    it = list.begin();
    end = list.end();
    limit = s_grgDoorOrderTable[(unsigned short)self->m_areaIdx][utlRandRange(0, 0x40)];
    count = 0;
    for (; it != end; it++) {
        if ((*it)->m_oid == 0) {
            continue;
        }
        if (count == limit) {
            break;
        }
        count++;
    }
    self->m_doorOid = (*it)->m_oid;
    if (self->m_doorOid == 0) {
        return 0;
    }
    target[0] = s_grgDoorTargets[(unsigned short)self->m_areaIdx][limit][0];
    target[1] = s_grgDoorTargets[(unsigned short)self->m_areaIdx][limit][1];
    target[2] = s_grgDoorTargets[(unsigned short)self->m_areaIdx][limit][2];
    target[3] = s_grgDoorTargets[(unsigned short)self->m_areaIdx][limit][3];

    ACHRstat *obj = (ACHRstat *)self->m_objStat;
    int *taskId = &obj->m_moveTaskID;
    int a = 2;
    int b = 3;
    int c = 4;
    float d = 1.0f;
    float e = 1.0f;
    achrSetValue(obj, 0x1100, &a);
    achrSetValue(obj, 0x1102, &b);
    achrSetValue(obj, 0x1101, &c);
    achrSetValue(obj, 0x1103, &d);
    achrSetValue(obj, 0x1104, &e);
    if (taskIsAlive(&g_gamTaskMan, *taskId) != 0) {
        taskKill(&g_gamTaskMan, *taskId);
        *taskId = -1;
    }
    TskMoveTypeGen *task = new TskMoveTypeGen(self->m_id, 0xD, (int)target, 0, 1.0f, 1.0f / 60.0f);
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, taskId, 0x11);
    return 1;
}

extern "C" int grgWalkStand(GrgOutWalk *self)
{
    self->m_standLoops = utlRandRange(2, 6);
    emyPlayMotion(self, 0x28, 0);
    return 4U;
}

void GrgOutWalk::exit()
{
    emyOutReset(this);
}

void GrgOutTest::enter()
{
    GrgOutTest *self = this;
    g_gamSysWork->m_unk14C = 1;
    self->m_step = 0;
}

int GrgOutTest::exec()
{
    GrgOutTest *self = this;
    switch (self->m_step) {
    case 0:
        emyPlayMotion(self, 0x15, 0);
        self->m_step = 1;
        break;
    case 1:
        if (GrgAnimDone(&g_gamMan, self)) {
            emyPlayMotion(self, 0x16, 0);
            self->m_step = 2;
        }
        break;
    case 2:
        if (GrgAnimDone(&g_gamMan, self)) {
            emyPlayMotion(self, 0x15, 0);
            self->m_step = 1;
        }
        break;
    case 3:
        if (GrgAnimDone(&g_gamMan, self)) {
            self->m_step = 1;
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F01C0);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", s_grgPatrolWaypoints);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", s_grgAreaDoorLimits);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", s_grgDoorTargets);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", s_grgDoorOrderTable);
