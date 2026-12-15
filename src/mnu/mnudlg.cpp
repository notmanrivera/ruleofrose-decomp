#include "include_asm.h"
#include "mnu/mnudlg.h"
#include "bed/bedpad.h"
#include "mag/magsystem.h"
#include "sdk/string.h"
#include "snd/sndman.h"

extern "C" void *X_alloc__9BedMemoryiPCciii(void *, int, const char *, int, int, int) asm("alloc__9BedMemoryiPCciii");
extern "C" int func_00134730(MagScene *, int, int, int, int);
extern "C" void func_001348B0(MagScene *, int);
extern "C" void func_001351B0(MagScene *, int, int);
extern "C" void func_00135594(MagScene *, int);
extern "C" void func_0018741C(void *);
extern "C" void func_00187464(void *);
extern "C" int func_001A17FC(MnuMcd *, BedPad *);
extern "C" int func_001A1B54(MnuMcd *, BedPad *);
extern "C" int func_001A239C(MnuMcd *, BedPad *);
extern "C" int func_001A2B14(MnuMcd *, BedPad *);
extern "C" int func_001A30CC(MnuMcd *, BedPad *);
extern "C" int func_001A3568(MnuMcd *);
extern "C" int func_001A36C4(MnuMcd *, BedPad *);
extern "C" int func_001A3B80(MnuMcd *, BedPad *);
extern "C" int func_001A3C4C(MnuMcd *, BedPad *);
extern "C" int func_001A44FC(MnuMcd *, BedPad *);
extern "C" int func_001A1CE4(...);
extern "C" int func_001874AC(MsgWin *);
extern "C" void func_001874F4(MnuMsgWin *, int, const char *, int);
extern "C" int func_001875C0(MsgWin *, int);
extern "C" int func_0018BB28(char *);
extern "C" void func_001A47F0(MnuMcd *);
extern "C" int func_001A4E88(...);
extern "C" int func_001A4F60(void *);
extern "C" void func_001A4FF0(void *);
extern "C" void func_001A5034(void *);
extern "C" void X_heapFree__FPv(void *) asm("heapFree__FPv");
extern int D_006E9800;
extern SndMan D_007B2580;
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

extern "C" int func_0017F8FC(SndMan *, int);
extern "C" int func_001A1430(MnuMcd *);
extern "C" int func_001A1468(MnuMcd *);
extern "C" int func_001A1574(MnuMcd *, unsigned char *) ASM_NOTHROW;
extern "C" int func_001A1684(MnuMcd *, int);
extern "C" int func_001A16B4(MnuMcd *, int, int);
extern "C" void func_001A1714(MnuMcd *, int);
extern "C" int func_001A171C(MnuMcd *, int, int);
extern "C" int func_001A17DC(MnuMcd *);
extern "C" int func_001A1B2C(MnuMcd *);
extern "C" int func_001A4D38(MnuDlgObj *);

static inline bool checkPortValid(const int &port)
{
    return port < 2;
}

static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline unsigned int padRepeatU(const BedPad *p) { return p->m_repeat; }

extern "C" void func_001A0950(MnuSub104 *arg0)
{
    if (arg0->m_lines[0] != 0) {
        for (int i = 0; i < 32; i++) {
            X_heapFree__FPv(arg0->m_lines[i]);
            arg0->m_lines[i] = 0;
        }
    }
}

