#include "include_asm.h"
#include "unk/002039A4.h"
#include "sdk/stdio.h"
#include "emy/emy.h"

extern const int s_emyTurnStdSndIds[];
extern const int s_emyTurnAltSndIds[];

void TskEnemyTurn::suspend()
{
    DogActor *actor;

    m_paused = 1;
    sndSeStop(&g_sndMan, m_sndHandle);
    if (m_active == 0) {
        return;
    }
    actor = m_actor;
    if (actor != 0) {
        actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
    }
}

void TskEnemyTurn::resume()
{
    DogActor *actor;

    m_paused = 0;
    if (m_active != 0) {
        actor = m_actor;
        if (actor != 0) {
            actor->m_motion_now.m_main.m_speed = m_mtnSpeed;
        }
    }
}

extern "C" void enemyTurnTickVoice(TskEnemyTurn *self, const float *pos)
{
    if (self->m_sndHandle >= 0) {
        int sndHandle = sndSeGetState(&g_sndMan, self->m_sndHandle);
        if (sndHandle != -1) {
            return;
        }
        self->m_sndHandle = sndHandle;
    }
    if (--self->m_sndTimer > 0) {
        return;
    }
    if (isNearXZ(pos, self->m_targetPos, 180.0f) != 0) {
        return;
    }
    self->m_sndTimer = utlRandRange(0x1E, 0x50);
    switch (self->m_sndType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        self->m_sndHandle = emyPlaySound(self->m_oid, 0xC);
        break;
    case 6:
        self->m_sndHandle = emyPlaySound(self->m_oid, s_emyTurnStdSndIds[utlRandRange(0, 0xF)]);
        break;
    case 10:
        self->m_sndHandle = emyPlaySound(self->m_oid, s_emyTurnAltSndIds[utlRandRange(0, 3)]);
        break;
    }
}

extern "C" void enemyTurnAimAhead(TskEnemyTurn *self, int oid, float *outPos)
{
    float pos[4];
    int pcOid = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0;
    if (oid != pcOid) {
        gamGetBodyPos(oid, outPos);
        return;
    }
    gamGetPos(&g_gamMan, oid, outPos);
    {
        float mtx[4][4];
        const char *nodeName = "Bip01 Spine1";
        DogActor *actor = &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, oid)];
        actor->vfunc17(mtx, actor->getNodeIndexByName(nodeName));
        pos[0] = mtx[3][0];
        pos[1] = mtx[3][1];
        pos[2] = mtx[3][2];
        outPos[0] = pos[0];
        outPos[2] = pos[2];
    }
    float moveSpeed;
    switch (g_magSystem.getPcState()) {
    case 6:
        if (g_magSystem.getPcHealthStat() != 0) {
            moveSpeed = 2.575f;
        } else {
            moveSpeed = 26.0f / 7.0f;
        }
        break;
    case 7:
        if (g_magSystem.getPcHealthStat() != 0) {
            moveSpeed = 2.575f;
        } else {
            moveSpeed = 90.0f / 13.0f;
        }
        break;
    case 8:
        moveSpeed = 2.5f;
        break;
    default:
        moveSpeed = 0.0f;
        break;
    }
    float lead = moveSpeed * 3.0f;
    float yaw = self->m_actor->getCurRotY();
    outPos[0] += sinf(yaw) * lead;
    outPos[2] += cosf(yaw) * lead;
}

GamTaskBase::GamTaskBase()
{
    taskClockInit(this);
}

GamTaskBase::~GamTaskBase()
{
}

extern "C" void taskClockInit(GamTaskBase *clock)
{
    unsigned int sysTime;

    clock->m_running = 0;
    g_gamMan.m_sysTime = (unsigned int)((float)(g_gamMan.m_vcount * 1000) / 25.0f);
    sysTime = g_gamMan.m_sysTime;
    clock->m_now = sysTime;
    clock->m_prev = sysTime;
    clock->m_unk10 = sysTime;
    clock->m_total = 0;
    clock->m_stopTotal = 0;
    clock->m_stepCount = 0;
    clock->m_unk1C = 0;
    clock->m_elapsedMs = 0;
    clock->m_stepTime = 0;
    clock->m_pausedTotal = 0;
}

extern "C" void taskClockStart(GamTaskBase *clock)
{
    if (clock->m_running == 0) {
        taskClockRead(clock);
        clock->m_pausedTotal += clock->m_total - clock->m_stopTotal;
    }
    clock->m_running = (void *)1;
}

extern "C" void taskClockStop(GamTaskBase *clock)
{
    if (clock->m_running != 0) {
        taskClockRead(clock);
        clock->m_stopTotal = clock->m_total;
    }
    clock->m_running = 0;
}

