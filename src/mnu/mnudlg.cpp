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

static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline unsigned int padRepeatU(const BedPad *p) { return p->m_repeat; }

extern "C" void mnuSelectFreeLines(MnuSub104 *arg0)
{
    if (arg0->m_lines[0] != 0) {
        for (int i = 0; i < 32; i++) {
            heapFree(arg0->m_lines[i]);
            arg0->m_lines[i] = 0;
        }
    }
}

extern "C" void mnuSelectSetText(MnuSub104 *self, const char *text, int flags)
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
        unsigned char no = text[1];
        text += 2;
        if ((unsigned int)(no - '0') < 10) {
            self->m_cursor[0] = (char)no - '0';
        }
    }
#ifdef ROR_ENHANCE
    text = ror_text(text);
#endif
    for (;;) {
        MnuSub104Menu &menu = *self;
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

extern "C" int mnuSelectGetResult(MnuSub104 *arg0)
{
    if (arg0->m_open == 0) {
        return -2;
    }
    return arg0->m_result;
}

extern "C" void mnuSelectEnd(MnuSub104 *arg0)
{
    if (arg0->m_open != 0 && arg0->m_active == 1) {
        arg0->m_subStep = 4;
    }
}

extern "C" int func_001A0BDC(MnuSub104 *self, int theArg)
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
extern MagScene D_006FBD80;

extern "C" int mnuSelectRunChoice(MnuSub104 *arg0, const BedPad *thePad)
{
    int ret = 0;
    int menu = 0;
    int i;
    int n;
    int moved = 0;
    MagSystem *system = MagSystem::m_current_system;
    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        g_dlgCursorIdleFrames = 0;
        g_dlgCursorLit = 0;
    case 1:
        if (arg0->m_active == 1) {
            MagScene *scene = &system->m_scene;
            arg0->m_winId = sceneOpenWindow(scene, 0x200, 0x100, 0, -1);
            system->setWindowRect(arg0->m_winId, arg0->m_winX, arg0->m_winY, arg0->m_winZ, 0x200, 0x100);
            sceneSetWindowTexRect(scene, arg0->m_winId, 0, 0, 0x200, 0x100);
            int *pitch = &arg0->m_pitch;
            sceneGetWindowCharH(scene, arg0->m_winId, pitch);
            *pitch = 0x12;
            S2dMes *mes = D_006FBD80.getS2dMes();
            s2dMesSetOffset(mes, 1, arg0->m_winX << 4, arg0->m_winY << 4);
            s2dMesSetPos(mes, 1, 0, 0);
            s2dMesClearFlag2(mes, 1);
            s2dMesResetColor(mes, 1);
            s2dMesSetShown(mes, 1, 1);
            s2dMesSetAnimated(mes, 1, 1);
            s2dMesSetTrackNo(mes, 1, 0);
            moved = 1;
            arg0->m_subStep = 3;
        }
        break;
    case 3:
        system->setWindowRect(arg0->m_winId, arg0->m_winX, arg0->m_winY, arg0->m_winZ, 0x200, 0x100);
        s2dMesSetOffset(D_006FBD80.getS2dMes(), 1, arg0->m_winX << 4, arg0->m_winY << 4);
        break;
    case 4: {
        MagScene *scene = &system->m_scene;
        sceneHideWindow(scene, arg0->m_winId, 1);
        sceneCloseWindow(scene, arg0->m_winId);
        S2dMes *mes = D_006FBD80.getS2dMes();
        s2dMesSetShown(mes, 1, 0);
        s2dMesSetAnimated(mes, 1, 0);
        arg0->m_subStep = 1;
        arg0->m_active = 0;
        ret = 1;
        break;
    }
    }
    if (arg0->m_active == 0) {
        return ret;
    }
    {
        if ((padTriggerU(thePad) >> BEDPAD_BIT_CROSS) & 1) {
            n = 0;
            for (i = 0; i < arg0->m_lineNum; i++) {
                if ((arg0->m_lineMask >> i) & 1) {
                    if (arg0->m_cursor[menu] == n) {
                        arg0->m_result = i;
                        arg0->m_subStep = 4;
                        break;
                    }
                    n++;
                }
            }
        } else {
            switch (arg0->m_isHoriz) {
            case 0:
                if (thePad->m_dpadRepeat & BEDPAD_UP) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (arg0->m_cursor[menu] > 0) {
                        arg0->m_cursor[menu] = arg0->m_cursor[menu] - 1;
                    } else {
                        arg0->m_cursor[menu] = arg0->m_max[menu] - 1;
                    }
                }
                if (thePad->m_dpadRepeat & BEDPAD_DOWN) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (arg0->m_cursor[menu] < arg0->m_max[menu] - 1) {
                        arg0->m_cursor[menu] = arg0->m_cursor[menu] + 1;
                    } else {
                        arg0->m_cursor[menu] = 0;
                    }
                }
                break;
            case 1:
                if (thePad->m_dpadRepeat & BEDPAD_LEFT) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (arg0->m_cursor[menu] > 0) {
                        arg0->m_cursor[menu] = arg0->m_cursor[menu] - 1;
                    } else {
                        arg0->m_cursor[menu] = arg0->m_max[menu] - 1;
                    }
                }
                if (thePad->m_dpadRepeat & BEDPAD_RIGHT) {
                    g_dlgCursorIdleFrames = 0;
                    g_dlgCursorLit = 0;
                    moved |= 1;
                    if (arg0->m_cursor[menu] < arg0->m_max[menu] - 1) {
                        arg0->m_cursor[menu] = arg0->m_cursor[menu] + 1;
                    } else {
                        arg0->m_cursor[menu] = 0;
                    }
                }
                break;
            }
        }
        if (arg0->m_canCancel == 1) {
            if ((padTriggerU(thePad) >> BEDPAD_BIT_CIRCLE) & 1) {
                arg0->m_result = -3;
                arg0->m_subStep = 4;
            }
        }
        g_dlgCursorLit = 1;
        g_dlgCursorIdleFrames++;
        if (moved != 0 && (moved & 7) != 0 && (moved & 1) != 0) {
            int color = 8;
            int show = 1;
            sceneClearPage(&system->m_scene, arg0->m_winId);
            switch (arg0->m_isHoriz) {
            case 0:
                n = 0;
                for (i = 0; i < arg0->m_lineNum; i++) {
                    color = 8;
                    show = 1;
                    if ((arg0->m_lineMask >> i) & 1) {
                        MnuSub104Menu &lines = *arg0;
                        if (n == lines.m_cursor[menu]) {
                            show = g_dlgCursorLit != 0;
                            color = 0;
                            s2dMesSetPos(D_006FBD80.getS2dMes(), 1, 0, (arg0->m_pitch * n) << 4);
                        }
                        if (show == 1) {
                            system->drawWindowText(arg0->m_winId, 0x20, arg0->m_pitch * n, (int)lines.getLine(i), color);
                        }
                        n++;
                    }
                }
                break;
            case 1: {
                int x = 0;
                n = 0;
                for (i = 0; i < arg0->m_lineNum; i++) {
                    color = 8;
                    show = 1;
                    if ((arg0->m_lineMask >> i) & 1) {
                        MnuSub104Menu &lines = *arg0;
                        if (i == lines.m_cursor[menu]) {
                            show = g_dlgCursorLit != 0;
                            color = 0;
                            s2dMesSetPos(D_006FBD80.getS2dMes(), 1, x << 4, 0);
                        }
                        if (show == 1) {
                            system->drawWindowText(arg0->m_winId, x + 0x20, 0, (int)lines.getLine(i), color);
                        }
                        x += sceneGetTextWidth(&system->m_scene, arg0->m_winId, lines.getLine(i));
                        n++;
                    }
                }
                break;
            }
            }
        }
    }
    return ret;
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