// NON_MATCHING: 123/124 differ, 3 relocs differ (size 0x1F0, game 0x1E8), 106 edits
#ifdef NON_MATCHING
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern "C" int Xiiii_strncmp(int, int, int) asm("strncmp");
extern "C" void func_001A09B8(int arg0, int arg1, int arg2)
{
    int temp_s4;
    int temp_v0_2;
    int temp_v0_3;
    int temp_v1_2;
    int temp_v1_3;
    int var_a1;
    int var_a3;
    int var_s3;
    int var_s1;
    signed char var_v0;
    int temp_v0;
    unsigned char temp_a0;
    unsigned char temp_v1;
    int temp_s2;

    
    var_s1 = arg1;
    var_s3 = 0;
    if (M2C_FIELD(arg0, int *, 0) == 0) {
        goto block_20;
    }
    if (M2C_FIELD(arg0, int *, 0x70) == 1) {
        goto block_20;
    }
    M2C_FIELD(arg0, int *, 0x74) = (int) ((arg2 >> 0x12) & 1);
    M2C_FIELD(arg0, int *, 0x68) = (int) ((arg2 >> 0x10) & 1);
    M2C_FIELD(arg0, int *, 0x70) = 1;
    M2C_FIELD(arg0, int *, 0x64) = -1;
    M2C_FIELD(arg0, int *, 0x6C) = arg2;
    M2C_FIELD(arg0, int *, 0x78) = 0;
    M2C_FIELD(arg0, int *, 0x20) = 0;
    var_v0 = M2C_FIELD(var_s1, signed char *, 0);
    if (var_v0 != 0x23) {
        goto block_13;
    }
    temp_v1 = M2C_FIELD(var_s1, unsigned char *, 1);
    var_s1 += 2;
    if ((unsigned int) (temp_v1 - 0x30) >= 0xAU) {
        goto block_12;
    }
    M2C_FIELD(arg0, int *, 4) = (int) ((signed char) temp_v1 - 0x30);
    goto block_12;
block_5:
    var_s1 += 4;
    var_s3 = 0;
    (*(signed char *)M2C_FIELD(((temp_v1_2 * 4) + temp_s2), int *, 0x80)) = 0;
    goto block_12;
block_6:
    temp_a0 = (unsigned char) (*(signed char *)(var_s1));
    var_s1 += 1;
    temp_v0 = M2C_FIELD(((temp_v1_3 * 4) + temp_s2), int *, 0x80) + var_s3;
    var_s3 += 1;
    (*(unsigned char *)(temp_v0)) = temp_a0;
    if (var_s3 < 0x1F) {
        goto block_12;
    }
    *(int *)(M2C_FIELD(((M2C_FIELD(arg0, int *, 0x78) * 4) + temp_s2), int *, 0x80) + var_s3) = 0;
loop_8:
    if ((*(signed char *)(var_s1)) == 0) {
        goto block_16;
    }
    if (Xiiii_strncmp(temp_s4, var_s1, 4) == 0) {
        goto block_11;
    }
    var_s1 += 1;
    goto loop_8;
block_11:
block_12:
    var_v0 = (*(signed char *)(var_s1));
block_13:
    temp_s2 = arg0 + 4;
    if (var_v0 == 0) {
        goto block_16;
    }
    temp_s4 = (int) "#0#0";
    temp_v1_3 = M2C_FIELD(arg0, int *, 0x78);
    if (Xiiii_strncmp(temp_s4, var_s1, 4) != 0) {
        goto block_6;
    }
    *(int *)(M2C_FIELD(((temp_v1_3 * 4) + temp_s2), int *, 0x80) + var_s3) = 0;
    temp_v1_2 = M2C_FIELD(arg0, int *, 0x78) + 1;
    M2C_FIELD(arg0, int *, 0x78) = temp_v1_2;
    if (temp_v1_2 < 0x20) {
        goto block_5;
    }
block_16:
    var_a1 = 0;
    var_a3 = 0;
    *(int *)(M2C_FIELD(((M2C_FIELD(arg0, int *, 0x78) * 4) + arg0), int *, 0x84) + var_s3) = 0;
    temp_v0_2 = M2C_FIELD(arg0, int *, 0x78) + 1;
    M2C_FIELD(arg0, int *, 0x78) = temp_v0_2;
    if (temp_v0_2 <= 0) {
        goto block_19;
    }
loop_18:
    temp_v0_3 = (int) M2C_FIELD(arg0, int *, 0x6C) >> var_a1;
    var_a1 += 1;
    var_a3 += temp_v0_3 & 1;
    if (var_a1 < temp_v0_2) {
        goto loop_18;
    }
block_19:
    M2C_FIELD(arg0, int *, 0x20) = var_a3;
block_20:
    return;
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A09B8);
#endif

extern "C" int func_001A0BA0(MnuSub104 *arg0)
{
    if (arg0->m_open == 0) {
        return -2;
    }
    return arg0->m_result;
}

extern "C" void func_001A0BB8(MnuSub104 *arg0)
{
    if (arg0->m_open != 0 && arg0->m_active == 1) {
        arg0->m_subStep = 4;
    }
}

extern "C" int func_001A0BDC()
{
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A0BE4);

MnuMcd::MnuMcd()
{
    m_open = 0;
    func_001A1B2C(this);
}

MnuMcd::~MnuMcd()
{
    func_001A1468(this);
}

