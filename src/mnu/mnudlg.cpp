#include "include_asm.h"
#include "mnu/mnudlg.h"
#include "bed/bedpad.h"
#include "mag/magsystem.h"
#include "sdk/string.h"
#include "snd/sndman.h"
#include "msg/msgman.h"
#include "mnu/mnusvld.h"
#include "bed/bedmemory.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif

extern "C" int mnuMcdRun(MnuMcd *, BedPad *);
extern "C" int mnuMcdStepParts(MnuMcd *, BedPad *);
extern "C" int mnuMcdRunBoot(MnuMcd *, BedPad *);
extern "C" int mnuMcdRunChoosePort(MnuMcd *, BedPad *);
extern "C" int mnuMcdRunCheckSave(MnuMcd *, BedPad *);
extern "C" int mnuMcdHasSaveData(MnuMcd *);
extern "C" int mnuMcdRunCheckLoad(MnuMcd *, BedPad *);
extern "C" int mnuMcdRunCheckOnce(MnuMcd *, BedPad *);
extern "C" int mnuMcdRunSave(MnuMcd *, BedPad *);
extern "C" int mnuMcdRunLoad(MnuMcd *, BedPad *);
extern "C" int mnuMcdStepOp(MnuMcd *self);
extern "C" int mcdHasRoomForSave(McdMan *);
extern "C" void mnuMcdStepTexts(MnuMcd *);
extern BedMemory g_bedMemory;
extern const char D_002F88E0[];
extern const char D_002F8910[];
extern const char D_002F8940[];
extern const char D_002F8970[];
extern const char D_002F89A0[];
extern const char D_002F89D8[];
extern const char D_002F8A10[];
extern const char D_002F8A38[];
extern const char D_002F8A68[];
extern const char D_002F8A90[];
extern const char D_002F8AB8[];
extern const char D_002F8AE8[];

extern "C" int mnuMcdOpen(MnuMcd *);
extern "C" int mnuMcdClose(MnuMcd *);
extern "C" int mnuMcdCheckSums(MnuMcd *, unsigned char *) ASM_NOTHROW;
extern "C" int mnuMcdGetPortState(MnuMcd *, int);
extern "C" int mnuMcdSetPortState(MnuMcd *, int, int);
extern "C" void mnuMcdSetPort(MnuMcd *, int);
extern "C" int mnuMcdRequestOp(MnuMcd *, int, int);
extern "C" int mnuMcdIsOpDone(MnuMcd *);
extern "C" int mnuMcdResetCursors(MnuMcd *);
extern "C" int mnuDlgClose(MnuDlgObj *);

static inline bool checkPortValid(const int &port)
{
    return port < 2;
}

static inline unsigned int padTriggerU(const BedPad *pad) { return pad->m_trigger; }
static inline unsigned int padRepeatU(const BedPad *pad) { return pad->m_repeat; }

extern "C" void mnuSelectFreeLines(MnuSelect *self)
{
    if (self->m_lines[0] != 0) {
        for (int i = 0; i < 32; i++) {
            heapFree(self->m_lines[i]);
            self->m_lines[i] = 0;
        }
    }
}

extern "C" void mnuSelectSetText(MnuSelect *self, const char *text, int flags)
{
    int col = 0;

    if (self->m_open == 0) {
        return;
    }
    if (self->m_active == 1) {
        return;
    }
    self->m_isHoriz = (flags >> 16) & 1;
    self->m_canCancel = (flags >> 18) & 1;
    self->m_active = 1;
    self->m_result = -1;
    self->m_lineMask = flags;
    self->m_lineNum = 0;
    self->m_max[0] = 0;
    if (*text == '#') {
        unsigned char defaultIdx = text[1];
        text += 2;
        if ((unsigned int)(defaultIdx - '0') < 10) {
            self->m_cursor[0] = (char)defaultIdx - '0';
        }
    }
#ifdef ROR_ENHANCE
    text = ror_text(text);
#endif
    for (;;) {
        MnuSelectBody &menu = *self;
        if (*text == 0) {
            break;
        }
        if (strncmp("#0#0", text, 4) == 0) {
            ((char *)menu.m_lines[self->m_lineNum])[col] = 0;
            self->m_lineNum++;
            if (self->m_lineNum >= 32) {
                break;
            }
            text += 4;
            col = 0;
            ((char *)menu.m_lines[self->m_lineNum])[0] = 0;
        } else {
            ((char *)menu.m_lines[self->m_lineNum])[col++] = *text++;
            if (col >= 31) {
                ((char *)menu.m_lines[self->m_lineNum])[col] = 0;
                for (;;) {
                    if (*text == 0) {
                        goto done;
                    }
                    if (strncmp("#0#0", text, 4) == 0) {
                        break;
                    }
                    text++;
                }
            }
        }
    }
done:
    (*((char **)self->m_lines + self->m_lineNum))[col] = 0;
    self->m_lineNum++;
    int count = 0;
    for (int i = 0; i < self->m_lineNum; i++) {
        count += (self->m_lineMask >> i) & 1;
    }
    self->m_max[0] = count;
}

extern "C" int mnuSelectGetResult(MnuSelect *self)
{
    if (self->m_open == 0) {
        return -2;
    }
    return self->m_result;
}

extern "C" void mnuSelectEnd(MnuSelect *self)
{
    if (self->m_open != 0 && self->m_active == 1) {
        self->m_subStep = 4;
    }
}

extern "C" int func_001A0BDC(MnuSelect *self, int theArg)
{
    return 0;
}

extern int g_dlgCursorIdleFrames;                          // frames since the cursor moved
extern int g_dlgCursorLit;                          // the cursor line is lit
extern "C" int s2dMesSetOffset(S2dMes *, int, int, int);
extern "C" int s2dMesSetPos(S2dMes *, int, int, int);
extern "C" int s2dMesSetShown(S2dMes *, int, int);
extern "C" int s2dMesSetAnimated(S2dMes *, int, int);
extern "C" int s2dMesSetTrackNo(S2dMes *, int, int);
extern "C" int s2dMesResetColor(S2dMes *, int);
extern "C" int s2dMesClearFlag2(S2dMes *, int);
extern "C" void sceneGetWindowCharH(MagScene *, int, int *);