extern "C" void mnuMcdInit(MnuMcd *arg0, int)
{
    arg0->m_winId0 = -1;
    arg0->m_winId1 = -1;
    arg0->m_checkBothPorts = 0;
    mnuMcdOpen(arg0);
    arg0->m_active = 1;
    arg0->m_pollEnable = 0;
    arg0->m_pollTick = 0;
    for (int i = 0; i < 2; i++) {
        arg0->m_portState[i] = 0;
    }
    arg0->m_opState = 0;
    arg0->m_reqOp = 0;
    arg0->m_sys = (int)MagSystem::m_current_system;
    mnuMcdSetPort(arg0, 0);
    arg0->m_statusFlags = 2;
    arg0->m_subState = 10;
    arg0->m_slotState = 0;
    arg0->m_textKind = 0;
    arg0->m_busy = 0;
}

extern "C" void mnuMcdTerm(MnuMcd *arg0)
{
    mnuMcdClose(arg0);
}

extern "C" int mnuMcdIsActive(MnuMcd *arg0)
{
    return arg0->m_active;
}

extern "C" int mnuMcdStep(MnuMcd *arg0, const BedPad *arg1)
{
    return mnuMcdRun(arg0, (BedPad *)arg1);
}

extern "C" void func_001A1428(MnuMcd *self)
{
}

extern "C" int mnuMcdOpen(MnuMcd *arg0)
{
    if (arg0->m_open == 1) {
        return -1;
    }
    arg0->m_open = 1;
    arg0->m_step = 0;
    arg0->m_mode = 4;
    arg0->m_curCmd = 0;
    arg0->m_reqCmd = 0;
    arg0->m_subStep = 0;
    return 0;
}

extern "C" int mnuMcdClose(MnuMcd *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    if (arg0->m_winId0 >= 0) {
        sceneCloseWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        arg0->m_winId0 = -1;
    }
    if (arg0->m_winId1 >= 0) {
        sceneCloseWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
        arg0->m_winId1 = -1;
    }
    mcdFreeIcons(&arg0->m_card);
    mcdTerm(&arg0->m_card);
    msgWinCloseAll(arg0->m_msgWin);
    arg0->m_open = 0;
    arg0->m_active = 0;
    return 0;
}

