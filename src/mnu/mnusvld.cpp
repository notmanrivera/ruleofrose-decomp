#include "include_asm.h"
#include "mnu/mnusvld.h"
#include <sdk/string.h>
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "bed/bedmemory.h"
#include "game/gamflags.h"
#include "snd/sndman.h"
#include "unk/0020ED9C.h"
#include "msg/msgman.h"
extern unsigned int D_002A7470[];
extern char D_006E94A0[0x80] __attribute__((aligned(8)));
extern char D_006E9520[0x80] __attribute__((aligned(8)));
extern char D_006E95A0[0xA0] __attribute__((aligned(8)));
struct SndMan;
struct MnuDlgObj;
extern "C" int func_0018C4D8(MnuRpk *, int, int);
extern "C" void func_001A1C08(MnuMcd *, const char *, int, void *, int, void *);
extern "C" void func_001A7498(MnuSvld *, int, unsigned int) ASM_NOTHROW;
extern "C" void func_001A6968(MnuSvld *, int, char *);
extern "C" void func_001A6AB8(MnuSvld *, int, char *);
extern "C" int func_001A1658(MnuMcd *, int);
extern "C" int func_0018C6C4(MnuRpk *, int, int);
extern "C" void func_001A5BF4(MnuSvld *);
extern "C" void func_001A5C80(MnuSvld *);
extern "C" int func_001A5D04(MnuSvld *);
extern "C" int func_001A5D74(MnuSvld *);
extern "C" int func_001A65F0(MnuSvld *);
extern "C" void func_001A6BF8(MnuSvld *);
extern "C" void func_001A6C90(MnuSvld *, int, int);
extern "C" void func_001A6FE8(MnuSvld *);
extern "C" void func_001A7088(MnuSvld *) ASM_NOTHROW;
extern "C" void func_0018C190(MnuRpk *, MnuRpkInitEnt *);
extern "C" void func_001A4E34(MnuDlgObj *, char **, int);
extern "C" void func_001A4DB8(MnuDlgObj *, char **, int, int);
extern "C" int func_001A5584(void *, int);
extern "C" int func_001A557C(void *, int);
extern "C" int func_0018BCC0(MnuRpk *, int);
extern "C" int func_0018BD94(MnuRpk *);
extern "C" int func_0018C068(MnuRpk *);
extern "C" int func_0018C130(MnuRpk *);
extern "C" int func_0018C2E4(MnuRpk *, const char *, int);
extern "C" void func_001A1514(MnuMcd *, unsigned char *);
extern "C" int func_001A5ED0(MnuSvld *self, const BedPad *pad);
extern "C" void func_001C5240(GamMan *, int, int);
extern "C" int func_001D6078(GamMan *, void *);
extern "C" int func_001D68A0(GamMan *, void *);
extern "C" void func_002155F4(const char *, int, const char *);
extern "C" int func_001A1C8C(MnuMcd *);
extern int D_002A4530;
extern int D_002A45C0;
extern MnuRpkInitEnt D_002A64E0[];
extern int _9MagSystem$m_current_system;
extern const char D_002F9118[];
extern const char D_002F9120[];
extern const char D_002F91E8[];
extern const char D_002F91F8[];
extern const char D_002F9248[];
extern const char D_002F9268[];
extern const char D_002F9278[];
extern int D_002F9428;
extern int D_002F9430;
extern BedMemory D_006E9800;

static inline unsigned int padTrigU_F40(int p) { return ((const BedPad *)p)->m_trigger; }

// func_001A4E88 .. func_001A4FF0 were game/mnudlg's: config/splits_manual.tsv
extern "C" int func_001A4E88(MnuDlg *arg0, int arg1)
{
    int ret = 0;

    if (arg0->m_open == 0) {
        return -1;
    }
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 1;
        break;
    case 1:
        arg0->m_step = 2;
        break;
    case 2:
        if (arg0->m_mode == 0) {
            int r = func_001A5584(arg0, arg1);
            if (r == 0) {
            } else if (r == 1) {
                arg0->m_step = 4;
            }
        }
        func_001A557C(arg0, arg1);
        break;
    case 4:
        arg0->m_step = 5;
    case 3:
    case 5:
    default:
        ret = 1;
        break;
    }
    return ret;
}

