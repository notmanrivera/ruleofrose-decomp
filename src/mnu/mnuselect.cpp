#include "ror.h"
#include "include_asm.h"
#include "mnu/mnucommon.h"
#include "bed/bedmemory.h"
#include "game/gamstat.h"

extern "C" int mnuSelectClose(MnuSelect *self);
extern "C" int mnuSelectRun(MnuSelect *self, int padArg);
extern "C" int mnuSelectClear(MnuSelect *self);
extern "C" void mnuSelectAllocLines(MnuSelect *self);
extern "C" void mnuSelectFreeLines(MnuSelect *self);

extern "C" int mnuSelectCtor(MnuSelect *self)
{
    self->m_open = 0;
    return mnuSelectClear(self);
}


extern "C" void mnuSelectDtor(MnuSelect *self, int flags)
{
    mnuSelectClose(self);
    if (flags & 1) {
        return __builtin_delete((void *)self);
    }
}


extern "C" int mnuSelectStep(MnuSelect *self, int padArg)
{
    return mnuSelectRun(self, padArg);
}


extern "C" int mnuSelectOpen(MnuSelect *self)
{
    if (self->m_open == 1) {
        return -1;
    }

    register int initialValue PS2_REG("$5") = 100;
    register int bound PS2_REG("$2") = 0x7FFF;
    register int noSelection PS2_REG("$3") = -1;
    do {
        do {
            self->m_winZ = bound;
            self->m_open = 1;
            self->m_active = 0;
        } while (0);
        self->m_winId = noSelection;
        self->m_winY = initialValue;
        self->m_isHoriz = 0;
        self->m_step = 0;
        self->m_mode = 0;
        self->m_subStep = 0;
    } while (0);
    self->m_winX = initialValue;
    mnuSelectAllocLines(self);
    return 0;
}


extern "C" int mnuSelectClose(MnuSelect *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    mnuSelectFreeLines(self);
    self->m_open = 0;
    return 0;
}


extern "C" int mnuSelectRun(MnuSelect *self, int padArg)
{
    int stepResult = 0;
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
            switch (mnuSelectRunChoice(self, (const BedPad *)padArg)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
        }
        func_001A0BDC(self, padArg);
        break;
    case 4:
        self->m_step = 5;
    case 3:
    case 5:
    default:
        stepResult = 1;
        break;
    }
    return stepResult;
}


extern "C" int mnuSelectClear(MnuSelect *self)
{
    for (int i = 0; i < 7; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max[0] = 1;
    self->m_lineMask = 0;
    self->m_max[1] = 2;
    self->m_active = 0;
    self->m_max[2] = 2;
    self->m_winId = -1;
    int i = 0;
    for (register int count PS2_REG("$4") = 31; count >= 0; --count) {
        self->m_lines[i++] = 0;
    }
    return 0;
}


extern "C" void mnuSelectAllocLines(MnuSelect *self)
{
    if (self->m_lines[0] == 0) {
        for (int i = 0; i < 32; i++) {
            self->m_lines[i] = g_bedMemory.alloc(0x20, "mnu/mnuselect.cpp", 0xB5, 0, 2);
        }
    }
}