extern "C" void mnuMcdMakeSums(MnuMcd *arg0, unsigned char *buf)
{
    (void)arg0;
    unsigned char *colSum = buf + 0x2D10;
    unsigned char *rowSum = buf + 0x2D20;
    for (int r = 0; r < 0x2D1; r++) {
        for (int c = 0; c < 0x10; c++) {
            *rowSum += *buf;
            colSum[c] += *buf;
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

    for (int r = 0; r < 0x2D1; r++) {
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

extern "C" void mnuMcdSetTextKind(MnuMcd *arg0, int arg1)
{
    arg0->m_textKind = arg1;
}

extern "C" int mnuMcdRequestCommand(MnuMcd *arg0, int arg1)
{
    if ((arg0->m_step ^ 4) != 0) {
        return 0;
    }
    arg0->m_reqCmd = arg1;
    arg0->m_result = 0;
    arg0->m_mode = 2;
    return 1;
}

extern "C" int mnuMcdGetPortState(MnuMcd *arg0, int port)
{
    if ((checkPortValid(port) ^ 1) & 1) {
        return 8;
    }
    return arg0->m_portState[port];
}

extern "C" int mnuMcdSetPortState(MnuMcd *arg0, int port, int val)
{
    if ((checkPortValid(port) ^ 1) & 1) {
        return 0;
    }
    arg0->m_portState[port] = val;
    return 1;
}

extern "C" void mnuMcdSetAllPortStates(MnuMcd *arg0, int val)
{
    for (int i = 0; i < 2; i++) {
        arg0->m_portState[i] = val;
    }
}

extern "C" void mnuMcdSetPort(MnuMcd *arg0, int arg1)
{
    arg0->m_port = arg1;
}

extern "C" int mnuMcdRequestOp(MnuMcd *arg0, int port, int op)
{
    arg0->m_pollEnable = 0;
    if (arg0->m_reqOp == 0) {
        mnuMcdSetPort(arg0, port);
        mnuMcdSetPortState(arg0, arg0->m_port, 0);
        arg0->m_reqOp = op;
        return 1;
    }
    return 0;
}

extern "C" void mnuMcdSetMessage(MnuMcd *arg0, int arg1)
{
    int flags = arg0->m_statusFlags;
    if (arg1 == arg0->m_slotState) {
        arg0->m_statusFlags = flags & ~0x10;
        return;
    }
    arg0->m_slotState = arg1;
    arg0->m_subState = 0xA;
    arg0->m_statusFlags = flags | 0x14;
}

extern "C" void mnuMcdSetChoiceText(MnuMcd *arg0, int arg1)
{
    int flags = arg0->m_statusFlags;
    if (arg1 == arg0->m_subState) {
        arg0->m_statusFlags = flags & ~0x20;
        return;
    }
    arg0->m_subState = arg1;
    arg0->m_statusFlags = flags | 0x20;
}

extern "C" int mnuMcdIsOpDone(MnuMcd *arg0)
{
    return mnuMcdGetPortState(arg0, arg0->m_port) != 0;
}

extern "C" int mnuMcdRun(MnuMcd *arg0, BedPad *arg1)
{
    int ok = 0;

    if (arg0->m_open == 0) {
        return -1;
    }

    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 1;
        mcdInit(&arg0->m_card);
        arg0->m_pad38[1] = 0;
        arg0->m_winId0 = sceneOpenWindow(&((MagSystem *)arg0->m_sys)->m_scene, 0x200, 0x100, 0, -1);
        sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        ((MagSystem *)arg0->m_sys)->setWindowRect(arg0->m_winId0, 0x3C, 0x82, 0x7FFF, 0x200, 0x100);
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 1);
        arg0->m_winId1 = sceneOpenWindow(&((MagSystem *)arg0->m_sys)->m_scene, 0x200, 0x100, 0, -1);
        sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
        ((MagSystem *)arg0->m_sys)->setWindowRect(arg0->m_winId1, 0x3C, 0x82, 0x7FFF, 0x200, 0x100);
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 1);
        msgWinOpenAll(arg0->m_msgWin);
        break;
    case 1:
        mcdLoadIcon(&arg0->m_card, 0);
        arg0->m_step = 4;
        break;
    case 4: {
        int next = arg0->m_mode;
        arg0->m_step = next;
        arg0->m_curCmd = arg0->m_reqCmd;
        arg0->m_mode = 4;
        break;
    }
    case 2:
        switch (arg0->m_curCmd) {
        case 0:
            switch (mnuMcdRunBoot(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 5;
                break;
            }
            break;
        case 1:
            switch (mnuMcdRunChoosePort(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 2:
            switch (mnuMcdRunCheckSave(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 3:
            switch (mnuMcdRunCheckLoad(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 4:
            switch (mnuMcdRunCheckOnce(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 5:
            switch (mnuMcdRunSave(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 6:
            switch (mnuMcdRunLoad(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        }
        mnuMcdStepParts(arg0, arg1);
        break;
    case 5:
        arg0->m_step = 6;
        arg0->m_pollEnable = 0;
        mnuMcdStepParts(arg0, arg1);
        break;
    case 6:
        mnuMcdStepParts(arg0, arg1);
        if (arg0->m_opState == 0) {
            sceneCloseWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
            arg0->m_winId0 = -1;
            sceneCloseWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
            arg0->m_winId1 = -1;
            mcdFreeIcons(&arg0->m_card);
            mcdTerm(&arg0->m_card);
            arg0->m_step = 7;
            msgWinCloseAll(arg0->m_msgWin);
        }
        break;
    case 3:
    case 7:
    default:
        arg0->m_step = 0;
        arg0->m_mode = 2;
        ok = 1;
        arg0->m_reqCmd = 0;
        break;
    }

    return ok;
}

extern "C" int mnuMcdResetCursors(MnuMcd *arg0)
{
    for (int i = 0; i < 7; i++) {
        arg0->m_cursor[i] = 0;
    }
    return 0;
}

extern "C" int mnuMcdStepParts(MnuMcd *arg0, BedPad *arg1)
{
    (void)arg1;
    mnuMcdStepOp(arg0);
    mcdStep(&arg0->m_card);
    mnuMcdStepTexts(arg0);
    return 0;
}

extern "C" void mnuMcdSetSaveArgs(MnuMcd *arg0, const char *dir, const char *file, int size, void *buf, int, void *)
{
    if (dir == 0) {
        arg0->m_dirName[0] = 0;
    } else {
        strcpy(arg0->m_dirName, dir);
    }
    if (file == 0) {
        arg0->m_fileName[0] = 0;
    } else {
        strcpy(arg0->m_fileName, file);
    }
    arg0->m_saveSize = size;
    arg0->m_saveBuf = (int)buf;
}

extern "C" void mnuMcdSetLoadArgs(MnuMcd *arg0, const char *dir, int size, void *buf, int, void *)
{
    if (dir == 0) {
        arg0->m_dirName[0] = 0;
    } else {
        strcpy(arg0->m_dirName, dir);
    }
    arg0->m_saveBuf = (int)buf;
    arg0->m_saveSize = size;
    arg0->m_fileName[0] = 0;
}

extern "C" void mnuMcdSetFileName(MnuMcd *arg0, const char *file)
{
    if (file == 0) {
        arg0->m_fileName[0] = 0;
        return;
    }
    strcpy(arg0->m_fileName, file);
}

extern "C" int mnuMcdGetFileNum(MnuMcd *arg0)
{
    return arg0->m_card.m_dirCount;
}

extern "C" char *mnuMcdGetFileName(MnuMcd *arg0, int idx)
{
    return arg0->m_card.getName(idx);
}

extern "C" int mnuMcdGetFileSize(MnuMcd *arg0, int idx)
{
    return arg0->m_card.getSize(idx);
}

extern "C" int mnuMcdStepOp(MnuMcd *arg0)
{
    switch (arg0->m_opState) {
    case 0:
        if (arg0->m_pollEnable == 1) {
            if (arg0->m_reqOp == 0) {
                if ((arg0->m_pollTick & 7) == 4) {
                    arg0->m_opState = 1;
                    mnuMcdSetPortState(arg0, arg0->m_port, 0);
                }
                arg0->m_pollTick++;
            } else {
                arg0->m_opState = arg0->m_reqOp;
                arg0->m_reqOp = 0;
                mnuMcdSetPortState(arg0, arg0->m_port, 0);
            }
        } else {
            int *req = &arg0->m_reqOp;
            bool has = *req != 0;
            if (has) {
                arg0->m_opState = *req;
                *req = 0;
                mnuMcdSetPortState(arg0, arg0->m_port, 0);
            }
        }
        break;
    case 1: {
        McdMan *card = &arg0->m_card;
        card->m_port = arg0->m_port;
        mnuMcdSetPortState(arg0, arg0->m_port, 0);
        if ((arg0->m_cardStart = mcdStart(card, 0)) != 1) {
            break;
        }
        arg0->m_opState = 2;
    }
    case 2: {
        McdMan *card = &arg0->m_card;
        arg0->m_cardStatus = mcdGetStatus(card);
        if (arg0->m_cardStatus == 1) {
            break;
        }
        arg0->m_opState = 0;
        if (arg0->m_cardStatus == 2) {
            switch (card->m_err) {
            case 1:
            case 21:
                mnuMcdSetPortState(arg0, arg0->m_port, 1);
                if (card->m_free == 0) {
                    mnuMcdSetPortState(arg0, arg0->m_port, 3);
                }
                break;
            case 8:
            case 14:
                mnuMcdSetPortState(arg0, arg0->m_port, 2);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
        } else {
            mnuMcdSetPortState(arg0, arg0->m_port, 8);
        }
        break;
    }
    case 4: {
        McdMan *card = &arg0->m_card;
        card->m_port = arg0->m_port;
        mnuMcdSetPortState(arg0, arg0->m_port, 0);
        card->setPath("/BASLUS-21448/*");
        if ((arg0->m_cardStart = mcdStart(card, 0x12)) != 1) {
            break;
        }
        arg0->m_opState = 5;
    }
    case 5: {
        McdMan *card = &arg0->m_card;
        switch (arg0->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 1:
                if (mcdHasIconSys(card) != 0) {
                    mnuMcdSetPortState(arg0, arg0->m_port, 5);
                } else {
                    mnuMcdSetPortState(arg0, arg0->m_port, 7);
                }
                break;
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(arg0, arg0->m_port, 8);
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 6: {
        McdMan *card = &arg0->m_card;
        card->m_port = arg0->m_port;
        mnuMcdSetPortState(arg0, arg0->m_port, 0);
        if ((arg0->m_cardStart = mcdStart(card, 0x11)) != 1) {
            break;
        }
        arg0->m_opState = 7;
    }
    case 7: {
        McdMan *card = &arg0->m_card;
        switch (arg0->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 1:
                mnuMcdSetPortState(arg0, arg0->m_port, 1);
                break;
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(arg0, arg0->m_port, 8);
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 8: {
        McdMan *card = &arg0->m_card;
        card->m_port = arg0->m_port;
        mnuMcdSetPortState(arg0, arg0->m_port, 0);
        if ((arg0->m_cardStart = mcdStart(card, 0x13)) != 1) {
            break;
        }
        arg0->m_opState = 9;
    }
    case 9: {
        McdMan *card = &arg0->m_card;
        switch (arg0->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 1:
                mnuMcdSetPortState(arg0, arg0->m_port, 1);
                break;
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(arg0, arg0->m_port, 8);
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 10: {
        McdMan *card = &arg0->m_card;
        card->m_port = arg0->m_port;
        mnuMcdSetPortState(arg0, arg0->m_port, 0);
        if ((arg0->m_cardStart = mcdStart(card, 0x14)) != 1) {
            break;
        }
        arg0->m_opState = 11;
    }
    case 11: {
        McdMan *card = &arg0->m_card;
        switch (arg0->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 1:
                mnuMcdSetPortState(arg0, arg0->m_port, 1);
                break;
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        case 3:
        default:
            mnuMcdSetPortState(arg0, arg0->m_port, 8);
            arg0->m_opState = 0;
            switch (card->m_err) {
            case 5:
                mnuMcdSetPortState(arg0, arg0->m_port, 6);
                break;
            case 15:
                mnuMcdSetPortState(arg0, arg0->m_port, 7);
                break;
            case 7:
                mnuMcdSetPortState(arg0, arg0->m_port, 4);
                break;
            case 8:
            case 14:
            default:
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
                break;
            }
            break;
        }
        break;
    }
    case 12: {
        McdMan *card = &arg0->m_card;
        card->m_port = arg0->m_port;
        mnuMcdSetPortState(arg0, arg0->m_port, 0);
        if ((arg0->m_cardStart = mcdStart(card, 8)) != 1) {
            break;
        }
        arg0->m_opState = 13;
        break;
    }
    case 13: {
        McdMan *card = &arg0->m_card;
        switch (arg0->m_cardStatus = mcdGetStatus(card)) {
        case 1:
            break;
        case 2:
            arg0->m_opState = 0;
            if (card->m_err != 1) {
                mnuMcdSetPortState(arg0, arg0->m_port, 8);
            } else {
                mnuMcdSetPortState(arg0, arg0->m_port, 1);
            }
            break;
        case 3:
        default:
            arg0->m_opState = 0;
            mnuMcdSetPortState(arg0, arg0->m_port, 8);
            break;
        }
        break;
    }
    }
    return 0;
}

extern "C" int mnuMcdRunBoot(MnuMcd *arg0, BedPad *arg1)
{
    int ret = 0;
    int r;
    int menu = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 0x1C;
        arg0->m_statusFlags |= 2;
        break;
    case 0x1C:
        arg0->m_subStep = 1;
        arg0->m_cursor[menu] = 2;
        arg0->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(arg0) == 1) {
            if (arg0->m_checkBothPorts != 0) {
                arg0->m_subStep = 3;
            } else {
                arg0->m_subStep = 0x12;
            }
        }
        break;
    case 3:
        if (mnuMcdRequestOp(arg0, 1, 1) == 1) {
            arg0->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(arg0) == 1) {
            arg0->m_subStep = 9;
        }
        break;
    case 9:
        if (mnuMcdGetPortState(arg0, 0) == 4) {
            arg0->m_cursor[menu] = 1;
            arg0->m_subStep = 0x32;
        } else if (mnuMcdGetPortState(arg0, 1) == 4) {
            arg0->m_cursor[menu] = 1;
            arg0->m_subStep = 0x32;
        } else if (mnuMcdGetPortState(arg0, 0) == 3 || mnuMcdGetPortState(arg0, 0) == 1) {
            arg0->m_subStep = 0xA;
        } else if (mnuMcdGetPortState(arg0, 1) == 3 || mnuMcdGetPortState(arg0, 1) == 1) {
            arg0->m_subStep = 0xF;
        } else if (mnuMcdGetPortState(arg0, 0) == 8 && mnuMcdGetPortState(arg0, 1) == 8) {
            arg0->m_subStep = 0x1D;
            arg0->m_statusFlags &= ~1;
            arg0->m_statusFlags &= ~2;
        } else if (mnuMcdGetPortState(arg0, 0) == 8 || mnuMcdGetPortState(arg0, 1) == 8) {
            arg0->m_subStep = 0x23;
            arg0->m_statusFlags &= ~1;
            arg0->m_statusFlags &= ~2;
        }
        break;
    case 0xA:
        if (mnuMcdRequestOp(arg0, 0, 4) == 1) {
            arg0->m_subStep = 0xE;
        }
        break;
    case 0xE:
        if (mnuMcdIsOpDone(arg0) == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 8:
                if (arg0->m_checkBothPorts == 0) {
                    arg0->m_subStep = 0x1D;
                    arg0->m_statusFlags &= ~1;
                    arg0->m_statusFlags &= ~2;
                } else if (mnuMcdGetPortState(arg0, 1) == 3 || mnuMcdGetPortState(arg0, 1) == 1) {
                    arg0->m_subStep = 0xF;
                } else {
                    arg0->m_subStep = 0x1D;
                    arg0->m_statusFlags &= ~1;
                    arg0->m_statusFlags &= ~2;
                }
                break;
            case 5:
                arg0->m_cursor[menu] = 1;
                arg0->m_subStep = 0x32;
                break;
            case 6:
            case 7:
                if (mcdHasRoomForSave(&arg0->m_card) == 1) {
                    arg0->m_cursor[menu] = 1;
                    arg0->m_subStep = 0x32;
                } else {
                    if (arg0->m_checkBothPorts == 0) {
                        arg0->m_subStep = 0x28;
                        arg0->m_statusFlags &= ~1;
                        arg0->m_statusFlags &= ~2;
                    } else if (mnuMcdGetPortState(arg0, 1) == 3 || mnuMcdGetPortState(arg0, 1) == 1) {
                        arg0->m_subStep = 0xF;
                    } else {
                        arg0->m_subStep = 0x28;
                        arg0->m_statusFlags &= ~1;
                        arg0->m_statusFlags &= ~2;
                    }
                }
                break;
            }
        }
        break;
    case 0xF:
        if (mnuMcdRequestOp(arg0, 1, 4) == 1) {
            arg0->m_subStep = 0x10;
        }
        break;
    case 0x10:
        if (mnuMcdIsOpDone(arg0) == 1) {
            arg0->m_subStep = 0x11;
        }
        break;
    case 0x11:
        if (mnuMcdGetPortState(arg0, 0) == 8 && mnuMcdGetPortState(arg0, 1) == 8) {
            arg0->m_subStep = 0x1D;
            arg0->m_statusFlags &= ~1;
            arg0->m_statusFlags &= ~2;
        } else {
            switch (mnuMcdGetPortState(arg0, 1)) {
            case 8:
                arg0->m_subStep = 0x28;
                arg0->m_statusFlags &= ~1;
                arg0->m_statusFlags &= ~2;
                break;
            case 5:
                arg0->m_cursor[menu] = 1;
                arg0->m_subStep = 0x32;
                break;
            case 6:
            case 7:
                r = mcdHasRoomForSave(&arg0->m_card);
                if (r == 1) {
                    arg0->m_cursor[menu] = r;
                    arg0->m_subStep = 0x32;
                } else {
                    if (mnuMcdGetPortState(arg0, 0) == 8) {
                        arg0->m_subStep = 0x2B;
                    } else {
                        arg0->m_subStep = 0x2D;
                    }
                    arg0->m_statusFlags &= ~1;
                    arg0->m_statusFlags &= ~2;
                }
                break;
            }
        }
        break;
    case 0x12:
        switch (mnuMcdGetPortState(arg0, 0)) {
        case 4:
            arg0->m_cursor[menu] = 1;
            arg0->m_subStep = 0x32;
            break;
        case 1:
        case 3:
            arg0->m_subStep = 0xA;
            break;
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            arg0->m_subStep = 0x23;
            arg0->m_statusFlags &= ~1;
            arg0->m_statusFlags &= ~2;
            break;
        }
        break;
    case 0x1D:
        if (arg0->m_checkBothPorts == 0) {
            mnuMcdSetMessage(arg0, 1);
        } else {
            mnuMcdSetMessage(arg0, 3);
        }
        if (arg0->m_cursor[menu] == 2) {
            arg0->m_cursor[menu] = 0;
        }
        break;
    case 0x23:
        if (arg0->m_checkBothPorts == 0) {
            mnuMcdSetMessage(arg0, 1);
        } else {
            mnuMcdSetMessage(arg0, 3);
        }
        if (arg0->m_cursor[menu] == 2) {
            arg0->m_cursor[menu] = 0;
        }
        break;
    case 0x28:
        mnuMcdSetMessage(arg0, 4);
        if (arg0->m_cursor[menu] == 2) {
            arg0->m_cursor[menu] = 0;
        }
        break;
    case 0x2B:
        mnuMcdSetMessage(arg0, 5);
        if (arg0->m_cursor[menu] == 2) {
            arg0->m_cursor[menu] = 0;
        }
        break;
    case 0x2D:
        if (arg0->m_checkBothPorts == 0) {
            mnuMcdSetMessage(arg0, 4);
        } else {
            mnuMcdSetMessage(arg0, 6);
        }
        if (arg0->m_cursor[menu] == 2) {
            arg0->m_cursor[menu] = 0;
        }
        break;
    case 0x32:
        arg0->m_subStep = 0x33;
        break;
    case 0x33:
        arg0->m_subStep = 0;
        ret = arg0->m_cursor[menu] == 1;
        break;
    }

    switch (arg0->m_subStep) {
    case 0x32:
    case 0x33:
        break;
    default: {
        if (arg0->m_cursor[menu] != 2) {
            if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
                sndPlaySe(&g_sndMan, 4);
                if (arg0->m_cursor[menu] == 1) {
                    arg0->m_subStep = 0x32;
                } else {
                    arg0->m_subStep = 0x1C;
                    sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
                    sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
                    arg0->m_statusFlags &= ~1;
                    arg0->m_statusFlags &= ~2;
                    if (arg0->m_checkBothPorts == 0) {
                        mnuMcdSetMessage(arg0, 8);
                    } else {
                        mnuMcdSetMessage(arg0, 0xA);
                    }
                    arg0->m_cursor[menu] = 2;
                }
            } else {
                if (arg1->m_dpadRepeat & 0x80) {
                    if (arg0->m_cursor[menu] != 0) {
                        arg0->m_cursor[menu] = 0;
                        sndPlaySe(&g_sndMan, 1);
                    }
                } else if (arg1->m_dpadRepeat & 0x20) {
                    if (arg0->m_cursor[menu] != 1) {
                        arg0->m_cursor[menu] = 1;
                        sndPlaySe(&g_sndMan, 1);
                    }
                }
            }
        }
        break;
    }
    }

    switch (arg0->m_cursor[menu]) {
    case 0:
        mnuMcdSetChoiceText(arg0, 0);
        break;
    case 1:
        mnuMcdSetChoiceText(arg0, 1);
        break;
    case 2:
        mnuMcdSetChoiceText(arg0, 0xA);
        break;
    }
    return ret;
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

extern "C" int mnuMcdRunChoosePort(MnuMcd *arg0, BedPad *arg1)
{
    int step = 0;
    int ret = 0;
    int menu = 1;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        step = 0x11;
        arg0->m_pad38[0] = 0x35;
        arg0->m_cursor[menu] = 0;
        arg0->m_pad80[0] = 0;
        arg0->m_pad80[1] = 0;
        arg0->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(arg0) == 1) {
            arg0->m_subStep = 3;
        }
        break;
    case 3:
        if (mnuMcdRequestOp(arg0, 1, 1) == 1) {
            arg0->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(arg0) == 1) {
            arg0->m_subStep = 9;
        }
        break;
    case 9:
        arg0->m_subStep = 0x1D;
        step = 0x11;
        arg0->m_pad80[0] = mnuMcdGetPortState(arg0, 0);
        arg0->m_pad80[1] = mnuMcdGetPortState(arg0, 1);
        break;
    case 0x32:
        arg0->m_subStep = 0x33;
        switch (arg0->m_cursor[menu]) {
        case 0:
            mnuMcdSetPort(arg0, 0);
            break;
        case 1:
            mnuMcdSetPort(arg0, 1);
            break;
        case 2:
            mnuMcdSetPort(arg0, 0);
            break;
        }
        /* fallthrough */
    case 0x33:
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 1);
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 1);
        ret = 1;
        arg0->m_subStep = 0;
        break;
    }

    if (arg0->m_pad38[0] == 0x32 && arg0->m_subStep == 0x1D) {
        arg0->m_subStep = arg0->m_pad38[0];
    }

    switch (arg0->m_subStep) {
    case 0x32:
    case 0x33:
        break;
    default:
        if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
            switch (arg0->m_pad80[0]) {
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
                switch (arg0->m_cursor[menu]) {
                case 0:
                case 1:
                    arg0->m_pad38[0] = 0x32;
                    sndPlaySe(&g_sndMan, 4);
                    break;
                }
                break;
            }
        } else if ((padRepeatU(arg1) >> BEDPAD_BIT_CIRCLE) & 1) {
            arg0->m_pad38[0] = 0x32;
            arg0->m_cursor[menu] = 2;
            sndPlaySe(&g_sndMan, 2);
        } else {
            if (arg1->m_dpadRepeat & 0x80) {
                step = 1;
                if (arg0->m_cursor[menu] != 0) {
                    arg0->m_cursor[menu] = 0;
                    sndPlaySe(&g_sndMan, 1);
                }
            } else if (arg1->m_dpadRepeat & 0x20) {
                step = 1;
                if (arg0->m_cursor[menu] != 1) {
                    arg0->m_cursor[menu] = 1;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
        }
        break;
    }

    if (step != 0) {
        sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 0);
        switch (step) {
        case 1:
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x14, (int)D_002F88E0, 0);
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x28, (int)D_002F8910, 0);
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x3C, (int)D_002F8940, 0);
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x50, (int)D_002F8970, 0);
            break;
        case 2:
            if (mnuMcdGetPortState(arg0, 0) == 8) {
                ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x14, (int)D_002F89A0, 0);
            } else if (mnuMcdGetPortState(arg0, 1) == 8) {
                ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x14, (int)D_002F89D8, 0);
            }
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x28, (int)D_002F8A10, 0);
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x3C, (int)D_002F8A38, 0);
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x50, (int)D_002F8970, 0);
            break;
        case 0x63:
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x14, (int)D_002F8A68, 0);
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x28, (int)D_002F8A90, 0);
            ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0, 0x3C, (int)D_002F8AB8, 0);
            break;
        }
        if (step != 0x63) {
            switch (arg0->m_cursor[menu]) {
            case 0:
                ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0x1E, 0x78, (int)D_002F8AE8, 0);
                break;
            case 1:
                ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId0, 0x1E, 0x78, (int)D_002F8AE8, 8);
                break;
            }
        }
    }

    arg0->m_unk64++;
    return ret;
}

