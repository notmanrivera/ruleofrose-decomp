#include "include_asm.h"
#include "sdk/string.h"
#include "unk/SeManager.h"

extern "C" void displayMessageTick(DisplayMessage *self)
{
    int timer;
    int nextTimer;

    timer = self->m_timer;
    nextTimer = timer - 1;
    if (timer != 0) {
        self->m_timer = nextTimer;
        if (nextTimer == 0) {
            gamCloseMessage(&g_gamMan);
        }
    }
}

void DisplayMessage::reset()
{
    m_curLineIdx = -1;
    m_lineNum = 0;
    m_timer = 0;
    gamCloseMessage(&g_gamMan);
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

extern "C" void displayLoadMessages(DisplayMessage *self, void *chunkData)
{
    BgIter iter;
    chunkOpen(&iter, chunkData);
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
        gamCloseMessage(&g_gamMan);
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
            gamSetMessageRect(&g_gamMan, &rect);
            gamShowMessage(&g_gamMan, self->m_lines[idx], 0, 0xB4);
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