extern "C" void taskClockRead(GamTaskBase *clock)
{
    unsigned int cur;
    unsigned int prev;
    unsigned int diff;

    clock->m_prev = clock->m_now;
    g_gamMan.getSysTime();
    cur = g_gamMan.m_sysTime;
    prev = (unsigned int)clock->m_prev;
    diff = (cur < prev) ? (prev - cur) : (cur - prev);
    clock->m_now = cur;
    clock->m_total += diff;
}

extern "C" void taskClockStep(GamTaskBase *clock)
{
    int prevElapsed;

    clock->m_stepCount = clock->m_stepCount + 1;
    taskClockRead(clock);
    if (clock->m_running != 0) {
        prevElapsed = clock->m_elapsedMs;
        clock->m_unk1C = prevElapsed;
        clock->m_elapsedMs = clock->m_total - clock->m_pausedTotal;
        clock->m_stepTime = prevElapsed;
    }
}

extern "C" void taskSetNo(GamTaskBase *clock, unsigned int stepTime)
{
    if ((clock->m_running != 0) && (stepTime >= (unsigned int)clock->m_stepTime)) {
        clock->m_stepTime = stepTime;
    }
}

extern "C" void gamTaskSyncStepTime(GamTaskBase *clock)
{
    if (clock->m_running != 0) {
        clock->m_stepTime = clock->m_elapsedMs;
    }
}

extern "C" void gamUpdateSysTime()
{
    g_gamMan.m_sysTime = (unsigned int)((float)(g_gamMan.m_vcount * 1000) / 25.0f);
}

extern "C" void gameSetup()
{
    scrSetup(&g_scrMan);
    gamInit(&g_gamMan);
}

extern "C" void gameRestart()
{
    scrRestart(&g_scrMan);
    gamDropAndInit(&g_gamMan);
}

INCLUDE_RODATA("asm/nonmatchings/unk/002039A4", D_002FF698);

INCLUDE_RODATA("asm/nonmatchings/unk/002039A4", s_emyTurnStdSndIds);

INCLUDE_RODATA("asm/nonmatchings/unk/002039A4", s_emyTurnAltSndIds);

extern "C" void gameReloadElf()
{
    char path[256];
    int fileDesc;

    sprintf(path, "host0:main.ee.elf");
    do {
        fileDesc = sceOpen(path, 1);
    } while (fileDesc < 0);
    sceClose(fileDesc);
    rxGsVSync(0);
    LoadExecPS2(path, 0, 0);
}

extern "C" void _$_9MagSystem(MagSystem *, int);

extern "C" void gameGlobalsInitTerm(int initMode, int targetId)
{
    if (targetId == 0xFFFF && initMode == 1) __9BedMemory(&g_bedMemory);
    if (targetId == 0xFFFF && initMode == 1) __9MagSystem(&g_magSystem);
    if (targetId == 0xFFFF && initMode == 1) __6GamMan(&g_gamMan);
    if (targetId == 0xFFFF && initMode == 1) taskManCtor(&g_gamTaskMan);
    if (targetId == 0xFFFF && initMode == 1) scrManInit(&g_scrMan);
    if (targetId == 0xFFFF && initMode == 1) __10EmyManager(&g_emyManager);
    if (targetId == 0xFFFF && initMode == 1) sndCtor(&g_sndMan);
    if (targetId == 0xFFFF && initMode == 1) movieCtor(&g_rxMpegPlayer);

    if (targetId == 0xFFFF && initMode == 0) movieDtor(&g_rxMpegPlayer, 2);
    if (targetId == 0xFFFF && initMode == 0) sndDtor(&g_sndMan, 2);
    if (targetId == 0xFFFF && initMode == 0) dtor_10EmyManager(&g_emyManager, 2);
    if (targetId == 0xFFFF && initMode == 0) scrManDtor(&g_scrMan, 2);
    if (targetId == 0xFFFF && initMode == 0) taskManDtor(&g_gamTaskMan, 2);
    if (targetId == 0xFFFF && initMode == 0) _$_6GamMan(&g_gamMan, 2);
    if (targetId == 0xFFFF && initMode == 0) _$_9MagSystem(&g_magSystem, 2);
    if (targetId == 0xFFFF && initMode == 0) destroy__9BedMemory(&g_bedMemory);
}

extern "C" void gameGlobalsStaticCtor()
{
    gameGlobalsInitTerm(1, 0xFFFF);
}

extern "C" void gameGlobalsStaticDtor()
{
    gameGlobalsInitTerm(0, 0xFFFF);
}