extern "C" void func_001A134C(MnuMcd *arg0)
{
    arg0->m_winId0 = -1;
    arg0->m_winId1 = -1;
    arg0->m_unk88 = 0;
    func_001A1430(arg0);
    arg0->m_active = 1;
    arg0->m_unk70 = 0;
    arg0->m_unk6C = 0;
    for (int i = 0; i < 2; i++) {
        arg0->m_portState[i] = 0;
    }
    arg0->m_unk8C = 0;
    arg0->m_reqOp = 0;
    arg0->m_sys = (int)MagSystem::m_current_system;
    func_001A1714(arg0, 0);
    arg0->m_statusFlags = 2;
    arg0->m_subState = 10;
    arg0->m_slotState = 0;
    arg0->m_unk13B8 = 0;
    arg0->m_busy = 0;
}

extern "C" void func_001A13F0(MnuMcd *arg0)
{
    func_001A1468(arg0);
}

extern "C" int func_001A140C(MnuMcd *arg0)
{
    return arg0->m_active;
}

extern "C" int func_001A1414(MnuMcd *arg0, BedPad *arg1)
{
    return func_001A17FC(arg0, arg1);
}

extern "C" void func_001A1428(void)
{
}

extern "C" int func_001A1430(MnuMcd *arg0)
{
    if (arg0->m_open == 1) {
        return -1;
    }
    arg0->m_open = 1;
    arg0->m_step = 0;
    arg0->m_mode = 4;
    arg0->m_unk2C = 0;
    arg0->m_reqCmd = 0;
    arg0->m_subStep = 0;
    return 0;
}

extern "C" int func_001A1468(MnuMcd *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    if (arg0->m_winId0 >= 0) {
        func_001348B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        arg0->m_winId0 = -1;
    }
    if (arg0->m_winId1 >= 0) {
        func_001348B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
        arg0->m_winId1 = -1;
    }
    func_00187C30(&arg0->m_card);
    func_001879C4(&arg0->m_card);
    func_00187464(arg0->m_msgWin);
    arg0->m_open = 0;
    arg0->m_active = 0;
    return 0;
}

extern "C" void func_001A1514(MnuMcd *arg0, unsigned char *buf)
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

