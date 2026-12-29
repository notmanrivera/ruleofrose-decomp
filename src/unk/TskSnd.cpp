#include "include_asm.h"
#include "unk/TskSnd.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "sdk/string.h"
#include "snd/sndman.h"
extern int (TskSnd::* const s_sndTaskExecFunc)();
extern int (TskSnd::* const s_sndTaskFadeSeFunc)(int, int);
extern int (TskSnd::* const s_sndTaskFadeStreamFunc)(int, int);
extern int (TskSnd::* const s_sndTaskFadeMasterFunc)(int, int);
extern int (TskSnd::* const s_sndTaskFadeSeMasterFunc)(int, int);
extern int (TskSnd::* const s_sndTaskFadeStrMasterFunc)(int, int);
extern int (TskSnd::* const s_sndTaskPlaySeFunc)(int, int);
extern int (TskSnd::* const s_sndTaskOpenStreamFunc)(int, int);
extern int (TskSnd::* const s_sndTaskStopLateFunc)(int, int);
extern int (TskSnd::* const s_sndTaskNoopFunc)(int, int);
#include "unk/TskMsgMan.h"
extern GamTaskMan g_gamTaskMan;
struct SndMan;
extern "C" int sndGetStreamState(SndMan *, int);
static inline GamSndMan *getSnd(GamMan *gamMan) { return (GamSndMan *)gamMan->m_snd; }