extern "C" int func_001A4F60(MnuDlg *arg0)
{
    int i;

    arg0->m_winId = -1;
    for (i = 0; i < 7; i++) {
        arg0->m_cursor[i] = 0;
    }
    arg0->m_active = 0;
    arg0->m_max[1] = 2;
    arg0->m_max[2] = 2;
    arg0->m_max[0] = 1;
    for (i = 0; i < 16; i++) {
        arg0->m_titleLines[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        arg0->m_bodyLines[i] = 0;
    }
    return 0;
}

extern "C" void func_001A4FF0(MnuDlg *arg0)
{
    func_001A4DB8((MnuDlgObj *)arg0, arg0->m_titleLines, 0x10, 0x100);
    func_001A4DB8((MnuDlgObj *)arg0, arg0->m_bodyLines, 0x10, 0x100);
}

extern "C" void func_001A5034(MnuDlg *arg0)
{
    func_001A4E34((MnuDlgObj *)arg0, arg0->m_titleLines, 0x10);
    func_001A4E34((MnuDlgObj *)arg0, arg0->m_bodyLines, 0x10);
}

// NON_MATCHING: 178/180 differ, 20 relocs differ (size 0x2D0, game 0x2F8), 208 edits
#ifdef NON_MATCHING
extern "C" int Xii_strlen(int) asm("strlen");
extern "C" int X5070_strcpy(int, int) asm("strcpy");
extern "C" int Xiii_strstr(int, int) asm("strstr");
extern "C" int Xiiii_strncpy(int, int, int) asm("strncpy");
extern "C" char *S5070_find(const char *, const char *) asm("strstr");
extern "C" unsigned int S5070_len(const char *) asm("strlen");
extern "C" char *S5070_copy(char *, const char *) asm("strcpy");
extern "C" char *S5070_ncopy(char *, const char *, unsigned int) asm("strncpy");
extern "C" void func_001A5070(MnuDlg *arg0, char *arg1, char *arg2, int arg3, int arg4, int arg5, int arg6)
{
    if (arg0->m_open && arg0->m_active != 1) {
        arg0->m_active = 1;
        arg0->m_result = -1;
        arg0->m_arg3 = arg3;
        arg0->m_arg4 = arg4;
        arg0->m_arg5 = arg5;
        arg0->m_arg6 = arg6;
        { char *p = arg1; char **slots = arg0->m_titleLines; int n = 0;
        while (*p) {
            char *a = S5070_find(p, D_002F9118);
            char *b = S5070_find(p, D_002F9120);
            if (!a) {
                if (!b) {
                    if (S5070_len(p)) S5070_copy(slots[n++], p);
                } else {
                    int length = b - p;
                    char **slot = &slots[n++];
                    S5070_ncopy(*slot, p, length);
                    (*slot)[length] = 0;
                }
                break;
            } else {
                int length = a - p;
                char **slot = &slots[n++];
                if (!b) {
                    S5070_ncopy(*slot, p, length);
                    p = a + 2;
                    (*slot)[length] = 0;
                } else if (length < b - p) {
                    S5070_ncopy(*slot, p, length);
                    p = a + 2;
                    (*slot)[length] = 0;
                } else {
                    length = b - p;
                    S5070_ncopy(*slot, p, length);
                    (*slot)[length] = 0;
                    break;
                }
            }
        }
        arg0->m_max[0] = n; }

        { char *p = arg2; char **slots = arg0->m_bodyLines; int n = 0;
        while (*p) {
            char *a = S5070_find(p, D_002F9118);
            char *b = S5070_find(p, D_002F9120);
            if (!a) {
                if (!b) {
                    if (S5070_len(p)) S5070_copy(slots[n++], p);
                } else {
                    int length = b - p;
                    char **slot = &slots[n++];
                    S5070_ncopy(*slot, p, length);
                    (*slot)[length] = 0;
                }
                break;
            } else {
                int length = a - p;
                char **slot = &slots[n++];
                if (!b) {
                    S5070_ncopy(*slot, p, length);
                    p = a + 2;
                    (*slot)[length] = 0;
                } else if (length < b - p) {
                    S5070_ncopy(*slot, p, length);
                    p = a + 2;
                    (*slot)[length] = 0;
                } else {
                    length = b - p;
                    S5070_ncopy(*slot, p, length);
                    (*slot)[length] = 0;
                    break;
                }
            }
        }
        arg0->m_max[1] = n; }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnusvld", func_001A5070);
#endif

// NON_MATCHING: 75/117 differ, 3 relocs differ (size 0x1D4, game 0x1D8), 34 edits
#ifdef NON_MATCHING
extern "C" int func_00184128(void *, MagMsgReq *);
extern "C" char *strncpy(char *, const char *, unsigned int);
static inline void splitLines(char **slots, char *p, int *count)
{
    int n = 0;
    while (*p != 0) {
        char *a = strstr(p, D_002F9118);
        char *b = strstr(p, D_002F9120);
        if (a == 0) {
            if (b == 0) {
                if (strlen(p) != 0) {
                    strcpy(slots[n], p);
                    n++;
                }
            } else {
                int length = b - p;
                strncpy(slots[n], p, length);
                slots[n][length] = 0;
                n++;
            }
            break;
        } else {
            int length = a - p;
            if (b == 0) {
                strncpy(slots[n], p, length);
                p = a + 2;
                slots[n][length] = 0;
                n++;
            } else if (length < b - p) {
                strncpy(slots[n], p, length);
                p = a + 2;
                slots[n][length] = 0;
                n++;
            } else {
                length = b - p;
                strncpy(slots[n], p, length);
                slots[n][length] = 0;
                n++;
                break;
            }
        }
    }
    *count = n;
}

extern "C" void func_001A5368(MnuDlg *arg0, MagMsgReq *arg1, char *arg2, int arg3, int arg4, int arg5, int arg6)
{
    if (arg0->m_open != 0 && arg0->m_active != 1) {
        arg0->m_arg3 = arg3;
        arg0->m_arg4 = arg4;
        arg0->m_arg5 = arg5;
        arg0->m_arg6 = arg6;
        arg0->m_result = -1;
        arg0->m_active = 1;
        func_00184128(arg0->m_msgWin, arg1);
        arg0->m_max[0] = 1;
        strcpy(arg0->m_titleLines[0], arg1->m_buf);
        splitLines(arg0->m_bodyLines, arg2, &arg0->m_max[1]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnusvld", func_001A5368);
#endif

extern "C" int func_001A5540(MnuDlg *arg0)
{
    if (arg0->m_open == 0) {
        return -2;
    }
    return arg0->m_result;
}

extern "C" void func_001A5558(MnuDlg *arg0)
{
    if (arg0->m_open != 0 && arg0->m_active == 1) {
        arg0->m_subStep = 4;
    }
}

extern "C" int func_001A557C(void *, int)
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9118);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9120);

// NON_MATCHING: 39/268 differ, 2 relocs differ (size 0x430, game 0x434), 9 edits
#ifdef NON_MATCHING
static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline unsigned int padRepeatU(const BedPad *p) { return p->m_repeat; }
extern "C" int func_001A5584(void *rawArg0, int rawArg1)
{
    MnuDlg *arg0 = (MnuDlg *)rawArg0;
    const BedPad *arg1 = (const BedPad *)rawArg1;
    int dirty = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        break;
    case 1:
        if (arg0->m_active == 1) {
            arg0->m_subStep = 3;
            arg0->m_winId = func_00134730(&((MagSystem *)arg0->m_sys)->m_scene, 0x100, 0x100, 0, -1);
            ((MagSystem *)arg0->m_sys)->func_00118980(arg0->m_winId, arg0->m_arg3, arg0->m_arg4, 0x7FFF, 0x100, 0x100);
            func_00134CD0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 0, 0, 0x100, 0x100);
            func_00135494(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 1);
            func_00135418(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 0);
            func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
            for (int i = 0; i < arg0->m_max[0]; i++) {
                func_001874F4((MnuMsgWin *)arg0->m_msgWin, arg0->m_winId, arg0->m_titleLines[i], 0);
                func_001874AC((MsgWin *)arg0->m_msgWin);
            }
            arg0->m_cursor[0] = 0;
            dirty = 1;
            func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 0);
        }
        break;
    case 3:
        break;
    case 4:
        func_001351B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 1);
        func_001348B0(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
        arg0->m_winId = -1;
        arg0->m_subStep = 1;
        arg0->m_active = 0;
        break;
    }

    if (arg0->m_active == 0) {
        return 0;
    }
    dirty |= (padRepeatU(arg1) >> BEDPAD_BIT_UP) & 1;
    dirty |= (padRepeatU(arg1) >> BEDPAD_BIT_DOWN) & 1;
    if ((padRepeatU(arg1) >> BEDPAD_BIT_LEFT) & 1) {
        int *cur = &arg0->m_cursor[1];
        dirty |= 1;
        if (*cur > 0) {
            (*cur)--;
        } else {
            *cur = arg0->m_max[1] - 1;
        }
    }
    if ((padRepeatU(arg1) >> BEDPAD_BIT_RIGHT) & 1) {
        int *cur = &arg0->m_cursor[1];
        dirty |= 1;
        if (*cur < arg0->m_max[1] - 1) {
            (*cur)++;
        } else {
            *cur = 0;
        }
    }
    if ((arg0->m_pad7EC[0] & 7) == 4) {
        dirty |= 1;
        arg0->m_pad7EC[1] = (arg0->m_pad7EC[1] == 0);
    }
    if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
        arg0->m_result = arg0->m_cursor[1];
    }
    if (dirty != 0 && (dirty & 7)) {
        if (dirty & 1) {
            arg0->m_pad7EC[0] = 0;
            func_00135594(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
            for (int i = 0; i < arg0->m_max[0]; i++) {
                func_001874F4((MnuMsgWin *)arg0->m_msgWin, arg0->m_winId, arg0->m_titleLines[i], 0);
                func_001874AC((MsgWin *)arg0->m_msgWin);
            }
            int x = 0;
            for (int i = 0; i < arg0->m_max[1]; i++) {
                int nextX = x + strlen(arg0->m_bodyLines[i]);
                if (i == arg0->m_cursor[1]) {
                    if (arg0->m_pad7EC[1] != 0) {
                        ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId, arg0->m_arg5 + x * 8, arg0->m_arg6, (int)arg0->m_bodyLines[i], 0xF);
                    }
                } else {
                    ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId, arg0->m_arg5 + x * 8, arg0->m_arg6, (int)arg0->m_bodyLines[i], 0xF);
                }
                x = nextX + 1;
                int maxIdx = 1;
                int *pMax = &arg0->m_max[maxIdx];
                if (i != *pMax - 1) {
                    ((MagSystem *)arg0->m_sys)->func_001189BC(arg0->m_winId, arg0->m_arg5 + x * 8, arg0->m_arg6, (int)" / ", 0xF);
                    x += 4;
                }
            }
        }
    }
    arg0->m_pad7EC[0]++;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnusvld", func_001A5584);
#endif

MnuSvld::MnuSvld()
{
    m_open = 0;
    m_isLoad = 1;
    func_001A65F0(this);
    m_active = 0;
    m_saveBuf = 0;
}

MnuSvld::~MnuSvld()
{
    if (m_active == 1) {
        func_001A5BF4(this);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9130);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9140);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9150);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9160);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9170);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9180);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9190);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91B0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91C0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91D0);

extern "C" void func_001A5AF4(MnuSvld *arg0, int arg1)
{
    MnuRpk *rpk = &arg0->m_rpk;
    func_0018BCC0(rpk, 0x49);
    rpk->setUnk8E8(1);
    arg0->m_rpk.m_loader.m_texInfo = (DogTexInfo *)arg1;
    func_001A5D04(arg0);
    func_001A5C80(arg0);
    rpk->setUnk8E8(1);
    func_0018C2E4(rpk, "fnt16US.bin", 0);
    func_0018C2E4(rpk, "fnt16US.bin", 1);
    arg0->m_active = 1;
    arg0->m_result = 0;
    if (arg0->m_saveBuf == 0) {
        arg0->m_saveBuf = D_006E9800.alloc(0x3000, D_002F91E8, 0x86, 0, 2);
        if (arg0->m_saveBuf == 0) {
            func_002155F4(D_002F91E8, 0x87, D_002F91F8);
        }
        memset(arg0->m_saveBuf, 0, 0x3000);
    }
}

extern "C" void func_001A5BF4(MnuSvld *arg0)
{
    if (arg0->m_active != 0) {
        func_0018C130(&arg0->m_rpk);
        register MagSystem *sys PS2_REG("$16") = &D_006E9840;
        func_001A5D74(arg0);
        MagScene *sc = sys->getScene();
        func_00135594(sc, arg0->m_winId);
        func_001348B0(sc, arg0->m_winId);
        func_00187464(arg0->m_msgWin);
        heapFree(arg0->m_saveBuf);
        arg0->m_saveBuf = 0;
        arg0->m_active = 0;
    }
}