// NON_MATCHING: 43/53 differ (size 0xD4, game 0xDC), 18 edits
#ifdef NON_MATCHING
extern "C" int func_001A1574(MnuMcd *arg0, unsigned char *buf)
{
    (void)arg0;
    int nonZero = 0;
    unsigned char *colSum = buf + 0x2D10;
    unsigned char *rowSum = buf + 0x2D20;
    unsigned char col[16];
    int i;
    for (i = 15; i >= 0; i--) {
        col[i] = 0;
    }

    for (int r = 0; r < 0x2D1; r++) {
        unsigned char sum = 0;
        for (i = 0; i < 0x10; i++) {
            sum += *buf;
            if (*buf != 0) {
                nonZero = 1;
            }
            col[i] += *buf;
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
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A1574);
#endif

extern "C" void func_001A1650(MnuMcd *arg0, int arg1)
{
    arg0->m_unk13B8 = arg1;
}

extern "C" int func_001A1658(MnuMcd *arg0, int arg1)
{
    if ((arg0->m_step ^ 4) != 0) {
        return 0;
    }
    arg0->m_reqCmd = arg1;
    arg0->m_result = 0;
    arg0->m_mode = 2;
    return 1;
}

extern "C" int func_001A1684(MnuMcd *arg0, int port)
{
    if ((checkPortValid(port) ^ 1) & 1) {
        return 8;
    }
    return arg0->m_portState[port];
}

extern "C" int func_001A16B4(MnuMcd *arg0, int port, int val)
{
    if ((checkPortValid(port) ^ 1) & 1) {
        return 0;
    }
    arg0->m_portState[port] = val;
    return 1;
}

extern "C" void func_001A16E8(MnuMcd *arg0, int val)
{
    for (int i = 0; i < 2; i++) {
        arg0->m_portState[i] = val;
    }
}

extern "C" void func_001A1714(MnuMcd *arg0, int arg1)
{
    arg0->m_port = arg1;
}

extern "C" int func_001A171C(MnuMcd *arg0, int port, int op)
{
    arg0->m_unk70 = 0;
    if (arg0->m_reqOp == 0) {
        func_001A1714(arg0, port);
        func_001A16B4(arg0, arg0->m_port, 0);
        arg0->m_reqOp = op;
        return 1;
    }
    return 0;
}

extern "C" void func_001A177C(MnuMcd *arg0, int arg1)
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

extern "C" void func_001A17B0(MnuMcd *arg0, int arg1)
{
    int flags = arg0->m_statusFlags;
    if (arg1 == arg0->m_subState) {
        arg0->m_statusFlags = flags & ~0x20;
        return;
    }
    arg0->m_subState = arg1;
    arg0->m_statusFlags = flags | 0x20;
}

extern "C" int func_001A17DC(MnuMcd *arg0)
{
    return func_001A1684(arg0, arg0->m_port) != 0;
}

// NON_MATCHING: 2/204 differ, 2 edits
#ifdef NON_MATCHING
extern "C" int func_001A17FC(MnuMcd *arg0, BedPad *arg1)
{
    int ok = 0;

    if (arg0->m_open == 0) {
        return -1;
    }

    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 1;
        func_00187788(&arg0->m_card);
        arg0->m_pad38[1] = 0;
        arg0->m_winId0 = func_00134730(&((MagSystem *)arg0->m_sys)->m_scene, 0x200, 0x100, 0, -1);
        func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        ((MagSystem *)arg0->m_sys)->func_00118980(arg0->m_winId0, 0x3C, 0x82, 0x7FFF, 0x200, 0x100);
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 1);
        arg0->m_winId1 = func_00134730(&((MagSystem *)arg0->m_sys)->m_scene, 0x200, 0x100, 0, -1);
        func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
        ((MagSystem *)arg0->m_sys)->func_00118980(arg0->m_winId1, 0x3C, 0x82, 0x7FFF, 0x200, 0x100);
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 1);
        func_0018741C(arg0->m_msgWin);
        break;
    case 1:
        func_00187B10(&arg0->m_card, 0);
        arg0->m_step = 4;
        break;
    case 4: {
        int next = arg0->m_mode;
        arg0->m_mode = 4;
        arg0->m_unk2C = arg0->m_reqCmd;
        arg0->m_step = next;
        break;
    }
    case 2:
        switch (arg0->m_unk2C) {
        case 0:
            switch (func_001A239C(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 5;
                break;
            }
            break;
        case 1:
            switch (func_001A2B14(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 2:
            switch (func_001A30CC(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 3:
            switch (func_001A36C4(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 4:
            switch (func_001A3B80(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 5:
            switch (func_001A3C4C(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        case 6:
            switch (func_001A44FC(arg0, arg1)) {
            case 0:
                break;
            case 1:
                arg0->m_step = 4;
                break;
            }
            break;
        }
        func_001A1B54(arg0, arg1);
        break;
    case 5:
        arg0->m_step = 6;
        arg0->m_unk70 = 0;
        func_001A1B54(arg0, arg1);
        break;
    case 6:
        func_001A1B54(arg0, arg1);
        if (arg0->m_unk8C == 0) {
            func_001348B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
            arg0->m_winId0 = -1;
            func_001348B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
            arg0->m_winId1 = -1;
            func_00187C30(&arg0->m_card);
            func_001879C4(&arg0->m_card);
            arg0->m_step = 7;
            func_00187464(arg0->m_msgWin);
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
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A17FC);
#endif

extern "C" int func_001A1B2C(MnuMcd *arg0)
{
    for (int i = 0; i < 7; i++) {
        arg0->m_cursor[i] = 0;
    }
    return 0;
}

extern "C" int func_001A1B54(MnuMcd *arg0, BedPad *arg1)
{
    (void)arg1;
    func_001A1CE4(arg0);
    func_00187C4C(&arg0->m_card);
    func_001A47F0(arg0);
    return 0;
}

extern "C" void func_001A1B8C(MnuMcd *arg0, const char *dir, const char *file, int size, int buf)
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
    arg0->m_saveBuf = buf;
}

extern "C" void func_001A1C08(MnuMcd *arg0, const char *dir, int size, int buf)
{
    if (dir == 0) {
        arg0->m_dirName[0] = 0;
    } else {
        strcpy(arg0->m_dirName, dir);
    }
    arg0->m_saveBuf = buf;
    arg0->m_saveSize = size;
    arg0->m_fileName[0] = 0;
}

extern "C" void func_001A1C64(MnuMcd *arg0, const char *file)
{
    if (file == 0) {
        arg0->m_fileName[0] = 0;
        return;
    }
    strcpy(arg0->m_fileName, file);
}

extern "C" int func_001A1C8C(MnuMcd *arg0)
{
    return arg0->m_card.m_dirCount;
}

extern "C" char *func_001A1C94(MnuMcd *arg0, int idx)
{
    return arg0->m_card.getName(idx);
}

extern "C" int func_001A1CBC(MnuMcd *arg0, int idx)
{
    return arg0->m_card.getSize(idx);
}

INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A1CE4);

INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A239C);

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

// NON_MATCHING: 2/366 differ, 2 edits
#ifdef NON_MATCHING
extern "C" int func_001A2B14(MnuMcd *arg0, BedPad *arg1)
{
    int step = 0;
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        step = 0x11;
        arg0->m_pad38[0] = 0x35;
        arg0->m_cursor[1] = 0;
        arg0->m_pad80[0] = 0;
        arg0->m_pad80[1] = 0;
        arg0->m_unk64 = 0;
        break;
    case 1:
        if (func_001A171C(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (func_001A17DC(arg0) == 1) {
            arg0->m_subStep = 3;
        }
        break;
    case 3:
        if (func_001A171C(arg0, 1, 1) == 1) {
            arg0->m_subStep = 4;
        }
        break;
    case 4:
        if (func_001A17DC(arg0) == 1) {
            arg0->m_subStep = 9;
        }
        break;
    case 9:
        arg0->m_subStep = 0x1D;
        step = 0x11;
        arg0->m_pad80[0] = func_001A1684(arg0, 0);
        arg0->m_pad80[1] = func_001A1684(arg0, 1);
        break;
    case 0x32:
        arg0->m_subStep = 0x33;
        switch (arg0->m_cursor[1]) {
        case 0:
            func_001A1714(arg0, 0);
            break;
        case 1:
            func_001A1714(arg0, 1);
            break;
        case 2:
            func_001A1714(arg0, 0);
            break;
        }
        /* fallthrough */
    case 0x33:
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 1);
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 1);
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
                func_0017F8FC(&D_007B2580, 3);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                step = 1;
                switch (arg0->m_cursor[1]) {
                case 0:
                case 1:
                    arg0->m_pad38[0] = 0x32;
                    func_0017F8FC(&D_007B2580, 4);
                    break;
                }
                break;
            }
        } else if ((padRepeatU(arg1) >> BEDPAD_BIT_CIRCLE) & 1) {
            arg0->m_pad38[0] = 0x32;
            arg0->m_cursor[1] = 2;
            func_0017F8FC(&D_007B2580, 2);
        } else {
            int *cursor = &arg0->m_cursor[1];
            if (arg1->m_dpadRepeat & 0x80) {
                step = 1;
                if (*cursor != 0) {
                    *cursor = 0;
                    func_0017F8FC(&D_007B2580, 1);
                }
            } else if (arg1->m_dpadRepeat & 0x20) {
                step = 1;
                if (*cursor != step) {
                    *cursor = step;
                    func_0017F8FC(&D_007B2580, 1);
                }
            }
        }
        break;
    }

    if (step != 0) {
        func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 0);
        switch (step) {
        case 1:
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x14, (int)D_002F88E0, 0);
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x28, (int)D_002F8910, 0);
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x3C, (int)D_002F8940, 0);
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x50, (int)D_002F8970, 0);
            break;
        case 2:
            if (func_001A1684(arg0, 0) == 8) {
                ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x14, (int)D_002F89A0, 0);
            } else if (func_001A1684(arg0, 1) == 8) {
                ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x14, (int)D_002F89D8, 0);
            }
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x28, (int)D_002F8A10, 0);
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x3C, (int)D_002F8A38, 0);
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x50, (int)D_002F8970, 0);
            break;
        case 0x63:
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x14, (int)D_002F8A68, 0);
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x28, (int)D_002F8A90, 0);
            ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0, 0x3C, (int)D_002F8AB8, 0);
            break;
        }
        if (step != 0x63) {
            switch (arg0->m_cursor[1]) {
            case 0:
                ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0x1E, 0x78, (int)D_002F8AE8, 0);
                break;
            case 1:
                ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId0, 0x1E, 0x78, (int)D_002F8AE8, 8);
                break;
            }
        }
    }

    arg0->m_unk64++;
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A2B14);
#endif

