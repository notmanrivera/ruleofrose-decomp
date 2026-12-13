#include "include_asm.h"
#include "sdk/string.h"
#include "unk/SeManager.h"

extern "C" void func_001F6CB8(DisplayMessage *self)
{
    int temp_v0;
    int temp_v1;

    temp_v0 = self->m_unk88;
    temp_v1 = temp_v0 - 1;
    if (temp_v0 != 0) {
        self->m_unk88 = temp_v1;
        if (temp_v1 == 0) {
            func_001CF95C(&D_007812C0);
        }
    }
}

extern "C" void func_001F6CEC(DisplayMessage *self)
{
    self->m_unk84 = -1;
    self->m_unk80 = 0;
    self->m_unk88 = 0;
    func_001CF95C(&D_007812C0);
}

extern "C" void func_001F6D20(DisplayMessage *self, char *str)
{
    self->m_unk00[self->m_unk80] = str;
    self->m_unk00[self->m_unk80][strlen(str)] = 0;
    self->m_unk80++;
}

extern "C" void func_001F6D84(DisplayMessage *self)
{
    self->m_unk80 = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE738);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE748);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE758);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE770);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE780);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE790);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE7A0);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE7B0);

extern "C" void func_001F6D8C(DisplayMessage *self, void *arg1)
{
    BgIter iter;
    func_001FCA84(&iter, arg1);
    self->m_unk80 = 0;
    self->m_unk88 = 0;
    self->m_unk84 = -1;
    while (func_001FCCF4(&iter, "strings")) {
        func_001F6D20(self, func_001FCDB8(&iter));
    }
    func_001FCAAC(&iter, 2);
}

extern "C" void func_001F6DFC(DisplayMessage *self, int idx, int timer)
{
    if (idx < -1) {
        idx = -1;
    }
    if (self->m_unk84 != idx) {
        func_001CF95C(&D_007812C0);
        if (idx >= 0 && idx < self->m_unk80) {
            GamMsgRect rect;
            rect.m_x = 0x20;
            rect.m_y = 0x140;
            rect.m_w = 0xFFFF;
            rect.m_h = 0x1C0;
            rect.m_unk10 = 0x50;
            rect.m_unk14 = 0;
            rect.m_unk18 = 0;
            rect.m_unk1C = 0;
            func_001CF7D0(&D_007812C0, &rect);
            func_001CF854(&D_007812C0, self->m_unk00[idx], 0, 0xB4);
            self->m_unk88 = timer;
        } else {
            idx = -1;
        }
        self->m_unk84 = idx;
    }
}

extern "C" void func_001F6EDC(SeManager *self)
{
    self->m_count = 0;
    self->m_vtable = &_vt$9SeManager;
}

SeManager::~SeManager()
{
    SeManager *self = this;
    self->m_vtable = &_vt$9SeManager;
    func_001F723C(self);
}