extern "C" int func_001A5C78(MnuSvld *arg0)
{
    return arg0->m_active;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91E8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91F8);

extern "C" void func_001A5C80(MnuSvld *arg0)
{
    func_0018F744(&arg0->m_rpk.m_loader, (MnuRpkEntry *)&D_002A4530, "data/mnurpk/mnusvld.rpk");
    do {
    } while (func_0018FEBC(&arg0->m_rpk.m_loader) == 0);
}

extern "C" int func_001A5CC4(MnuSvld *self, const BedPad *pad)
{
    return func_001A5ED0(self, pad);
}

extern "C" void func_001A5CD8(MnuSvld *arg0, int arg1)
{
    MnuRpk *rpk = &arg0->m_rpk;
    arg0->m_renderCtx = arg1;
    if (arg1 != 0) {
        rpk->setRenderCtx((I3dRenderStage *)arg1);
        func_0018BD94(rpk);
    }
}

extern "C" int func_001A5D04(MnuSvld *arg0)
{
  if (arg0->m_open == 1)
  {
    return -1;
  }
  arg0->m_open = 1;
  arg0->m_mode = 1;
  arg0->m_step = 0;
  arg0->m_subStep = 0;
  arg0->m_unk24EC = 0;
  arg0->m_unk24F4 = 0;
  arg0->m_unk24FC = 0;
  arg0->m_unk2500 = 0;
  arg0->m_unk2504 = 0;
  arg0->m_cursor[1] = 0;
  arg0->m_cursor[2] = 0;
  arg0->m_unk1470 = 6;
  arg0->m_unk24E4 = 3;
  func_0018741C(arg0->m_msgWin);
  return 0;
}

extern "C" int func_001A5D74(MnuSvld *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    arg0->m_open = 0;
    return 0;
}

extern "C" int func_001A5D90()
{
    return 0;
}

extern "C" int func_001A5D98()
{
    return 0;
}

extern "C" void func_001A5DA0(MnuSvld *arg0, int show)
{
    if (show != 0) {
        if (arg0->m_winShown == 0) {
            register MagSystem *sys PS2_REG("$16") = &D_006E9840;
            MagScene *sc = sys->getScene();
            func_001351B0(sc, arg0->m_winId, 0);
            func_001C5094(&D_007812C0, 5, 1, 0);
            func_001C5094(&D_007812C0, 4, 1, 0);
            func_00135088(sc, arg0->m_winId, 0xF, 0, 0x80);
            func_001C51E0(&D_007812C0, 5, 0xF);
            func_001C51E0(&D_007812C0, 4, 0xF);
            arg0->m_winShown = 1;
        }
    } else {
        if (arg0->m_winShown != 0) {
            register MagSystem *sys PS2_REG("$4") = &D_006E9840;
            MagScene *sc = sys->getScene();
            func_0013511C(sc, arg0->m_winId, 0xF, 0, 0x80);
            func_001C5240(&D_007812C0, 5, 0xF);
            func_001C5240(&D_007812C0, 4, 0xF);
            arg0->m_winShown = 0;
        }
    }
}

