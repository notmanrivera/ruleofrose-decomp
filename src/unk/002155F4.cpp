#include "include_asm.h"
#include "mnu/mnudlg.h"
#include "mag/magsystem.h"
extern "C" int scePrintf(const char *, ...);
extern "C" void func_001A13F0(MnuMcd *);
extern int D_002DB280;
extern int D_002DB284;
extern int D_002DB288;
extern int D_002DB28C;
extern int D_002DB290;
extern int D_002DB294;
extern int D_002DB298;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" void func_00215998(int, int);
// The memory card menu object that func_00215998 builds and tears down.
extern MnuMcd D_002D9E80;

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

extern "C" void func_002155F4(const char *file, int line, const char *expr)
{
    scePrintf("Assertion Failed: %s(%d)   %s\n", file, line, expr);
    for (;;) {
    }
}

// The assertion handler ends at 00215634; the following entry is a debug menu.
extern "C" void func_00215634()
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

    switch (D_002DB298) {
    case 0:
        changed = 1;
        scePrintf("--------------------------------------------------futuki\n");
        D_002DB298 = changed;
        D_002DB280 = 0;
        D_002DB284 = 0;
        D_002DB288 = 0;
        D_002DB28C = 3;
        break;
    case 1:
        if ((pad->m_repeat >> BEDPAD_BIT_SQUARE) & 1) {
            D_002DB298 = 2;
        }
        break;
    case 3:
        func_001A1414(&D_002D9E80, pad);
        if ((pad->m_repeat >> BEDPAD_BIT_SQUARE) & 1) {
            D_002DB298 = 4;
        }
        break;
    case 4:
        func_001A13F0(&D_002D9E80);
        D_002DB298 = 1;
        break;
    case 2:
    default:
        break;
    }

    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_UP) & 1) {
        int *value;
        switch (D_002DB28C) {
        case 0:
            value = &D_002DB280;
            goto decrement;
        case 1:
            value = &D_002DB284;
            goto decrement;
        case 2:
            value = &D_002DB288;
        decrement:
            if (*value > 0) {
                --*value;
            }
            break;
        default:
            break;
        }
        changed |= 1;
    }
    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_DOWN) & 1) {
        int *value;
        switch (D_002DB28C) {
        case 0:
            ++D_002DB280;
            break;
        case 1:
            value = &D_002DB284;
            goto increment;
        case 2:
            value = &D_002DB288;
        increment:
            if (*value < 6) {
                ++*value;
            }
            break;
        default:
            break;
        }
        changed |= 1;
    }
    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_RIGHT) & 1) {
        if (D_002DB28C < 2) {
            ++D_002DB28C;
        }
        changed |= 1;
    }
    repeat = pad->m_repeat;
    if ((repeat >> BEDPAD_BIT_LEFT) & 1) {
        if (D_002DB28C > 0) {
            --D_002DB28C;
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

extern "C" void func_00215998(int arg0, int arg1)
{
    if (arg1 == 0xFFFF) {
        if (arg0 == 1) {
            func_001A1244(&D_002D9E80);
        }
        if (arg0 == 0) {
            func_001A12A8(&D_002D9E80, 2);
        }
    }
}


extern "C" void func_002159F0()
{
    func_00215998(1, 0xFFFF);
}


extern "C" void func_00215A10()
{
    func_00215998(0, 0xFFFF);
}