extern "C" int func_001A30CC(MnuMcd *arg0, BedPad *arg1)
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
        func_001A177C(arg0, 8);
        arg0->m_cursor[2] = 2;
        arg0->m_unk64 = 0;
        break;
    case 1:
        if (func_001A171C(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (func_001A17DC(arg0) == 1) {
            switch (func_001A1684(arg0, arg0->m_port)) {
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
        if (func_001A171C(arg0, 0, 4) == 1) {
            arg0->m_subStep = 4;
        }
        break;
    case 4:
        if (func_001A17DC(arg0) == 1) {
            switch (func_001A1684(arg0, arg0->m_port)) {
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
                r = func_0018BB28((char *)&arg0->m_card);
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
                func_0017F8FC(&D_007B2580, 4);
                if (*cursor == 1) {
                    arg0->m_result = 2;
                    arg0->m_subStep = 0x32;
                } else {
                    arg0->m_subStep = 0x1C;
                    step = 0x63;
                    func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
                    func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
                    *cursor = 2;
                }
            } else {
                if (arg1->m_dpadRepeat & 0x80) {
                    if (cur != 0) {
                        *cursor = 0;
                        func_0017F8FC(&D_007B2580, 1);
                    }
                } else if (arg1->m_dpadRepeat & 0x20) {
                    if (cur != 1) {
                        *cursor = 1;
                        func_0017F8FC(&D_007B2580, 1);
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
            func_001A177C(arg0, 1);
            break;
        case 2:
            func_001A177C(arg0, 7);
            break;
        case 0x63:
            func_001A177C(arg0, 8);
            break;
        }
        if (step != 0x63) {
            switch (arg0->m_unk13B8) {
            case 0:
                break;
            case 1:
                switch (arg0->m_cursor[2]) {
                case 0:
                    func_001A17B0(arg0, 2);
                    break;
                case 1:
                    func_001A17B0(arg0, 3);
                    break;
                }
                break;
            case 2:
                switch (arg0->m_cursor[2]) {
                case 0:
                    func_001A17B0(arg0, 4);
                    break;
                case 1:
                    func_001A17B0(arg0, 5);
                    break;
                }
                break;
            }
        }
    }

    arg0->m_unk64++;
    return ret;
}

// NON_MATCHING: 8/87 differ, 8 edits
#ifdef NON_MATCHING
extern "C" int atoi(const char *);
extern "C" int func_001A3568(MnuMcd *arg0)
{
    int values[5];
    char digits[3];
    int i = 0;

    if (func_001A1C8C(arg0) <= 0) {
        return 0;
    }
    while (i < func_001A1C8C(arg0)) {
        const char *name = ((const MnuMcd *)arg0)->m_card.getName(i);
        if (name[0] == 'd' && name[1] == 't') {
            const char *p = name;
            int error = 0;
            int n = 0;
            int *out = values;
            do {
                unsigned char a = p[2];
                digits[0] = a;
                unsigned char b = p[3];
                p += 2;
                digits[2] = 0;
                digits[1] = b;
                if ((signed char)a == '_' || (signed char)b == '_') {
                    error = 1;
                } else {
                    int value = atoi(digits);
                    if (value < 0) {
                        error = 1;
                        break;
                    }
                    *out = value;
                }
                n++;
                out++;
            } while (n < 5);
            if (error != 1 && values[0] >= 0 && values[1] / 10 == 0) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A3568);
#endif

extern "C" int func_001A36C4(MnuMcd *arg0, BedPad *arg1)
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
        func_001A177C(arg0, 8);
        arg0->m_cursor[3] = 2;
        arg0->m_unk64 = 0;
        break;
    case 1:
        if (func_001A171C(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2:
        if (func_001A17DC(arg0) == 1) {
            switch (func_001A1684(arg0, arg0->m_port)) {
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
        if (func_001A171C(arg0, 0, 4) == 1) {
            arg0->m_subStep = 4;
        }
        break;
    case 4:
        if (func_001A17DC(arg0) == 1) {
            switch (func_001A1684(arg0, arg0->m_port)) {
            case 8:
                arg0->m_subStep = 0x1D;
                break;
            case 4:
            case 6:
                arg0->m_subStep = 0x28;
                break;
            case 5:
            case 7:
                if (func_001A3568(arg0) != 0) {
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
                func_0017F8FC(&D_007B2580, 4);
                if (*cursor == 1) {
                    arg0->m_result = 2;
                    arg0->m_subStep = 0x32;
                } else {
                    arg0->m_subStep = 0x1C;
                    step = 0x63;
                    func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
                    func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
                    *cursor = 2;
                }
            } else {
                if (arg1->m_dpadRepeat & 0x80) {
                    if (cur != 0) {
                        *cursor = 0;
                        func_0017F8FC(&D_007B2580, 1);
                    }
                } else if (arg1->m_dpadRepeat & 0x20) {
                    if (cur != 1) {
                        *cursor = 1;
                        func_0017F8FC(&D_007B2580, 1);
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
            func_001A177C(arg0, 1);
            break;
        case 2:
            func_001A177C(arg0, 4);
            break;
        case 3:
            func_001A177C(arg0, 0x17);
            break;
        case 0x63:
            func_001A177C(arg0, 8);
            break;
        }
        if (step != 0x63) {
            switch (arg0->m_unk13B8) {
            case 0:
                break;
            case 1:
                switch (arg0->m_cursor[3]) {
                case 0:
                    func_001A17B0(arg0, 2);
                    break;
                case 1:
                    func_001A17B0(arg0, 3);
                    break;
                }
                break;
            case 2:
                switch (arg0->m_cursor[3]) {
                case 0:
                    func_001A17B0(arg0, 4);
                    break;
                case 1:
                    func_001A17B0(arg0, 5);
                    break;
                }
                break;
            }
        }
    }

    arg0->m_unk64++;
    return ret;
}

extern "C" int func_001A3B80(MnuMcd *arg0, BedPad *arg1)
{
    (void)arg1;
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        if (func_001A171C(arg0, 0, 1) == 1) {
            arg0->m_subStep = 1;
        }
        break;
    case 1: {
        int r = func_001A17DC(arg0);
        if (r == 1) {
            func_001A1684(arg0, arg0->m_port);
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

INCLUDE_ASM("asm/nonmatchings/mnu/mnudlg", func_001A3C4C);

extern "C" int func_001A44FC(MnuMcd *arg0, BedPad *arg1)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_statusFlags &= ~1;
        arg0->m_statusFlags &= ~2;
        arg0->m_subStep = 1;
        func_001A177C(arg0, 0xC);
        arg0->m_cursor[6] = 2;
        /* fallthrough */
    case 1:
        if (func_001A171C(arg0, 0, 1) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2: {
        int r = func_001A17DC(arg0);
        if (r == 1) {
            switch (func_001A1684(arg0, arg0->m_port)) {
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
        if (func_001A171C(arg0, 0, 0xA) == 1) {
            arg0->m_subStep = 0x23;
        }
        break;
    }
    case 0x23: {
        int r = func_001A17DC(arg0);
        if (r == 1) {
            if (func_001A1684(arg0, arg0->m_port) != 1) {
                arg0->m_result = 3;
                arg0->m_subStep = 0x2D;
            } else if (func_001A1574(arg0, (unsigned char *)arg0->m_saveBuf) == 1) {
                arg0->m_subStep = 0x28;
            } else {
                arg0->m_result = 4;
                arg0->m_subStep = 0x2B;
            }
        }
        break;
    }
    case 0x28:
        func_001A177C(arg0, 0x14);
        arg0->m_subStep = 0x29;
        arg0->m_unk68 = 0x3C;
        /* fallthrough */
    case 0x29:
        if (arg0->m_unk68-- <= 0) {
            arg0->m_subStep = 0x2A;
        }
        break;
    case 0x2A:
        func_001A177C(arg0, 0);
        arg0->m_result = 1;
        arg0->m_subStep = 0x32;
        break;
    case 0x2B:
        func_001A177C(arg0, 0x10);
        arg0->m_subStep = 0x2C;
        goto wait_btn;
    case 0x2D:
        func_001A177C(arg0, 0x11);
        arg0->m_subStep = 0x2E;
    case 0x2C:
    case 0x2E:
    wait_btn:
        if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
            arg0->m_subStep = 0x32;
            func_0017F8FC(&D_007B2580, 4);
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

extern "C" void func_001A47F0(MnuMcd *arg0)
{
    if (arg0->m_winId0 < 0 || arg0->m_winId1 < 0) {
        return;
    }
    if (arg0->m_statusFlags & 1) {
        return;
    }

    if (arg0->m_statusFlags & 2) {
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 1);
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 1);
        func_00187464(arg0->m_msgWin);
        arg0->m_busy = 0;
    } else {
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0, 0);
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1, 0);
        arg0->m_busy = 1;
    }

    if (arg0->m_statusFlags & 4) {
        arg0->m_statusFlags &= ~4;
        func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId0);
        func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId1);
        func_00187464(arg0->m_msgWin);
    }

    if (arg0->m_statusFlags & 8) {
        arg0->m_unk64 = 0;
    }

    if (arg0->m_statusFlags & 0x10) {
        arg0->m_statusFlags &= ~0x10;
        if (func_001875C0(arg0->m_msgWin, arg0->m_winId0) != 0) {
            func_00187464(arg0->m_msgWin);
        }
        func_0018741C(arg0->m_msgWin);
        switch (arg0->m_slotState) {
        case 1:
        case 2:
        case 3:
            switch (arg0->m_unk13B8) {
            case 0:
                func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x1D), 0);
                break;
            case 1:
                func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x1E), 0);
                break;
            case 2:
                func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x1F), 0);
                break;
            }
            break;
        case 4:
        case 5:
        case 6:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x20), 0);
            break;
        case 7:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x21), 0);
            break;
        case 8:
        case 9:
        case 10:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x23), 0);
            break;
        case 11:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x24), 0);
            break;
        case 12:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x25), 0);
            break;
        case 13:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x26), 0);
            break;
        case 14:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x27), 0);
            break;
        case 15:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x28), 0);
            break;
        case 16:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x29), 0);
            break;
        case 17:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x2A), 0);
            break;
        case 21:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x2B), 0);
            break;
        case 22:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x2C), 0);
            break;
        case 18:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x2D), 0);
            break;
        case 19:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x2E), 0);
            break;
        case 20:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x2F), 0);
            break;
        case 23:
            func_001874F4(arg0->m_msgWin, arg0->m_winId0, func_001832E8(0x22), 0);
            break;
        }
    }

    if (arg0->m_statusFlags & 0x20) {
        arg0->m_statusFlags &= ~0x20;
        if (func_001875C0(arg0->m_msgWin, arg0->m_winId1) != 0) {
            func_00187464(arg0->m_msgWin);
        }
        func_0018741C(arg0->m_msgWin);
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
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x30), 0);
                break;
            case 1:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x31), 0);
                break;
            case 2:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x32), 0);
                break;
            case 3:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x33), 0);
                break;
            case 4:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x34), 0);
                break;
            case 5:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x35), 0);
                break;
            case 6:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x36), 0);
                break;
            case 7:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x37), 0);
                break;
            case 8:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x38), 0);
                break;
            case 9:
                func_001874F4(arg0->m_msgWin, arg0->m_winId1, func_001832E8(0x39), 0);
                break;
            }
            break;
        }
    }

    arg0->m_unk64++;
    if (arg0->m_unk64 >= 0x31) {
        arg0->m_unk64 = 0;
    }

    if (func_001875C0(arg0->m_msgWin, arg0->m_winId0) != 0 ||
        func_001875C0(arg0->m_msgWin, arg0->m_winId1) != 0) {
        func_001874AC(arg0->m_msgWin);
    }
}

