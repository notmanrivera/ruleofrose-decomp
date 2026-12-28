#include "include_asm.h"
#include "unk/TskSnd.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "sdk/string.h"
#include "snd/sndman.h"
extern int (TskSnd::* const D_002FEA00)();
extern int (TskSnd::* const D_002FEA08)(int, int);
extern int (TskSnd::* const D_002FEA10)(int, int);
extern int (TskSnd::* const D_002FEA18)(int, int);
extern int (TskSnd::* const D_002FEA20)(int, int);
extern int (TskSnd::* const D_002FEA28)(int, int);
extern int (TskSnd::* const D_002FEA30)(int, int);
extern int (TskSnd::* const D_002FEA38)(int, int);
extern int (TskSnd::* const D_002FEA40)(int, int);
extern int (TskSnd::* const D_002FEA48)(int, int);
#include "unk/TskMsgMan.h"
extern GamTaskMan D_007A3D80;
struct SndMan;
extern "C" int sndGetStreamState(SndMan *, int);
static inline GamSndMan *getSnd(GamMan *g) { return (GamSndMan *)g->m_snd; }

extern "C" void func_001F8FB8(void) {
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA00);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA08);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA10);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA18);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA20);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA28);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA30);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA38);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA40);

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA48);

TskSnd::TskSnd(unsigned int mode, GamSndMessage *msg)
{
    *(GamSndMessage *)&m_unk80 = *msg;
    m_maxCnt = m_unk94;
    m_cnt = 0;
    m_func = D_002FEA00;
    m_mode = mode;
    switch (mode) {
    case 0:
        m_func2C = D_002FEA08;
        break;
    case 1:
        m_func2C = D_002FEA10;
        break;
    case 2:
        m_func2C = D_002FEA18;
        break;
    case 3:
        m_func2C = D_002FEA20;
        break;
    case 4:
        m_func2C = D_002FEA28;
        break;
    case 5:
        m_func2C = D_002FEA30;
        break;
    case 7:
        strncpy(m_name04, (const char *)msg->m_unk1C, 0x1B);
        m_func2C = D_002FEA38;
        break;
    case 6:
        if (gamSndSeMessage(getSnd(&D_007812C0), m_unk80, 0x16, 0) != 0) {
            m_func2C = D_002FEA40;
        } else {
            m_func2C = D_002FEA48;
        }
        break;
    }
    m_unk40 = 0x64;
}

int TskSnd::exec(int, int, void *)
{
    return (this->*m_func)();
}

void TskSnd::term()
{
    int temp_a2;
    int off = 0x18E00;

    if (m_mode == 2) {
        temp_a2 = m_val84;
        gamSndCommand((GamSndMan *)((int)&D_007812C0 + off), 0xD, temp_a2, temp_a2, 0, -1);
    }
}

extern "C" float sndFadeGetRatio(TskSnd *self)
{
    float var_f0;
    int temp_v0;

    temp_v0 = self->m_maxCnt;
    var_f0 = 0.0f;
    if (temp_v0 > 0) {
        var_f0 = (float) self->m_cnt / (float) temp_v0;
    }
    return var_f0;
}

extern "C" int tskSndFade(TskSnd *self)
{
    switch (self->m_unk40) {
    case 0x64: {
        float t = sndFadeGetRatio(self);
        float inv = 1.0f - t;
        self->m_cnt++;
        int v1 = (int)((float)self->m_val84 * t + (float)self->m_unkA0 * inv);
        int v2 = (int)((float)self->m_val88 * t + (float)self->m_unkA4 * inv);
        return (self->*(self->m_func2C))(v1, v2);
    }
    case 0x65:
        return 1;
    default:
        return 0;
    }
}

extern "C" int sndFadeSe(TskSnd *self, int arg1, int arg2)
{
    if (arg1 == 0 && arg2 == 0) {
        gamSndSeMessage(getSnd(&D_007812C0), self->m_unk80, 1, 0);
    }
    if (gamSndSetSeVolume(getSnd(&D_007812C0), self->m_unk80, self->m_unk8C, arg1, arg2) != 0 && self->m_cnt <= self->m_maxCnt) {
        return 0;
    }
    return 1;
}

extern "C" int sndFadeStream(TskSnd *self, int arg1, int arg2)
{
    if (arg1 == 0 && arg2 == 0) {
        if (self->m_unkA8 != 0) {
            gamSndStreamMessage(getSnd(&D_007812C0), self->m_unk80, 0x17, 0);
        } else {
            gamSndStreamMessage(getSnd(&D_007812C0), self->m_unk80, 1, 0);
        }
        return 1;
    }
    if (gamSndSetStreamVolume(getSnd(&D_007812C0), self->m_unk80, self->m_unk8C, arg1, arg2) != 0 && self->m_cnt <= self->m_maxCnt) {
        return 0;
    }
    return 1;
}

extern "C" int sndFadeMaster(TskSnd *self, int arg1, int arg2)
{
    int off = 0x18E00;

    gamSndCommand((GamSndMan *)((int)&D_007812C0 + off), 0xD, arg1, arg2, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int sndFadeSeMaster(TskSnd *self, int arg1, int arg2)
{
    int off = 0x18E00;

    gamSndCommand((GamSndMan *)((int)&D_007812C0 + off), 0xE, arg1, arg2, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int sndFadeStreamMaster(TskSnd *self, int arg1, int arg2)
{
    int off = 0x18E00;

    gamSndCommand((GamSndMan *)((int)&D_007812C0 + off), 0xF, arg1, arg2, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int sndFadeGetTarget(TskSnd *self, int *arg1, int *arg2)
{
    *arg1 = self->m_val84;
    *arg2 = self->m_val88;
    return 0;
}

extern "C" int sndFadePlaySe(TskSnd *self)
{
    gamSndPlaySe(getSnd(&D_007812C0), self->m_unk80, self->m_val84, self->m_val88, self->m_unk98, self->m_unk90, 0, 0);
    return 1;
}

extern "C" int sndFadeOpenStream(TskSnd *self)
{
    if (sndGetStreamState(&D_007B2580, self->m_unk8C) != -1) {
        sndStopStream(&D_007B2580, self->m_unk8C);
        return 0;
    }
    sndOpenStreamIn(&D_007B2580, self->m_name04, self->m_unkAC, self->m_unkB0, self->m_unkA8);
    if (self->m_unkA8 != 0) {
        sndSetStreamLoop(&D_007B2580, self->m_unkB0, 1);
    }
    return 1;
}

extern "C" int tskSndStopLate(TskSnd *self)
{
    GamSndMessage msg;

    if (self->m_cnt++ >= self->m_maxCnt) {
        msg.m_unk04 = 0;
        msg.m_unk08 = 0;
        msg.m_unk14 = 10;
        gamSndSeMessage(getSnd(&D_007812C0), self->m_unk80, 0x13, &msg);
        return 1;
    }
    return 0;
}

extern "C" int func_001F97C0()
{
    return 1;
}

extern "C" void taskAddFrameFunc(int arg0, int arg1)
{
    int prio = D_007A3D80.m_base.m_stepCount + arg1;
    CmnITask *task = new TskGenFrameFunc(1, (void *)arg0, 0);
    taskAdd(&D_007A3D80, 1, prio, 1, 0, task, 0, 0, 1);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA70);