extern "C" int func_00134730(MagScene *, int, int, int, int);
extern "C" int func_00191F98(S2dMes *, int);
extern "C" int func_00191FF0(S2dMes *, int);
extern "C" int func_001920C4(S2dMes *, int);
extern "C" void func_0018F060(MnuRpk *);
extern "C" void func_0018F09C(MnuRpk *);
extern "C" void func_0018F0B4(MnuRpk *);
extern "C" void func_001A134C(MnuMcd *, int);
extern "C" void func_001A13F0(MnuMcd *);
extern "C" void func_001A1650(MnuMcd *, int);
extern "C" void func_001A665C(MnuSvld *);
extern "C" int func_001A66F0(MnuSvld *, const BedPad *);
extern "C" int func_001A8000(MnuSvld *, const BedPad *);
extern "C" int func_001A8730(MnuSvld *, const BedPad *);
extern "C" int func_001A891C(MnuSvld *, const BedPad *);
extern "C" int func_001A8B7C(MnuSvld *, const BedPad *);
extern "C" int func_001A5ED0(MnuSvld *self, const BedPad *pad)
{
    int ret = 0;

    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_step) {
    case 0: {
        MagSystem *sys = &D_006E9840;
        self->m_winShown = 0;
        self->m_doneFlag = 0;
        MagScene *scene = sys->getScene();
        self->m_winId = func_00134730(scene, 0x200, 0xE0, 0, -1);
        S2dMes *mes = scene->getS2dMes();
        func_00135594(scene, self->m_winId);
        sys->func_00118980(self->m_winId, 0x88, 0x1A0, 0x8001, 0x200, 0xE0);
        func_001351B0(scene, self->m_winId, 1);
        func_001874F4(self->m_msgWin, self->m_winId, func_001832E8(0x19), 0);
        func_001A6BF8(self);
        func_00191FF0(mes, 0);
        func_00191FF0(mes, 2);
        func_00191FF0(mes, 1);
        func_00191FF0(mes, 3);
        func_00191FF0(mes, 5);
        func_00191FF0(mes, 4);
        func_00191FF0(mes, 6);
        func_00191FF0(mes, 7);
        func_00191FF0(mes, 8);
        func_00191FF0(mes, 9);
        func_00191FF0(mes, 10);
        func_00191FF0(mes, 11);
        func_00191FF0(mes, 12);
        func_00191FF0(mes, 13);
        func_00191F98(mes, 0);
        func_00191F98(mes, 2);
        func_00191F98(mes, 1);
        func_00191F98(mes, 3);
        func_00191F98(mes, 5);
        func_00191F98(mes, 4);
        func_00191F98(mes, 6);
        func_00191F98(mes, 7);
        func_00191F98(mes, 8);
        func_00191F98(mes, 9);
        func_00191F98(mes, 10);
        func_00191F98(mes, 11);
        func_00191F98(mes, 12);
        func_00191F98(mes, 13);
        self->m_step = 1;
        func_001A6FE8(self);
        /* fallthrough */
    }
    case 1:
        self->m_step = 2;
        func_001A134C(&self->m_mcd, 0);
        switch (self->m_isLoad) {
        case 1:
            func_001A1650(&self->m_mcd, 1);
            break;
        case 0:
            func_001A1650(&self->m_mcd, 2);
            break;
        }
        /* fallthrough */
    case 2:
        self->m_step = 3;
        func_001A665C(self);
        func_001C5094(&D_007812C0, 5, 0, 0);
        func_001C5094(&D_007812C0, 4, 0, 0);
        func_001C5168(&D_007812C0, 5, 0x11C, 0x19A);
        func_001C5168(&D_007812C0, 4, 0x194, 0x19A);
        /* fallthrough */
    case 3: {
        func_001A6FE8(self);
        self->m_step = 4;
        self->m_unk24F4 = 1;
        self->m_sys = (int)MagSystem::m_current_system;
        func_00131184(((MagSystem *)self->m_sys)->getScene(), 0xF, 7, 0);
        MnuRpk *rpk = &self->m_rpk;
        func_0018F09C(rpk);
        func_0018F060(rpk);
        func_0017F8FC(&D_007B2580, 5);
        break;
    }
    case 4:
        switch (self->m_mode) {
        case 0: {
            int res = func_001A8000(self, pad);
            switch (res) {
            case 0:
                break;
            case 1:
                self->m_mode = 1;
                break;
            case 2:
                self->m_mode = 2;
                break;
            case 3:
                self->m_mode = 3;
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        case 1: {
            int res = func_001A8730(self, pad);
            switch (res) {
            case 0:
            case 1:
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        case 2: {
            int res = func_001A891C(self, pad);
            switch (res) {
            case 0:
                break;
            case 1:
                self->m_mode = 1;
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        case 3: {
            int res = func_001A8B7C(self, pad);
            switch (res) {
            case 0:
                break;
            case 1:
                self->m_mode = res;
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        default:
            self->m_step = 6;
            break;
        }
        func_001A1414(&self->m_mcd, pad);
        func_001A66F0(self, pad);
        break;
    case 6:
        func_001311BC(((MagSystem *)self->m_sys)->getScene(), 0xF, 7, 0);
        if (self->m_winShown != 0) {
            func_0013511C(D_006E9840.getScene(), self->m_winId, 0xF, 0, 0x80);
            func_001C5240(&D_007812C0, 5, 0xF);
            func_001C5240(&D_007812C0, 4, 0xF);
        }
        self->m_step = 7;
        break;
    case 7: {
        bool ok = func_00131550(((MagSystem *)self->m_sys)->getScene()) >= 5;
        if (ok == 1) {
            self->m_rpk.setUnk04(0);
            func_001A13F0(&self->m_mcd);
            self->m_step = 8;
        }
        break;
    }
    case 5:
    case 8:
    default: {
        MnuRpk *rpk = &self->m_rpk;
        if (self->m_isLoad == 1) {
            reinterpret_cast<GamSysWork *>(D_007A4440.m_varBufA)->m_unk54 = 7;
        } else {
            reinterpret_cast<GamSysWork *>(D_007A4440.m_varBufA)->m_unk54 = 8;
        }
        register int *p PS2_REG("$3") = &D_007B2060->m_flags;
        *p &= ~0x40000000;
        MagSystem *sys = &D_006E9840;
        MagScene *scene = sys->getScene();
        ret = 1;
        func_0018F0B4(rpk);
        self->m_step = 0;
        self->m_subStep = 0;
        func_00135594(scene, self->m_winId);
        func_001348B0(scene, self->m_winId);
        func_001C5094(&D_007812C0, 5, 0, 0);
        func_001C5094(&D_007812C0, 4, 0, 0);
        S2dMes *mes = scene->getS2dMes();
        func_001920C4(mes, 0);
        func_001920C4(mes, 2);
        func_001920C4(mes, 1);
        func_001920C4(mes, 3);
        func_001920C4(mes, 5);
        func_001920C4(mes, 4);
        func_001920C4(mes, 6);
        func_001920C4(mes, 7);
        func_001920C4(mes, 8);
        func_001920C4(mes, 9);
        func_001920C4(mes, 10);
        func_001920C4(mes, 11);
        func_001920C4(mes, 12);
        func_001920C4(mes, 13);
        break;
    }
    }
    return ret;
}

extern "C" int func_001A65F0(MnuSvld *arg0)
{
    int i;

    for (i = 0; i < 9; i++) {
        arg0->m_cursor[i] = 0;
    }
    func_001A6BF8(arg0);
    arg0->m_max[1] = 0xC;
    arg0->m_max[2] = 5;
    arg0->m_max[8] = 0x24;
    arg0->m_unk24F0 = 0;
    return 0;
}

extern "C" void func_001A665C(MnuSvld *arg0)
{
    MnuRpk *rpk = &arg0->m_rpk;
    arg0->m_sys = _9MagSystem$m_current_system;
    rpk->setTbl(&D_002A45C0);
    func_0018C190(rpk, D_002A64E0);
    int v = arg0->m_isLoad;
    if (v != 0) {
        if (v == 1) {
            func_0018C4D8(rpk, 0x3E, 1);
        }
    } else {
        func_0018C4D8(rpk, 0x3E, 3);
    }
    rpk->setUnk04(1);
}

extern "C" int func_001A66F0(MnuSvld *arg0, const BedPad *)
{
    func_001874AC(arg0->m_msgWin);
    func_0018C068(&arg0->m_rpk);
    bool ok = func_00131550(((MagSystem *)arg0->m_sys)->getScene()) >= 5;
    if (ok == 1) {
        int *p = &D_007B2060->m_flags;
        *p |= 0x40000000;
    }
    return 0;
}

extern "C" void *func_001A6764(MnuSvld *arg0)
{
    if (arg0->m_saveBuf == 0) {
        func_002155F4(D_002F91E8, 0x2C4, D_002F91F8);
    }
    memset(arg0->m_saveBuf, 0, 0x3000);
    func_001D6078(&D_007812C0, arg0->m_saveBuf);
    func_001A1514(&arg0->m_mcd, (unsigned char *)arg0->m_saveBuf);
    return arg0->m_saveBuf;
}

extern "C" int func_001A67D8(MnuSvld *arg0)
{
    if (arg0->m_saveBuf == 0) {
        func_002155F4(D_002F91E8, 0x2D7, D_002F91F8);
    }
    func_001D68A0(&D_007812C0, arg0->m_saveBuf);
    return 1;
}

extern "C" int func_001A6830(MnuSvld *arg0, int arg1)
{
    return (unsigned int)(~arg0->m_slots[arg1].m_status) >> 31;
}

extern "C" void func_001A6858(MnuSvld *arg0, int arg1, char *arg2)
{
    sprintf(
        arg2, D_002F9248, D_002F9268, D_002F9278,
        arg1,
        arg0->m_slots[arg1].m_status,
        arg0->m_slots[arg1].m_clearFlg,
        arg0->m_slots[arg1].m_chapter,
        arg0->m_slots[arg1].m_hours,
        arg0->m_slots[arg1].m_minutes
    );
}

extern "C" void func_001A68E0(MnuSvld *arg0, int arg1, char *arg2)
{
    sprintf(
        arg2, D_002F9248, D_002F9268, D_002F9278,
        arg1,
        arg0->m_slots[arg1].m_status,
        arg0->m_slots[arg1].m_clearFlg,
        arg0->m_slots[arg1].m_chapter,
        arg0->m_slots[arg1].m_hours,
        arg0->m_slots[arg1].m_minutes
    );
}

// NON_MATCHING: 4/84 differ, 4 edits
#ifdef NON_MATCHING
extern "C" void func_001A6968(MnuSvld *arg0, int arg1, char *arg2)
{
    int secs = 0;
    int chapter = 0;
    func_001C6CCC(&D_007812C0, 4, &chapter);
    int clearFlg = 1;
    func_001C6CCC(&D_007812C0, 3, &secs);
    int hrs = secs / 60;
    int mins = secs % 60;
    int ok = (secs < 5999);
    chapter = (chapter - 1 < 0) ? 0 : chapter - 1;
    mins = (mins < 0) ? 0 : mins;
    hrs = (hrs >= 100) ? 99 : hrs;
    if (chapter >= 13) {
        chapter = 12;
    }
    if (!ok) {
        hrs = 99;
        mins = 59;
    } else {
        hrs = (hrs < 0) ? 0 : hrs;
        mins = (mins >= 60) ? 59 : mins;
    }
    if (D_007B2060->m_words[8] & 0x1000) {
        chapter = 0;
        hrs = 0;
        mins = 0;
    } else {
        if (D_007B2060->m_unk00 < 0) {
            clearFlg = 1;
        } else {
            clearFlg = 0;
        }
    }
    sprintf(arg2, D_002F9248, D_002F9268, D_002F9278, arg1, 0, clearFlg, chapter, hrs, mins);
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnusvld", func_001A6968);
#endif

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9248);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9268);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9278);

extern "C" void func_001A6AB8(MnuSvld *arg0, int arg1, char *arg2)
{
    int d1 = arg1 / 10;
    int d0 = arg1 % 10;
    char c1 = '0';
    char c0 = '0';
    c1 += d1;
    c0 += d0;
    *arg2 = 0;
    sprintf(arg2, "%s/%s%d%d________", D_002F9268, D_002F9278, d1, d0);
    if (func_001A1C8C(&arg0->m_mcd) > 0) {
        for (int i = 0; i < func_001A1C8C(&arg0->m_mcd); i++) {
            char *name = arg0->m_mcd.m_card.getName(i);
            if (name[0] == 'd' && name[1] == 't' && name[2] == c1 && name[3] == c0) {
                *arg2 = 0;
                sprintf(arg2, "%s/%s", D_002F9268, name);
                return;
            }
        }
    }
}

extern "C" void func_001A6BF8(MnuSvld *arg0)
{
    for (int i = 0; i < 12; i++) {
        arg0->m_slots[i].m_status = -1;
        arg0->m_slots[i].m_clearFlg = -1;
        arg0->m_slots[i].m_chapter = -1;
        arg0->m_slots[i].m_hours = -1;
        arg0->m_slots[i].m_minutes = -1;
        arg0->m_slots[i].m_year = -1;
        arg0->m_slots[i].m_month = -1;
        arg0->m_slots[i].m_day = -1;
        arg0->m_slots[i].m_hour = -1;
        arg0->m_slots[i].m_min = -1;
        arg0->m_slots[i].m_sec = -1;
    }
}


INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92A8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92B0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92B8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92C0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92C8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92D0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92D8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92E0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92E8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92F0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92F8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9300);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9318);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9330);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9340);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9350);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9360);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9370);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9380);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9390);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93B0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93C0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93D0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93E0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93F0);