extern "C" int mnuSelectRunChoice(MnuSelect *self, const BedPad *thePad)
{
    int done = 0;
    int menu = 0;
    int i;
    int optIdx;
    int moved = 0;
    MagSystem *system = MagSystem::m_current_system;
    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 1;
        g_dlgCursorIdleFrames = 0;
        g_dlgCursorLit = 0;
    case 1:
        if (self->m_active == 1) {
            MagScene *scene = &system->m_scene;
            self->m_winId = sceneOpenWindow(scene, 0x200, 0x100, 0, -1);
            system->setWindowRect(self->m_winId, self->m_winX, self->m_winY, self->m_winZ, 0x200, 0x100);
            sceneSetWindowTexRect(scene, self->m_winId, 0, 0, 0x200, 0x100);
            int *pitch = &self->m_pitch;
            sceneGetWindowCharH(scene, self->m_winId, pitch);
            *pitch = 0x12;
            S2dMes *mes = g_magSystem.m_scene.getS2dMes();
            s2dMesSetOffset(mes, 1, self->m_winX << 4, self->m_winY << 4);
            s2dMesSetPos(mes, 1, 0, 0);
            s2dMesClearFlag2(mes, 1);
            s2dMesResetColor(mes, 1);
            s2dMesSetShown(mes, 1, 1);
            s2dMesSetAnimated(mes, 1, 1);
            s2dMesSetTrackNo(mes, 1, 0);
            moved = 1;
            self->m_subStep = 3;
        }
        break;
    case 3:
        system->setWindowRect(self->m_winId, self->m_winX, self->m_winY, self->m_winZ, 0x200, 0x100);
        s2dMesSetOffset(g_magSystem.m_scene.getS2dMes(), 1, self->m_winX << 4, self->m_winY << 4);
        break;
    case 4: {
        MagScene *scene = &system->m_scene;
        sceneHideWindow(scene, self->m_winId, 1);
        sceneCloseWindow(scene, self->m_winId);
        S2dMes *mes = g_magSystem.m_scene.getS2dMes();
        s2dMesSetShown(mes, 1, 0);
        s2dMesSetAnimated(mes, 1, 0);
        self->m_subStep = 1;
        self->m_active = 0;
        done = 1;
        break;
    }
    }
    if (self->m_active == 0) {
        return done;
    }
    {
        if ((padTriggerU(thePad) >> BEDPAD_BIT_CROSS) & 1) {
            optIdx = 0;
            for (i = 0; i < self->m_lineNum; i++) {
                if ((self->m_lineMask >> i) & 1) {
                    if (self->m_cursor[menu] == optIdx) {
                        self->m_result = i;
                        self->m_subStep = 4;
                        break;
                    }
                    optIdx++;
                }
            }
        } else {
            switch (self->m_isHoriz) {
            case 0:
                if (thePad->m_dpadRepeat & BEDPAD_UP) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (self->m_cursor[menu] > 0) {
                        self->m_cursor[menu] = self->m_cursor[menu] - 1;
                    } else {
                        self->m_cursor[menu] = self->m_max[menu] - 1;
                    }
                }
                if (thePad->m_dpadRepeat & BEDPAD_DOWN) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (self->m_cursor[menu] < self->m_max[menu] - 1) {
                        self->m_cursor[menu] = self->m_cursor[menu] + 1;
                    } else {
                        self->m_cursor[menu] = 0;
                    }
                }
                break;
            case 1:
                if (thePad->m_dpadRepeat & BEDPAD_LEFT) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (self->m_cursor[menu] > 0) {
                        self->m_cursor[menu] = self->m_cursor[menu] - 1;
                    } else {
                        self->m_cursor[menu] = self->m_max[menu] - 1;
                    }
                }
                if (thePad->m_dpadRepeat & BEDPAD_RIGHT) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (self->m_cursor[menu] < self->m_max[menu] - 1) {
                        self->m_cursor[menu] = self->m_cursor[menu] + 1;
                    } else {
                        self->m_cursor[menu] = 0;
                    }
                }
                break;
            }
        }
        if (self->m_canCancel == 1) {
            if ((padTriggerU(thePad) >> BEDPAD_BIT_CIRCLE) & 1) {
                self->m_result = -3;
                self->m_subStep = 4;
            }
        }
        g_dlgCursorLit = 1;
        g_dlgCursorIdleFrames++;
        if (moved != 0 && (moved & 7) != 0 && (moved & 1) != 0) {
            int color = 8;
            int show = 1;
            sceneClearPage(&system->m_scene, self->m_winId);
            switch (self->m_isHoriz) {
            case 0:
                optIdx = 0;
                for (i = 0; i < self->m_lineNum; i++) {
                    color = 8;
                    show = 1;
                    if ((self->m_lineMask >> i) & 1) {
                        MnuSelectBody &lines = *self;
                        if (optIdx == lines.m_cursor[menu]) {
                            show = g_dlgCursorLit != 0;
                            color = 0;
                            s2dMesSetPos(g_magSystem.m_scene.getS2dMes(), 1, 0, (self->m_pitch * optIdx) << 4);
                        }
                        if (show == 1) {
                            system->drawWindowText(self->m_winId, 0x20, self->m_pitch * optIdx, (int)lines.getLine(i), color);
                        }
                        optIdx++;
                    }
                }
                break;
            case 1: {
                int x = 0;
                optIdx = 0;
                for (i = 0; i < self->m_lineNum; i++) {
                    color = 8;
                    show = 1;
                    if ((self->m_lineMask >> i) & 1) {
                        MnuSelectBody &lines = *self;
                        if (i == lines.m_cursor[menu]) {
                            show = g_dlgCursorLit != 0;
                            color = 0;
                            s2dMesSetPos(g_magSystem.m_scene.getS2dMes(), 1, x << 4, 0);
                        }
                        if (show == 1) {
                            system->drawWindowText(self->m_winId, x + 0x20, 0, (int)lines.getLine(i), color);
                        }
                        x += sceneGetTextWidth(&system->m_scene, self->m_winId, lines.getLine(i));
                        optIdx++;
                    }
                }
                break;
            }
            }
        }
    }
    return done;
}

MnuMcd::MnuMcd()
{
    m_open = 0;
    mnuMcdResetCursors(this);
}

MnuMcd::~MnuMcd()
{
    mnuMcdClose(this);
}

extern "C" void mnuMcdInit(MnuMcd *self, int)
{
    self->m_winId0 = -1;
    self->m_winId1 = -1;
    self->m_checkBothPorts = 0;
    mnuMcdOpen(self);
    self->m_active = 1;
    self->m_pollEnable = 0;
    self->m_pollTick = 0;
    for (int i = 0; i < 2; i++) {
        self->m_portState[i] = 0;
    }
    self->m_opState = 0;
    self->m_reqOp = 0;
    self->m_sys = (int)MagSystem::m_current_system;
    mnuMcdSetPort(self, 0);
    self->m_statusFlags = 2;
    self->m_subState = 10;
    self->m_slotState = 0;
    self->m_textKind = 0;
    self->m_busy = 0;
}

extern "C" void mnuMcdTerm(MnuMcd *self)
{
    mnuMcdClose(self);
}

extern "C" int mnuMcdIsActive(MnuMcd *self)
{
    return self->m_active;
}

extern "C" int mnuMcdStep(MnuMcd *self, const BedPad *pad)
{
    return mnuMcdRun(self, (BedPad *)pad);
}

extern "C" void func_001A1428(MnuMcd *self)
{
}

extern "C" int mnuMcdOpen(MnuMcd *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_step = 0;
    self->m_mode = 4;
    self->m_curCmd = 0;
    self->m_reqCmd = 0;
    self->m_subStep = 0;
    return 0;
}

extern "C" int mnuMcdClose(MnuMcd *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    if (self->m_winId0 >= 0) {
        sceneCloseWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
        self->m_winId0 = -1;
    }
    if (self->m_winId1 >= 0) {
        sceneCloseWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1);
        self->m_winId1 = -1;
    }
    mcdFreeIcons(&self->m_card);
    mcdTerm(&self->m_card);
    msgWinCloseAll(self->m_msgWin);
    self->m_open = 0;
    self->m_active = 0;
    return 0;
}

extern "C" void mnuMcdMakeSums(MnuMcd *self, unsigned char *buf)
{
    (void)self;
    unsigned char *colSum = buf + 0x2D10;
    unsigned char *rowSum = buf + 0x2D20;
    for (int row = 0; row < 0x2D1; row++) {
        for (int col = 0; col < 0x10; col++) {
            *rowSum += *buf;
            colSum[col] += *buf;
            buf++;
        }
        rowSum++;
    }
}

extern "C" int mnuMcdCheckSums(MnuMcd *, unsigned char *buf)
{
    int nonZero = 0;
    unsigned char *colSum = buf + 0x2D10;
    unsigned char *rowSum = buf + 0x2D20;
    unsigned char col[16];
    int i;
    for (i = 0; i < 16; i++) {
        col[i] = 0;
    }

    for (int row = 0; row < 0x2D1; row++) {
        unsigned char sum;
        i = 0;
        sum = 0;
        for (; i < 0x10; i++) {
            sum += *buf;
            col[i] += *buf;
            if (*buf != 0) {
                nonZero = 1;
            }
            buf++;
        }
        if (sum != *rowSum) {
            return 0;
        }
        rowSum++;
    }
    if (nonZero == 0) {
        return 0;
    }
    for (i = 0; i < 0x10; i++) {
        if (col[i] != colSum[i]) {
            return 0;
        }
    }
    return 1;
}

extern "C" void mnuMcdSetTextKind(MnuMcd *self, int kind)
{
    self->m_textKind = kind;
}

extern "C" int mnuMcdRequestCommand(MnuMcd *self, int cmd)
{
    if ((self->m_step ^ 4) != 0) {
        return 0;
    }
    self->m_reqCmd = cmd;
    self->m_result = 0;
    self->m_mode = 2;
    return 1;
}

extern "C" int mnuMcdGetPortState(MnuMcd *self, int port)
{
    if ((checkPortValid(port) ^ 1) & 1) {
        return 8;
    }
    return self->m_portState[port];
}

extern "C" int mnuMcdSetPortState(MnuMcd *self, int port, int state)
{
    if ((checkPortValid(port) ^ 1) & 1) {
        return 0;
    }
    self->m_portState[port] = state;
    return 1;
}

