#include "include_asm.h"
#include "mnu/mnudlg.h"
#include "mag/magsystem.h"
extern "C" int scePrintf(const char *, ...);
extern "C" void mnuMcdTerm(MnuMcd *);
extern int D_002DB280;
extern int D_002DB284;
extern int D_002DB288;
extern int g_dbgCardCursor;
extern int D_002DB290;
extern int D_002DB294;
extern int g_dbgCardMenuState;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" void mnuMcdInitTerm(int, int);
// The memory card menu object that mnuMcdInitTerm builds and tears down.
extern MnuMcd g_dbgCardMnuMcd;

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301720);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301730);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301748);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301760);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301778);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301790);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_003017A8);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_003017C0);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_003017D8);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_003017F0);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301808);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_0030180C);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301820);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301838);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301850);

INCLUDE_RODATA("asm/nonmatchings/unk/002155F4", D_00301868);

extern "C" void assertFailed(const char *file, int line, const char *expr)
{
    scePrintf("Assertion Failed: %s(%d)   %s\n", file, line, expr);
    for (;;) {
    }
}

// The assertion handler ends at 00215634; the following entry is a debug menu.
extern "C" void dbgCardMenu()
{
    BedPad localPad;
    int changed = 0;
    BedPad *pad = &MagSystem::m_current_system->m_pad[0];
    unsigned int repeat;
    int *enabled = &D_002DB290;
    if (*enabled == 0) {
        *enabled = 1;
    }
    if (*enabled != 1 || D_002DB294 != 0) {
        goto done;
    }

    switch (g_dbgCardMenuState) {
    case 0:
        changed = 1;
        scePrintf("--------------------------------------------------futuki\n");
        g_dbgCardMenuState = changed;
        D_002DB280 = 0;
        D_002DB284 = 0;
        D_002DB288 = 0;
        g_dbgCardCursor = 3;
        break;
    case 1:
        if ((pad->m_repeat >> BEDPAD_BIT_SQUARE) & 1) {
            g_dbgCardMenuState = 2;
        }
        break;
    case 3:
        mnuMcdStep(&g_dbgCardMnuMcd, pad);
        if ((pad->m_repeat >> BEDPAD_BIT_SQUARE) & 1) {
            g_dbgCardMenuState = 4;
        }
        break;
    case 4:
        mnuMcdTerm(&g_dbgCardMnuMcd);
        g_dbgCardMenuState = 1;
        break;
    case 2:
    default:
        break;
    }

    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_UP) & 1) {
        int *targetField;
        switch (g_dbgCardCursor) {
        case 0:
            targetField = &D_002DB280;
            goto decrement;
        case 1:
            targetField = &D_002DB284;
            goto decrement;
        case 2:
            targetField = &D_002DB288;
        decrement:
            if (*targetField > 0) {
                --*targetField;
            }
            break;
        default:
            break;
        }
        changed |= 1;
    }
    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_DOWN) & 1) {
        int *targetField;
        switch (g_dbgCardCursor) {
        case 0:
            ++D_002DB280;
            break;
        case 1:
            targetField = &D_002DB284;
            goto increment;
        case 2:
            targetField = &D_002DB288;
        increment:
            if (*targetField < 6) {
                ++*targetField;
            }
            break;
        default:
            break;
        }
        changed |= 1;
    }
    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_RIGHT) & 1) {
        if (g_dbgCardCursor < 2) {
            ++g_dbgCardCursor;
        }
        changed |= 1;
    }
    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_LEFT) & 1) {
        if (g_dbgCardCursor > 0) {
            --g_dbgCardCursor;
        }
        changed |= 1;
    }
    changed |= (pad->m_repeat >> BEDPAD_BIT_L1) & 1;
    changed |= (pad->m_repeat >> BEDPAD_BIT_L2) & 1;
    if (pad->getLeftX() > 0.1f) {
        changed |= 1;
    }
    if (pad->getLeftX() < -0.1f) {
        changed |= 1;
    }
    if (pad->getLeftY() > 0.1f) {
        changed |= 1;
    }
    if (pad->getLeftY() < -0.1f) {
        changed |= 1;
    }
    changed |= (pad->m_repeat >> BEDPAD_BIT_CROSS) & 1;
    if (changed != 0) {
        scePrintf("--------------------------------------------------\n");
    }
done:
    return;
}

extern "C" void mnuMcdInitTerm(int action, int targetId)
{
    if (targetId == 0xFFFF) {
        if (action == 1) {
            mnuMcdCtor(&g_dbgCardMnuMcd);
        }
        if (action == 0) {
            mnuMcdDtor(&g_dbgCardMnuMcd, 2);
        }
    }
}


extern "C" void mnuMcdStaticCtor()
{
    mnuMcdInitTerm(1, 0xFFFF);
}


extern "C" void mnuMcdStaticDtor()
{
    mnuMcdInitTerm(0, 0xFFFF);
}

