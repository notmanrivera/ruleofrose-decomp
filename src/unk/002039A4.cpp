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
        int h = sndSeGetState(&g_sndMan, self->m_sndHandle);
        if (h != -1) {
            return;
        }
        self->m_sndHandle = h;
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
        DogActor *actor = &D_006FE6A0[gamGetChrID(&g_gamMan, oid)];
        actor->vfunc17(mtx, actor->getNodeIndexByName(nodeName));
        pos[0] = mtx[3][0];
        pos[1] = mtx[3][1];
        pos[2] = mtx[3][2];
        outPos[0] = pos[0];
        outPos[2] = pos[2];
    }
    float speed;
    switch (g_magSystem.getPcState()) {
    case 6:
        if (g_magSystem.getPcHealthStat() != 0) {
            speed = 2.575f;
        } else {
            speed = 26.0f / 7.0f;
        }
        break;
    case 7:
        if (g_magSystem.getPcHealthStat() != 0) {
            speed = 2.575f;
        } else {
            speed = 90.0f / 13.0f;
        }
        break;
    case 8:
        speed = 2.5f;
        break;
    default:
        speed = 0.0f;
        break;
    }
    float lead = speed * 3.0f;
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

extern "C" void taskClockInit(GamTaskBase *arg0)
{
    unsigned int t;

    arg0->m_running = 0;
    g_gamMan.m_sysTime = (unsigned int)((float)(g_gamMan.m_vcount * 1000) / 25.0f);
    t = g_gamMan.m_sysTime;
    arg0->m_now = t;
    arg0->m_prev = t;
    arg0->m_unk10 = t;
    arg0->m_total = 0;
    arg0->m_stopTotal = 0;
    arg0->m_stepCount = 0;
    arg0->m_unk1C = 0;
    arg0->m_elapsedMs = 0;
    arg0->m_stepTime = 0;
    arg0->m_pausedTotal = 0;
}

extern "C" void taskClockStart(GamTaskBase *arg0)
{
    if (arg0->m_running == 0) {
        taskClockRead(arg0);
        arg0->m_pausedTotal += arg0->m_total - arg0->m_stopTotal;
    }
    arg0->m_running = (void *)1;
}

extern "C" void taskClockStop(GamTaskBase *arg0)
{
    if (arg0->m_running != 0) {
        taskClockRead(arg0);
        arg0->m_stopTotal = arg0->m_total;
    }
    arg0->m_running = 0;
}

extern "C" void taskClockRead(GamTaskBase *arg0)
{
    unsigned int cur;
    unsigned int prev;
    unsigned int diff;

    arg0->m_prev = arg0->m_now;
    g_gamMan.getSysTime();
    cur = g_gamMan.m_sysTime;
    prev = (unsigned int)arg0->m_prev;
    diff = (cur < prev) ? (prev - cur) : (cur - prev);
    arg0->m_now = cur;
    arg0->m_total += diff;
}

extern "C" void taskClockStep(GamTaskBase *arg0)
{
    int temp_a0;

    arg0->m_stepCount = arg0->m_stepCount + 1;
    taskClockRead(arg0);
    if (arg0->m_running != 0) {
        temp_a0 = arg0->m_elapsedMs;
        arg0->m_unk1C = temp_a0;
        arg0->m_elapsedMs = arg0->m_total - arg0->m_pausedTotal;
        arg0->m_stepTime = temp_a0;
    }
}

extern "C" void taskSetNo(GamTaskBase *arg0, unsigned int arg1)
{
    if ((arg0->m_running != 0) && (arg1 >= (unsigned int)arg0->m_stepTime)) {
        arg0->m_stepTime = arg1;
    }
}

extern "C" void func_00204090(GamTaskBase *arg0)
{
    if (arg0->m_running != 0) {
        arg0->m_stepTime = arg0->m_elapsedMs;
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
    int fd;

    sprintf(path, "host0:main.ee.elf");
    do {
        fd = sceOpen(path, 1);
    } while (fd < 0);
    sceClose(fd);
    rxGsVSync(0);
    LoadExecPS2(path, 0, 0);
}

extern "C" void _$_9MagSystem(MagSystem *, int);

extern "C" void func_002041F8(int arg0, int arg1)
{
    if (arg1 == 0xFFFF && arg0 == 1) __9BedMemory(&g_bedMemory);
    if (arg1 == 0xFFFF && arg0 == 1) __9MagSystem(&g_magSystem);
    if (arg1 == 0xFFFF && arg0 == 1) __6GamMan(&g_gamMan);
    if (arg1 == 0xFFFF && arg0 == 1) taskManCtor(&g_gamTaskMan);
    if (arg1 == 0xFFFF && arg0 == 1) scrManInit(&g_scrMan);
    if (arg1 == 0xFFFF && arg0 == 1) __10EmyManager(&g_emyManager);
    if (arg1 == 0xFFFF && arg0 == 1) sndCtor(&g_sndMan);
    if (arg1 == 0xFFFF && arg0 == 1) movieCtor(&g_rxMpegPlayer);

    if (arg1 == 0xFFFF && arg0 == 0) movieDtor(&g_rxMpegPlayer, 2);
    if (arg1 == 0xFFFF && arg0 == 0) sndDtor(&g_sndMan, 2);
    if (arg1 == 0xFFFF && arg0 == 0) dtor_10EmyManager(&g_emyManager, 2);
    if (arg1 == 0xFFFF && arg0 == 0) scrManDtor(&g_scrMan, 2);
    if (arg1 == 0xFFFF && arg0 == 0) taskManDtor(&g_gamTaskMan, 2);
    if (arg1 == 0xFFFF && arg0 == 0) _$_6GamMan(&g_gamMan, 2);
    if (arg1 == 0xFFFF && arg0 == 0) _$_9MagSystem(&g_magSystem, 2);
    if (arg1 == 0xFFFF && arg0 == 0) destroy__9BedMemory(&g_bedMemory);
}

extern "C" void func_0020439C()
{
    func_002041F8(1, 0xFFFF);
}

extern "C" void func_002043BC()
{
    func_002041F8(0, 0xFFFF);
}