extern "C" void mnuMcdSetAllPortStates(MnuMcd *self, int state)
{
    for (int i = 0; i < 2; i++) {
        self->m_portState[i] = state;
    }
}

extern "C" void mnuMcdSetPort(MnuMcd *self, int port)
{
    self->m_port = port;
}

extern "C" int mnuMcdRequestOp(MnuMcd *self, int port, int op)
{
    self->m_pollEnable = 0;
    if (self->m_reqOp == 0) {
        mnuMcdSetPort(self, port);
        mnuMcdSetPortState(self, self->m_port, 0);
        self->m_reqOp = op;
        return 1;
    }
    return 0;
}

extern "C" void mnuMcdSetMessage(MnuMcd *self, int slotState)
{
    int flags = self->m_statusFlags;
    if (slotState == self->m_slotState) {
        self->m_statusFlags = flags & ~0x10;
        return;
    }
    self->m_slotState = slotState;
    self->m_subState = 0xA;
    self->m_statusFlags = flags | 0x14;
}

extern "C" void mnuMcdSetChoiceText(MnuMcd *self, int choice)
{
    int flags = self->m_statusFlags;
    if (choice == self->m_subState) {
        self->m_statusFlags = flags & ~0x20;
        return;
    }
    self->m_subState = choice;
    self->m_statusFlags = flags | 0x20;
}

extern "C" int mnuMcdIsOpDone(MnuMcd *self)
{
    return mnuMcdGetPortState(self, self->m_port) != 0;
}

