#include "include_asm.h"
#include "sdk/string.h"
#include "unk/SeManager.h"

extern "C" void displayMessageTick(DisplayMessage *self)
{
    int temp_v0;
    int temp_v1;

    temp_v0 = self->m_timer;
    temp_v1 = temp_v0 - 1;
    if (temp_v0 != 0) {
        self->m_timer = temp_v1;
        if (temp_v1 == 0) {
            gamCloseMessage(&D_007812C0);
        }
    }
}

void DisplayMessage::reset()
{
    m_curLineIdx = -1;
    m_lineNum = 0;
    m_timer = 0;
    gamCloseMessage(&D_007812C0);
}

void DisplayMessage::addLine(char *str)
{
    m_lines[m_lineNum] = str;
    m_lines[m_lineNum][strlen(str)] = 0;
    m_lineNum++;
}

void DisplayMessage::clearLines()
{
    m_lineNum = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE738);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE748);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE758);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE770);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE780);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE790);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE7A0);

INCLUDE_RODATA("asm/nonmatchings/unk/SeManager", D_002FE7B0);

extern "C" void displayLoadMessages(DisplayMessage *self, void *arg1)
{
    BgIter iter;
    chunkOpen(&iter, arg1);
    self->m_lineNum = 0;
    self->m_timer = 0;
    self->m_curLineIdx = -1;
    while (chunkFind(&iter, "strings")) {
        self->addLine(chunkGetData(&iter));
    }
    chunkDtor(&iter, 2);
}

extern "C" void displayShowMessage(DisplayMessage *self, int idx, int timer)
{
    if (idx < -1) {
        idx = -1;
    }
    if (self->m_curLineIdx != idx) {
        gamCloseMessage(&D_007812C0);
        if (idx >= 0 && idx < self->m_lineNum) {
            GamMsgRect rect;
            rect.m_x = 0x20;
            rect.m_y = 0x140;
            rect.m_w = 0xFFFF;
            rect.m_h = 0x1C0;
            rect.m_texH = 0x50;
            rect.m_unk14 = 0;
            rect.m_unk18 = 0;
            rect.m_unk1C = 0;
            gamSetMessageRect(&D_007812C0, &rect);
            gamShowMessage(&D_007812C0, self->m_lines[idx], 0, 0xB4);
            self->m_timer = timer;
        } else {
            idx = -1;
        }
        self->m_curLineIdx = idx;
    }
}

extern "C" void __9SeManager(SeManager *self)
{
    self->m_count = 0;
    self->m_vtable = &_vt$9SeManager;
}

SeManager::~SeManager()
{
    SeManager *self = this;
    self->m_vtable = &_vt$9SeManager;
    seStopAll(self);
}
