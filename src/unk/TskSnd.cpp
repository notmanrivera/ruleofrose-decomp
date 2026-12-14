#include "include_asm.h"
#include "unk/TskSnd.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "sdk/string.h"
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
extern GamTaskMan D_007A3D80;
struct Buf40_97C8 {
    char m_data[0x40];
};
extern "C" void func_001F4088(CmnITask *, int, void *, int);
struct SndMan;
extern SndMan D_007B2580;
extern "C" int func_001800D0(SndMan *, int);
extern "C" void func_001801C8(SndMan *, int);
extern "C" int func_0017FD58(SndMan *, char *, int, int, int);
extern "C" void func_00180078(SndMan *, int, int);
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
        if (func_001E5E58(getSnd(&D_007812C0), m_unk80, 0x16, 0) != 0) {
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
        func_001E6734((GamSndMan *)((int)&D_007812C0 + off), 0xD, temp_a2, temp_a2, 0, -1);
    }
}

extern "C" float func_001F9294(TskSnd *self)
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

extern "C" int func_001F92C8(TskSnd *self)
{
    switch (self->m_unk40) {
    case 0x64: {
        float t = func_001F9294(self);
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

extern "C" int func_001F93D8(TskSnd *self, int arg1, int arg2)
{
    if (arg1 == 0 && arg2 == 0) {
        func_001E5E58(getSnd(&D_007812C0), self->m_unk80, 1, 0);
    }
    if (func_001E63C0(getSnd(&D_007812C0), self->m_unk80, self->m_unk8C, arg1, arg2) != 0 && self->m_cnt <= self->m_maxCnt) {
        return 0;
    }
    return 1;
}

extern "C" int func_001F9484(TskSnd *self, int arg1, int arg2)
{
    if (arg1 == 0 && arg2 == 0) {
        if (self->m_unkA8 != 0) {
            func_001E5660(getSnd(&D_007812C0), self->m_unk80, 0x17, 0);
        } else {
            func_001E5660(getSnd(&D_007812C0), self->m_unk80, 1, 0);
        }
        return 1;
    }
    if (func_001E5C40(getSnd(&D_007812C0), self->m_unk80, self->m_unk8C, arg1, arg2) != 0 && self->m_cnt <= self->m_maxCnt) {
        return 0;
    }
    return 1;
}

extern "C" int func_001F9550(TskSnd *self, int arg1, int arg2)
{
    int off = 0x18E00;

    func_001E6734((GamSndMan *)((int)&D_007812C0 + off), 0xD, arg1, arg2, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int func_001F95A8(TskSnd *self, int arg1, int arg2)
{
    int off = 0x18E00;

    func_001E6734((GamSndMan *)((int)&D_007812C0 + off), 0xE, arg1, arg2, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int func_001F9600(TskSnd *self, int arg1, int arg2)
{
    int off = 0x18E00;

    func_001E6734((GamSndMan *)((int)&D_007812C0 + off), 0xF, arg1, arg2, 0, -1);
    return self->m_cnt > self->m_maxCnt;
}

extern "C" int func_001F9658(TskSnd *self, int *arg1, int *arg2)
{
    *arg1 = self->m_val84;
    *arg2 = self->m_val88;
    return 0;
}

extern "C" int func_001F9670(TskSnd *self)
{
    func_001E50C8(getSnd(&D_007812C0), self->m_unk80, self->m_val84, self->m_val88, self->m_unk98, self->m_unk90, 0, 0);
    return 1;
}

extern "C" int func_001F96C0(TskSnd *self)
{
    if (func_001800D0(&D_007B2580, self->m_unk8C) != -1) {
        func_001801C8(&D_007B2580, self->m_unk8C);
        return 0;
    }
    func_0017FD58(&D_007B2580, self->m_name04, self->m_unkAC, self->m_unkB0, self->m_unkA8);
    if (self->m_unkA8 != 0) {
        func_00180078(&D_007B2580, self->m_unkB0, 1);
    }
    return 1;
}

extern "C" int func_001F974C(TskSnd *self)
{
    GamSndMessage msg;

    if (self->m_cnt++ >= self->m_maxCnt) {
        msg.m_unk04 = 0;
        msg.m_unk08 = 0;
        msg.m_unk14 = 10;
        func_001E5E58(getSnd(&D_007812C0), self->m_unk80, 0x13, &msg);
        return 1;
    }
    return 0;
}

extern "C" int func_001F97C0()
{
    return 1;
}

extern "C" void func_001F97C8(void *arg0, int arg1)
{
    int prio = D_007A3D80.m_base.m_prio + arg1;
    CmnITask *task = (CmnITask *)new Buf40_97C8;
    func_001F4088(task, 1, arg0, 0);
    func_001E71FC(&D_007A3D80, 1, prio, 1, 0, task, 0, 0, 1);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskSnd", D_002FEA70);