extern "C" int mnuMcdRun(MnuMcd *self, BedPad *pad)
{
    int done = 0;

    if (self->m_open == 0) {
        return -1;
    }

    switch (self->m_step) {
    case 0:
        self->m_step = 1;
        mcdInit(&self->m_card);
        self->m_pad38[1] = 0;
        self->m_winId0 = sceneOpenWindow(&((MagSystem *)self->m_sys)->m_scene, 0x200, 0x100, 0, -1);
        sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
        ((MagSystem *)self->m_sys)->setWindowRect(self->m_winId0, 0x3C, 0x82, 0x7FFF, 0x200, 0x100);
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0, 1);
        self->m_winId1 = sceneOpenWindow(&((MagSystem *)self->m_sys)->m_scene, 0x200, 0x100, 0, -1);
        sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1);
        ((MagSystem *)self->m_sys)->setWindowRect(self->m_winId1, 0x3C, 0x82, 0x7FFF, 0x200, 0x100);
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1, 1);
        msgWinOpenAll(self->m_msgWin);
        break;
    case 1:
        mcdLoadIcon(&self->m_card, 0);
        self->m_step = 4;
        break;
    case 4: {
        int next = self->m_mode;
        self->m_step = next;
        self->m_curCmd = self->m_reqCmd;
        self->m_mode = 4;
        break;
    }
    case 2:
        switch (self->m_curCmd) {
        case 0:
            switch (mnuMcdRunBoot(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_step = 5;
                break;
            }
            break;
        case 1:
            switch (mnuMcdRunChoosePort(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
            break;
        case 2:
            switch (mnuMcdRunCheckSave(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
            break;
        case 3:
            switch (mnuMcdRunCheckLoad(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
            break;
        case 4:
            switch (mnuMcdRunCheckOnce(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
            break;
        case 5:
            switch (mnuMcdRunSave(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
            break;
        case 6:
            switch (mnuMcdRunLoad(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_step = 4;
                break;
            }
            break;
        }
        mnuMcdStepParts(self, pad);
        break;
    case 5:
        self->m_step = 6;
        self->m_pollEnable = 0;
        mnuMcdStepParts(self, pad);
        break;
    case 6:
        mnuMcdStepParts(self, pad);
        if (self->m_opState == 0) {
            sceneCloseWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
            self->m_winId0 = -1;
            sceneCloseWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1);
            self->m_winId1 = -1;
            mcdFreeIcons(&self->m_card);
            mcdTerm(&self->m_card);
            self->m_step = 7;
            msgWinCloseAll(self->m_msgWin);
        }
        break;
    case 3:
    case 7:
    default:
        self->m_step = 0;
        self->m_mode = 2;
        done = 1;
        self->m_reqCmd = 0;
        break;
    }

    return done;
}

extern "C" int mnuMcdResetCursors(MnuMcd *self)
{
    for (int i = 0; i < 7; i++) {
        self->m_cursor[i] = 0;
    }
    return 0;
}

extern "C" int mnuMcdStepParts(MnuMcd *self, BedPad *pad)
{
    (void)pad;
    mnuMcdStepOp(self);
    mcdStep(&self->m_card);
    mnuMcdStepTexts(self);
    return 0;
}

extern "C" void mnuMcdSetSaveArgs(MnuMcd *self, const char *dir, const char *file, int size, void *buf, int, void *)
{
    if (dir == 0) {
        self->m_dirName[0] = 0;
    } else {
        strcpy(self->m_dirName, dir);
    }
    if (file == 0) {
        self->m_fileName[0] = 0;
    } else {
        strcpy(self->m_fileName, file);
    }
    self->m_saveSize = size;
    self->m_saveBuf = (int)buf;
}

extern "C" void mnuMcdSetLoadArgs(MnuMcd *self, const char *dir, int size, void *buf, int, void *)
{
    if (dir == 0) {
        self->m_dirName[0] = 0;
    } else {
        strcpy(self->m_dirName, dir);
    }
    self->m_saveBuf = (int)buf;
    self->m_saveSize = size;
    self->m_fileName[0] = 0;
}

extern "C" void mnuMcdSetFileName(MnuMcd *self, const char *file)
{
    if (file == 0) {
        self->m_fileName[0] = 0;
        return;
    }
    strcpy(self->m_fileName, file);
}

extern "C" int mnuMcdGetFileNum(MnuMcd *self)
{
    return self->m_card.m_dirCount;
}

extern "C" char *mnuMcdGetFileName(MnuMcd *self, int idx)
{
    return self->m_card.getName(idx);
}

extern "C" int mnuMcdGetFileSize(MnuMcd *self, int idx)
{
    return self->m_card.getSize(idx);
}

extern "C" int mnuMcdStepOp(MnuMcd *self)
{
    switch (self->m_opState) {
    case 0:
        if (self->m_pollEnable == 1) {
            if (self->m_reqOp == 0) {
                if ((self->m_pollTick & 7) == 4) {
                    self->m_opState = 1;
                    mnuMcdSetPortState(self, self->m_port, 0);
                }
                self->m_pollTick++;
            } else {
                self->m_opState = self->m_reqOp;
                self->m_reqOp = 0;
                mnuMcdSetPortState(self, self->m_port, 0);
            }
        } else {
            int *req = &self->m_reqOp;
            bool has = *req != 0;
            if (has) {
                self->m_opState = *req;
                *req = 0;
                mnuMcdSetPortState(self, self->m_port, 0);
            }
        }
        break;
    case 1: {
        McdMan *card = &self->m_card;
        card->m_port = self->m_port;
        mnuMcdSetPortState(self, self->m_port, 0);
        if ((self->m_cardStart = mcdStart(card, 0)) != 1) {
            break;
        }
        self->m_opState = 2;
    }
    case 2: {
        McdMan *card = &self->m_card;
        self->m_cardStatus = mcdGetStatus(card);
        if (self->m_cardStatus == 1) {
            break;
        }
        self->m_opState = 0;
        if (self->m_cardStatus == 2) {
            switch (card->m_err) {
            case 1:
            case 21:
                mnuMcdSetPortState(self, self->m_port, 1);
                if (card->m_free == 0) {
                    mnuMcdSetPortState(self, self->m_port, 3);
                }
                break;
            case 8:
            case 14:
                mnuMcdSetPortState(self, self->m_port, 2);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
        } else {
            mnuMcdSetPortState(self, self->m_port, 8);
        }
        break;
    }
    case 4: {
        McdMan *card = &self->m_card;
        card->m_port = self->m_port;
        mnuMcdSetPortState(self, self->m_port, 0);
        card->setPath("/BASLUS-21448/*");
        if ((self->m_cardStart = mcdStart(card, 0x12)) != 1) {
            break;
        }
        self->m_opState = 5;
    }
    case 5: {
        McdMan *card = &self->m_card;
        switch (self->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            self->m_opState = 0;
            switch (card->m_err) {
            case 1:
                if (mcdHasIconSys(card) != 0) {
                    mnuMcdSetPortState(self, self->m_port, 5);
                } else {
                    mnuMcdSetPortState(self, self->m_port, 7);
                }
                break;
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(self, self->m_port, 8);
            self->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 6: {
        McdMan *card = &self->m_card;
        card->m_port = self->m_port;
        mnuMcdSetPortState(self, self->m_port, 0);
        if ((self->m_cardStart = mcdStart(card, 0x11)) != 1) {
            break;
        }
        self->m_opState = 7;
    }
    case 7: {
        McdMan *card = &self->m_card;
        switch (self->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            self->m_opState = 0;
            switch (card->m_err) {
            case 1:
                mnuMcdSetPortState(self, self->m_port, 1);
                break;
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(self, self->m_port, 8);
            self->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 8: {
        McdMan *card = &self->m_card;
        card->m_port = self->m_port;
        mnuMcdSetPortState(self, self->m_port, 0);
        if ((self->m_cardStart = mcdStart(card, 0x13)) != 1) {
            break;
        }
        self->m_opState = 9;
    }
    case 9: {
        McdMan *card = &self->m_card;
        switch (self->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            self->m_opState = 0;
            switch (card->m_err) {
            case 1:
                mnuMcdSetPortState(self, self->m_port, 1);
                break;
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(self, self->m_port, 8);
            self->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 10: {
        McdMan *card = &self->m_card;
        card->m_port = self->m_port;
        mnuMcdSetPortState(self, self->m_port, 0);
        if ((self->m_cardStart = mcdStart(card, 0x14)) != 1) {
            break;
        }
        self->m_opState = 11;
    }
    case 11: {
        McdMan *card = &self->m_card;
        switch (self->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            self->m_opState = 0;
            switch (card->m_err) {
            case 1:
                mnuMcdSetPortState(self, self->m_port, 1);
                break;
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(self, self->m_port, 8);
            self->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(self, self->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(self, self->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(self, self->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(self, self->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 12: {
        McdMan *card = &self->m_card;
        card->m_port = self->m_port;
        mnuMcdSetPortState(self, self->m_port, 0);
        if ((self->m_cardStart = mcdStart(card, 8)) != 1) {
            break;
        }
        self->m_opState = 13;
        break;
    }
    case 13: {
        McdMan *card = &self->m_card;
        switch (self->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            self->m_opState = 0;
            if (card->m_err != 1) {
                mnuMcdSetPortState(self, self->m_port, 8);
            } else {
                mnuMcdSetPortState(self, self->m_port, 1);
            }
            break;
        case 3:
        default:
            self->m_opState = 0;
            mnuMcdSetPortState(self, self->m_port, 8);
            break;
        }
        break;
    }
    }
    return 0;
}

extern "C" int mnuMcdRunBoot(MnuMcd *self, BedPad *pad)
{
    int done = 0;
    int hasRoom;
    int menu = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 0x1C;
        self->m_statusFlags |= 2;
        break;
    case 0x1C:
        self->m_subStep = 1;
        self->m_cursor[menu] = 2;
        self->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(self, 0, 1) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(self) == 1) {
            if (self->m_checkBothPorts != 0) {
                self->m_subStep = 3;
            } else {
                self->m_subStep = 0x12;
            }
        }
        break;
    case 3:
        if (mnuMcdRequestOp(self, 1, 1) == 1) {
            self->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(self) == 1) {
            self->m_subStep = 9;
        }
        break;
    case 9:
        if (mnuMcdGetPortState(self, 0) == 4) {
            self->m_cursor[menu] = 1;
            self->m_subStep = 0x32;
        } else if (mnuMcdGetPortState(self, 1) == 4) {
            self->m_cursor[menu] = 1;
            self->m_subStep = 0x32;
        } else if (mnuMcdGetPortState(self, 0) == 3 || mnuMcdGetPortState(self, 0) == 1) {
            self->m_subStep = 0xA;
        } else if (mnuMcdGetPortState(self, 1) == 3 || mnuMcdGetPortState(self, 1) == 1) {
            self->m_subStep = 0xF;
        } else if (mnuMcdGetPortState(self, 0) == 8 && mnuMcdGetPortState(self, 1) == 8) {
            self->m_subStep = 0x1D;
            self->m_statusFlags &= ~1;
            self->m_statusFlags &= ~2;
        } else if (mnuMcdGetPortState(self, 0) == 8 || mnuMcdGetPortState(self, 1) == 8) {
            self->m_subStep = 0x23;
            self->m_statusFlags &= ~1;
            self->m_statusFlags &= ~2;
        }
        break;
    case 0xA:
        if (mnuMcdRequestOp(self, 0, 4) == 1) {
            self->m_subStep = 0xE;
        }
        break;
    case 0xE:
        if (mnuMcdIsOpDone(self) == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 8:
                if (self->m_checkBothPorts == 0) {
                    self->m_subStep = 0x1D;
                    self->m_statusFlags &= ~1;
                    self->m_statusFlags &= ~2;
                } else if (mnuMcdGetPortState(self, 1) == 3 || mnuMcdGetPortState(self, 1) == 1) {
                    self->m_subStep = 0xF;
                } else {
                    self->m_subStep = 0x1D;
                    self->m_statusFlags &= ~1;
                    self->m_statusFlags &= ~2;
                }
                break;
            case 5:
                self->m_cursor[menu] = 1;
                self->m_subStep = 0x32;
                break;
            case 6:
            case 7:
                if (mcdHasRoomForSave(&self->m_card) == 1) {
                    self->m_cursor[menu] = 1;
                    self->m_subStep = 0x32;
                } else {
                    if (self->m_checkBothPorts == 0) {
                        self->m_subStep = 0x28;
                        self->m_statusFlags &= ~1;
                        self->m_statusFlags &= ~2;
                    } else if (mnuMcdGetPortState(self, 1) == 3 || mnuMcdGetPortState(self, 1) == 1) {
                        self->m_subStep = 0xF;
                    } else {
                        self->m_subStep = 0x28;
                        self->m_statusFlags &= ~1;
                        self->m_statusFlags &= ~2;
                    }
                }
                break;
            }
        }
        break;
    case 0xF:
        if (mnuMcdRequestOp(self, 1, 4) == 1) {
            self->m_subStep = 0x10;
        }
        break;
    case 0x10:
        if (mnuMcdIsOpDone(self) == 1) {
            self->m_subStep = 0x11;
        }
        break;
    case 0x11:
        if (mnuMcdGetPortState(self, 0) == 8 && mnuMcdGetPortState(self, 1) == 8) {
            self->m_subStep = 0x1D;
            self->m_statusFlags &= ~1;
            self->m_statusFlags &= ~2;
        } else {
            switch (mnuMcdGetPortState(self, 1)) {
            case 8:
                self->m_subStep = 0x28;
                self->m_statusFlags &= ~1;
                self->m_statusFlags &= ~2;
                break;
            case 5:
                self->m_cursor[menu] = 1;
                self->m_subStep = 0x32;
                break;
            case 6:
            case 7:
                hasRoom = mcdHasRoomForSave(&self->m_card);
                if (hasRoom == 1) {
                    self->m_cursor[menu] = hasRoom;
                    self->m_subStep = 0x32;
                } else {
                    if (mnuMcdGetPortState(self, 0) == 8) {
                        self->m_subStep = 0x2B;
                    } else {
                        self->m_subStep = 0x2D;
                    }
                    self->m_statusFlags &= ~1;
                    self->m_statusFlags &= ~2;
                }
                break;
            }
        }
        break;
    case 0x12:
        switch (mnuMcdGetPortState(self, 0)) {
        case 4:
            self->m_cursor[menu] = 1;
            self->m_subStep = 0x32;
            break;
        case 1:
        case 3:
            self->m_subStep = 0xA;
            break;
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            self->m_subStep = 0x23;
            self->m_statusFlags &= ~1;
            self->m_statusFlags &= ~2;
            break;
        }
        break;
    case 0x1D:
        if (self->m_checkBothPorts == 0) {
            mnuMcdSetMessage(self, 1);
        } else {
            mnuMcdSetMessage(self, 3);
        }
        if (self->m_cursor[menu] == 2) {
            self->m_cursor[menu] = 0;
        }
        break;
    case 0x23:
        if (self->m_checkBothPorts == 0) {
            mnuMcdSetMessage(self, 1);
        } else {
            mnuMcdSetMessage(self, 3);
        }
        if (self->m_cursor[menu] == 2) {
            self->m_cursor[menu] = 0;
        }
        break;
    case 0x28:
        mnuMcdSetMessage(self, 4);
        if (self->m_cursor[menu] == 2) {
            self->m_cursor[menu] = 0;
        }
        break;
    case 0x2B:
        mnuMcdSetMessage(self, 5);
        if (self->m_cursor[menu] == 2) {
            self->m_cursor[menu] = 0;
        }
        break;
    case 0x2D:
        if (self->m_checkBothPorts == 0) {
            mnuMcdSetMessage(self, 4);
        } else {
            mnuMcdSetMessage(self, 6);
        }
        if (self->m_cursor[menu] == 2) {
            self->m_cursor[menu] = 0;
        }
        break;
    case 0x32:
        self->m_subStep = 0x33;
        break;
    case 0x33:
        self->m_subStep = 0;
        done = self->m_cursor[menu] == 1;
        break;
    }

    switch (self->m_subStep) {
    case 0x32:
    case 0x33:
        break;
    default: {
        if (self->m_cursor[menu] != 2) {
            if ((padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1) {
                sndPlaySe(&g_sndMan, 4);
                if (self->m_cursor[menu] == 1) {
                    self->m_subStep = 0x32;
                } else {
                    self->m_subStep = 0x1C;
                    sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
                    sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1);
                    self->m_statusFlags &= ~1;
                    self->m_statusFlags &= ~2;
                    if (self->m_checkBothPorts == 0) {
                        mnuMcdSetMessage(self, 8);
                    } else {
                        mnuMcdSetMessage(self, 0xA);
                    }
                    self->m_cursor[menu] = 2;
                }
            } else {
                if (pad->m_dpadRepeat & 0x80) {
                    if (self->m_cursor[menu] != 0) {
                        self->m_cursor[menu] = 0;
                        sndPlaySe(&g_sndMan, 1);
                    }
                } else if (pad->m_dpadRepeat & 0x20) {
                    if (self->m_cursor[menu] != 1) {
                        self->m_cursor[menu] = 1;
                        sndPlaySe(&g_sndMan, 1);
                    }
                }
            }
        }
        break;
    }
    }

    switch (self->m_cursor[menu]) {
    case 0:
        mnuMcdSetChoiceText(self, 0);
        break;
    case 1:
        mnuMcdSetChoiceText(self, 1);
        break;
    case 2:
        mnuMcdSetChoiceText(self, 0xA);
        break;
    }
    return done;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F88E0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8910);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8940);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8970);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F89A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F89D8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8A10);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8A38);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8A68);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8A90);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8AB8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnudlg", D_002F8AE8);

extern "C" int mnuMcdRunChoosePort(MnuMcd *self, BedPad *pad)
{
    int step = 0;
    int done = 0;
    int menu = 1;

    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 1;
        step = 0x11;
        self->m_pad38[0] = 0x35;
        self->m_cursor[menu] = 0;
        self->m_pad80[0] = 0;
        self->m_pad80[1] = 0;
        self->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(self, 0, 1) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(self) == 1) {
            self->m_subStep = 3;
        }
        break;
    case 3:
        if (mnuMcdRequestOp(self, 1, 1) == 1) {
            self->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(self) == 1) {
            self->m_subStep = 9;
        }
        break;
    case 9:
        self->m_subStep = 0x1D;
        step = 0x11;
        self->m_pad80[0] = mnuMcdGetPortState(self, 0);
        self->m_pad80[1] = mnuMcdGetPortState(self, 1);
        break;
    case 0x32:
        self->m_subStep = 0x33;
        switch (self->m_cursor[menu]) {
        case 0:
            mnuMcdSetPort(self, 0);
            break;
        case 1:
            mnuMcdSetPort(self, 1);
            break;
        case 2:
            mnuMcdSetPort(self, 0);
            break;
        }
        /* fallthrough */
    case 0x33:
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0, 1);
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1, 1);
        done = 1;
        self->m_subStep = 0;
        break;
    }

    if (self->m_pad38[0] == 0x32 && self->m_subStep == 0x1D) {
        self->m_subStep = self->m_pad38[0];
    }

    switch (self->m_subStep) {
    case 0x32:
    case 0x33:
        break;
    default:
        if ((padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1) {
            switch (self->m_pad80[0]) {
            case 0:
            case 2:
            case 8:
                step = 2;
                sndPlaySe(&g_sndMan, 3);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                step = 1;
                switch (self->m_cursor[menu]) {
                case 0:
                case 1:
                    self->m_pad38[0] = 0x32;
                    sndPlaySe(&g_sndMan, 4);
                    break;
                }
                break;
            }
        } else if ((padRepeatU(pad) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_pad38[0] = 0x32;
            self->m_cursor[menu] = 2;
            sndPlaySe(&g_sndMan, 2);
        } else {
            if (pad->m_dpadRepeat & 0x80) {
                step = 1;
                if (self->m_cursor[menu] != 0) {
                    self->m_cursor[menu] = 0;
                    sndPlaySe(&g_sndMan, 1);
                }
            } else if (pad->m_dpadRepeat & 0x20) {
                step = 1;
                if (self->m_cursor[menu] != 1) {
                    self->m_cursor[menu] = 1;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
        }
        break;
    }

    if (step != 0) {
        sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0, 0);
        switch (step) {
        case 1:
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x14, (int)D_002F88E0, 0);
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x28, (int)D_002F8910, 0);
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x3C, (int)D_002F8940, 0);
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x50, (int)D_002F8970, 0);
            break;
        case 2:
            if (mnuMcdGetPortState(self, 0) == 8) {
                ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x14, (int)D_002F89A0, 0);
            } else if (mnuMcdGetPortState(self, 1) == 8) {
                ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x14, (int)D_002F89D8, 0);
            }
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x28, (int)D_002F8A10, 0);
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x3C, (int)D_002F8A38, 0);
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x50, (int)D_002F8970, 0);
            break;
        case 0x63:
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x14, (int)D_002F8A68, 0);
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x28, (int)D_002F8A90, 0);
            ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0, 0x3C, (int)D_002F8AB8, 0);
            break;
        }
        if (step != 0x63) {
            switch (self->m_cursor[menu]) {
            case 0:
                ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0x1E, 0x78, (int)D_002F8AE8, 0);
                break;
            case 1:
                ((MagSystem *)self->m_sys)->drawWindowText(self->m_winId0, 0x1E, 0x78, (int)D_002F8AE8, 8);
                break;
            }
        }
    }

    self->m_unk64++;
    return done;
}

extern "C" int mnuMcdRunCheckSave(MnuMcd *self, BedPad *pad)
{
    int step = 0;
    int done = 0;
    int hasRoom;

    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 0x1C;
        break;
    case 0x1C:
        self->m_statusFlags &= ~1;
        self->m_statusFlags &= ~2;
        self->m_subStep = 1;
        mnuMcdSetMessage(self, 8);
        self->m_cursor[2] = 2;
        self->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(self, 0, 1) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(self) == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 1:
            case 3:
                self->m_subStep = 3;
                break;
            case 4:
                self->m_cursor[2] = 1;
                self->m_result = 1;
                self->m_subStep = 0x32;
                break;
            case 2:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                self->m_subStep = 0x1D;
                break;
            }
        }
        break;
    case 3:
        if (mnuMcdRequestOp(self, 0, 4) == 1) {
            self->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(self) == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 8:
                self->m_subStep = 0x1D;
                break;
            case 4:
            case 5:
                self->m_cursor[2] = 1;
                self->m_result = 1;
                self->m_subStep = 0x32;
                break;
            case 6:
            case 7:
                hasRoom = mcdHasRoomForSave(&self->m_card);
                if (hasRoom == 1) {
                    self->m_cursor[2] = hasRoom;
                    self->m_result = hasRoom;
                    self->m_subStep = 0x32;
                } else {
                    self->m_subStep = 0x23;
                }
                break;
            }
        }
        break;
    case 0x1D: {
        int *cursor = &self->m_cursor[2];
        step = 1;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x23: {
        int *cursor = &self->m_cursor[2];
        step = 2;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x32:
        self->m_subStep = 0x33;
        break;
    case 0x33:
        self->m_statusFlags = 2;
        self->m_subStep = 0;
        done = self->m_cursor[2] == 1;
        break;
    }

    switch (self->m_subStep) {
    case 0:
    case 0x1C:
    case 0x32:
    case 0x33:
        break;
    default: {
        int *cursor = &self->m_cursor[2];
        int cur = *cursor;
        if (cur != 2) {
            if ((padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1) {
                sndPlaySe(&g_sndMan, 4);
                if (*cursor == 1) {
                    self->m_result = 2;
                    self->m_subStep = 0x32;
                } else {
                    self->m_subStep = 0x1C;
                    step = 0x63;
                    sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
                    sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1);
                    *cursor = 2;
                }
            } else {
                if (pad->m_dpadRepeat & 0x80) {
                    if (cur != 0) {
                        *cursor = 0;
                        sndPlaySe(&g_sndMan, 1);
                    }
                } else if (pad->m_dpadRepeat & 0x20) {
                    if (cur != 1) {
                        *cursor = 1;
                        sndPlaySe(&g_sndMan, 1);
                    }
                }
            }
        }
        break;
    }
    }

    if (step != 0) {
        self->m_statusFlags &= ~1;
        self->m_statusFlags &= ~2;
        switch (step) {
        case 1:
            mnuMcdSetMessage(self, 1);
            break;
        case 2:
            mnuMcdSetMessage(self, 7);
            break;
        case 0x63:
            mnuMcdSetMessage(self, 8);
            break;
        }
        if (step != 0x63) {
            switch (self->m_textKind) {
            case 0:
                break;
            case 1:
                switch (self->m_cursor[2]) {
                case 0:
                    mnuMcdSetChoiceText(self, 2);
                    break;
                case 1:
                    mnuMcdSetChoiceText(self, 3);
                    break;
                }
                break;
            case 2:
                switch (self->m_cursor[2]) {
                case 0:
                    mnuMcdSetChoiceText(self, 4);
                    break;
                case 1:
                    mnuMcdSetChoiceText(self, 5);
                    break;
                }
                break;
            }
        }
    }

    self->m_unk64++;
    return done;
}

extern "C" int atoi(const char *);
extern "C" int mnuMcdHasSaveData(MnuMcd *self)
{
    int parts[5];
    char digits[3];

    if (mnuMcdGetFileNum(self) <= 0) {
        return 0;
    }
    for (int i = 0; i < mnuMcdGetFileNum(self); i++) {
        const char *name = ((const MnuMcd *)self)->m_card.getName(i);
        if (name[0] == 'd' && name[1] == 't') {
            int error = 0;
            for (int fieldIdx = 0; fieldIdx < 5; fieldIdx++) {
                digits[0] = name[fieldIdx * 2 + 2];
                digits[1] = name[fieldIdx * 2 + 3];
                digits[2] = 0;
                if (digits[0] == '_' || digits[1] == '_') {
                    error = 1;
                } else {
                    int parsed = atoi(digits);
                    if (parsed < 0) {
                        error = 1;
                        break;
                    }
                    parts[fieldIdx] = parsed;
                }
            }
            if (error != 1 && parts[0] >= 0 && parts[1] / 10 == 0) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int mnuMcdRunCheckLoad(MnuMcd *self, BedPad *pad)
{
    int step = 0;
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 0x1C;
        break;
    case 0x1C:
        self->m_statusFlags &= ~1;
        self->m_statusFlags &= ~2;
        self->m_subStep = 1;
        mnuMcdSetMessage(self, 8);
        self->m_cursor[3] = 2;
        self->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(self, 0, 1) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(self) == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 1:
            case 3:
                self->m_subStep = 3;
                break;
            case 4:
                self->m_subStep = 0x28;
                break;
            case 2:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                self->m_subStep = 0x1D;
                break;
            }
        }
        break;
    case 3:
        if (mnuMcdRequestOp(self, 0, 4) == 1) {
            self->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(self) == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 8:
                self->m_subStep = 0x1D;
                break;
            case 4:
            case 6:
                self->m_subStep = 0x28;
                break;
            case 5:
            case 7:
                if (mnuMcdHasSaveData(self) != 0) {
                    self->m_cursor[3] = 1;
                    self->m_result = 1;
                    self->m_subStep = 0x32;
                } else {
                    self->m_subStep = 0x28;
                }
                break;
            }
        }
        break;
    case 0x1D: {
        int *cursor = &self->m_cursor[3];
        step = 1;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x23: {
        int *cursor = &self->m_cursor[3];
        step = 2;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x28: {
        int *cursor = &self->m_cursor[3];
        step = 3;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x32:
        self->m_subStep = 0x33;
        break;
    case 0x33:
        self->m_statusFlags = 2;
        self->m_subStep = 0;
        done = self->m_cursor[3] == 1;
        break;
    }

    switch (self->m_subStep) {
    case 0:
    case 0x1C:
    case 0x32:
    case 0x33:
        break;
    default: {
        int *cursor = &self->m_cursor[3];
        int cur = *cursor;
        if (cur != 2) {
            if ((padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1) {
                sndPlaySe(&g_sndMan, 4);
                if (*cursor == 1) {
                    self->m_result = 2;
                    self->m_subStep = 0x32;
                } else {
                    self->m_subStep = 0x1C;
                    step = 0x63;
                    sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
                    sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1);
                    *cursor = 2;
                }
            } else {
                if (pad->m_dpadRepeat & 0x80) {
                    if (cur != 0) {
                        *cursor = 0;
                        sndPlaySe(&g_sndMan, 1);
                    }
                } else if (pad->m_dpadRepeat & 0x20) {
                    if (cur != 1) {
                        *cursor = 1;
                        sndPlaySe(&g_sndMan, 1);
                    }
                }
            }
        }
        break;
    }
    }

    if (step != 0) {
        self->m_statusFlags &= ~1;
        self->m_statusFlags &= ~2;
        switch (step) {
        case 1:
            mnuMcdSetMessage(self, 1);
            break;
        case 2:
            mnuMcdSetMessage(self, 4);
            break;
        case 3:
            mnuMcdSetMessage(self, 0x17);
            break;
        case 0x63:
            mnuMcdSetMessage(self, 8);
            break;
        }
        if (step != 0x63) {
            switch (self->m_textKind) {
            case 0:
                break;
            case 1:
                switch (self->m_cursor[3]) {
                case 0:
                    mnuMcdSetChoiceText(self, 2);
                    break;
                case 1:
                    mnuMcdSetChoiceText(self, 3);
                    break;
                }
                break;
            case 2:
                switch (self->m_cursor[3]) {
                case 0:
                    mnuMcdSetChoiceText(self, 4);
                    break;
                case 1:
                    mnuMcdSetChoiceText(self, 5);
                    break;
                }
                break;
            }
        }
    }

    self->m_unk64++;
    return done;
}

extern "C" int mnuMcdRunCheckOnce(MnuMcd *self, BedPad *pad)
{
    (void)pad;
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        if (mnuMcdRequestOp(self, 0, 1) == 1) {
            self->m_subStep = 1;
        }
        break;
    case 1: {
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            mnuMcdGetPortState(self, self->m_port);
            self->m_result = opDone;
            self->m_subStep = 0x32;
        }
        break;
    }
    case 50:
        self->m_subStep = 0;
        done = 1;
        break;
    }
    return done;
}

extern "C" int mnuMcdRunSave(MnuMcd *self, BedPad *pad)
{
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_statusFlags &= ~1;
        self->m_statusFlags &= ~2;
        self->m_subStep = 1;
        mnuMcdSetMessage(self, 8);
        self->m_cursor[5] = 2;
        /* fallthrough */
    case 1:
        if (mnuMcdRequestOp(self, 0, 1) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(self) == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 1:
                switch (self->m_card.m_err) {
                case 1:
                    self->m_subStep = 0x12;
                    break;
                case 0x15:
                    self->m_result = 2;
                    self->m_subStep = 0x32;
                    break;
                }
                break;
            case 3:
                self->m_subStep = 0x12;
                break;
            case 4:
                self->m_subStep = 3;
                break;
            case 2:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                self->m_result = 2;
                self->m_subStep = 0x32;
                break;
            }
        }
        break;
    case 3:
        mnuMcdSetMessage(self, 0xD);
        self->m_cursor[5] = 0;
        self->m_subStep = 4;
        /* fallthrough */
    case 4:
        self->m_decided = 0;
        if (mnuMcdRequestOp(self, 0, 1) != 1) {
            break;
        }
        self->m_subStep = 5;
        /* fallthrough */
    case 5:
    {
        int pressed = (padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1;
        if (pressed != 0) {
            self->m_decided = pressed;
            sndPlaySe(&g_sndMan, 4);
        } else if (self->m_decided == 0) {
            if (pad->m_dpadRepeat & 0x80) {
                int *cursor = &self->m_cursor[5];
                if (*cursor != 0) {
                    *cursor = 0;
                    sndPlaySe(&g_sndMan, 1);
                }
            } else if (pad->m_dpadRepeat & 0x20) {
                int *cursor = &self->m_cursor[5];
                if (*cursor != 1) {
                    *cursor = 1;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
        }
        int *cursors = self->m_cursor;
        switch (self->m_cursor[5]) {
        case 0:
            mnuMcdSetChoiceText(self, 6);
            break;
        case 1:
            mnuMcdSetChoiceText(self, 7);
            break;
        }
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 4:
                if (self->m_decided != 0) {
                    switch (cursors[5]) {
                    case 0:
                        self->m_result = 2;
                        self->m_subStep = 0x32;
                        break;
                    case 1:
                        self->m_subStep = 9;
                        break;
                    }
                } else {
                    self->m_subStep = 4;
                }
                break;
            case 2:
                self->m_result = 2;
                self->m_subStep = 0x32;
                break;
            case 8:
            default:
                self->m_subStep = 0x2D;
                break;
            }
        }
        break;
    }
    case 9:
        mnuMcdSetMessage(self, 0xE);
        mnuMcdSetChoiceText(self, 0xA);
        if (mnuMcdRequestOp(self, 0, 0xC) == 1) {
            self->m_subStep = 0xA;
        }
        break;
    case 0xA: {
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            if (mnuMcdGetPortState(self, self->m_port) != 1) {
                self->m_subStep = 0x2F;
            } else {
                self->m_subStep = 0xB;
                mnuMcdSetMessage(self, 0xF);
                mnuMcdSetChoiceText(self, 0xA);
                self->m_waitTimer = 0x3C;
            }
        }
        break;
    }
    case 0xB:
        if (mnuMcdRequestOp(self, 0, 1) != 1) {
            break;
        }
        self->m_subStep = 0xC;
        /* fallthrough */
    case 0xC: {
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            if (mnuMcdGetPortState(self, self->m_port) == 1) {
                if (self->m_waitTimer <= 0) {
                    self->m_subStep = 0xE;
                    mnuMcdSetMessage(self, 0xB);
                } else {
                    self->m_subStep = 0xB;
                }
            } else {
                self->m_subStep = 0x2D;
            }
        }
        self->m_waitTimer--;
        break;
    }
    case 0xE:
        if (mnuMcdRequestOp(self, 0, 6) == 1) {
            self->m_subStep = 0xF;
        }
        break;
    case 0xF: {
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 1:
                self->m_subStep = 0x10;
                break;
            case 2:
                self->m_result = 2;
                self->m_subStep = 0x32;
                break;
            case 8:
            default:
                self->m_subStep = 0x2D;
                break;
            }
        }
        break;
    }
    case 0x10:
        self->m_subStep = 0x11;
        /* fallthrough */
    case 0x11:
        self->m_subStep = 0x1D;
        break;
    case 0x12:
        if (mnuMcdRequestOp(self, 0, 4) == 1) {
            self->m_subStep = 0x13;
        }
        break;
    case 0x13:
        if (mnuMcdIsOpDone(self) == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 6:
            case 7:
                if (mcdHasRoomForSave(&self->m_card) == 1) {
                    self->m_subStep = 0xE;
                    mnuMcdSetMessage(self, 0xB);
                } else {
                    self->m_subStep = 0x1D;
                }
                break;
            case 5:
                self->m_subStep = 0x1D;
                break;
            case 4:
            case 8:
                self->m_result = 2;
                self->m_subStep = 0x32;
                break;
            }
        }
        break;
    case 0x1D:
        if (mcdHasFile(&self->m_card, self->m_fileName[0] != 0 ? &self->m_fileName[14] : 0) != 0) {
            self->m_subStep = 0x20;
        } else {
            self->m_subStep = 0x1E;
        }
        break;
    case 0x1E: {
        self->m_card.setPath(self->m_fileName);
        self->m_card.setPath2(self->m_dirName);
        MnuMcdCard *card = &self->m_card;
        card->m_buf = (void *)self->m_saveBuf;
        card->m_bufSize = self->m_saveSize;
        mnuMcdSetMessage(self, 0xB);
        mnuMcdSetChoiceText(self, 0xA);
        self->m_subStep = 0x1F;
    }
        /* fallthrough */
    case 0x1F:
        if (mnuMcdRequestOp(self, 0, 8) == 1) {
            self->m_subStep = 0x23;
        }
        break;
    case 0x20:
        mnuMcdSetMessage(self, 0x12);
        self->m_cursor[5] = 0;
        self->m_subStep = 0x21;
        /* fallthrough */
    case 0x21:
        self->m_decided = 0;
        if (mnuMcdRequestOp(self, 0, 1) != 1) {
            break;
        }
        self->m_subStep = 0x22;
        /* fallthrough */
    case 0x22:
    {
        int pressed = (padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1;
        if (pressed != 0) {
            self->m_decided = pressed;
            sndPlaySe(&g_sndMan, 4);
        } else if (self->m_decided == 0) {
            if (pad->m_dpadRepeat & 0x80) {
                int *cursor = &self->m_cursor[5];
                if (*cursor != 0) {
                    *cursor = 0;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
            if (pad->m_dpadRepeat & 0x20) {
                int *cursor = &self->m_cursor[5];
                if (*cursor != 1) {
                    *cursor = 1;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
        }
        int *cursors = self->m_cursor;
        switch (self->m_cursor[5]) {
        case 0:
            mnuMcdSetChoiceText(self, 8);
            break;
        case 1:
            mnuMcdSetChoiceText(self, 9);
            break;
        }
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 1:
            case 3:
                if (self->m_decided != 0) {
                    switch (cursors[5]) {
                    case 0:
                        self->m_result = 2;
                        self->m_subStep = 0x32;
                        break;
                    case 1:
                        self->m_subStep = 0x1E;
                        break;
                    }
                } else {
                    self->m_subStep = 0x21;
                }
                break;
            case 8:
            default:
                self->m_result = 2;
                self->m_subStep = 0x32;
                break;
            }
        }
        break;
    }
    case 0x23: {
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            if (mnuMcdGetPortState(self, self->m_port) != 1) {
                self->m_subStep = 0x2D;
            } else {
                self->m_subStep = 0x28;
            }
        }
        break;
    }
    case 0x28:
        mnuMcdSetMessage(self, 0x13);
        self->m_subStep = 0x29;
        self->m_waitTimer = 0x3C;
        /* fallthrough */
    case 0x29:
        if (self->m_waitTimer-- <= 0) {
            self->m_subStep = 0x2B;
        }
        break;
    case 0x2B:
        mnuMcdSetMessage(self, 0);
        self->m_result = 1;
        self->m_subStep = 0x32;
        break;
    case 0x2D:
        mnuMcdSetMessage(self, 0x15);
        self->m_cursor[5] = 0;
        self->m_decided = 0;
        self->m_subStep = 0x2E;
        goto wait_btn;
    case 0x2F:
        mnuMcdSetMessage(self, 0x16);
        self->m_cursor[5] = 0;
        self->m_decided = 0;
        self->m_subStep = 0x30;
    case 0x2E:
    case 0x30:
    wait_btn: {
        int pressed = (padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1;
        if (pressed != 0) {
            self->m_decided = pressed;
            sndPlaySe(&g_sndMan, 4);
        }
        if (self->m_decided != 0) {
            self->m_result = 2;
            self->m_subStep = 0x32;
        }
        break;
    }
    case 0x32:
        self->m_subStep = 0x33;
        /* fallthrough */
    case 0x33:
        self->m_subStep = 0;
        self->m_statusFlags = 2;
        done = 1;
        break;
    }

    self->m_unk64++;
    return done;
}

extern "C" int mnuMcdRunLoad(MnuMcd *self, BedPad *pad)
{
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_statusFlags &= ~1;
        self->m_statusFlags &= ~2;
        self->m_subStep = 1;
        mnuMcdSetMessage(self, 0xC);
        self->m_cursor[6] = 2;
        /* fallthrough */
    case 1:
        if (mnuMcdRequestOp(self, 0, 1) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2: {
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            switch (mnuMcdGetPortState(self, self->m_port)) {
            case 1:
            case 3:
                switch (self->m_card.m_err) {
                case 1:
                    self->m_subStep = 0x1D;
                    break;
                case 0x15:
                    self->m_result = 3;
                    self->m_subStep = 0x2D;
                    break;
                }
                break;
            case 4:
                self->m_result = 3;
                self->m_subStep = 0x2D;
                break;
            default:
                self->m_result = 3;
                self->m_subStep = 0x2D;
                break;
            }
        }
        break;
    }
    case 0x1D: {
        MnuMcdCard *card = &self->m_card;
        card->setPath(self->m_dirName);
        card->m_buf = (void *)self->m_saveBuf;
        card->m_bufSize = self->m_saveSize;
        if (mnuMcdRequestOp(self, 0, 0xA) == 1) {
            self->m_subStep = 0x23;
        }
        break;
    }
    case 0x23: {
        int opDone = mnuMcdIsOpDone(self);
        if (opDone == 1) {
            if (mnuMcdGetPortState(self, self->m_port) != 1) {
                self->m_result = 3;
                self->m_subStep = 0x2D;
            } else if (mnuMcdCheckSums(self, (unsigned char *)self->m_saveBuf) == 1) {
                self->m_subStep = 0x28;
            } else {
                self->m_result = 4;
                self->m_subStep = 0x2B;
            }
        }
        break;
    }
    case 0x28:
        mnuMcdSetMessage(self, 0x14);
        self->m_subStep = 0x29;
        self->m_waitTimer = 0x3C;
        /* fallthrough */
    case 0x29:
        if (self->m_waitTimer-- <= 0) {
            self->m_subStep = 0x2A;
        }
        break;
    case 0x2A:
        mnuMcdSetMessage(self, 0);
        self->m_result = 1;
        self->m_subStep = 0x32;
        break;
    case 0x2B:
        mnuMcdSetMessage(self, 0x10);
        self->m_subStep = 0x2C;
        goto wait_btn;
    case 0x2D:
        mnuMcdSetMessage(self, 0x11);
        self->m_subStep = 0x2E;
    case 0x2C:
    case 0x2E:
    wait_btn:
        if ((padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1) {
            self->m_subStep = 0x32;
            sndPlaySe(&g_sndMan, 4);
        }
        break;
    case 0x32:
        self->m_subStep = 0x33;
        /* fallthrough */
    case 0x33:
        self->m_subStep = 0;
        self->m_statusFlags = 2;
        done = 1;
        break;
    }
    self->m_unk64++;
    return done;
}

extern "C" void mnuMcdStepTexts(MnuMcd *self)
{
    if (self->m_winId0 < 0 || self->m_winId1 < 0) {
        return;
    }
    if (self->m_statusFlags & 1) {
        return;
    }

    if (self->m_statusFlags & 2) {
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0, 1);
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1, 1);
        msgWinCloseAll(self->m_msgWin);
        self->m_busy = 0;
    } else {
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0, 0);
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1, 0);
        self->m_busy = 1;
    }

    if (self->m_statusFlags & 4) {
        self->m_statusFlags &= ~4;
        sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId0);
        sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_winId1);
        msgWinCloseAll(self->m_msgWin);
    }

    if (self->m_statusFlags & 8) {
        self->m_unk64 = 0;
    }

    if (self->m_statusFlags & 0x10) {
        self->m_statusFlags &= ~0x10;
        if (msgWinGetState(self->m_msgWin, self->m_winId0) != 0) {
            msgWinCloseAll(self->m_msgWin);
        }
        msgWinOpenAll(self->m_msgWin);
        switch (self->m_slotState) {
        case 1:
        case 2:
        case 3:
            switch (self->m_textKind) {
            case 0:
                msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x1D), 0);
                break;
            case 1:
                msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x1E), 0);
                break;
            case 2:
                msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x1F), 0);
                break;
            }
            break;
        case 4:
        case 5:
        case 6:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x20), 0);
            break;
        case 7:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x21), 0);
            break;
        case 8:
        case 9:
        case 10:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x23), 0);
            break;
        case 11:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x24), 0);
            break;
        case 12:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x25), 0);
            break;
        case 13:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x26), 0);
            break;
        case 14:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x27), 0);
            break;
        case 15:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x28), 0);
            break;
        case 16:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x29), 0);
            break;
        case 17:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x2A), 0);
            break;
        case 21:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x2B), 0);
            break;
        case 22:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x2C), 0);
            break;
        case 18:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x2D), 0);
            break;
        case 19:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x2E), 0);
            break;
        case 20:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x2F), 0);
            break;
        case 23:
            msgWinShowText(self->m_msgWin, self->m_winId0, msgGetText(0x22), 0);
            break;
        }
    }

    if (self->m_statusFlags & 0x20) {
        self->m_statusFlags &= ~0x20;
        if (msgWinGetState(self->m_msgWin, self->m_winId1) != 0) {
            msgWinCloseAll(self->m_msgWin);
        }
        msgWinOpenAll(self->m_msgWin);
        switch (self->m_slotState) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 13:
        case 18:
        case 23:
            switch (self->m_subState) {
            case 0:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x30), 0);
                break;
            case 1:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x31), 0);
                break;
            case 2:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x32), 0);
                break;
            case 3:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x33), 0);
                break;
            case 4:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x34), 0);
                break;
            case 5:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x35), 0);
                break;
            case 6:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x36), 0);
                break;
            case 7:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x37), 0);
                break;
            case 8:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x38), 0);
                break;
            case 9:
                msgWinShowText(self->m_msgWin, self->m_winId1, msgGetText(0x39), 0);
                break;
            }
            break;
        }
    }

    self->m_unk64++;
    if (self->m_unk64 >= 0x31) {
        self->m_unk64 = 0;
    }

    if (msgWinGetState(self->m_msgWin, self->m_winId0) != 0 ||
        msgWinGetState(self->m_msgWin, self->m_winId1) != 0) {
        msgWinStepAll(self->m_msgWin);
    }
}