extern "C" int mnuMcdRunCheckSave(MnuMcd *arg0, BedPad *arg1)
{
    int step = 0;
    int ret = 0;
    int r;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 0x1C;
        break;
    case 0x1C:
        arg0->m_statusFlags &= ~1;
        arg0->m_statusFlags &= ~2;
        arg0->m_subStep = 1;
        mnuMcdSetMessage(arg0, 8);
        arg0->m_cursor[2] = 2;
        arg0->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(arg0) == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 1:
            case 3:
                arg0->m_subStep = 3;
                break;
            case 4:
                arg0->m_cursor[2] = 1;
                arg0->m_result = 1;
                arg0->m_subStep = 0x32;
                break;
            case 2:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                arg0->m_subStep = 0x1D;
                break;
            }
        }
        break;
    case 3:
        if (mnuMcdRequestOp(arg0, 0, 4) == 1) {
            arg0->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(arg0) == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 8:
                arg0->m_subStep = 0x1D;
                break;
            case 4:
            case 5:
                arg0->m_cursor[2] = 1;
                arg0->m_result = 1;
                arg0->m_subStep = 0x32;
                break;
            case 6:
            case 7:
                r = mcdHasRoomForSave(&arg0->m_card);
                if (r == 1) {
                    arg0->m_cursor[2] = r;
                    arg0->m_result = r;
                    arg0->m_subStep = 0x32;
                } else {
                    arg0->m_subStep = 0x23;
                }
                break;
            }
        }
        break;
    case 0x1D: {
        int *cursor = &arg0->m_cursor[2];
        step = 1;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x23: {
        int *cursor = &arg0->m_cursor[2];
        step = 2;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x32:
        arg0->m_subStep = 0x33;
        break;
    case 0x33:
        arg0->m_statusFlags = 2;
        arg0->m_subStep = 0;
        ret = arg0->m_cursor[2] == 1;
        break;
    }

    switch (arg0->m_subStep) {
    case 0:
    case 0x1C:
    case 0x32:
    case 0x33:
        break;
    default: {
        int *cursor = &arg0->m_cursor[2];
        int cur = *cursor;
        if (cur != 2) {
            if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
                sndPlaySe(&g_sndMan, 4);
                if (*cursor == 1) {
                    arg0->m_result = 2;
                    arg0->m_subStep = 0x32;
                } else {
                    arg0->m_subStep = 0x1C;
                    step = 0x63;
                    sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
                    sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
                    *cursor = 2;
                }
            } else {
                if (arg1->m_dpadRepeat & 0x80) {
                    if (cur != 0) {
                        *cursor = 0;
                        sndPlaySe(&g_sndMan, 1);
                    }
                } else if (arg1->m_dpadRepeat & 0x20) {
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
        arg0->m_statusFlags &= ~1;
        arg0->m_statusFlags &= ~2;
        switch (step) {
        case 1:
            mnuMcdSetMessage(arg0, 1);
            break;
        case 2:
            mnuMcdSetMessage(arg0, 7);
            break;
        case 0x63:
            mnuMcdSetMessage(arg0, 8);
            break;
        }
        if (step != 0x63) {
            switch (arg0->m_textKind) {
            case 0:
                break;
            case 1:
                switch (arg0->m_cursor[2]) {
                case 0:
                    mnuMcdSetChoiceText(arg0, 2);
                    break;
                case 1:
                    mnuMcdSetChoiceText(arg0, 3);
                    break;
                }
                break;
            case 2:
                switch (arg0->m_cursor[2]) {
                case 0:
                    mnuMcdSetChoiceText(arg0, 4);
                    break;
                case 1:
                    mnuMcdSetChoiceText(arg0, 5);
                    break;
                }
                break;
            }
        }
    }

    arg0->m_unk64++;
    return ret;
}

extern "C" int atoi(const char *);
extern "C" int mnuMcdHasSaveData(MnuMcd *arg0)
{
    int values[5];
    char digits[3];

    if (mnuMcdGetFileNum(arg0) <= 0) {
        return 0;
    }
    for (int i = 0; i < mnuMcdGetFileNum(arg0); i++) {
        const char *name = ((const MnuMcd *)arg0)->m_card.getName(i);
        if (name[0] == 'd' && name[1] == 't') {
            int error = 0;
            for (int n = 0; n < 5; n++) {
                digits[0] = name[n * 2 + 2];
                digits[1] = name[n * 2 + 3];
                digits[2] = 0;
                if (digits[0] == '_' || digits[1] == '_') {
                    error = 1;
                } else {
                    int value = atoi(digits);
                    if (value < 0) {
                        error = 1;
                        break;
                    }
                    values[n] = value;
                }
            }
            if (error != 1 && values[0] >= 0 && values[1] / 10 == 0) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int mnuMcdRunCheckLoad(MnuMcd *arg0, BedPad *arg1)
{
    int step = 0;
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 0x1C;
        break;
    case 0x1C:
        arg0->m_statusFlags &= ~1;
        arg0->m_statusFlags &= ~2;
        arg0->m_subStep = 1;
        mnuMcdSetMessage(arg0, 8);
        arg0->m_cursor[3] = 2;
        arg0->m_unk64 = 0;
        break;
    case 1:
        if (mnuMcdRequestOp(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(arg0) == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 1:
            case 3:
                arg0->m_subStep = 3;
                break;
            case 4:
                arg0->m_subStep = 0x28;
                break;
            case 2:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                arg0->m_subStep = 0x1D;
                break;
            }
        }
        break;
    case 3:
        if (mnuMcdRequestOp(arg0, 0, 4) == 1) {
            arg0->m_subStep = 4;
        }
        break;
    case 4:
        if (mnuMcdIsOpDone(arg0) == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 8:
                arg0->m_subStep = 0x1D;
                break;
            case 4:
            case 6:
                arg0->m_subStep = 0x28;
                break;
            case 5:
            case 7:
                if (mnuMcdHasSaveData(arg0) != 0) {
                    arg0->m_cursor[3] = 1;
                    arg0->m_result = 1;
                    arg0->m_subStep = 0x32;
                } else {
                    arg0->m_subStep = 0x28;
                }
                break;
            }
        }
        break;
    case 0x1D: {
        int *cursor = &arg0->m_cursor[3];
        step = 1;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x23: {
        int *cursor = &arg0->m_cursor[3];
        step = 2;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x28: {
        int *cursor = &arg0->m_cursor[3];
        step = 3;
        if (*cursor == 2) {
            *cursor = 0;
        }
        break;
    }
    case 0x32:
        arg0->m_subStep = 0x33;
        break;
    case 0x33:
        arg0->m_statusFlags = 2;
        arg0->m_subStep = 0;
        ret = arg0->m_cursor[3] == 1;
        break;
    }

    switch (arg0->m_subStep) {
    case 0:
    case 0x1C:
    case 0x32:
    case 0x33:
        break;
    default: {
        int *cursor = &arg0->m_cursor[3];
        int cur = *cursor;
        if (cur != 2) {
            if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
                sndPlaySe(&g_sndMan, 4);
                if (*cursor == 1) {
                    arg0->m_result = 2;
                    arg0->m_subStep = 0x32;
                } else {
                    arg0->m_subStep = 0x1C;
                    step = 0x63;
                    sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
                    sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
                    *cursor = 2;
                }
            } else {
                if (arg1->m_dpadRepeat & 0x80) {
                    if (cur != 0) {
                        *cursor = 0;
                        sndPlaySe(&g_sndMan, 1);
                    }
                } else if (arg1->m_dpadRepeat & 0x20) {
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
        arg0->m_statusFlags &= ~1;
        arg0->m_statusFlags &= ~2;
        switch (step) {
        case 1:
            mnuMcdSetMessage(arg0, 1);
            break;
        case 2:
            mnuMcdSetMessage(arg0, 4);
            break;
        case 3:
            mnuMcdSetMessage(arg0, 0x17);
            break;
        case 0x63:
            mnuMcdSetMessage(arg0, 8);
            break;
        }
        if (step != 0x63) {
            switch (arg0->m_textKind) {
            case 0:
                break;
            case 1:
                switch (arg0->m_cursor[3]) {
                case 0:
                    mnuMcdSetChoiceText(arg0, 2);
                    break;
                case 1:
                    mnuMcdSetChoiceText(arg0, 3);
                    break;
                }
                break;
            case 2:
                switch (arg0->m_cursor[3]) {
                case 0:
                    mnuMcdSetChoiceText(arg0, 4);
                    break;
                case 1:
                    mnuMcdSetChoiceText(arg0, 5);
                    break;
                }
                break;
            }
        }
    }

    arg0->m_unk64++;
    return ret;
}

extern "C" int mnuMcdRunCheckOnce(MnuMcd *arg0, BedPad *arg1)
{
    (void)arg1;
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        if (mnuMcdRequestOp(arg0, 0, 1) == 1) {
            arg0->m_subStep = 1;
        }
        break;
    case 1: {
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            mnuMcdGetPortState(arg0, arg0->m_port);
            arg0->m_result = r;
            arg0->m_subStep = 0x32;
        }
        break;
    }
    case 50:
        arg0->m_subStep = 0;
        ret = 1;
        break;
    }
    return ret;
}

extern "C" int mnuMcdRunSave(MnuMcd *arg0, BedPad *arg1)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_statusFlags &= ~1;
        arg0->m_statusFlags &= ~2;
        arg0->m_subStep = 1;
        mnuMcdSetMessage(arg0, 8);
        arg0->m_cursor[5] = 2;
        /* fallthrough */
    case 1:
        if (mnuMcdRequestOp(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdIsOpDone(arg0) == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 1:
                switch (arg0->m_card.m_err) {
                case 1:
                    arg0->m_subStep = 0x12;
                    break;
                case 0x15:
                    arg0->m_result = 2;
                    arg0->m_subStep = 0x32;
                    break;
                }
                break;
            case 3:
                arg0->m_subStep = 0x12;
                break;
            case 4:
                arg0->m_subStep = 3;
                break;
            case 2:
            case 5:
            case 6:
            case 7:
            case 8:
            default:
                arg0->m_result = 2;
                arg0->m_subStep = 0x32;
                break;
            }
        }
        break;
    case 3:
        mnuMcdSetMessage(arg0, 0xD);
        arg0->m_cursor[5] = 0;
        arg0->m_subStep = 4;
        /* fallthrough */
    case 4:
        arg0->m_decided = 0;
        if (mnuMcdRequestOp(arg0, 0, 1) != 1) {
            break;
        }
        arg0->m_subStep = 5;
        /* fallthrough */
    case 5:
    {
        int on = (padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1;
        if (on != 0) {
            arg0->m_decided = on;
            sndPlaySe(&g_sndMan, 4);
        } else if (arg0->m_decided == 0) {
            if (arg1->m_dpadRepeat & 0x80) {
                int *cursor = &arg0->m_cursor[5];
                if (*cursor != 0) {
                    *cursor = 0;
                    sndPlaySe(&g_sndMan, 1);
                }
            } else if (arg1->m_dpadRepeat & 0x20) {
                int *cursor = &arg0->m_cursor[5];
                if (*cursor != 1) {
                    *cursor = 1;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
        }
        int *cursors = arg0->m_cursor;
        switch (arg0->m_cursor[5]) {
        case 0:
            mnuMcdSetChoiceText(arg0, 6);
            break;
        case 1:
            mnuMcdSetChoiceText(arg0, 7);
            break;
        }
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 4:
                if (arg0->m_decided != 0) {
                    switch (cursors[5]) {
                    case 0:
                        arg0->m_result = 2;
                        arg0->m_subStep = 0x32;
                        break;
                    case 1:
                        arg0->m_subStep = 9;
                        break;
                    }
                } else {
                    arg0->m_subStep = 4;
                }
                break;
            case 2:
                arg0->m_result = 2;
                arg0->m_subStep = 0x32;
                break;
            case 8:
            default:
                arg0->m_subStep = 0x2D;
                break;
            }
        }
        break;
    }
    case 9:
        mnuMcdSetMessage(arg0, 0xE);
        mnuMcdSetChoiceText(arg0, 0xA);
        if (mnuMcdRequestOp(arg0, 0, 0xC) == 1) {
            arg0->m_subStep = 0xA;
        }
        break;
    case 0xA: {
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            if (mnuMcdGetPortState(arg0, arg0->m_port) != 1) {
                arg0->m_subStep = 0x2F;
            } else {
                arg0->m_subStep = 0xB;
                mnuMcdSetMessage(arg0, 0xF);
                mnuMcdSetChoiceText(arg0, 0xA);
                arg0->m_waitTimer = 0x3C;
            }
        }
        break;
    }
    case 0xB:
        if (mnuMcdRequestOp(arg0, 0, 1) != 1) {
            break;
        }
        arg0->m_subStep = 0xC;
        /* fallthrough */
    case 0xC: {
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            if (mnuMcdGetPortState(arg0, arg0->m_port) == 1) {
                if (arg0->m_waitTimer <= 0) {
                    arg0->m_subStep = 0xE;
                    mnuMcdSetMessage(arg0, 0xB);
                } else {
                    arg0->m_subStep = 0xB;
                }
            } else {
                arg0->m_subStep = 0x2D;
            }
        }
        arg0->m_waitTimer--;
        break;
    }
    case 0xE:
        if (mnuMcdRequestOp(arg0, 0, 6) == 1) {
            arg0->m_subStep = 0xF;
        }
        break;
    case 0xF: {
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 1:
                arg0->m_subStep = 0x10;
                break;
            case 2:
                arg0->m_result = 2;
                arg0->m_subStep = 0x32;
                break;
            case 8:
            default:
                arg0->m_subStep = 0x2D;
                break;
            }
        }
        break;
    }
    case 0x10:
        arg0->m_subStep = 0x11;
        /* fallthrough */
    case 0x11:
        arg0->m_subStep = 0x1D;
        break;
    case 0x12:
        if (mnuMcdRequestOp(arg0, 0, 4) == 1) {
            arg0->m_subStep = 0x13;
        }
        break;
    case 0x13:
        if (mnuMcdIsOpDone(arg0) == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 6:
            case 7:
                if (mcdHasRoomForSave(&arg0->m_card) == 1) {
                    arg0->m_subStep = 0xE;
                    mnuMcdSetMessage(arg0, 0xB);
                } else {
                    arg0->m_subStep = 0x1D;
                }
                break;
            case 5:
                arg0->m_subStep = 0x1D;
                break;
            case 4:
            case 8:
                arg0->m_result = 2;
                arg0->m_subStep = 0x32;
                break;
            }
        }
        break;
    case 0x1D:
        if (mcdHasFile(&arg0->m_card, arg0->m_fileName[0] != 0 ? &arg0->m_fileName[14] : 0) != 0) {
            arg0->m_subStep = 0x20;
        } else {
            arg0->m_subStep = 0x1E;
        }
        break;
    case 0x1E: {
        arg0->m_card.setPath(arg0->m_fileName);
        arg0->m_card.setPath2(arg0->m_dirName);
        MnuMcdCard *card = &arg0->m_card;
        card->m_buf = (void *)arg0->m_saveBuf;
        card->m_bufSize = arg0->m_saveSize;
        mnuMcdSetMessage(arg0, 0xB);
        mnuMcdSetChoiceText(arg0, 0xA);
        arg0->m_subStep = 0x1F;
    }
        /* fallthrough */
    case 0x1F:
        if (mnuMcdRequestOp(arg0, 0, 8) == 1) {
            arg0->m_subStep = 0x23;
        }
        break;
    case 0x20:
        mnuMcdSetMessage(arg0, 0x12);
        arg0->m_cursor[5] = 0;
        arg0->m_subStep = 0x21;
        /* fallthrough */
    case 0x21:
        arg0->m_decided = 0;
        if (mnuMcdRequestOp(arg0, 0, 1) != 1) {
            break;
        }
        arg0->m_subStep = 0x22;
        /* fallthrough */
    case 0x22:
    {
        int on = (padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1;
        if (on != 0) {
            arg0->m_decided = on;
            sndPlaySe(&g_sndMan, 4);
        } else if (arg0->m_decided == 0) {
            if (arg1->m_dpadRepeat & 0x80) {
                int *cursor = &arg0->m_cursor[5];
                if (*cursor != 0) {
                    *cursor = 0;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
            if (arg1->m_dpadRepeat & 0x20) {
                int *cursor = &arg0->m_cursor[5];
                if (*cursor != 1) {
                    *cursor = 1;
                    sndPlaySe(&g_sndMan, 1);
                }
            }
        }
        int *cursors = arg0->m_cursor;
        switch (arg0->m_cursor[5]) {
        case 0:
            mnuMcdSetChoiceText(arg0, 8);
            break;
        case 1:
            mnuMcdSetChoiceText(arg0, 9);
            break;
        }
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 1:
            case 3:
                if (arg0->m_decided != 0) {
                    switch (cursors[5]) {
                    case 0:
                        arg0->m_result = 2;
                        arg0->m_subStep = 0x32;
                        break;
                    case 1:
                        arg0->m_subStep = 0x1E;
                        break;
                    }
                } else {
                    arg0->m_subStep = 0x21;
                }
                break;
            case 8:
            default:
                arg0->m_result = 2;
                arg0->m_subStep = 0x32;
                break;
            }
        }
        break;
    }
    case 0x23: {
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            if (mnuMcdGetPortState(arg0, arg0->m_port) != 1) {
                arg0->m_subStep = 0x2D;
            } else {
                arg0->m_subStep = 0x28;
            }
        }
        break;
    }
    case 0x28:
        mnuMcdSetMessage(arg0, 0x13);
        arg0->m_subStep = 0x29;
        arg0->m_waitTimer = 0x3C;
        /* fallthrough */
    case 0x29:
        if (arg0->m_waitTimer-- <= 0) {
            arg0->m_subStep = 0x2B;
        }
        break;
    case 0x2B:
        mnuMcdSetMessage(arg0, 0);
        arg0->m_result = 1;
        arg0->m_subStep = 0x32;
        break;
    case 0x2D:
        mnuMcdSetMessage(arg0, 0x15);
        arg0->m_cursor[5] = 0;
        arg0->m_decided = 0;
        arg0->m_subStep = 0x2E;
        goto wait_btn;
    case 0x2F:
        mnuMcdSetMessage(arg0, 0x16);
        arg0->m_cursor[5] = 0;
        arg0->m_decided = 0;
        arg0->m_subStep = 0x30;
    case 0x2E:
    case 0x30:
    wait_btn: {
        int on = (padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1;
        if (on != 0) {
            arg0->m_decided = on;
            sndPlaySe(&g_sndMan, 4);
        }
        if (arg0->m_decided != 0) {
            arg0->m_result = 2;
            arg0->m_subStep = 0x32;
        }
        break;
    }
    case 0x32:
        arg0->m_subStep = 0x33;
        /* fallthrough */
    case 0x33:
        arg0->m_subStep = 0;
        arg0->m_statusFlags = 2;
        ret = 1;
        break;
    }

    arg0->m_unk64++;
    return ret;
}

extern "C" int mnuMcdRunLoad(MnuMcd *arg0, BedPad *arg1)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_statusFlags &= ~1;
        arg0->m_statusFlags &= ~2;
        arg0->m_subStep = 1;
        mnuMcdSetMessage(arg0, 0xC);
        arg0->m_cursor[6] = 2;
        /* fallthrough */
    case 1:
        if (mnuMcdRequestOp(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2: {
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            switch (mnuMcdGetPortState(arg0, arg0->m_port)) {
            case 1:
            case 3:
                switch (arg0->m_card.m_err) {
                case 1:
                    arg0->m_subStep = 0x1D;
                    break;
                case 0x15:
                    arg0->m_result = 3;
                    arg0->m_subStep = 0x2D;
                    break;
                }
                break;
            case 4:
                arg0->m_result = 3;
                arg0->m_subStep = 0x2D;
                break;
            default:
                arg0->m_result = 3;
                arg0->m_subStep = 0x2D;
                break;
            }
        }
        break;
    }
    case 0x1D: {
        MnuMcdCard *card = &arg0->m_card;
        card->setPath(arg0->m_dirName);
        card->m_buf = (void *)arg0->m_saveBuf;
        card->m_bufSize = arg0->m_saveSize;
        if (mnuMcdRequestOp(arg0, 0, 0xA) == 1) {
            arg0->m_subStep = 0x23;
        }
        break;
    }
    case 0x23: {
        int r = mnuMcdIsOpDone(arg0);
        if (r == 1) {
            if (mnuMcdGetPortState(arg0, arg0->m_port) != 1) {
                arg0->m_result = 3;
                arg0->m_subStep = 0x2D;
            } else if (mnuMcdCheckSums(arg0, (unsigned char *)arg0->m_saveBuf) == 1) {
                arg0->m_subStep = 0x28;
            } else {
                arg0->m_result = 4;
                arg0->m_subStep = 0x2B;
            }
        }
        break;
    }
    case 0x28:
        mnuMcdSetMessage(arg0, 0x14);
        arg0->m_subStep = 0x29;
        arg0->m_waitTimer = 0x3C;
        /* fallthrough */
    case 0x29:
        if (arg0->m_waitTimer-- <= 0) {
            arg0->m_subStep = 0x2A;
        }
        break;
    case 0x2A:
        mnuMcdSetMessage(arg0, 0);
        arg0->m_result = 1;
        arg0->m_subStep = 0x32;
        break;
    case 0x2B:
        mnuMcdSetMessage(arg0, 0x10);
        arg0->m_subStep = 0x2C;
        goto wait_btn;
    case 0x2D:
        mnuMcdSetMessage(arg0, 0x11);
        arg0->m_subStep = 0x2E;
    case 0x2C:
    case 0x2E:
    wait_btn:
        if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
            arg0->m_subStep = 0x32;
            sndPlaySe(&g_sndMan, 4);
        }
        break;
    case 0x32:
        arg0->m_subStep = 0x33;
        /* fallthrough */
    case 0x33:
        arg0->m_subStep = 0;
        arg0->m_statusFlags = 2;
        ret = 1;
        break;
    }
    arg0->m_unk64++;
    return ret;
}