// NON_MATCHING: 164/216 differ, 5 relocs differ (size 0x360, game 0x358), 75 edits
#ifdef NON_MATCHING
extern int D_002A7460;
extern char D_006E9450[];
struct Text6_6C90 { char text[6]; } __attribute__((packed));
extern "C" int C6C90_sprite(int, int, int) asm("func_0018C4D8");
extern "C" void func_001A6C90(MnuSvld *object, int arg1, int arg2)
{
    register MnuSvld *arg0 PS2_REG("$21") = object;
    register int number PS2_REG("$22") = arg1 + 0x29;
    MnuRpk *sub = &arg0->m_rpk;
    sub->m_sprTbl[number].m_color = &D_002A7460;
    if (arg2 < 12) {
        MnuSprElem *data = sub->m_sprTbl;
        int sprite = arg1 + 0x1D;
        unsigned int value = arg0->m_slots[arg2].m_chapter;

        if (value >= 13) {
            data[sprite].m_iconId = 10;
            C6C90_sprite((int)sub, sprite, 0);
            sub->m_sprTbl[sprite].m_vis0C = 0;
            sub->m_sprTbl[sprite].m_vis10 = 0;
            sub->m_sprTbl[66].m_vis10 = 0;
            sub->m_sprTbl[64].m_vis10 = 0;
            sub->m_sprTbl[65].m_vis10 = 0;
            sub->m_sprTbl[67].m_vis10 = 0;
        } else {
            data[sprite].m_iconId = value + 10;
            sub->m_sprTbl[sprite].m_vis10 = 1;
            C6C90_sprite((int)sub, sprite, 0);
            sub->m_sprTbl[sprite].m_vis0C = 1;
        }
        MnuSvldSlot *slots = arg0->m_slots;
        int *hours = &slots[arg2].m_hours;
        int h = *hours;

        if (h < 0) {
            *(Text6_6C90 *)(D_006E9450 + arg1 * 6) = *(const Text6_6C90 *)"--:--";
        } else {
            if (h >= 100) {
                D_006E9450[arg1 * 6 + 0] = '9'; D_006E9450[arg1 * 6 + 1] = '9';
            } else {
                D_006E9450[arg1 * 6 + 0] = h / 10 + '0';
                D_006E9450[arg1 * 6 + 1] = *hours % 10 + '0';
            }
            D_006E9450[arg1 * 6 + 2] = ':';
            int *minutes = &arg0->m_slots[arg2].m_minutes;
            int m = *minutes;
            if (m >= 60) {
                D_006E9450[arg1 * 6 + 3] = '5'; D_006E9450[arg1 * 6 + 4] = '9';
            } else {
                D_006E9450[arg1 * 6 + 3] = m / 10 + '0';
                D_006E9450[arg1 * 6 + 4] = *minutes % 10 + '0';
            }
            D_006E9450[arg1 * 6 + 5] = 0;
        }
        sub->m_sprTbl[number].m_unk144 = 0;
        sub->m_sprTbl[number].m_unk148 = 0;
        sub->m_sprTbl[number].m_text = D_006E9450 + arg1 * 6;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnusvld", func_001A6C90);
#endif

extern "C" void func_001A6FE8(MnuSvld *arg0)
{
    int i;

    for (i = 0; i < arg0->m_max[1]; i++) {
        func_001A6C90(arg0, i, i);
    }
}

extern "C" int func_001A7040(unsigned char arg0)
{
    unsigned int temp_v0;

    temp_v0 = arg0 & 0xFF;
    return ((temp_v0 >> 4) * 0xA) + (temp_v0 & 0xF);
}

extern "C" int func_001A7060(int arg0)
{
    return ((arg0 / 10) * 0x10) + (arg0 % 10);
}


// NON_MATCHING: 160/229 differ, 14 relocs differ (size 0x394, game 0x390), 27 edits
#ifdef NON_MATCHING
static inline int svldYear(const McdMan *card, int idx) { unsigned short ret = 0; if (idx < card->m_dirCount) { ret = card->m_dir[idx]._Modify.Year; } return ret; }
static inline unsigned char svldMonth(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Month; }
static inline unsigned char svldDay(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Day; }
static inline unsigned char svldHour(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Hour; }
static inline unsigned char svldMin(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Min; }
static inline unsigned char svldSec(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Sec; }
struct SvldClock { unsigned char stat, second, minute, hour, pad, day, month, year; };
extern "C" int atoi(const char *);
extern "C" void sceScfGetLocalTimefromRTC(SvldClock *);
extern "C" void func_001A7088(MnuSvld *arg0)
{
    int values[5];
    char digits[3];
    SvldClock rtc;
    func_001A6BF8(arg0);
    if (func_001A1C8C(&arg0->m_mcd) > 0) {
        for (int i = 0; i < func_001A1C8C(&arg0->m_mcd); i++) {
            const char *name = ((const MnuMcd &)arg0->m_mcd).m_card.getName(i);
            if (name[0] == 'd' && name[1] == 't') {
                int error = 0;
                int n = 0;
                for (; n < 5; n++) {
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
                if (error != 1 && values[0] >= 0) {
                    if (values[0] < arg0->m_max[1]) {
                        arg0->m_slots[values[0]].m_status = values[1] / 10;
                        arg0->m_slots[values[0]].m_clearFlg = values[1] % 10;
                        arg0->m_slots[values[0]].m_chapter = values[2];
                        arg0->m_slots[values[0]].m_hours = values[3];
                        arg0->m_slots[values[0]].m_minutes = values[4];
                        int y = svldYear(&arg0->m_mcd.m_card, i);
                        rtc.year = func_001A7060(y < 2000 ? y : y - 2000);
                        rtc.month = func_001A7060(svldMonth(&arg0->m_mcd.m_card, i));
                        rtc.day = func_001A7060(svldDay(&arg0->m_mcd.m_card, i));
                        rtc.hour = func_001A7060(svldHour(&arg0->m_mcd.m_card, i));
                        rtc.minute = func_001A7060(svldMin(&arg0->m_mcd.m_card, i));
                        rtc.second = func_001A7060(svldSec(&arg0->m_mcd.m_card, i));
                        sceScfGetLocalTimefromRTC(&rtc);
                        int year = func_001A7040(rtc.year);
                        int month = func_001A7040(rtc.month);
                        int day = func_001A7040(rtc.day);
                        int hour = func_001A7040(rtc.hour);
                        int min = func_001A7040(rtc.minute);
                        int sec = func_001A7040(rtc.second);
                        arg0->m_slots[values[0]].m_year = year;
                        arg0->m_slots[values[0]].m_month = month;
                        arg0->m_slots[values[0]].m_day = day;
                        arg0->m_slots[values[0]].m_hour = hour;
                        arg0->m_slots[values[0]].m_min = min;
                        arg0->m_slots[values[0]].m_sec = sec;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnusvld", func_001A7088);
#endif

extern "C" void func_001A7418(MnuSvld *arg0, int type)
{
  MnuRpk *rpk0;
  int one;
  int row = arg0->m_cursor[1] - arg0->m_cursor[2];
  one = 1;
  switch (type)
  {
    case 0:
    {
      MnuRpk *rpk = &arg0->m_rpk;
      func_0018C6C4(rpk, one, row);
      rpk0 = rpk;
      rpk0->setSpr08(1, 5);
      break;
    }

    case 1:
    {
      MnuRpk *rpk = &arg0->m_rpk;
      func_0018C6C4(rpk, type, row);
      rpk->setSpr08(one, 5);
      break;
    }

  }

}

extern "C" void func_0018D7EC(MnuRpk *, int, int, int, int *, int *);
extern int D_002A60E8[];
extern int D_002A60D8[];
// Colours of one sprite.
static inline void svldSprColor(MnuRpk *rpk, int no, int r, int g, int b, int a)
{
    rpk->m_sprTbl[no].m_rgba[0] = r;
    rpk->m_sprTbl[no].m_rgba[1] = g;
    rpk->m_sprTbl[no].m_rgba[2] = b;
    rpk->m_sprTbl[no].m_rgba[3] = a;
}

// Colour fade of one sprite; 0 stops it.
static inline void svldSprType(MnuRpk *rpk, int no, int type)
{
    rpk->m_sprTbl[no].m_type = type;
}

extern "C" void func_001A7498(MnuSvld *self, int slot, unsigned int mode)
{
    int i = 0;
    int end;
    if (slot == 0xC) {
        end = 0xC;
    } else {
        i = slot;
        end = i + 1;
    }
    switch (mode) {
    case 0:
        for (; i < end; i++) {
            MnuRpk *rpk = &self->m_rpk;
            svldSprColor(rpk, i + 0x11, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 0x11, 0);
            svldSprColor(rpk, i + 0x1D, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 0x1D, 0);
            svldSprColor(rpk, i + 0x29, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 0x29, 0);
            svldSprColor(rpk, i + 5, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 5, 0);
            func_0018C4D8(rpk, i + 0x11, 0);
            rpk->setSprVis0C(i + 0x11, 1);
        }
        break;
    case 1:
        for (; i < end; i++) {
            MnuRpk *rpk = &self->m_rpk;
            func_0018D7EC(rpk, i + 0x11, 0x100, 0x1E, D_002A60E8, D_002A60D8);
            func_0018D7EC(rpk, i + 0x1D, 0x100, 0x1E, D_002A60E8, D_002A60D8);
            func_0018D7EC(rpk, i + 0x29, 0x100, 0x1E, D_002A60E8, D_002A60D8);
            func_0018D7EC(rpk, i + 5, 0x100, 0x1E, D_002A60E8, D_002A60D8);
            func_0018C4D8(rpk, i + 0x11, 1);
            rpk->setSprVis0C(i + 0x11, 1);
        }
        break;
    case 2:
        for (; i < end; i++) {
            MnuRpk *rpk = &self->m_rpk;
            svldSprColor(rpk, i + 0x11, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 0x11, 0);
            svldSprColor(rpk, i + 0x1D, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 0x1D, 0);
            svldSprColor(rpk, i + 0x29, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 0x29, 0);
            svldSprColor(rpk, i + 5, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 5, 0);
            func_0018C4D8(rpk, i + 0x11, 0);
            rpk->setSprVis0C(i + 0x11, 1);
        }
        break;
    case 3: {
        func_001A7498(self, 0xC, 0U);
        MnuRpk *rpk = &self->m_rpk;
        svldSprColor(rpk, 0x3A, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x3B, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x35, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x46, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x47, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x48, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x40, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x41, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x42, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x43, 0x10, 0x10, 0x10, 0x80);
        break;
    }
    case 4: {
        MnuRpk *rpk = &self->m_rpk;
        svldSprColor(rpk, 0x3A, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x3B, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x35, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x46, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x47, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x48, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x40, 0x60, 0x60, 0x60, 0x60);
        svldSprColor(rpk, 0x41, 0x60, 0x60, 0x60, 0x60);
        svldSprColor(rpk, 0x42, 0x60, 0x60, 0x60, 0x60);
        svldSprColor(rpk, 0x43, 0x60, 0x60, 0x60, 0x60);
        break;
    }
    }
}

extern "C" void *func_001A7B90(void *arg0, const unsigned char *arg1)
{
    char buf[64];
    int count = 0;

    while (arg1[0] == 0x81 && arg1[1] == 0x40) {
        arg1 += 2;
        count++;
    }
    buf[0] = '\0';
    for (int i = 0; i < count; i++) {
        const char *s = (const char *)&D_002F9428;
        strcpy(buf + strlen(buf), s);
    }
    snprintf((char *)arg0, 0x40, (const char *)&D_002F9430, buf, arg1, 0);
    return arg0;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9428);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9430);

extern "C" void func_001A7C54(MnuSvld *arg0, int index)
{
    MnuRpk *rpk = &arg0->m_rpk;

    rpk->setSprVis10(0x42, 1);
    rpk->setSprVis10(0x40, 1);
    rpk->setSprVis10(0x41, 1);
    rpk->setSprVis10(0x43, 1);
    strcpy(D_006E94A0, " ");
    strcpy(D_006E9520, " ");
    strcpy(D_006E95A0, " ");

    if (arg0->m_slots[index].m_year > 0) {
        int tmp;
        D_006E94A0[0] = (arg0->m_slots[index].m_month / 10) + '0';
        D_006E94A0[1] = (arg0->m_slots[index].m_month % 10) + '0';
        D_006E94A0[2] = '/';
        D_006E94A0[3] = (arg0->m_slots[index].m_day / 10) + '0';
        D_006E94A0[4] = (arg0->m_slots[index].m_day % 10) + '0';
        D_006E94A0[5] = '/';
        tmp = arg0->m_slots[index].m_year % 1000;
        D_006E94A0[6] = (tmp / 10) + '0';
        D_006E94A0[7] = ((tmp % 10) % 10) + '0';
        D_006E94A0[8] = '\0';
    }

    if (arg0->m_slots[index].m_chapter >= 0) {
        const char *str = 0;
        if ((unsigned int)arg0->m_slots[index].m_chapter < 0xD) {
            str = func_001832E8(arg0->m_slots[index].m_chapter + 0x1C6);
        }
        if (arg0->m_slots[index].m_clearFlg != 0) {
            func_001A7B90(D_006E9520, (const unsigned char *)str);
        } else if (str != 0) {
            strcpy(D_006E9520, str);
        } else {
            strcpy(D_006E9520, " ");
        }
    }

    if (arg0->m_slots[index].m_status == 1) {
        strcpy(D_006E95A0, "Save data is corrupted.    ");
    }

    rpk->m_sprTbl[0x40].m_color = D_002A7470;
    rpk->m_sprTbl[0x41].m_color = D_002A7470;
    rpk->m_sprTbl[0x42].m_color = D_002A7470;
    rpk->m_sprTbl[0x43].m_color = D_002A7470;

    if (arg0->m_slots[index].m_status == 1) {
        rpk->m_sprTbl[0x42].m_unk144 = 0;
        rpk->m_sprTbl[0x42].m_unk148 = 0;
        rpk->m_sprTbl[0x42].m_text = D_006E95A0;
    } else {
        rpk->m_sprTbl[0x40].m_unk144 = 0;
        rpk->m_sprTbl[0x40].m_unk148 = 0;
        rpk->m_sprTbl[0x40].m_text = D_006E94A0;
        rpk->m_sprTbl[0x41].m_unk144 = 0;
        rpk->m_sprTbl[0x41].m_unk148 = 0;
        rpk->m_sprTbl[0x41].m_text = D_006E9520;
    }
}

extern "C" int func_001A7F40(MnuSvld *arg0, int arg1)
{
    int var_s2 = 0;

    switch (arg0->m_subStep) {
    case 13:
        break;
    case 0:
        arg0->m_cursor[0] = 0;
        arg0->m_subStep = 0xD;
        func_001A6BF8(arg0);
        func_001A6FE8(arg0);
        break;
    case 17:
        arg0->m_subStep = 0;
        break;
    case 1:
        arg0->m_subStep = 0xD;
        break;
    }
    if ((padTrigU_F40(arg1) >> 0xD) & 1) {
        var_s2 = 2;
        func_0017F8FC(&D_007B2580, 2);
    }
    return var_s2;
}

extern "C" int func_001A1684(MnuMcd *, int);
extern "C" int func_0018C630(MnuRpk *, int, MnuMotionTrack *);
extern "C" void func_001A7C54(MnuSvld *, int);
extern MnuMotionTrack D_002A6438[];
extern "C" int func_001A8000(MnuSvld *self, const BedPad *pad)
{
    int menu = 1;                       // the slot list's cursor; menu + 1 is its row on screen
    unsigned int dirty = 0;
    int ret = 0;

    switch (self->m_subStep) {
    case 0: {
        self->m_unk2738 = 0;
        self->m_unk273C = 0;
        MnuRpk *rpk = &self->m_rpk;
        func_0018C630(rpk, 1, D_002A6438);
        func_0018C630(rpk, 2, D_002A6438);
        func_0018C630(rpk, 3, D_002A6438);
        func_0018C630(rpk, 4, D_002A6438);
        func_0018C630(rpk, 5, D_002A6438);
        func_0018C630(rpk, 6, D_002A6438);
        func_0018C630(rpk, 7, D_002A6438);
        func_0018C630(rpk, 8, D_002A6438);
        func_0018C630(rpk, 9, D_002A6438);
        func_0018C630(rpk, 10, D_002A6438);
        func_0018C630(rpk, 11, D_002A6438);
        func_0018C630(rpk, 12, D_002A6438);
        func_001A7498(self, 0xC, 0U);
        dirty = 1;
        func_001A7498(self, self->m_cursor[menu], 1U);
        self->m_subStep = 0xD;
        break;
    }
    case 12:
        self->m_unk273C = 0;
        self->m_subStep = 0xD;
        func_001A6FE8(self);
        func_001A7498(self, 0xC, 3U);
        func_001A7498(self, self->m_cursor[menu], 0U);
        /* fallthrough */
    case 13:
        switch (self->m_unk273C) {
        case 0:
            if (func_001A1658(&self->m_mcd, 4) == 1) {
                func_001A7498(self, 0xC, 4U);
                self->m_unk2738 = 0;
                self->m_subStep = 0xE;
            }
            break;
        case 1:
        case 2:
            self->m_subStep = 0x11;
            break;
        }
        break;
    case 14: {
        int res = 0;
        if (self->m_mcd.m_step == 4) {
            res = self->m_mcd.m_result;
        }
        self->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            switch (self->m_isLoad) {
            case 1:
                switch (func_001A1684(&self->m_mcd, 0)) {
                case 5:
                case 6:
                case 7:
                    ret = 1;
                    self->m_subStep = 0;
                    self->m_unk2738 = 1;
                    self->m_rpk.setSprVis10(0x3C, 0);
                    self->m_rpk.setSprVis10(0x3D, 0);
                    break;
                case 0:
                    self->m_unk2738 = 0;
                    break;
                case 1:
                case 3:
                case 4:
                    self->m_unk2738 = 1;
                    self->m_subStep = 0xD;
                    break;
                case 2:
                case 8:
                default:
                    self->m_unk2738 = 0;
                    self->m_subStep = 0;
                    ret = 1;
                    self->m_rpk.setSprVis10(0x3C, 0);
                    self->m_rpk.setSprVis10(0x3D, 0);
                    break;
                }
                break;
            case 0:
                switch (func_001A1684(&self->m_mcd, 0)) {
                case 0:
                    self->m_unk2738 = 0;
                    break;
                case 1:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    self->m_unk2738 = 1;
                    self->m_subStep = 0xD;
                    break;
                case 2:
                case 8:
                default:
                    self->m_unk2738 = 0;
                    self->m_subStep = 0;
                    ret = 1;
                    self->m_rpk.setSprVis10(0x3C, 0);
                    self->m_rpk.setSprVis10(0x3D, 0);
                    break;
                }
                break;
            }
            break;
        case 2:
            self->m_subStep = 0x11;
            break;
        }
        break;
    }
    case 17:
        switch (self->m_unk273C) {
        case 0:
            break;
        case 1:
            switch (self->m_isLoad) {
            case 0:
                ret = 3;
                break;
            case 1:
                ret = 2;
                break;
            }
            break;
        case 2:
            ret = 0x3E7;
            break;
        }
        self->m_rpk.setSprVis10(0x3C, 0);
        self->m_rpk.setSprVis10(0x3D, 0);
        self->m_subStep = 0;
        break;
    }

    int cursor = self->m_cursor[menu];
    int *row = &self->m_cursor[menu + 1];
    switch (self->m_subStep) {
    case 13:
    case 14:
    case 15:
    case 16: {
        MnuRpk *rpk = &self->m_rpk;
        if ((padTrigU_F40((int)pad) >> 14) & 1) {
            if (self->m_unk273C == 0) {
                switch (self->m_isLoad) {
                case 0:
                    if (func_001A6830(self, cursor) == 1) {
                        self->m_unk273C = 1;
                        func_0017F8FC(&D_007B2580, 4);
                    } else {
                        func_0017F8FC(&D_007B2580, 3);
                    }
                    break;
                case 1:
                    self->m_unk273C = 1;
                    func_0017F8FC(&D_007B2580, 4);
                    break;
                }
            }
        } else {
            int one = 1;
            if (rpk->m_sprTbl[1].m_mode == 0 && self->m_unk273C == 0) {
                if ((pad->m_dpadRepeat & 0x10) && cursor > 0) {
                    dirty |= 1;
                    func_0017F8FC(&D_007B2580, 1);
                    self->m_cursor[menu]--;
                    func_0018C4D8(rpk, 0x3C, 1);
                    rpk->setSprVis0C(0x3C, one);
                    if (*row > 0) {
                        func_001A7498(self, cursor, 0U);
                        (*row)--;
                        func_001A7498(self, self->m_cursor[menu], 1U);
                        func_0018C4D8(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, one);
                        MnuSprElem *spr = &rpk->m_sprTbl[0x35];
                        spr->m_basePos[1] -= 0x180;
                    } else {
                        func_001A7498(self, cursor, 0U);
                        func_001A7418(self, 1);
                        func_001A7498(self, self->m_cursor[menu], 1U);
                        func_0018C4D8(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, one);
                    }
                }
                if ((pad->m_dpadRepeat & 0x40) && self->m_max[1] - 1 > self->m_cursor[menu]) {
                    func_0017F8FC(&D_007B2580, 1);
                    self->m_cursor[menu]++;
                    int row2 = menu + 1;
                    dirty |= 1;
                    func_0018C4D8(rpk, 0x3D, 1);
                    rpk->setSprVis0C(0x3D, 1);
                    if (self->m_cursor[row2] < self->m_max[2] - 1) {
                        func_001A7498(self, cursor, 0U);
                        self->m_cursor[row2]++;
                        func_001A7498(self, self->m_cursor[menu], 1U);
                        func_0018C4D8(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, 1);
                        MnuSprElem *spr = &rpk->m_sprTbl[0x35];
                        spr->m_basePos[1] += 0x180;
                    } else {
                        func_001A7498(self, cursor, 0U);
                        func_001A7418(self, 0);
                        func_001A7498(self, self->m_cursor[menu], 1U);
                        func_0018C4D8(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, 1);
                    }
                }
            }
        }
        if (((padTrigU_F40((int)pad) >> 13) & 1) && self->m_unk273C == 0) {
            self->m_unk273C = 2;
            func_0017F8FC(&D_007B2580, 2);
        }
        break;
    }
    }
    if (dirty != 0 && (dirty & 7) && (dirty & 1)) {
        if (self->m_cursor[menu] == 0) {
            self->m_rpk.setSprVis10(0x3C, 0);
        } else {
            self->m_rpk.setSprVis10(0x3C, 1);
        }
        if (self->m_max[menu] - 1 == self->m_cursor[menu]) {
            self->m_rpk.setSprVis10(0x3D, 0);
        } else {
            self->m_rpk.setSprVis10(0x3D, 1);
        }
        func_001A7C54(self, self->m_cursor[menu]);
    }
    return ret;
}

extern "C" int func_001A8730(MnuSvld *arg0, const BedPad *)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        arg0->m_rpk.setSprVis10(0x3C, 0);
        arg0->m_rpk.setSprVis10(0x3D, 0);
        func_001A7498(arg0, 0xC, 3U);
        func_001A5DA0(arg0, 0);
        /* fallthrough */
    case 1:
        switch (arg0->m_isLoad) {
        case 1:
            if (func_001A1658(&arg0->m_mcd, 2) == 1) {
                arg0->m_subStep = 2;
            }
            break;
        case 0:
            if (func_001A1658(&arg0->m_mcd, 3) == 1) {
                arg0->m_subStep = 2;
            }
            break;
        }
        break;
    case 2: {
        int res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            func_001A6BF8(arg0);
            func_001A6FE8(arg0);
            break;
        case 1:
            if (arg0->m_result != 1) {
                func_001A5DA0(arg0, 1);
            }
            arg0->m_doneFlag = 1;
            func_001A7088(arg0);
            func_001A6FE8(arg0);
            arg0->m_mode = 0;
            arg0->m_subStep = 0;
            break;
        case 2:
            arg0->m_subStep = 0;
            arg0->m_step = 6;
            break;
        }
        break;
    }
    case 13:
        break;
    case 17:
        ret = 1;
        func_001A7498(arg0, 0xC, 4U);
        arg0->m_mode = 0;
        arg0->m_subStep = 0xD;
        break;
    }
    if (arg0->m_mcd.m_busy == 1) {
        func_0018C4D8(&arg0->m_rpk, 0x45, 0);
        arg0->m_rpk.setSprVis0C(0x45, 1);
        arg0->m_rpk.setSprVis10(0x45, 1);
    } else {
        arg0->m_rpk.setSprVis0C(0x45, 0);
        arg0->m_rpk.setSprVis10(0x45, 0);
    }
    return ret;
}

extern "C" int func_001A891C(MnuSvld *arg0, const BedPad *)
{
    char buf1[64];
    char buf2[64];
    int res;
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        {
            unsigned int *p = &D_007B2060->m_words[2];
            *p &= 0xFFFEFFFF;
        }
        func_001A5DA0(arg0, 0);
        break;
    case 1:
        {
            MnuRpk *rpk = &arg0->m_rpk;
            func_0018C4D8(rpk, 0x45, 0);
            rpk->setSprVis0C(0x45, 1);
            rpk->setSprVis10(0x45, 1);
            int *index = &arg0->m_cursor[1];
            func_001A6AB8(arg0, *index, buf1);
            func_001A6968(arg0, *index, buf2);
            func_001A6764(arg0);
            func_001A1B8C(&arg0->m_mcd, buf2, buf1, 0x3000, arg0->m_saveBuf, 0x3000, arg0->m_saveBuf);
            func_001A7498(arg0, 0xC, 3U);
            arg0->m_subStep = 0xD;
        }
        break;
    case 2:
        if (func_001A1658(&arg0->m_mcd, 4) == 1) {
            func_001A7498(arg0, 0xC, 4U);
            arg0->m_subStep = 3;
        }
        break;
    case 3:
        res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            arg0->m_doneFlag = 1;
            arg0->m_subStep = 2;
            break;
        case 2:
            arg0->m_subStep = 0x11;
            break;
        case 3:
            break;
        }
        break;
    case 13:
        if (func_001A1658(&arg0->m_mcd, 5) == 1) {
            arg0->m_subStep = 0xE;
        }
        break;
    case 14:
        res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            {
                unsigned int *p = &D_007B2060->m_words[2];
                *p |= 0x10000;
            }
            arg0->m_subStep = 0x11;
            break;
        case 2:
            arg0->m_subStep = 0x11;
            break;
        case 3:
            break;
        }
        break;
    case 17:
        {
            MnuRpk *rpk = &arg0->m_rpk;
            func_0018C4D8(rpk, 0x45, 0);
            ret = 1;
            rpk->setSprVis0C(0x45, 0);
            rpk->setSprVis10(0x45, 0);
            arg0->m_mode = 0;
            arg0->m_subStep = 0;
        }
        break;
    }
    return ret;
}

extern "C" int func_001A8B7C(MnuSvld *arg0, const BedPad *)
{
    int ret = 0;
    switch (arg0->m_subStep) {
    case 0: {
        char buf[64];
        func_0018C4D8(&arg0->m_rpk, 0x45, 0);
        arg0->m_rpk.setSprVis0C(0x45, 1);
        arg0->m_rpk.setSprVis10(0x45, 1);
        arg0->m_subStep = 1;
        func_001A68E0(arg0, arg0->m_cursor[1], buf);
        memset(arg0->m_saveBuf, 0, 0x3000);
        func_001A1C08(&arg0->m_mcd, buf, 0x3000, arg0->m_saveBuf, 0x3000, arg0->m_saveBuf);
        func_001A7498(arg0, 0xC, 3U);
        func_001A5DA0(arg0, 0);
        /* fallthrough */
    }
    case 1:
        if (func_001A1658(&arg0->m_mcd, 6) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2: {
        unsigned int res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            arg0->m_doneFlag = 1;
            func_001A67D8(arg0);
            arg0->m_result = 1;
            /* fallthrough */
        case 2:
            arg0->m_subStep = 0x11;
            break;
        case 3:
        case 4:
            arg0->m_subStep = 0;
            ret = 1;
            break;
        }
        break;
    }
    case 0x11:
        if (arg0->m_result != 1) {
            func_001A5DA0(arg0, 1);
        }
        func_0018C4D8(&arg0->m_rpk, 0x45, 0);
        ret = 0x3E7;
        arg0->m_rpk.setSprVis0C(0x45, 0);
        arg0->m_rpk.setSprVis10(0x45, 0);
        arg0->m_subStep = 0;
        break;
    default:
        break;
    }
    return ret;
}

// NON_MATCHING: 62/79 differ, 1 reloc differs (size 0x13C, game 0x140), 11 edits
#ifdef NON_MATCHING
extern "C" int func_001A8D44(MnuSvld *arg0, int arg1)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0: {
        MnuRpk *rpk = &arg0->m_rpk;
        arg0->m_cursor[5] = 0;
        arg0->m_subStep = 0xD;
        func_0018C4D8(rpk, 0x45, 0);
        rpk->setSprVis0C(0x45, 1);
        rpk->setSprVis10(0x45, 1);
        break;
    }
    case 1:
    case 13:
        break;
    case 17:
        ret = 1;
        arg0->m_rpk.m_sprTbl[0x45].m_vis10 = 0;
        arg0->m_mode = 0;
        arg0->m_subStep = 0;
        arg0->m_unk24FC = 0;
        break;
    }
    if (ret == 0 && arg0->m_unk24EC == 0) {
        unsigned int trig = padTrigU_F40(arg1);
        if ((trig >> 14) & 1) {
        } else if (((BedPad *)arg1)->m_dpadRepeat & 0x10) {
        } else if (((BedPad *)arg1)->m_dpadRepeat & 0x40) {
        } else if (((BedPad *)arg1)->m_dpadRepeat & 0x80) {
        } else if (((BedPad *)arg1)->m_dpadRepeat & 0x20) {
        } else if ((trig >> 13) & 1) {
            arg0->m_subStep = 0x11;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/mnu/mnusvld", func_001A8D44);
#endif

// NON_MATCHING: 106/108 differ, 2 relocs differ (size 0x1B0, game 0x258), 96 edits
extern "C" int func_001A90DC(MnuSvld *, int);
extern "C" int func_001A90E4(MnuSvld *, int);
extern "C" int func_001A8E84(MnuSvld *self, const BedPad *pad)
{
    int menu = 8;                       // the 9 x 4 grid's cursor
    int dirty = 0;
    int ret = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_cursor[menu] = 0;
        self->m_subStep = 0xD;
        dirty = 1;
        break;
    case 1:
    case 13:
        break;
    }

    int cursor = self->m_cursor[menu];
    if (self->m_unk24EC == 0) {
        unsigned int trig = pad->m_trigger;
        if ((trig >> 14) & 1) {
            dirty |= 2;
            self->m_unk24EC = 1;
        } else if (pad->m_dpadRepeat & 0x10) {
            dirty |= 1;
            if (cursor > 0) {
                self->m_cursor[menu] = cursor - 1;
            } else {
                self->m_cursor[menu] = self->m_max[menu] - 1;
            }
        } else if (pad->m_dpadRepeat & 0x40) {
            dirty |= 1;
            if (cursor < self->m_max[menu] - 1) {
                self->m_cursor[menu] = cursor + 1;
            } else {
                self->m_cursor[menu] = 0;
            }
        } else if (pad->m_dpadRepeat & 0x80) {
            dirty |= 1;
            if (cursor < 9) {
                self->m_cursor[menu] = self->m_max[menu] + cursor - 9;
            } else {
                self->m_cursor[menu] = cursor - 9;
            }
        } else if (pad->m_dpadRepeat & 0x20) {
            dirty |= 1;
            if (cursor < self->m_max[menu] - 9) {
                self->m_cursor[menu] = cursor + 9;
            } else {
                self->m_cursor[menu] = 9 - (self->m_max[menu] - cursor);
            }
        } else if ((trig >> 13) & 1) {
            ret = 1;
        }
    }

    switch (self->m_unk24EC) {
    case 0:
        break;
    case 1:
        if (self->m_unk24F4 == 2) {
            if (func_001A90DC(self, self->m_cursor[menu]) == 0) {
                self->m_unk24EC = 2;
                self->m_unk24F4 = 0;
            } else {
                self->m_unk24F4 = 1;
                self->m_unk24EC = 0;
            }
        }
        break;
    case 2:
        if (func_001A90E4(self, self->m_cursor[menu]) == 1) {
            self->m_unk24F4 = 1;
            self->m_unk24EC = 0;
        }
        break;
    }
    if (dirty != 0 && (dirty & 7) && (dirty & 1)) {
        // What the two loops did was compiled out; only the counting is left.
        int x = 0;
        for (int i = 0; i < 2; i++) {
            if (self->m_isLoad == 1) {
                x += 4;
            }
        }
        for (int j = 0; j < 2; j++) {
            if (self->m_isLoad == 1) {
                x += 4;
            }
        }
    }
    return ret;
}

extern "C" int func_001A90DC(MnuSvld *, int)
{
    return 0;
}


extern "C" int func_001A90E4(MnuSvld *, int)
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F95D8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F95E8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F95F8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9608);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9618);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9628);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9638);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9648);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9658);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9668);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9678);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9688);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9698);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96A8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96B8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96C8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96D8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96E8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96F8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9708);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9718);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9728);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9738);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9748);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9758);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9768);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9778);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9788);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9798);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97A8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97B8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97C8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97D8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97E8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97F8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9808);