MnuDlgObj::MnuDlgObj()
{
    m_open = 0;
    func_001A4F60(this);
}

MnuDlgObj::~MnuDlgObj()
{
    func_001A4D38(this);
}

extern "C" int func_001A4CC8()
{
    return func_001A4E88();
}

extern "C" int func_001A4CDC(MnuDlgObj *arg0)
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
    func_001A4FF0(arg0);
    func_0018741C(arg0->m_msgWin);
    return 0;
}

extern "C" int func_001A4D38(MnuDlgObj *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    func_001A5034(arg0);
    func_00187464(arg0->m_msgWin);
    if (arg0->m_winId >= 0) {
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 1);
        func_001348B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
    }
    arg0->m_open = 0;
    return 0;
}

// Keep the allocation source string on the 16-byte boundary after the ten-entry switch table.
extern const char dlgSourceFile[] __attribute__((aligned(16))) = "mnu/mnudlg.cpp";

extern "C" void func_001A4DB8(MnuDlgObj *arg0, char **lines, int count, int size)
{
    (void)arg0;
    if (count > 0) {
        char **p = lines;
        int n = count;
        do {
            if (*p == 0) {
                *p = (char *)X_alloc__9BedMemoryiPCciii(&D_006E9800, size, dlgSourceFile, 0x78, 0, 2);
            }
            n--;
            p++;
        } while (n != 0);
    }
}

extern "C" void func_001A4E34(MnuDlgObj *arg0, char **lines, int count)
{
    (void)arg0;
    if (count > 0) {
        char **p = lines;
        int n = count;
        do {
            if (*p != 0) {
                X_heapFree__FPv(*p);
            }
            n--;
            *p = 0;
            p++;
        } while (n != 0);
    }
}
