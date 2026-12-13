#include "ror.h"
#include "include_asm.h"
#include "mnu/mnucommon.h"

extern "C" int func_001A074C(MnuSub104 *self);
extern "C" int func_001A0788(MnuSub104 *self, int arg1);
extern "C" int func_001A0860(MnuSub104 *self);
extern "C" void func_001A08D4(MnuSub104 *self);
extern "C" void func_001A0950(MnuSub104 *self);
extern "C" void func_001A0BDC(MnuSub104 *self, int arg1);
extern "C" int func_001A0BE4(MnuSub104 *self, int arg1);
extern "C" void *alloc__9BedMemoryiPCciii(void *, int, const char *, int, int, int);
extern char D_006E9800[];

extern "C" int func_001A066C(MnuSub104 *self)
{
    self->m_open = 0;
    return func_001A0860(self);
}


extern "C" void func_001A0684(MnuSub104 *arg0, int arg1)
{
    func_001A074C(arg0);
    if (arg1 & 1) {
        return __builtin_delete((void *)arg0);
    }
}


extern "C" int func_001A06D4(MnuSub104 *self, int arg1)
{
    return func_001A0788(self, arg1);
}


extern "C" int func_001A06E8(MnuSub104 *self)
{
    if (self->m_open == 1) {
        return -1;
    }

    register int initialValue PS2_REG("$5") = 100;
    register int bound PS2_REG("$2") = 0x7FFF;
    register int noSelection PS2_REG("$3") = -1;
    do {
        do {
            self->m_unk5C = bound;
            self->m_open = 1;
            self->m_active = 0;
        } while (0);
        self->m_unk60 = noSelection;
        self->m_unk58 = initialValue;
        self->m_unk68 = 0;
        self->m_step = 0;
        self->m_mode = 0;
        self->m_subStep = 0;
    } while (0);
    self->m_unk54 = initialValue;
    func_001A08D4(self);
    return 0;
}


extern "C" int func_001A074C(MnuSub104 *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    func_001A0950(self);
    self->m_open = 0;
    return 0;
}


extern "C" int func_001A0788(MnuSub104 *self, int arg1)
{
    int r = 0;
    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_step) {
    case 0:
        self->m_step = 1;
        break;
    case 1:
        self->m_step = 2;
        break;
    case 2:
        if (self->m_mode == 0) {
            switch (func_001A0BE4(self, arg1)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
        }
        func_001A0BDC(self, arg1);
        break;
    case 4:
        self->m_step = 5;
    case 3:
    case 5:
    default:
        r = 1;
        break;
    }
    return r;
}


extern "C" int func_001A0860(MnuSub104 *self)
{
    for (int i = 0; i < 7; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max[0] = 1;
    self->m_unk6C = 0;
    self->m_max[1] = 2;
    self->m_active = 0;
    self->m_max[2] = 2;
    self->m_unk60 = -1;
    int i = 0;
    for (register int count PS2_REG("$4") = 31; count >= 0; --count) {
        self->m_lines[i++] = 0;
    }
    return 0;
}


extern "C" void func_001A08D4(MnuSub104 *self)
{
    if (self->m_lines[0] == 0) {
        for (int i = 0; i < 32; i++) {
            self->m_lines[i] = alloc__9BedMemoryiPCciii(D_006E9800, 0x20, "mnu/mnuselect.cpp", 0xB5, 0, 2);
        }
    }
}