extern "C" void mnuMcdStepTexts(MnuMcd *arg0)
{
    if (arg0->m_winId0 < 0 || arg0->m_winId1 < 0) {
        return;
    }
    if (arg0->m_statusFlags & 1) {
        return;
    }

    if (arg0->m_statusFlags & 2) {
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 1);
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 1);
        msgWinCloseAll(arg0->m_msgWin);
        arg0->m_busy = 0;
    } else {
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 0);
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 0);
        arg0->m_busy = 1;
    }

    if (arg0->m_statusFlags & 4) {
        arg0->m_statusFlags &= ~4;
        sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
        msgWinCloseAll(arg0->m_msgWin);
    }

    if (arg0->m_statusFlags & 8) {
        arg0->m_unk64 = 0;
    }

    if (arg0->m_statusFlags & 0x10) {
        arg0->m_statusFlags &= ~0x10;
        if (msgWinGetState(arg0->m_msgWin, arg0->m_winId0) != 0) {
            msgWinCloseAll(arg0->m_msgWin);
        }
        msgWinOpenAll(arg0->m_msgWin);
        switch (arg0->m_slotState) {
        case 1:
        case 2:
        case 3:
            switch (arg0->m_textKind) {
            case 0:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x1D), 0);
                break;
            case 1:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x1E), 0);
                break;
            case 2:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x1F), 0);
                break;
            }
            break;
        case 4:
        case 5:
        case 6:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x20), 0);
            break;
        case 7:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x21), 0);
            break;
        case 8:
        case 9:
        case 10:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x23), 0);
            break;
        case 11:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x24), 0);
            break;
        case 12:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x25), 0);
            break;
        case 13:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x26), 0);
            break;
        case 14:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x27), 0);
            break;
        case 15:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x28), 0);
            break;
        case 16:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x29), 0);
            break;
        case 17:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x2A), 0);
            break;
        case 21:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x2B), 0);
            break;
        case 22:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x2C), 0);
            break;
        case 18:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x2D), 0);
            break;
        case 19:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x2E), 0);
            break;
        case 20:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x2F), 0);
            break;
        case 23:
            msgWinShowText(arg0->m_msgWin, arg0->m_winId0, msgGetText(0x22), 0);
            break;
        }
    }

    if (arg0->m_statusFlags & 0x20) {
        arg0->m_statusFlags &= ~0x20;
        if (msgWinGetState(arg0->m_msgWin, arg0->m_winId1) != 0) {
            msgWinCloseAll(arg0->m_msgWin);
        }
        msgWinOpenAll(arg0->m_msgWin);
        switch (arg0->m_slotState) {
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
            switch (arg0->m_subState) {
            case 0:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x30), 0);
                break;
            case 1:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x31), 0);
                break;
            case 2:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x32), 0);
                break;
            case 3:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x33), 0);
                break;
            case 4:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x34), 0);
                break;
            case 5:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x35), 0);
                break;
            case 6:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x36), 0);
                break;
            case 7:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x37), 0);
                break;
            case 8:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x38), 0);
                break;
            case 9:
                msgWinShowText(arg0->m_msgWin, arg0->m_winId1, msgGetText(0x39), 0);
                break;
            }
            break;
        }
    }

    arg0->m_unk64++;
    if (arg0->m_unk64 >= 0x31) {
        arg0->m_unk64 = 0;
    }

    if (msgWinGetState(arg0->m_msgWin, arg0->m_winId0) != 0 ||
        msgWinGetState(arg0->m_msgWin, arg0->m_winId1) != 0) {
        msgWinStepAll(arg0->m_msgWin);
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

extern "C" int mnuDlgOpen(MnuDlgObj *arg0)
{
    if (arg0->m_open == 1) {
        return -1;
    }
    int cur = (int)MagSystem::m_current_system;
    arg0->m_open = 1;
    arg0->m_sys = cur;
    arg0->m_step = 0;
    arg0->m_mode = 0;
    arg0->m_subStep = 0;
    mnuDlgAllocText((MnuDlg *)arg0);
    msgWinOpenAll(arg0->m_msgWin);
    return 0;
}

extern "C" int mnuDlgClose(MnuDlgObj *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    mnuDlgFreeText((MnuDlg *)arg0);
    msgWinCloseAll(arg0->m_msgWin);
    if (arg0->m_winId >= 0) {
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 1);
        sceneCloseWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
    }
    arg0->m_open = 0;
    return 0;
}

// Keep the allocation source string on the 16-byte boundary after the ten-entry switch table.
extern const char dlgSourceFile[] __attribute__((aligned(16))) = "mnu/mnudlg.cpp";

extern "C" void mnuDlgAllocLines(MnuDlgObj *arg0, char **lines, int count, int size)
{
    (void)arg0;
    if (count > 0) {
        char **p = lines;
        int n = count;
        do {
            if (*p == 0) {
                *p = (char *)g_bedMemory.alloc(size, dlgSourceFile, 0x78, 0, 2);
            }
            n--;
            p++;
        } while (n != 0);
    }
}

extern "C" void mnuDlgFreeLines(MnuDlgObj *arg0, char **lines, int count)
{
    (void)arg0;
    if (count > 0) {
        char **p = lines;
        int n = count;
        do {
            if (*p != 0) {
                heapFree(*p);
            }
            n--;
            *p = 0;
            p++;
        } while (n != 0);
    }
}