extern "C" void func_001F8FB8(void) {
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskExecFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskFadeSeFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskFadeStreamFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskFadeMasterFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskFadeSeMasterFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskFadeStrMasterFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskPlaySeFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskOpenStreamFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskStopLateFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", s_sndTaskNoopFunc);

TskSnd::TskSnd(unsigned int mode, GamSndMessage *msg)
{
    *(GamSndMessage *)&m_id = *msg;
    m_maxCnt = m_frames;
    m_cnt = 0;
    m_func = s_sndTaskExecFunc;
    m_mode = mode;
    switch (mode) {
    case 0:
        m_func2C = s_sndTaskFadeSeFunc;
        break;
    case 1:
        m_func2C = s_sndTaskFadeStreamFunc;
        break;
    case 2:
        m_func2C = s_sndTaskFadeMasterFunc;
        break;
    case 3:
        m_func2C = s_sndTaskFadeSeMasterFunc;
        break;
    case 4:
        m_func2C = s_sndTaskFadeStrMasterFunc;
        break;
    case 5:
        m_func2C = s_sndTaskPlaySeFunc;
        break;
    case 7:
        strncpy(m_name04, (const char *)msg->m_name, 0x1B);
        m_func2C = s_sndTaskOpenStreamFunc;
        break;
    case 6:
        if (gamSndSeMessage(getSnd(&g_gamMan), m_id, 0x16, 0) != 0) {
            m_func2C = s_sndTaskStopLateFunc;
        } else {
            m_func2C = s_sndTaskNoopFunc;
        }
        break;
    }
    m_state = 0x64;
}

int TskSnd::exec(int, int, void *)
{
    return (this->*m_func)();
}

void TskSnd::term()
{
    int targetVol;
    int off = 0x18E00;

    if (m_mode == 2) {
        targetVol = m_val84;
        gamSndCommand((GamSndMan *)((int)&g_gamMan + off), 0xD, targetVol, targetVol, 0, -1);
    }
}

extern "C" float sndFadeGetRatio(TskSnd *self)
{
    float fadeRatio;
    int maxCnt;

    maxCnt = self->m_maxCnt;
    fadeRatio = 0.0f;
    if (maxCnt > 0) {
        fadeRatio = (float) self->m_cnt / (float) maxCnt;
    }
    return fadeRatio;
}

extern "C" int tskSndFade(TskSnd *self)
{
    switch (self->m_state) {
    case 0x64: {
        float ratio = sndFadeGetRatio(self);
        float inv = 1.0f - ratio;
        self->m_cnt++;
        int volLeft = (int)((float)self->m_val84 * ratio + (float)self->m_startL * inv);
        int volRight = (int)((float)self->m_val88 * ratio + (float)self->m_startR * inv);
        return (self->*(self->m_func2C))(volLeft, volRight);
    }
    case 0x65:
        return 1;
    default:
        return 0;
    }
}

extern "C" int sndFadeSe(TskSnd *self, int volLeft, int volRight)
{
    if (volLeft == 0 && volRight == 0) {
        gamSndSeMessage(getSnd(&g_gamMan), self->m_id, 1, 0);
    }
    if (gamSndSetSeVolume(getSnd(&g_gamMan), self->m_id, self->m_hnd, volLeft, volRight) != 0 && self->m_cnt <= self->m_maxCnt) {
        return 0;
    }
    return 1;
}

extern "C" int sndFadeStream(TskSnd *self, int volLeft, int volRight)
{
    if (volLeft == 0 && volRight == 0) {
        if (self->m_fadeMode != 0) {
            gamSndStreamMessage(getSnd(&g_gamMan), self->m_id, 0x17, 0);
        } else {
            gamSndStreamMessage(getSnd(&g_gamMan), self->m_id, 1, 0);
        }
        return 1;
    }
    if (gamSndSetStreamVolume(getSnd(&g_gamMan), self->m_id, self->m_hnd, volLeft, volRight) != 0 && self->m_cnt <= self->m_maxCnt) {
        return 0;
    }
    return 1;
}

extern "C" int sndFadeMaster(TskSnd *self, int volLeft, int volRight)
{
    int off = 0x18E00;

    gamSndCommand((GamSndMan *)((int)&g_gamMan + off), 0xD, volLeft, volRight, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int sndFadeSeMaster(TskSnd *self, int volLeft, int volRight)
{
    int off = 0x18E00;

    gamSndCommand((GamSndMan *)((int)&g_gamMan + off), 0xE, volLeft, volRight, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int sndFadeStreamMaster(TskSnd *self, int volLeft, int volRight)
{
    int off = 0x18E00;

    gamSndCommand((GamSndMan *)((int)&g_gamMan + off), 0xF, volLeft, volRight, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int sndFadeGetTarget(TskSnd *self, int *outLeft, int *outRight)
{
    *outLeft = self->m_val84;
    *outRight = self->m_val88;
    return 0;
}

extern "C" int sndFadePlaySe(TskSnd *self)
{
    gamSndPlaySe(getSnd(&g_gamMan), self->m_id, self->m_val84, self->m_val88, self->m_pitch, self->m_reverb, 0, 0);
    return 1;
}

extern "C" int sndFadeOpenStream(TskSnd *self)
{
    if (sndGetStreamState(&g_sndMan, self->m_hnd) != -1) {
        sndStopStream(&g_sndMan, self->m_hnd);
        return 0;
    }
    sndOpenStreamIn(&g_sndMan, self->m_name04, self->m_streamType, self->m_slotId, self->m_fadeMode);
    if (self->m_fadeMode != 0) {
        sndSetStreamLoop(&g_sndMan, self->m_slotId, 1);
    }
    return 1;
}

extern "C" int tskSndStopLate(TskSnd *self)
{
    GamSndMessage msg;

    if (self->m_cnt++ >= self->m_maxCnt) {
        msg.m_volL = 0;
        msg.m_volR = 0;
        msg.m_frames = 10;
        gamSndSeMessage(getSnd(&g_gamMan), self->m_id, 0x13, &msg);
        return 1;
    }
    return 0;
}

extern "C" int func_001F97C0()
{
    return 1;
}

extern "C" void taskAddFrameFunc(int funcPtr, int prioOffset)
{
    int prio = g_gamTaskMan.m_base.m_stepCount + prioOffset;
    CmnITask *task = new TskGenFrameFunc(1, (void *)funcPtr, 0);
    taskAdd(&g_gamTaskMan, 1, prio, 1, 0, task, 0, 0, 1);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA70);