MnuDlgObj::MnuDlgObj()
{
    m_open = 0;
    mnuDlgClear((MnuDlg *)this);
}

MnuDlgObj::~MnuDlgObj()
{
    mnuDlgClose(this);
}

extern "C" int mnuDlgStep(MnuDlgObj *self, int theArg)
{
    return mnuDlgRun((MnuDlg *)self, theArg);
}

extern "C" int mnuDlgOpen(MnuDlgObj *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    int cur = (int)MagSystem::m_current_system;
    self->m_open = 1;
    self->m_sys = cur;
    self->m_step = 0;
    self->m_mode = 0;
    self->m_subStep = 0;
    mnuDlgAllocText((MnuDlg *)self);
    msgWinOpenAll(self->m_msgWin);
    return 0;
}

extern "C" int mnuDlgClose(MnuDlgObj *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    mnuDlgFreeText((MnuDlg *)self);
    msgWinCloseAll(self->m_msgWin);
    if (self->m_winId >= 0) {
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId, 1);
        sceneCloseWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_winId);
    }
    self->m_open = 0;
    return 0;
}

// Keep the allocation source string on the 16-byte boundary after the ten-entry switch table.
extern const char dlgSourceFile[] __attribute__((aligned(16))) = "mnu/mnudlg.cpp";

extern "C" void mnuDlgAllocLines(MnuDlgObj *self, char **lines, int count, int size)
{
    (void)self;
    if (count > 0) {
        char **linePtr = lines;
        int rem = count;
        do {
            if (*linePtr == 0) {
                *linePtr = (char *)g_bedMemory.alloc(size, dlgSourceFile, 0x78, 0, 2);
            }
            rem--;
            linePtr++;
        } while (rem != 0);
    }
}

extern "C" void mnuDlgFreeLines(MnuDlgObj *self, char **lines, int count)
{
    (void)self;
    if (count > 0) {
        char **linePtr = lines;
        int rem = count;
        do {
            if (*linePtr != 0) {
                heapFree(*linePtr);
            }
            rem--;
            *linePtr = 0;
            linePtr++;
        } while (rem != 0);
    }
}
