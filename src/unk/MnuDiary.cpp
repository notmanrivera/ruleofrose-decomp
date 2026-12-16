#include "include_asm.h"
#include "unk/MnuDiary.h"
#include <sdk/string.h>
#include "bed/bedpad.h"
#include "unk/0018BD94.h"
#include "unk/0020ED9C.h"
#include "game/gamflags.h"
#include "mag/magsystem.h"
#include "sdk/stdio.h"
#include "sdk/stddef.h"

struct DiaryRGB { signed char r,g,b; };

static inline int *sysWork() { return (int *)D_007A4440.m_varBufA; }
static inline MagGameFlags *scriptFlags() { return (MagGameFlags *)D_007A4440.m_varBufB; }
static inline void *gamUnq()
{
    int offset = offsetof(GamMan, m_unq);
    int address = reinterpret_cast<int>(&D_007812C0) + offset;
    return reinterpret_cast<void *>(address);
}

// Unmangled game functions, now declared under their own names.
extern "C" int func_001874F4(int, int, int, int);
extern "C" void func_00192BA4(MnuBase *, int, int, int, int, int);
extern "C" int func_001D83D0(GamMan *, int, int, int);
extern "C" void *func_00194588(int);
extern "C" void func_0019397C(void *, const char *, int, int);
extern "C" int func_001C9198(void *, GamItem);
extern "C" void func_001C8214(void *, int);
extern "C" void func_001C94D8(void *, int, int);
extern "C" void func_001C812C(void *, int, GamItem *);
extern "C" void func_0019B020(MnuStock *, int);
extern "C" void func_0019B384(MnuStock *, int);
extern "C" void func_0019BD6C(MnuStock *);
extern "C" int func_001C51E0(int, int, int);
extern "C" int func_001C5094(int, int, int, int);
extern "C" int func_001C5168(int, int, int, int);
extern "C" int func_00134730(int, int, int, int, int);
extern "C" int func_001351B0(int, unsigned int, int);
extern "C" int func_00135418(int, unsigned int, int);
extern "C" int func_00135494(int, unsigned int, int);
extern "C" int func_00134AB8(int, unsigned int, int, int);
extern "C" int func_00134A00(int, unsigned int, int, int, int);
extern "C" int func_00134CD0(int, unsigned int, int, int, int, int);
extern "C" int func_00135594(int, unsigned int);
extern "C" int func_001348B0(int, unsigned int);
extern "C" void func_00187464(void *);
extern "C" int func_0018741C(int);
extern "C" int func_001874AC(int);
extern "C" int func_0018BCC0(MnuRpk *, int);
extern "C" int func_00131550(MagScene *);
extern "C" int func_0017F8FC(int, int);
extern "C" void func_00183B24(MnuMsgWin *, int);
extern "C" int func_0019A054(MnuDiary *, int);
extern "C" int func_0019A1D0(MnuDiary *);
extern "C" int func_0019A20C(MnuDiary *, int);
extern "C" int func_0019A24C(MnuDiary *, int);
extern "C" void func_0019A290(MnuDiary *, int);
extern "C" void func_00193FEC(MnuBase *, int, int);
extern "C" void func_00199AB4(MnuDiary *, int, int);
extern "C" void func_00199A08(MnuDiary *, int, int, int);
extern "C" void func_0019A3C0(MnuDiary *, int);
extern "C" void func_0019A6B8(MnuStock *);
extern "C" int func_0019A780(MnuStock *);
extern "C" int func_0019A7D8(MnuStock *);
extern "C" int func_0019A824(MnuStock *, BedPad *);
extern "C" int func_0019AE20(MnuStock *);
extern "C" void func_0019C0E4(MnuStock *, int);
extern "C" void func_0019DBC8(MnuStock *, int, int);
extern "C" int func_001DD00C(void *, int, int);
extern "C" int func_00194404(void *, int, int);
extern "C" int func_001DC48C(void *, unsigned short, int, void *);
extern "C" void func_00199B3C(MnuDiary *, int, int);
extern "C" void *func_0022AED8(void *, int);
extern "C" void func_00194688(void *);
extern "C" void func_00193868(MnuBase *);

extern "C" int func_0019C048(MnuStock *, int);
extern "C" char D_002F8228[];
extern int D_002A42C0;
extern char *D_002A42E0;
extern char D_002F84B8[];
inline void *operator new(unsigned int, void *p) { return p; }

struct UnkHdr_9AB4 {
    int unk00;
    int unk04;
    unsigned short unk08;
};
struct UnkItem_9AB4 {
    int pad[7];
    int unk1C;
};
struct Arg223558_v7 {
    int unk00;
    void *unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};
extern "C" int func_00223558(int, Arg223558_v7 *);
extern "C" void func_00223228(int, int);
struct Msg_9A598 {
    unsigned char m_unk[0x3BC];
    ~Msg_9A598() asm("func_00183B24");
};
struct Spr_9A598 {
    unsigned char m_unk[0xD70];
    ~Spr_9A598() asm("func_0018BC18");
};
struct Pad_9A598 {
    unsigned char m_pad[0x58];
};
struct Base_9A598 {
    Msg_9A598 m_msg[2];
    inline ~Base_9A598() {}
};
struct Obj_9A598 : public Pad_9A598, public Base_9A598 {
    Spr_9A598 m_spr;
    int m_1540;
    ~Obj_9A598() asm("func_0019A598");
};
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern MnuDiaryInfo D_0029C368[];
extern MnuFixedVec3 D_002A3208[];
extern MnuSpriteTrack D_002A2DA8[];
extern char D_002A4500[][3];
extern int D_002A42A8;
extern int D_002A26B0;
extern int D_002A2D80;

namespace MnuDiaryAbi {
extern "C" void *_vt$8MnuDiary[];
}

// NON_MATCHING: 45/64 differ, 1 reloc differs (size 0x100, game 0x108), 35 edits
#ifdef NON_MATCHING
extern "C" int func_00198420(MnuPBook *, int);
extern "C" int func_00198318(MnuPBook *self, int forward)
{
    register int index PS2_REG("$16");
    register int page PS2_REG("$18");
    MnuBookPage *pages;
    register int flags PS2_REG("$4");

    if (forward != 0) {
        register int currentPage PS2_REG("$3") = self->m_curPage;
        page = currentPage >= 0 ? currentPage / 2 : -1;
        register int limit PS2_REG("$3") = self->m_pageNum;
        register int nextPaper PS2_REG("$16") = page + 1;
        register bool canTurn PS2_REG("$3") = nextPaper < limit;
        if (!canTurn) {
            goto unavailable;
        }
        if (func_00198420(self, nextPaper) != 0) {
            goto unavailable;
        }
        limit = self->m_pageNum;
        index = page + 2;
        if (index >= limit) {
            return 1;
        }
        pages = self->m_pages;
    } else {
        register int currentPage PS2_REG("$3") = self->m_curPage;
        register int paper PS2_REG("$5") = currentPage >= 0 ? currentPage / 2 : -1;
        index = paper;
        if (index < 0) {
            goto unavailable;
        }
        int animating = func_00198420(self, paper);
        --index;
        if (animating != 0) {
            return 0;
        }
        if (index < 0) {
            return 1;
        }
        pages = self->m_pages;
    }
    flags = pages[index].m_flags;
    if ((flags & 5) != 1 && (flags & 0xA) != 2) {
        return 1;
    }
unavailable:
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_00198318);
#endif

extern "C" int func_00198420(MnuPBook *arg0, int arg1)
{
    MnuBookPage *p = &arg0->m_pages[arg1];
    return p->m_frame < arg0->m_animSlots[p->m_animIdx].m_len;
}


extern "C" void func_0019844C(MnuPBook *arg0, int arg1, int arg2, int arg3)
{
    char buf[32];
    MnuBookPage *e = &arg0->m_pages[arg1];
    int page = (arg1 >= 0) ? (arg1 * 2) : -1;
    int var_a1 = 2;
    if (arg2 != 0 && e->m_leftTex == -1 && !(e->m_flags & 4)) {
        e->m_leftTex = func_00194404(arg0, 2, 0x21);
        if (e->m_flags & 0x10) {
            sprintf(buf, "pb_pagebrk%02d_tcc", page);
        } else {
            sprintf(buf, "pb_page%02d_tcc", page);
        }
        func_0019397C(arg0, buf, 4, e->m_leftTex);
        var_a1 = e->m_leftTex + 1;
    }
    if (arg3 != 0 && e->m_rightTex == -1 && !(e->m_flags & 8)) {
        e->m_rightTex = func_00194404(arg0, var_a1, 0x21);
        if (e->m_flags & 0x20) {
            sprintf(buf, "pb_pagebrk%02d_tcc", page + 1);
        } else {
            sprintf(buf, "pb_page%02d_tcc", page + 1);
        }
        func_0019397C(arg0, buf, 4, e->m_rightTex);
    }
}

extern "C" void func_001985B0(MnuPBook *arg0, int arg1) {
    int idx = (arg1 >= 0) ? (arg1 / 2) : -1;
    MnuBookPage *e = &arg0->m_pages[idx];
    memset(arg0->m_textBuf, 0, 0x200);
    __builtin_memcpy(arg0->m_textBuf, "#r#L#T#f00#w001#F20", 20);
    if (arg1 >= 0 && !(e->m_flags & 0x28)) {
        char *s1 = (char *)func_001832E8(arg0->m_info->m_msgBase + arg1);
        char *dst = arg0->m_textBuf + strlen(arg0->m_textBuf);
        memcpy(dst, s1, strlen(s1));
    }
    arg1++;
    e++;
    if (arg1 >= 0 && !(e->m_flags & 0x14)) {
        char *s2 = (char *)func_001832E8(arg0->m_info->m_msgBase + arg1);
        char *dst = arg0->m_textBuf + strlen(arg0->m_textBuf);
        memcpy(dst, s2, strlen(s2));
    }
    func_001874F4((int)arg0->m_msgWin, arg0->m_msgId, (int)arg0->m_textBuf, 0);
}

MnuDiary::MnuDiary()
{
    int i = 1;
    MnuMsgWin *p = (MnuMsgWin *)m_msgs;
    do { new (p) MnuMsgWin; p++; } while (--i != -1);
    m_unk130 = -1;
    m_msgId = -1;
    m_diaryId = -1;
    m_unk118 = -1;
    m_unk11C = -1;
    m_type = 7;
    m_slots = 0;
    m_textBuf = 0;
    m_info = 0;
    m_texPageMap = 0;
}

extern "C" void dtor_8MnuDiary(MnuDiary *arg0, int arg1)
{
    MnuMsgWin *start = (MnuMsgWin *)arg0->m_msgs;
    *(void **)((char *)arg0 + 0x10C) = MnuDiaryAbi::_vt$8MnuDiary;
    arg0->term();
    if (start != 0) {
        MnuMsgWin *p = start + 2;
        if (start != p) {
            do {
                --p;
                func_00183B24(p, 2);
            } while (start != p);
        }
    }
    dtor_7mnuBase(arg0, 0);
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8190);

void MnuDiary::init(int arg1)
{
    MnuDiary *arg0 = this;
    func_00192BA4(arg0, arg1, 0x10, 6, 2, 0x13);
    arg0->m_unk118 = func_001D83D0(&D_007812C0, 1, arg0->m_diaryId, 0);
    int v = sysWork()[func_001D83D0(&D_007812C0, 1, arg0->m_diaryId, 4)];
    arg0->m_flags |= 0x40000;
    arg0->m_unk11C = v;
    arg0->m_curPage = sysWork()[func_001D83D0(&D_007812C0, 1, arg0->m_diaryId, 7)] & ~1;
    arg0->m_texPageMap = (int *)func_00194588(0x4C);
    memset(arg0->m_texPageMap, -1, 0x4C);
    int pages = (arg0->m_info->m_pageCount / 2) + 1;
    arg0->m_unk8B4 = 0;
    arg0->m_flags |= 2;
    arg0->m_unk120 = 0;
    arg0->m_state = 0;
    arg0->m_paperNum = pages;
    arg0->m_textBuf = (char *)func_00194588(0x4C8);
    __builtin_memcpy(arg0->m_rpkPath, "data/mnurpk/mnupbook/mnupbook.rpk", 34);
    arg0->vfunc10();
    func_0019397C(arg0, "ehonbg", 4, 1);
    func_0019397C(arg0, "ehontex01_tcc", 4, 0);
}

void MnuDiary::term()
{
    MnuDiary *arg0 = this;
    if (arg0->m_textBuf != 0) {
        func_00194688(arg0->m_textBuf);
        arg0->m_textBuf = 0;
    }
    if (arg0->m_slots != 0) {
        func_00194688(arg0->m_slots);
        arg0->m_slots = 0;
    }
    arg0->m_paperNum = 0;
    if (arg0->m_texPageMap != 0) {
        func_00194688(arg0->m_texPageMap);
        arg0->m_texPageMap = 0;
    }
    func_00193868(arg0);
    if (arg0->m_unk130 != -1) {
        func_001348B0(arg0->m_scene, arg0->m_unk130);
        arg0->m_unk130 = -1;
    }
    if (arg0->m_msgId != -1) {
        func_001348B0(arg0->m_scene, arg0->m_msgId);
        arg0->m_msgId = -1;
    }
    func_00187464(arg0->m_msgs);
    arg0->m_info = 0;
    arg0->m_diaryId = -1;
    arg0->m_unk118 = -1;
    arg0->m_unk11C = -1;
    term__7mnuBase(arg0);
}

extern "C" int func_00198B04(MnuDiary *arg0, int arg1)
{
    for (arg0->m_info = D_0029C368; arg0->m_info->m_id != -1; arg0->m_info++) {
        if (arg0->m_info->m_id == arg1) {
            break;
        }
    }
    if (arg0->m_info->m_id == -1) {
        return 0;
    }
    arg0->m_diaryId = arg1;
    return 1;
}

extern "C" void func_00198B54(MnuDiary *arg0)
{
    char buf[32];
    arg0->m_slots = (MnuBookPage *)func_00194588(0xA0);
    MnuBookPage *p = arg0->m_slots;
    int i = 4;
    do {
        i -= 1;
        p->m_flags = 0;
        p->m_rightTex = -1;
        p->m_leftTex = -1;
        p->m_animIdx = -1;
        p->m_frame = 0;
        p++;
    } while (i >= 0);
    func_0019397C(arg0, "a_diary", 4, 2);
    sprintf(buf, "%s_base.i3s", arg0->m_info->m_prefix);
    func_0019397C(arg0, buf, 1, 5);
    int paper = (arg0->m_curPage + 1) / 2;
    func_0019A290(arg0, paper - 1);
    func_0019A290(arg0, paper);
    sprintf(buf, "%s01_base.i3s", arg0->m_info->m_prefix);
    func_0019397C(arg0, buf, 1, 0);
    sprintf(buf, "%s01_turn_r.i3s", arg0->m_info->m_prefix);
    func_0019397C(arg0, buf, 2, 0);
    sprintf(buf, "%s01_turn_l.i3s", arg0->m_info->m_prefix);
    func_0019397C(arg0, buf, 2, 1);
}

extern "C" void func_00192E94(MnuBase *, float, float);
extern "C" void func_0019381C(MnuBase *);
extern "C" void func_00194148(MnuBase *, int, int);
extern "C" void func_00198CA8(MnuDiary *arg0)
{
    int temp_s0_2;
    int temp_s0_3;
    int temp_s0_4;
    int temp_s1;
    int temp_s3;
    int doubled;
    int var_s2;
    unsigned int temp_s0;
    MnuAnimSlot *temp_v1_2;
    MnuBookPage *temp_v1_3;
    MnuBookPage *temp_v1_4;
    int var_a1;

    var_s2 = 1;
    func_00192E94(arg0, 512.0f, 0.785398080945015f);
    func_0019381C(arg0);
    do {
        func_00194148(arg0, var_s2, 0);
    } while (++var_s2 < 5);
    var_s2 = 0;
    if (arg0->m_animSlotNum >= 1) {
        do {
            arg0->m_animSlots[var_s2].m_len *= 2;
            var_s2 += 1;
        } while (var_s2 < arg0->m_animSlotNum);
    }
    temp_s0 = arg0->m_curPage + 1;
    temp_s0_2 = temp_s0 + (temp_s0 >> 0x1F);
    temp_s0_3 = temp_s0_2 >> 1;
    var_s2 = func_0019A1D0(arg0);
    temp_v1_3 = &arg0->m_slots[var_s2];
    temp_s1 = temp_s0_3 - 1;
    temp_v1_3->m_animIdx = 1;
    temp_v1_3->m_page = temp_s1;
    temp_v1_3->m_flags |= 3;
    temp_v1_3->m_frame = arg0->m_animSlots[1].m_len;
    func_00193FEC(arg0, var_s2, 1);
    doubled = temp_s1 * 2;
    func_00199A08(arg0, temp_s1, doubled + 1, 0);
    func_00199A08(arg0, temp_s1, doubled + 2, 1);
    var_s2 = func_0019A1D0(arg0);
    temp_v1_4 = &arg0->m_slots[var_s2];
    temp_v1_4->m_page = temp_s0_3;
    temp_v1_4->m_animIdx = 0;
    temp_v1_4->m_flags |= 3;
    temp_v1_4->m_frame = arg0->m_animSlots[0].m_len;
    func_00193FEC(arg0, var_s2, 0);
    temp_s3 = temp_s0_3 * 2;
    func_00199A08(arg0, temp_s0_3, temp_s3 + 1, 0);
    func_00199A08(arg0, temp_s0_3, temp_s3 + 2, 1);
    func_00199AB4(arg0, arg0->m_curPage, 0);
    func_00199AB4(arg0, arg0->m_curPage + 1, 1);
    temp_s0_4 = (arg0->m_curPage + 1) / 2;
    func_0019A290(arg0, temp_s0_4 + 1);
    func_0019A290(arg0, temp_s0_4 - 2);
}

extern "C" void func_00198EB4(MnuDiary *arg0)
{
    int temp_v0_2;
    int temp_v0_3;
    int temp_s2;
    int temp_v0;

    temp_s2 = (int)arg0->m_msgs;
    temp_v0 = (int)arg0->m_textBuf;
    *(DiaryRGB *)temp_v0 = *(DiaryRGB *)&D_002F8228;
    func_0018741C(temp_s2);
    temp_v0_2 = func_00134730(arg0->m_scene, 0x200, 0x100, 0, -1);
    arg0->m_msgId = temp_v0_2;
    func_00134A00(arg0->m_scene, (unsigned int) temp_v0_2, 0, 0x20, 0x7FFF);
    func_00134CD0(arg0->m_scene, (unsigned int) arg0->m_msgId, 0, 0, 0x200, 0x100);
    func_00134AB8(arg0->m_scene, (unsigned int) arg0->m_msgId, 0x200, 0x100);
    func_00135494(arg0->m_scene, (unsigned int) arg0->m_msgId, 1);
    func_00135418(arg0->m_scene, (unsigned int) arg0->m_msgId, 0);
    func_001351B0(arg0->m_scene, (unsigned int) arg0->m_msgId, 0);
    func_00135594(arg0->m_scene, (unsigned int) arg0->m_msgId);
    func_0019A3C0(arg0, arg0->m_curPage);
    func_001C5168((int)&D_007812C0, (int) 4, 0xDC, 0x198);
    func_001C51E0((int)&D_007812C0, (int) 4, 0);
    func_001C5094((int)&D_007812C0, (int) 4, 0, 0);
    func_0018741C(temp_s2);
    temp_v0_3 = func_00134730(arg0->m_scene, 0x40, 0x20, 0, -1);
    arg0->m_unk130 = temp_v0_3;
    func_00134A00(arg0->m_scene, (unsigned int) temp_v0_3, 0xF6, 0x19A, 0x7FFF);
    func_00134CD0(arg0->m_scene, (unsigned int) arg0->m_unk130, 0, 0, 0x40, 0x20);
    func_00135494(arg0->m_scene, (unsigned int) arg0->m_unk130, 1);
    func_00135418(arg0->m_scene, (unsigned int) arg0->m_unk130, 0);
    func_001351B0(arg0->m_scene, (unsigned int) arg0->m_unk130, 1);
    func_00135594(arg0->m_scene, (unsigned int) arg0->m_unk130);
    int texture = (int)func_001832E8(0x1AU);
    func_001874F4(temp_s2, arg0->m_unk130, texture, 0);
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8228);

// NON_MATCHING: 44/238 differ, 1 reloc differs (size 0x3B8, game 0x3BC), 33 edits
#ifdef NON_MATCHING

extern int diaryV5Sound asm("D_007B2580");
extern "C" int diaryV5Xii_func_00193A1C(int) asm("func_00193A1C");
extern "C" int diaryV5Xii_func_00198B54(int) asm("func_00198B54");
extern "C" int diaryV5Xii_func_00198CA8(int) asm("func_00198CA8");
extern "C" int diaryV5Xii_func_00198EB4(int) asm("func_00198EB4");
extern "C" int diaryV5Xii_func_00199714(int) asm("func_00199714");
extern "C" int diaryV5Xii_func_001D44E4(int) asm("func_001D44E4");
extern "C" int diaryV5Xiii_func_0019946C(int, int) asm("func_0019946C");
extern "C" int diaryV5Xiiiii_func_00131184(int, int, int, int) asm("func_00131184");
extern "C" int diaryV5Xiiiii_func_001311BC(int, int, int, int) asm("func_001311BC");
inline bool diaryV5Ready(int p) { return func_00131550((MagScene *)p) >= 5; }
inline int diaryV5SlotA(char *p) { return *(int *)(p+0xDC1C); }
inline int diaryV5SlotB(char *p) { return *(int *)(p+0xDC20); }
inline void diaryV5Clear(int *p, int mask) { *p &= ~mask; }
inline void diaryV5Set(int *p, int mask) { *p |= mask; }
extern "C" int MnuDiary__vfunc_05(MnuDiary *arg0, BedPad *arg1)
{
    int temp_a1;
    int temp_a0;
    int temp_v1_2;
    int temp_v1_3;
    int var_s2;
    int var_v0;
    unsigned int temp_v0_3;
    unsigned int temp_v1;
    int temp_v0;
    int temp_v0_2;
    int temp_v0_4;

    var_s2 = 0;
    diaryV5Xii_func_00193A1C((int)arg0);
    diaryV5Xii_func_00199714((int)arg0);
    temp_v1 = (unsigned int)arg0->m_state;
    arg0->m_unk10 = temp_v1;
    switch (temp_v1) {
    case 0:
        if (!(arg0->m_flags & 0x20000) && diaryV5Ready(arg0->m_scene)) {
            arg0->m_flags = (int) (arg0->m_flags | 0x20000);
        }
        temp_v1_2 = arg0->m_flags;
        if (!(temp_v1_2 & 0x10000) && (arg0->m_resUsed == 0)) {
            arg0->m_flags = (int) (temp_v1_2 | 0x10000);
            arg0->vfunc11();
            sprintf(arg0->m_rpkPath, "data/mnurpk/mnupbook/%s.rpk", arg0->m_info->m_prefix);
            arg0->vfunc10();
            diaryV5Xii_func_00198B54((int)arg0);
            arg0->m_flags = (int) (arg0->m_flags | 0x20000);
        }
        var_v0 = 0;
        if ((arg0->m_flags & 0x30000) == 0x30000) {
            arg0->m_state = 1U;
        } else { return 0;
        default:
            break;
        }
        break;
    case 1:
        if (arg0->m_resUsed != 0) return 0;
        if (arg0->m_resUsed == 0) {
            diaryV5Xii_func_00198CA8((int)arg0);
            arg0->m_flags = (int) (arg0->m_flags & 0xFFFCFFFF);
            diaryV5Xiiiii_func_00131184((int) arg0->m_scene, 0xF, 7, 0);
            arg0->m_state = 2U;
            break;
        }
        break;
    case 2:
        if (!(arg0->m_flags & 0x20000) && diaryV5Ready(arg0->m_scene)) {
            arg0->m_flags = (int) (arg0->m_flags | 0x20000);
        }
        temp_v1_3 = arg0->m_flags;
        if (!(temp_v1_3 & 0x10000) && (arg0->m_resUsed == 0)) {
            arg0->m_flags = (int) (temp_v1_3 | 0x10000);
            diaryV5Xii_func_00198EB4((int)arg0);
        }
        temp_a0 = arg0->m_flags;
        var_v0 = 0;
        if ((temp_a0 & 0x30000) == 0x30000) {
            arg0->m_state = 3U;
            arg0->m_flags = (int) (temp_a0 & ~2);
            break;
        }
        break;
    case 3:
        if (diaryV5Xiii_func_0019946C((int)arg0, (int)arg1) == 0) {
            diaryV5Xiiiii_func_001311BC((int) arg0->m_scene, 0xF, 7, 0);
            func_0017F8FC((int)&diaryV5Sound, 2);
            func_001C5094((int)&D_007812C0, (int) 4, 0, 0);
            func_001351B0((int) arg0->m_scene, (unsigned int)arg0->m_unk130, 1);
            arg0->m_state = 4U;
        }
        break;
    case 4:
        if (diaryV5Ready(arg0->m_scene)) {
            arg0->m_state = 5U;
        }
        break;
    case 5:
        M2C_FIELD(diaryV5SlotA((char *)&D_007A4440), int *, 0x44) = func_001D83D0(&D_007812C0, 1, arg0->m_diaryId, 2);
        M2C_FIELD(diaryV5SlotA((char *)&D_007A4440), int *, 0x194) = (int) arg0->m_unk118;
        diaryV5Clear((int *)(diaryV5SlotB((char *)&D_007A4440)+4), 0x04000000);
        if (diaryV5Xii_func_001D44E4((int)&D_007812C0) != 0) {
            diaryV5Set((int *)(diaryV5SlotB((char *)&D_007A4440)+4), 0x02000000);
        }
        temp_v0_3 = func_001D83D0(&D_007812C0, 1, arg0->m_diaryId, 6);
        temp_a1 = ((temp_v0_3 >> 5) * 4) + diaryV5SlotB((char *)&D_007A4440);
        var_s2 = 1;
        (*(int *)(temp_a1)) &= ~(1 << (temp_v0_3 & 0x1F));
        arg0->restoreCamera();
        arg0->vfunc03();
        break;
    }
    return var_s2;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", MnuDiary__vfunc_05);
#endif

inline int diaryPressed(unsigned int bits) { return (bits >> 13) & 1; }
inline void diaryTick(unsigned int *counter) { *counter = (*counter + 1) % 300U; }
extern int D_007B2580;
extern "C" int func_0019946C(MnuDiary *arg0, BedPad *arg1)
{
    int temp_v0;
    int temp_v0_3;
    int temp_v1;
    unsigned int temp_a1;

    if (arg0->m_flags & 0x40000) {
        func_001C5094((int)&D_007812C0, (int) 4, 1, 0);
        func_001351B0(arg0->m_scene, (unsigned int)arg0->m_unk130, 0);
    }
    temp_v0 = arg0->m_unk120;

    if (temp_v0 > 0) {
        temp_v0 -= 1;
        arg0->m_unk120 = temp_v0;
        if (temp_v0 == 0) {
            arg0->m_flags = (int) (arg0->m_flags & 0xFFE7FFFD);
            func_0019A3C0(arg0, arg0->m_curPage);
            if ((arg0->m_curPage + 1) >= arg0->m_unk11C) {
                arg0->m_flags = (int) (arg0->m_flags | 0x40000);
            }
        }
    }
    func_001874AC((int)arg0->m_msgs);
    temp_v1 = arg0->m_flags;
    if (temp_v1 & 2) goto tick;
    {
        if (diaryPressed(arg1->m_trigger) && (temp_v1 & 0x40000)) {
            func_001351B0(arg0->m_scene, (unsigned int)arg0->m_msgId, 1);
            arg0->m_flags = (int) (arg0->m_flags | 2);
            return 0;
        }
        if (arg0->m_unk120 == 0) {
            if ((((arg1->m_press >> 5) & 1 & 0xFFFF) || (arg1->getLeftX() >= 0.75f)) && (func_0019A054(arg0, 1) != 0)) {
                temp_v0_3 = arg0->m_curPage;
                temp_a1 = temp_v0_3 + 3;
                arg0->m_curPage = (int) (temp_v0_3 + 2);
                func_00199B3C(arg0, ((int) (temp_a1 + (temp_a1 >> 0x1F)) >> 1) - 1, 1);
                arg0->m_flags = (int) (arg0->m_flags | 0x100002);
                func_0017F8FC((int)&D_007B2580, 8);
                func_0019A3C0(arg0, -1);
            } else if ((((arg1->m_press >> 7) & 1 & 0xFFFF) || (arg1->getLeftX() <= -0.75f)) && (func_0019A054(arg0, 0) != 0)) {
                func_00199B3C(arg0, ((int) (arg0->m_curPage + 1) / 2) - 1, 0);
                arg0->m_curPage = (int) (arg0->m_curPage - 2);
                arg0->m_flags = (int) (arg0->m_flags | 0x80002);
                func_0017F8FC((int)&D_007B2580, 8);
                func_0019A3C0(arg0, -1);
            }
        }

    }
    if (arg0->m_flags & 2) {
tick:
        arg0->m_unk8B4 = (arg0->m_unk8B4 + 1) % 300U;
    }
    return 1;
}

// NON_MATCHING: 73/189 differ, 63 edits
#ifdef NON_MATCHING
extern "C" void func_00194370(MnuBase *, int);
extern "C" void func_00199714(MnuDiary *self)
{
    MnuBookPage *pg = self->m_slots;
    int n, paper, page, tex, t;
    if (pg != 0) {
    for (n = 4; n >= 0; n--, pg++) {
        bool disabled = !(pg->m_flags & 1);
        if (!disabled) {
            int anim = pg->m_animIdx;
            int frame = pg->m_frame;
            MnuAnimSlot *a = &self->m_animSlots[anim];
            if (frame < a->m_len) {
                pg->m_frame = ++frame;
                t = a->m_len - frame;
                if (t == 0) {
                    if (!(anim & 1)) {
                        func_00199AB4(self, pg->m_page * 2 + 1, 1);
                    } else {
                        func_00199AB4(self, pg->m_page * 2 + 2, 0);
                    }
                } else if (t == 4) {
                    t = func_0019A20C(self, ((anim & 1) ^ 0) != 0 ? pg->m_page - 1 : pg->m_page + 1);
                    if (t != -1) {
                        self->m_slots[t].m_flags &= ~3;
                    }
                } else if (frame == 4) {
                    t = func_0019A20C(self, ((anim & 1) ^ 0) != 0 ? pg->m_page + 1 : pg->m_page - 1);
                    if (t != -1) {
                        self->m_slots[t].m_flags |= 2;
                    }
                }
            }
        }
    }
    n = (self->m_curPage + 1) / 2 - 2;
    while (n >= -1) {
        int prev = n - 1;
        if (func_0019A20C(self, n) == -1) {
            for (n = prev * 2 + 2; n >= 0; n--) {
            t = func_0019A24C(self, n);
            if (t != -1) {
                func_00194370(self, t);
                self->m_texPageMap[t] = -1;
            }
            }
            break;
        }
        n = prev;
    }
    n = (self->m_curPage + 1) / 2 + 1;
    while (n < self->m_paperNum) {
        int next = n + 1;
        if (func_0019A20C(self, n) == -1) {
            for (n = next * 2 + 1; n < self->m_info->m_pageCount; n++) {
            t = func_0019A24C(self, n);
            if (t != -1) {
                func_00194370(self, t);
                self->m_texPageMap[t] = -1;
            }
            }
            break;
        }
        n = next;
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_00199714);
#endif

extern "C" void func_00199A08(MnuDiary *arg0, int arg1, int arg2, int arg3)
{
    int idx1 = func_0019A20C(arg0, arg1);
    int idx2 = func_0019A24C(arg0, arg2);
    UnkHdr_9AB4 **p = (UnkHdr_9AB4 **)func_0022AED8(arg0->m_models[idx1].m_data + 0x10, arg3 != 0);
    (*(UnkItem_9AB4 **)func_0022AAD0(p, 0))->unk1C = arg0->m_texSlots[idx2].m_texId;
    (*p)->unk08++;
}

extern "C" void func_00199AB4(MnuDiary *arg0, int arg1, int arg2)
{
    int idx = func_0019A24C(arg0, arg1);
    UnkHdr_9AB4 **p = (UnkHdr_9AB4 **)func_0022AED8(arg0->m_models[5].m_data + 0x10, arg2 != 0);
    (*(UnkItem_9AB4 **)func_0022AAD0(p, 0))->unk1C = arg0->m_texSlots[idx].m_texId;
    (*p)->unk08++;
}


static inline void diaryLoadPaper(MnuDiary *self, int paper, int page2)
{
    func_00199A08(self, paper, page2 + 1, 0);
    func_00199A08(self, paper, page2 + 2, 1);
}

extern "C" void func_00199B3C(MnuDiary *self, int paper, int forward)
{
    int idx = func_0019A20C(self, paper);
    MnuBookPage *pg = &self->m_slots[idx];
    pg->m_animIdx = (forward != 0);
    pg->m_frame = 0;
    func_00193FEC(self, idx, (forward != 0));
    int cur2 = paper * 2;
    diaryLoadPaper(self, paper, cur2);
    self->m_unk120 = 0xA;
    func_00199AB4(self, (forward != 0) ? (cur2 + 3) : cur2, forward);
    func_0019A290(self, (forward != 0) ? (paper + 2) : (paper - 2));

    idx = func_0019A1D0(self);
    pg = &self->m_slots[idx];
    int anim = forward == 0;
    int next = (forward != 0) ? (paper + 1) : (paper - 1);
    pg->m_page = next;
    pg->m_animIdx = anim;
    pg->m_flags |= 1;
    pg->m_frame = self->m_animSlots[anim].m_len;
    func_00193FEC(self, idx, anim);
    diaryLoadPaper(self, next, next * 2);
}

// NON_MATCHING: 180/207 differ, 10 relocs differ (size 0x33C, game 0x338), 26 edits
#ifdef NON_MATCHING

struct DiaryV6Pair { long long a,b; };
extern "C" int X_func_0021B550(...) asm("func_0021B550");
extern "C" int X_func_00237340(...) asm("func_00237340");
extern "C" int X_func_002378B0(...) asm("func_002378B0");
extern "C" int Xiii_func_00192F68(int, int) asm("func_00192F68");
extern "C" int Xiii_func_001930F8(int, int) asm("func_001930F8");
extern "C" int Xiii_func_00193210(int, int) asm("func_00193210");
extern "C" int Xiiiff_func_00193258(int, float, float, int) asm("func_00193258");
extern "C" int Xiiiiiii_func_0019368C(int, int, int, int, int, int) asm("func_0019368C");
extern int D_002F8270;
extern "C" void MnuDiary__vfunc_06(MnuDiary *arg0, int arg1)
{
    struct { float sp0; float sp4; float sp8; float spC; float sp10; float sp14; float sp18; float sp1C; float sp20; float sp24; float sp28; float sp2C; float sp30; char pad34[12]; DiaryV6Pair vec; int sp50; char pad54[44]; float sp80; float sp84; float sp88; } stack;
    float temp_f0;
    float temp_f0_2;
    int var_s1;
    MnuBookPage *var_s0;

    if ((unsigned int) (arg0->m_unk10 - 2) < 3U) {
        Xiii_func_00192F68((int)arg0, arg1);
        Xiii_func_00193210((int)arg0, 1);
        stack.sp0 = 0.0f;
        stack.sp8 = 512.0f;
        stack.spC = 448.0f;
        stack.sp1C = 0.875f;


        stack.sp18 = stack.sp2C = stack.sp28 = stack.sp24 = stack.sp20 = 1.0f;
        Xiiiff_func_00193258((int)arg0, stack.sp4 = stack.sp30 = stack.sp10 = stack.sp14 = stack.sp0, stack.sp0, (int)&stack);
        Xiii_func_00193210((int)arg0, 0);
        if ((arg0->m_curPage - 1) >= 0) {
            if (arg0->m_flags & 0x80000) {
                var_s1 = (unsigned int) ((unsigned int) (unsigned int)arg0->m_unk8B4 >> 1) % 3U;
            } else {
                var_s1 = 0;
            }
            stack.spC = 16.0f;
            temp_f0 = ((float) var_s1 * 16.0f) + 48.0f;
            stack.sp8 = 28.0f;
            stack.sp18 = 0.21875f;
            stack.sp10 = 0.0f;
            stack.sp14 = temp_f0 * 0.0078125f;
            stack.sp1C = (temp_f0 + 16.0f) * 0.0078125f;
            Xiiiff_func_00193258((int)arg0, 100.0f, 412.0f, (int)&stack);
        }
        if ((arg0->m_curPage + 2) < arg0->m_info->m_pageCount) {
            if (arg0->m_flags & 0x100000) {
                var_s1 = (unsigned int) ((unsigned int) (unsigned int)arg0->m_unk8B4 >> 1) % 3U;
            } else {
                var_s1 = 0;
            }
            stack.sp10 = 0.0f;
            stack.spC = 16.0f;
            temp_f0_2 = ((float) var_s1 * 16.0f) + stack.sp10;
            stack.sp8 = 28.0f;
            stack.sp18 = 0.21875f;
            stack.sp14 = temp_f0_2 * 0.0078125f;
            stack.sp1C = (temp_f0_2 + 16.0f) * 0.0078125f;
            Xiiiff_func_00193258((int)arg0, 384.0f, 412.0f, (int)&stack);
        }
        var_s1 = 0;
        arg0->m_pkt = X_func_0021B550(arg0->m_pkt, 0x47, 0x503FD);
        Xiii_func_001930F8((int)arg0, arg1);
        stack.vec = *(DiaryV6Pair *)&D_002F8270;
        X_func_00237340((int)&stack.sp50);
        X_func_002378B0((int)&stack.sp50, (int)&stack.sp50, (int)&stack.vec);
        stack.sp80 = 21.0f;
        stack.sp84 = 8.0f;
        stack.sp88 = 220.0f;
        Xiiiiiii_func_0019368C((int)arg0, arg1, (int)&stack.sp50, 5, -1, 0);
        var_s0 = arg0->m_slots;
        do {
            if (var_s0->m_flags & 2) {
                Xiiiiiii_func_0019368C((int)arg0, arg1, (int)&stack.sp50, var_s1, var_s0->m_animIdx, var_s0->m_frame);
            }
            var_s1 += 1;
            var_s0++;
        } while (var_s1 < 5);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", MnuDiary__vfunc_06);
#endif

extern "C" void MnuDiary__vfunc_07(MnuDiary *arg0, int arg1)
{
    int arr[16];
    Arg223558_v7 q;
    MnuTexSlot *p1;
    MnuTexSlot *p2;
    int v;

    p1 = arg0->m_texSlots;
    arr[0] = p1[0].m_texId;
    p1[0].m_unk0C = 0;
    p2 = arg0->m_texSlots;
    arr[1] = p2[1].m_texId;
    {
        register int one PS2_REG("$6") = 1;
        p2[1].m_unk0C = one;
    }
    {
        register int two PS2_REG("$6") = 2;
        q.unk08 = two;
    }
    q.unk00 = 0;
    q.unk04 = arr;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    v = func_00223558(arg1, &q);
    arg0->m_unkAC = v;
    func_00223228(arg1, v);
}

// NON_MATCHING: 22/73 differ (size 0x124, game 0x120), 15 edits
#ifdef NON_MATCHING
extern "C" int func_0019A174(MnuDiary *, int);
extern "C" int func_001943D8(MnuBase *, int);
static inline int tail_A054(MnuDiary *arg0, int id)
{
    register int i PS2_REG("$5") = func_0019A24C(arg0, id);
    if (i != -1) {
        if (func_001943D8(arg0, i) != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_0019A054(MnuDiary *arg0, int arg1)
{
    int idx;
    int page;

    if (func_0019A1D0(arg0) == -1) {
        return 0;
    }
    if (arg1 != 0) {
        idx = (arg0->m_curPage + 1) / 2;
        if (idx >= arg0->m_paperNum) {
            return 0;
        }
        if (func_0019A174(arg0, idx) != 0) {
            return 0;
        }
        idx++;
        if (idx >= arg0->m_paperNum) {
            return 1;
        }
        return tail_A054(arg0, idx * 2 + 1);
    } else {
        page = (arg0->m_curPage + 1) / 2;
        idx = page - 1;
        if (idx < 0) {
            return 0;
        }
        if (func_0019A174(arg0, idx) != 0) {
            return 0;
        }
        idx = page - 2;
        if (idx < -1) {
            return 1;
        }
        return tail_A054(arg0, idx * 2 + 2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019A054);
#endif

extern "C" int func_0019A174(MnuDiary *arg0, int paper)
{
    int idx = func_0019A20C(arg0, paper);
    if (idx != -1) {
        MnuBookPage *p = &arg0->m_slots[idx];
        return p->m_frame < arg0->m_animSlots[p->m_animIdx].m_len;
    }
    return 0;
}

extern "C" int func_0019A1D0(MnuDiary *self)
{
    MnuBookPage *p = self->m_slots;
    int i;

    for (i = 0; i < 5; i++) {
        if ((p->m_flags ^ 1) & 1) {
            return i;
        }
        p++;
    }
    return -1;
}

extern "C" int func_0019A20C(MnuDiary *arg0, int arg1)
{
    MnuBookPage *p = arg0->m_slots;
    int i = 0;

    for (;;) {
        if (p->m_flags & 1) {
            if (p->m_page == arg1) {
                return i;
            }
        }
        i += 1;
        if (i < 5) {
            p++;
            continue;
        }
        return -1;
    }
}

extern "C" int func_0019A24C(MnuDiary *arg0, int arg1)
{
    for (int i = 0; i < arg0->m_texSlotNum; i++) {
        if (arg0->m_texPageMap[i] == arg1) {
            return i;
        }
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8270);

extern "C" void func_0019A290(MnuDiary *arg0, int arg1)
{
    char buf[32];
    int page;
    int idx;

    page = arg0->getPageByPaper(arg1);
    if (page >= 0 && page < arg0->m_info->m_pageCount && func_0019A24C(arg0, page) == -1) {
        idx = func_00194404(arg0, 3, 0x12);
        arg0->m_texPageMap[idx] = page;
        sprintf(buf, "dy_page%02d_tcc", page);
        func_0019397C(arg0, buf, 4, idx);
    }
    page++;
    if (page >= 0 && page < arg0->m_info->m_pageCount && func_0019A24C(arg0, page) == -1) {
        idx = func_00194404(arg0, 3, 0x12);
        arg0->m_texPageMap[idx] = page;
        sprintf(buf, "dy_page%02d_tcc", page);
        func_0019397C(arg0, buf, 4, idx);
    }
}

extern "C" void func_0019A3C0(MnuDiary *arg0, int arg1)
{
    memset(arg0->m_textBuf, 0, 0x4C8);
    __builtin_memcpy(arg0->m_textBuf, "#r#L#T#[50#]50#f00#w001#F20", 28);
    if (arg1 >= -1) {
        char *s1 = (char *)func_001832E8(arg0->m_info->m_msgBase + arg1 - 1);
        if (s1 != 0 && strcmp(s1, D_002F8228) != 0) {
            strlen(s1);
            char *dst = arg0->m_textBuf + strlen(arg0->m_textBuf);
            memcpy(dst, s1, strlen(s1));
        }
        char *s2 = (char *)func_001832E8(arg0->m_info->m_msgBase + arg1);
        if (s2 != 0) {
            strlen(s2);
            char *dst = arg0->m_textBuf + strlen(arg0->m_textBuf);
            memcpy(dst, s2, strlen(s2));
        }
    }
    func_001874F4((int)arg0->m_msgs, arg0->m_msgId, (int)arg0->m_textBuf, 0);
}

extern "C" void func_0019A52C(MnuStock *arg0)
{
    MnuMsgWin *temp_a0;
    MnuMsgWin *var_s0;
    int var_s2;

    var_s0 = (MnuMsgWin *)arg0->m_msgs;
    var_s2 = 1;
    do {
        temp_a0 = var_s0;
        ++var_s0;
        new (temp_a0) MnuMsgWin;
        var_s2 -= 1;
    } while (var_s2 != -1);
    new (&arg0->m_rpk) MnuRpk;
    arg0->m_open = 0;
    func_0019AE20(arg0);
    arg0->m_active = 0;
}


Obj_9A598::~Obj_9A598() {
    func_0019A7D8((MnuStock *)this);
    if (m_1540 == 1) {
        func_0019A6B8((MnuStock *)this);
    }
}

extern "C" void func_0019A650(MnuStock *arg0, int arg1)
{
    int var_s2 = 1;

    if (arg0->m_active == 0) {
        arg0->m_cursor[1] = 0;
        arg0->m_cursor[3] = 0;
        func_0018BCC0(&arg0->m_rpk, 0x8A);
        arg0->m_rpk.m_loader.m_texInfo = (DogTexInfo *)arg1;
        func_0019A780(arg0);
        arg0->m_active = var_s2;
        arg0->m_flg2B = var_s2;
    }
}

extern "C" void func_0019A6B8(MnuStock *arg0)
{
    int temp_s0;

    if (arg0->m_active != 0) {
        func_0018C130(&arg0->m_rpk);
        temp_s0 = (int)&D_006E9840;
        temp_s0 += 0x12540;
        func_00135594(temp_s0, (unsigned int)arg0->m_unk1580);
        func_001348B0(temp_s0, (unsigned int)arg0->m_unk1580);
        func_00187464(arg0->m_msgs);
        func_0019A7D8(arg0);
        arg0->m_active = 0;
    }
}

extern "C" int func_0019A730(MnuStock *arg0)
{
    return arg0->m_active;
}


extern "C" void func_0019A738(void) {
}

extern "C" int func_0019A740(MnuStock *arg0, BedPad *arg1)
{
    return func_0019A824(arg0, arg1);
}


extern "C" void func_0019A754(MnuStock *arg0, int arg1)
{
    MnuRpk *rpk = &arg0->m_rpk;
    arg0->m_renderCtx = arg1;
    if (arg1 != 0) {
        rpk->setRenderCtx((void *)arg1);
        func_0018BD94(rpk);
    }
}


extern "C" int func_0019A780(MnuStock *arg0)
{
    if (arg0->m_open == 1) {
        return -1;
    }
    arg0->m_open = 1;
    arg0->m_unk3C = 0;
    arg0->m_unk54 = 3;
    arg0->m_unk40 = 0;
    arg0->m_unk44 = 0;
    arg0->m_equipIdx = -1;
    arg0->m_findIdx = -1;
    func_0018741C((int)arg0->m_msgs);
    return 0;
}

extern "C" int func_0019A7D8(MnuStock *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    func_0019C0E4(arg0, 1);
    arg0->m_open = 0;
    return 0;
}

extern "C" int func_0019A814()
{
    return 0;
}


extern "C" int func_0019A81C()
{
    return 0;
}


INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F82C8);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F82E0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F82F0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8300);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8310);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8320);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8330);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8340);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8350);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8360);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8370);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8380);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8390);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83A0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83B0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83C0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83D0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83E0);

// NON_MATCHING: 114 edits
#ifdef NON_MATCHING
extern int D_002999B0[], D_002999A0[];
extern MnuRpkEntry D_0029C430[];
extern "C" void func_0018F744(SprTexture *, MnuRpkEntry *, const char *);
extern "C" int func_0018FEBC(SprTexture *);
extern "C" void func_0019C16C(MnuStock *);
extern "C" void func_0019AE78(MnuStock *);
extern "C" void func_0019DCBC(MnuStock *self, int spr, int buf, int idx);
extern "C" int func_0019AFB0(MnuStock *, int);
extern "C" void func_00131184(MagScene *, int, int, int);
extern "C" void func_001311BC(MagScene *, int, int, int);
extern "C" void func_00135088(MagScene *, int, int, int, int);
extern "C" void func_0013511C(MagScene *, int, int, int, int);
extern "C" void func_001C5240(GamMan *, int, int);
extern "C" int func_0019CF48(MnuStock *, BedPad *);
extern "C" int func_0019E474(MnuStock *, BedPad *);
extern "C" int func_0019FBC8(MnuStock *, BedPad *);
extern "C" int func_0019CEAC(MnuStock *, BedPad *);
extern "C" int func_0019A824(MnuStock *self, BedPad *pad)
{
    int done = 0;
    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_unk3C) {
    case 0: {
        MagSystem *sys = &D_006E9840;
        MagScene *scene = &sys->m_scene;
        int win = func_00134730((int)scene, 0x200, 0xE0, 0, -1);
        self->m_unk1580 = win;
        func_00135594((int)scene, win);
        sys->func_00118980(self->m_unk1580, 0x90, 0x1A0, 0x8001, 0x200, 0xE0);
        func_001351B0((int)scene, self->m_unk1580, 0);
        func_001874F4((int)self->m_msgs, self->m_unk1580, (int)func_001832E8(0x1B), 0);
        if (D_007812C0.m_cursolInitFlgStock != 0) {
            for (int i = 0; i < 7; i++) {
                self->m_cursor[i] = 0;
            }
            D_007812C0.m_cursolInitFlgStock = 0;
        }
        self->m_unk3C = 1;
        self->m_unk1574 = 0x1E;
        self->m_timer = 0;
        break;
    }
    case 1:
        func_0018F744(&self->m_rpk.m_loader, D_0029C430, "data/mnurpk/mnustock.rpk");
        self->m_unk3C = 2;
        break;
    case 2:
        if (func_0018FEBC(&self->m_rpk.m_loader) != 0) {
            MnuRpk *rpk = &self->m_rpk;
            self->m_unk3C = 3;
            rpk->m_unk8E8 = 1;
            func_0018C2E4(rpk, "fnt16US.bin", 0);
            func_0018C2E4(rpk, "fnt16US.bin", 1);
            func_0019C0E4(self, 0);
            func_0019AE78(self);
            func_0019C16C(self);
        }
        break;
    case 3: {
        self->m_unk3C = 4;
        for (int i = 0; i < 9; i++) {
            func_0019DBC8(self, self->m_unk10C4[i], i);
            func_0019DCBC(self, self->m_unk10C4[i] + 9, i, i);
        }
        MnuRpk *rpk = &self->m_rpk;
        func_0018F1F4(rpk, 0x37, self->m_unk1574, 0xA, 0, -1, D_002999B0, D_002999A0);
        if (func_0019AFB0(self, 0) == 0) {
            func_0018F3E0(rpk, 0x35);
        } else {
            func_0018F1F4(rpk, 0x35, self->m_unk1574, 0xA, 0, -1, D_002999B0, D_002999A0);
        }
        if (func_0019AFB0(self, 1) == 0) {
            func_0018F3E0(rpk, 0x36);
        } else {
            func_0018F1F4(rpk, 0x36, self->m_unk1574, 0xA, 0, -1, D_002999B0, D_002999A0);
        }
        self->m_magSys = MagSystem::m_current_system;
        func_00131184(&self->m_magSys->m_scene, 0xF, 7, 0);
        func_00135088(&D_006E9840.m_scene, self->m_unk1580, 0xF, 0, 0x80);
        func_001C5094((int)&D_007812C0, 5, 1, 0);
        func_001C5094((int)&D_007812C0, 4, 1, 0);
        func_001C5168((int)&D_007812C0, 5, 0x11C, 0x19A);
        func_001C5168((int)&D_007812C0, 4, 0x194, 0x19A);
        func_001C51E0((int)&D_007812C0, 5, 0xF);
        func_001C51E0((int)&D_007812C0, 4, 0xF);
        func_0018F09C(rpk);
        func_0018F060();
        func_0017F8FC((int)&D_007B2580, 5);
        break;
    }
    case 4: {
        int r;
        switch (self->m_unk40) {
        case 0:
            r = func_0019CF48(self, pad);
            break;
        case 1:
            r = func_0019E474(self, pad);
            break;
        case 2:
            r = func_0019FBC8(self, pad);
            break;
        }
        switch (r) {
        case 0:
            break;
        case 1:
            self->m_unk3C = 6;
            break;
        }
        func_0019CEAC(self, pad);
        break;
    }
    case 6:
        func_001311BC(&self->m_magSys->m_scene, 0xF, 7, 0);
        func_0013511C(&D_006E9840.m_scene, self->m_unk1580, 0xF, 0, 0x80);
        func_001C5240(&D_007812C0, 5, 0xF);
        func_001C5240(&D_007812C0, 4, 0xF);
        self->m_unk3C = 7;
        break;
    case 7: {
        bool ok = func_00131550(&self->m_magSys->m_scene) >= 5;
        if (ok == 1) {
            D_007B205C->m_unk54 = 6;
            MagScene *scene = &D_006E9840.m_scene;
            self->m_rpk.m_active = 0;
            func_00135594((int)scene, self->m_unk1580);
            func_001348B0((int)scene, self->m_unk1580);
            func_001C5094((int)&D_007812C0, 5, 0, 0);
            func_001C5094((int)&D_007812C0, 4, 0, 0);
            self->m_unk3C = 8;
            break;
        }
        return done;
    }
    case 8:
    default:
        done = 1;
        D_007B2060->m_flags &= ~0x40000000;
        func_0018F0B4(&self->m_rpk);
        self->m_unk3C = 0;
        self->m_unk44 = 0;
        break;
    }
    return done;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019A824);
#endif

extern "C" int func_0019AE20(MnuStock *self)
{
    int i;
    for (i = 0; i < 7; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max[0] = 7;
    self->m_max[1] = 8;
    self->m_max[2] = 2;
    self->m_flg1B = 1;
    self->m_flg1A = 1;
    self->m_flg2B = 1;
    self->m_flg2A = 1;
    return 0;
}

static inline bool hasFlag_AE78(int mask) {
    return scriptFlags()->m_flags & mask;
}
extern "C" void func_0019AE78(MnuStock *arg0)
{
    bool b1 = hasFlag_AE78(1);
    if (b1 == 1) {
        arg0->m_flg1B = b1;
        arg0->m_flg1A = b1;
    } else {
        arg0->m_flg1B = 0;
        arg0->m_flg1A = 0;
    }
    int f2 = scriptFlags()->m_flags & 2;
    if (f2) {
        bool b2 = f2;
        arg0->m_flg2B = b2;
        arg0->m_flg2A = b2;
    } else {
        arg0->m_flg2B = 0;
        arg0->m_flg2A = 0;
    }
    arg0->m_flg4 = hasFlag_AE78(4);
}

extern "C" int func_0019AF08(int arg0, int arg1)
{
    switch (arg1) {                                 
    case 0xB3B:
        
    case 0xA00:
        return (int)&D_002A26B0;
    default:
        return (int)&D_002A2D80;
    }
}


extern "C" int func_0019AF34(MnuStock *arg0, int arg1)
{
    struct { unsigned short sp0; } stack;
    int temp_v0;

    (void)arg0;
    if ((arg1 == 0xA00) || (arg1 == 0xB3B)) {
        return 0;
    }
    func_001DC48C(gamUnq(), arg1 & 0xFFFF, 0xD, &stack);
    if (stack.sp0 != 0) {
        stack.sp0 += 0xFFFF;
    }
    temp_v0 = (stack.sp0 * 4) + 0x6D;
    return (temp_v0 >= 0x24F) ? 0x6D : temp_v0;
}

// NON_MATCHING: 26/29 differ (size 0x74, game 0x70), 13 edits
#ifdef NON_MATCHING
extern "C" int func_0019AFB0(MnuStock *self, int dir)
{
    register MnuStock *stock PS2_REG("$6") = self;
    register int count PS2_REG("$7") = stock->m_stockCount;

    register bool enough PS2_REG("$3") = count >= 8;
    if (enough) {
        switch (dir) {
        case 0:
            if (stock->m_cursor[1] != stock->m_cursor[3]) {
                return 1;
            }
            break;
        case 1: {
            register int spaces PS2_REG("$4") = 7 - stock->m_cursor[1];
            int start = stock->m_cursor[3];
            register int last PS2_REG("$5") = count - 1;
            if (start + spaces < last) {
                return 1;
            }
            break;
        }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019AFB0);
#endif

// NON_MATCHING: 188/194 differ, 17 relocs differ (size 0x308, game 0x364), 156 edits
#ifdef NON_MATCHING

extern char D_002A4300[] __attribute__((aligned(8)));
extern char D_002A42F0[];
extern char D_002F8470[];
extern int D_002999B0[], D_002999A0[];
struct DiaryB020Text { char text[29]; } __attribute__((packed));
struct DiaryB020Item { int m_unq,m_oid; unsigned short m_uid,m_num; int m_unk0c; };
struct DiaryB020Node { DiaryB020Node *prev,*next; int pad[2]; DiaryB020Item data; };
struct DiaryB020Iter { DiaryB020Node *p; DiaryB020Iter(DiaryB020Node *n=0):p(n) {} DiaryB020Iter(const DiaryB020Iter &o):p(o.p) {} DiaryB020Iter operator++(int) { DiaryB020Iter old(*this); p=p->next; return old; } };
extern "C" char *strcpy(char *,const char *);
inline DiaryB020Node *diaryBFirst(char *base) { return *(DiaryB020Node **)(base+0x1A7F4); }
inline DiaryB020Node *diaryBHead(char *base) { return (DiaryB020Node *)(base+0x1A7F0); }
extern "C" int diaryB020_func_0019E43C(int,int,int) asm("func_0019E43C");
extern "C" int diaryB020_func_0019AFB0(int,int) asm("func_0019AFB0");
extern "C" int diaryB020_func_0018F41C(int,int,int) asm("func_0018F41C");
extern "C" int diaryB020_func_0018F1F4(int,int,int,int,int,int,int,int) asm("func_0018F1F4");
inline void diaryBCopyTitle(char *dst,const char *src) { *(int *)(dst+0x28)=*(const int *)(src+8); *(long long *)(dst+0x20)=*(const long long *)src; }
inline void diaryBCopySeparator(char *dst,const char *src) { *(long long *)dst=*(const long long *)src; *(long long *)(dst+8)=*(const long long *)(src+8); dst[16]=src[16]; }
extern "C" void func_0019B020(MnuStock *self,int arg1) {
    int arg0=(int)self;
    DiaryB020Iter it, end;
    it = DiaryB020Iter(diaryBFirst((char *)&D_007812C0));
    end = DiaryB020Iter(diaryBHead((char *)&D_007812C0));
    int var_t2 = 1;
    static const char title[16] __attribute__((aligned(8))) = "Item Change";
    static const char separator[24] __attribute__((aligned(8))) = "----------------";
    diaryBCopyTitle(D_002A4300, title);
    diaryBCopySeparator(D_002A4300, separator);
    *(DiaryB020Text *)(D_002A4300+0xBA) = *(DiaryB020Text *)D_002F8470;
    M2C_FIELD(D_002A42F0, short *,8)=0xA00;
    M2C_FIELD(D_002A42F0,char **,0)=D_002A4300;
    M2C_FIELD(D_002A42F0,int *,4)=0;
    self->m_stockItems[0]=(GamItem *)D_002A42F0;
    DiaryB020Item **out=(DiaryB020Item **)&self->m_stockItems[1];
    while (it.p != end.p) {
        *out=0;
        if (arg1 != 0) {
            if (arg1 >= 0) {
                if (arg1 < 7 && arg1 == M2C_FIELD(it.p->data.m_unq, unsigned short *,0xB8)) { *out++=&it.p->data; ++var_t2; }
            }
        } else { ++var_t2; *out++=&it.p->data; }
        it++;
    }
    int temp_v1,temp_a2_2,temp_a0,temp_a1,temp_v1_2,var_v0;
    char *temp_s0;
    self->m_listCount = var_t2;
    self->m_stockCount = var_t2;
    if (self->m_cursor[1] >= self->m_max[1]) {
        self->m_cursor[1] = 0;
    }
    temp_v1 = self->m_cursor[1];
    if ((self->m_cursor[3] - temp_v1) < 0) {
        self->m_cursor[3] = temp_v1;
    }
    temp_a2_2 = self->m_cursor[1];
    temp_a0 = self->m_max[1];
    temp_a1 = self->m_stockCount;
    if (temp_a0 >= temp_a1) {
        self->m_cursor[3] = temp_a2_2;
        temp_v1_2 = self->m_stockCount;
        if (self->m_cursor[1] >= temp_v1_2) {
            self->m_cursor[1] = (int) (temp_v1_2 - 1);
            var_v0 = self->m_stockCount - 1;
            goto block_19;
        }
    } else if ((((self->m_cursor[3] - temp_a2_2) + temp_a0) - 1) >= temp_a1) {
        var_v0 = temp_a1 + (temp_a2_2 - temp_a0);
block_19:
        self->m_cursor[3] = var_v0;
    }
    temp_s0 = (char *)&self->m_rpk;
    M2C_FIELD(M2C_FIELD((int)temp_s0, char **, 0x4AC), int *, 0x4974) = (int) (diaryB020_func_0019E43C((int) arg0, self->m_cursor[3], self->m_stockCount) * 0x10);
    
    if (diaryB020_func_0019AFB0(arg0, 0) == 0) {
        if (M2C_FIELD(M2C_FIELD((int)temp_s0, char **, 0x4AC), int *, 0x4674) != 0) {
            diaryB020_func_0018F41C((int)temp_s0, 0x35, 0xA);
        }
    } else if ((M2C_FIELD(M2C_FIELD((int)temp_s0, char **, 0x4AC), int *, 0x4674) ^ 1) != 0) {
        diaryB020_func_0018F1F4((int)temp_s0, 0x35, self->m_unk1574, 0xA, 0, -1, (int)&D_002999B0, (int)&D_002999A0);
    }

    if (diaryB020_func_0019AFB0(arg0, 1) == 0) {
        if (M2C_FIELD(M2C_FIELD((int)temp_s0, char **, 0x4AC), int *, 0x47C8) != 0) {
            diaryB020_func_0018F41C((int)temp_s0, 0x36, 0xA);
        }
    } else if ((M2C_FIELD(M2C_FIELD((int)temp_s0, char **, 0x4AC), int *, 0x47C8) ^ 1) != 0) {
        diaryB020_func_0018F1F4((int)temp_s0, 0x36, self->m_unk1574, 0xA, 0, -1, (int)&D_002999B0, (int)&D_002999A0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019B020);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8470);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8490);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8498);

// NON_MATCHING: 219/285 differ, 21 relocs differ (size 0x474, game 0x470), 124 edits
#ifdef NON_MATCHING

extern "C" void func_0019B384(MnuStock *self, int idx)
{
    GamItemHave *have = D_007812C0.getItemHavePtr();
    GamItem *end = have->m_end;
    GamItem *it;
    int i;
    if (idx >= 0) {
        for (it = have->m_begin, i = 0; it != end; it++, i++) {
            if (i == idx) {
                self->m_haveItems[i] = it;
                break;
            }
        }
    } else if (idx == -1) {
        GamItem **dst = self->m_haveItems;
        for (it = have->m_begin; it != end; it++) {
            *dst++ = it;
        }
    }
    for (it = have->m_begin, i = 0; it != end; it++, i++) {
        GamItem *item;
        MnuRpk *rpk = &self->m_rpk;
        int icon, num;
        char *text;
        item = self->m_haveItems[i];
        icon = i + 0x4D;
        num = i + 0x59;
        if (item->m_uid != 0xA00) {
            func_0018C448(rpk, icon, (MnuSpriteTrack *)func_0019AF08((int)self, item->m_uid));
            rpk->m_sprTbl[icon].m_iconId = func_0019AF34(self, item->m_uid);
            func_0018C4D8(rpk, icon, 0);
            rpk->m_sprTbl[icon].m_vis0C = 1;
            rpk->m_sprTbl[icon].m_vis10 = 1;
            func_0018C448(rpk, num, D_002A2DA8);
            rpk->m_sprTbl[num].m_iconId = i + 0x61;
            func_0018C4D8(rpk, num, 0);
            rpk->m_sprTbl[num].m_vis0C = 1;
            rpk->m_sprTbl[num].m_vis10 = 1;
            rpk->m_sprTbl[num].m_color = &D_002A42A8;
            rpk->m_sprTbl[num].m_rgba[0] = 0x80;
            rpk->m_sprTbl[num].m_rgba[1] = 0x80;
            rpk->m_sprTbl[num].m_rgba[2] = 0x80;
            rpk->m_sprTbl[num].m_rgba[3] = 0x80;
            if (func_001DD00C(gamUnq(), item->m_uid, 0x20000) != 0) {
                sprintf(text = D_002A4500[i], "%2d", item->m_num);
                rpk->m_sprTbl[num].m_unk144 = 0;
                rpk->m_sprTbl[num].m_unk148 = 0;
                rpk->m_sprTbl[num].m_text = text;
                continue;
            }
            if (item->m_uid != 0xA3E && item->m_uid != 0xA43) {
                rpk->m_sprTbl[num].m_vis0C = 0;
                rpk->m_sprTbl[num].m_vis10 = 0;
                sprintf(text = D_002A4500[i], "  ");
                rpk->m_sprTbl[num].m_unk144 = 0;
                rpk->m_sprTbl[num].m_unk148 = 0;
                rpk->m_sprTbl[num].m_text = text;
            } else {
                sprintf(text = D_002A4500[i], "%2d", item->m_num);
                rpk->m_sprTbl[num].m_unk144 = 0;
                rpk->m_sprTbl[num].m_unk148 = 0;
                rpk->m_sprTbl[num].m_text = text;
            }
        } else {
            func_0018C448(rpk, icon, (MnuSpriteTrack *)func_0019AF08((int)self, 0xB3B));
            func_0018C4D8(rpk, icon, 0);
            rpk->m_sprTbl[icon].m_vis0C = 0;
            rpk->m_sprTbl[icon].m_vis10 = 0;
            rpk->m_sprTbl[num].m_vis0C = 0;
            rpk->m_sprTbl[num].m_vis10 = 0;
            sprintf(text = D_002A4500[i], "  ");
            rpk->m_sprTbl[num].m_unk144 = 0;
            rpk->m_sprTbl[num].m_unk148 = 0;
            rpk->m_sprTbl[num].m_text = text;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019B384);
#endif

// NON_MATCHING: 333/334 differ, 21 relocs differ (size 0x538, game 0x578), 467 edits
#ifdef NON_MATCHING
extern MnuFixedVec3 D_002A3150;
extern "C" int func_0019FB88(MnuStock *, int, int);

static inline void setStockSprite(MnuRpkInitEnt *entry, MnuSpriteTrack *tracks)
{
    entry->m_unk08 = 1;
    entry->m_unk0C = 0;
    entry->m_unk10 = 0;
    entry->m_vis10 = 0;
    entry->m_unk20 = 0;
    if (tracks == (MnuSpriteTrack *)&D_002A26B0) {
        entry->m_tracks = tracks;
        entry->m_vis0C = 0;
        entry->m_frame = 0;
    } else {
        entry->m_frame = 1;
        entry->m_tracks = tracks;
        entry->m_vis0C = 1;
    }
}

extern "C" void func_0019B7F4(MnuStock *stock)
{
    MnuRpkInitEnt entries[2];
    MnuRpk *rpk = &stock->m_rpk;

    for (int i = 0; i < 12; ++i) {
        int icon = i + 0x4D;
        int quantity = i + 0x59;
        unsigned short uid = stock->m_haveItems[i]->m_uid;
        MnuSpriteTrack *tracks = (MnuSpriteTrack *)func_0019AF08((int)stock, uid == 0xA00 ? 0xB3B : uid);
        entries[1].m_id = -1;
        entries[0].m_id = icon;
        uid = stock->m_haveItems[i]->m_uid;
        entries[0].m_iconId = func_0019AF34(stock, uid == 0xA00 ? 0xB3B : uid);
        const MnuFixedVec3 *position = &D_002A3208[i];
        entries[0].m_position.x = position->x;
        entries[0].m_position.y = position->y;
        entries[0].m_position.z = position->z;
        setStockSprite(&entries[0], tracks);
        func_0018C190(rpk, entries);

        bool dim = func_0019FB88(stock, stock->m_haveItems[i]->m_uid, 0x1000000) == 1;
        if (dim) {
            rpk->m_sprTbl[icon].m_rgba[0] = 0x80;
            rpk->m_sprTbl[icon].m_rgba[1] = 0x80;
            rpk->m_sprTbl[icon].m_rgba[2] = 0x80;
            rpk->m_sprTbl[icon].m_rgba[3] = 0x28;
        } else {
            rpk->m_sprTbl[icon].m_rgba[0] = 0x80;
            rpk->m_sprTbl[icon].m_rgba[1] = 0x80;
            rpk->m_sprTbl[icon].m_rgba[2] = 0x80;
            rpk->m_sprTbl[icon].m_rgba[3] = 0x80;
        }

        if (stock->m_haveItems[i]->m_uid == 0xA00) {
            tracks = (MnuSpriteTrack *)func_0019AF08((int)stock, 0xB3B);
        } else {
            tracks = D_002A2DA8;
        }
        entries[1].m_id = -1;
        entries[0].m_iconId = i + 0x61;
        entries[0].m_position.x = position->x + 0xA0;
        entries[0].m_position.y = position->y + 0xF0;
        entries[0].m_position.z = position->z;
        entries[0].m_id = quantity;
        setStockSprite(&entries[0], tracks);
        func_0018C190(rpk, entries);

        dim = func_0019FB88(stock, stock->m_haveItems[i]->m_uid, 0x1000000) == 1;
        if (dim) {
            rpk->m_sprTbl[quantity].m_rgba[0] = 0x80;
            rpk->m_sprTbl[quantity].m_rgba[1] = 0x80;
            rpk->m_sprTbl[quantity].m_rgba[2] = 0x80;
            rpk->m_sprTbl[quantity].m_rgba[3] = 0x28;
        } else {
            rpk->m_sprTbl[quantity].m_rgba[0] = 0x80;
            rpk->m_sprTbl[quantity].m_rgba[1] = 0x80;
            rpk->m_sprTbl[quantity].m_rgba[2] = 0x80;
            rpk->m_sprTbl[quantity].m_rgba[3] = 0x80;
        }
        rpk->m_sprTbl[quantity].m_color = &D_002A42A8;
        GamItem *item = stock->m_haveItems[i];
        if (func_001DD00C(gamUnq(), item->m_uid, 0x20000) != 0 ||
            item->m_uid == 0xA3E || item->m_uid == 0xA43) {
            char *text = D_002A4500[i];
            sprintf(text, "%2d", item->m_num);
            rpk->m_sprTbl[quantity].m_unk144 = 0;
            rpk->m_sprTbl[quantity].m_unk148 = 0;
            rpk->m_sprTbl[quantity].m_text = text;
        }
    }

    unsigned short uid = stock->m_stockItems[0]->m_uid;
    MnuSpriteTrack *tracks = (MnuSpriteTrack *)func_0019AF08((int)stock, uid == 0xA00 ? 0xB3B : uid);
    entries[1].m_id = -1;
    entries[0].m_id = 0x22;
    entries[0].m_iconId = func_0019AF34(stock, stock->m_haveItems[0]->m_uid == 0xA00 ? 0xB3B : stock->m_stockItems[0]->m_uid);
    entries[0].m_position.x = D_002A3150.x;
    entries[0].m_position.y = D_002A3150.y;
    entries[0].m_position.z = D_002A3150.z;
    setStockSprite(&entries[0], tracks);
    func_0018C190(rpk, entries);
    rpk->m_sprTbl[0x22].m_rgba[0] = 0x80;
    rpk->m_sprTbl[0x22].m_rgba[1] = 0x80;
    rpk->m_sprTbl[0x22].m_rgba[2] = 0x80;
    rpk->m_sprTbl[0x22].m_rgba[3] = 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019B7F4);
#endif

// NON_MATCHING: 9/81 differ, 12 edits: the constant 4 kept for m_max[page] is
// set after i = 0 in the game, the slot address adds the other way round, and
// the else branch sets up the second call's arguments in another order.
#ifdef NON_MATCHING
extern "C" void func_0019DCBC(MnuStock *, int, int, int);
extern "C" void func_0019BD6C(MnuStock *self)
{
    int page = 1;
    int cursor = self->m_cursor[page];
    int index = 0;
    if (cursor == 0) {
        index = self->m_cursor[3];
    } else if (self->m_stockCount >= self->m_max[page]) {
        int *first = &self->m_cursor[3];
        index = *first - cursor;
        if (index < 0) {
            *first = cursor;
            index = 0;
        }
    }

    register int i PS2_REG("$18") = 0;
    if (self->m_max[page] > 0) {
        register int nextIndex PS2_REG("$20") = index + 1;
        do {
            int nextRow = i + 1;
            register int *slot PS2_REG("$16");
            if (i == 0) {
                slot = &self->m_unk10C4[0];
                index = nextIndex;
                func_0019DBC8(self, *slot, 0);
                func_0019DCBC(self, *slot + 9, 0, 0);
            } else {
                slot = &self->m_unk10C4[i];
                func_0019DBC8(self, *slot, index);
                int oldIndex = index;
                index = nextIndex;
                func_0019DCBC(self, *slot + 9, i, oldIndex);
            }
            i = nextRow;
            nextIndex = index + 1;
        } while (i < self->m_max[page]);
    }

    func_0019B384(self, -2);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019BD6C);
#endif

extern "C" int func_0019BEB0(MnuStock *arg0, int arg1, int arg2) {
    int ret = 0;
    GamItem *p1110 = arg0->m_stockItems[arg2];
    if (p1110->m_uid == 0xA00) {
        GamItem *p1510 = arg0->m_haveItems[arg1];
        if (p1510->m_uid != 0xA00) {
            func_001C9198(&D_007812C0, *p1510);
            ret = 1;
            func_001C8214(&D_007812C0, arg1);
        }
    } else {
        GamItem item = *p1110;
        GamItem *p1510 = arg0->m_haveItems[arg1];
        if (p1510->m_uid != 0xA00) {
            if (p1110->m_uid != p1510->m_uid) {
                func_001C9198(&D_007812C0, *p1510);
                func_001C8214(&D_007812C0, arg1);
            }
        }
        ret = 1;
        func_001C94D8(&D_007812C0, arg0->m_stockItems[arg2]->m_uid, 0);
        func_001C812C(&D_007812C0, arg1, &item);
    }
    func_0019B020(arg0, arg0->m_cursor[0]);
    func_0019B384(arg0, arg0->m_cursor[2]);
    func_0019BD6C(arg0);
    return ret;
}

extern "C" int func_0019C048(MnuStock *self, int uid)
{
    if (uid == 0xA00) {
        return -1;
    }
    for (int i = 0; i < 12; i++) {
        if (uid == self->m_haveItems[i]->m_uid) {
            return i;
        }
    }
    return -1;
}

extern "C" int func_0019C09C()
{
    int offset = offsetof(GamMan, m_itemHave);
    int address = reinterpret_cast<int>(&D_007812C0) + offset;
    register GamItemHave *have PS2_REG("$2") = reinterpret_cast<GamItemHave *>(address);
    register int count PS2_REG("$6") = 0;
    GamItem *end = have->m_end;
    GamItem *it = have->m_begin;
    if (it != end) {
        do {
            if (it->m_uid != 0xA00) {
                count++;
            }
            it++;
        } while (it != end);
    }
    return count;
}

extern "C" void func_0019C0E4(MnuStock *arg0, int arg1)
{
    if (arg1 != 0) {
        return;
    }
    func_0019B384(arg0, -1);
    arg0->m_equipIdx = func_0019C048(arg0, D_007812C0.m_pcEquipItem);
    arg0->m_findIdx = func_0019C048(arg0, D_007812C0.m_findTargetItem);
    return func_0019B020(arg0, 0);
}

// NON_MATCHING: 235/294 differ, 22 relocs differ (size 0x498, game 0x4C4), 147 edits
#ifdef NON_MATCHING
extern char D_0029C508[];
extern MnuRpkInitEnt D_002A3298[];
extern MnuMotionTrack D_002A30C8[];
extern "C" void func_0019B7F4(MnuStock *);
extern "C" void func_0019C16C(MnuStock *self)
{
    MnuRpk *rpk = &self->m_rpk;
    rpk->m_tbl = D_0029C508;
    func_0018C190(rpk, D_002A3298);
    rpk->m_unk4B8 = 0x69;
    rpk->m_unk4BC = 0x89;
    rpk->m_unk4C0 = 0x69;
    func_0019B7F4(self);
    rpk->m_sprTbl[7].m_iconId = 0x12;
    rpk->m_sprTbl[8].m_iconId = 0x13;
    rpk->m_sprTbl[9].m_iconId = 0x14;
    rpk->m_sprTbl[10].m_iconId = 0x15;
    rpk->m_sprTbl[11].m_iconId = 0x16;
    rpk->m_sprTbl[12].m_iconId = 0x17;
    rpk->m_sprTbl[13].m_iconId = 0x18;
    rpk->m_sprTbl[14].m_iconId = 0x19;
    rpk->m_sprTbl[15].m_iconId = 0x1A;
    rpk->m_sprTbl[16].m_iconId = 0x1B;
    rpk->m_sprTbl[17].m_iconId = 0x1C;
    rpk->m_sprTbl[18].m_iconId = 0x1D;
    rpk->m_sprTbl[19].m_iconId = 0x1E;
    rpk->m_sprTbl[20].m_iconId = 0x1F;
    rpk->m_sprTbl[21].m_iconId = 0x20;
    rpk->m_sprTbl[22].m_iconId = 0x21;
    rpk->m_sprTbl[23].m_iconId = 0x22;
    rpk->m_sprTbl[24].m_iconId = 0x23;
    rpk->m_sprTbl[46].m_iconId = 0x2D;
    rpk->m_sprTbl[47].m_iconId = 0x31;
    rpk->m_sprTbl[48].m_iconId = 0x35;
    rpk->m_sprTbl[49].m_iconId = 0x39;
    rpk->m_sprTbl[50].m_iconId = 0x3D;
    rpk->m_sprTbl[51].m_iconId = 0x41;
    rpk->m_sprTbl[52].m_iconId = 0x45;
    self->m_unk10E8 = 0x19;
    self->m_unk10EC[0] = 0x1A;
    self->m_unk10EC[1] = 0x1B;
    self->m_unk10EC[3] = 0x1D;
    self->m_unk10EC[2] = 0x1C;
    self->m_unk10EC[4] = 0x1E;
    self->m_unk10EC[6] = 0x20;
    self->m_unk10C4[3] = 0xA;
    self->m_unk10C4[4] = 0xB;
    self->m_unk10C4[6] = 0xD;
    self->m_unk10C4[7] = 0xE;
    self->m_unk10C4[8] = 0xF;
    self->m_unk10C4[0] = 7;
    self->m_unk10EC[5] = 0x1F;
    self->m_unk10C4[1] = 8;
    self->m_unk10C4[2] = 9;
    self->m_unk10C4[5] = 0xC;
    self->m_unk10EC[7] = 0x21;
    func_0018C630(rpk, 7, D_002A30C8);
    func_0018C630(rpk, 8, D_002A30C8);
    func_0018C630(rpk, 9, D_002A30C8);
    func_0018C630(rpk, 0xA, D_002A30C8);
    func_0018C630(rpk, 0xB, D_002A30C8);
    func_0018C630(rpk, 0xC, D_002A30C8);
    func_0018C630(rpk, 0xD, D_002A30C8);
    func_0018C630(rpk, 0xE, D_002A30C8);
    func_0018C630(rpk, 0xF, D_002A30C8);
    func_0018C630(rpk, 0x19, D_002A30C8);
    func_0018C630(rpk, 0x1A, D_002A30C8);
    func_0018C630(rpk, 0x1B, D_002A30C8);
    func_0018C630(rpk, 0x1C, D_002A30C8);
    func_0018C630(rpk, 0x1D, D_002A30C8);
    func_0018C630(rpk, 0x1E, D_002A30C8);
    func_0018C630(rpk, 0x1F, D_002A30C8);
    func_0018C630(rpk, 0x20, D_002A30C8);
    func_0018C630(rpk, 0x21, D_002A30C8);
    if (self->m_equipIdx != -1) {
        rpk->m_sprTbl[101].m_vis10 = 0;
        func_0018C4D8(rpk, 0x65, 0);
        rpk->m_sprTbl[101].m_vis0C = 1;
        const MnuFixedVec3 *position = &D_002A3208[self->m_equipIdx];
        rpk->m_sprTbl[101].m_basePos[0] = position->x;
        rpk->m_sprTbl[101].m_basePos[1] = position->y;
        rpk->m_sprTbl[101].m_basePos[2] = position->z;
    }
    if (self->m_findIdx != -1) {
        rpk->m_sprTbl[102].m_vis10 = 0;
        func_0018C4D8(rpk, 0x66, 0);
        rpk->m_sprTbl[102].m_vis0C = 1;
        const MnuFixedVec3 *position = &D_002A3208[self->m_findIdx];
        rpk->m_sprTbl[102].m_basePos[0] = position->x;
        rpk->m_sprTbl[102].m_basePos[1] = position->y;
        rpk->m_sprTbl[102].m_basePos[2] = position->z;
    }
    rpk->m_active = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019C16C);
#endif

extern "C" void func_0019C630(MnuStock *self, int direction)
{
    int temp_a1;
    int temp_a1_2;
    int temp_a3;
    int temp_a3_2;
    register int temp_a4 PS2_REG("$8");
    register int temp_a4_2 PS2_REG("$8");
    register int temp_a5 PS2_REG("$9");
    register int temp_a5_2 PS2_REG("$9");
    register int temp_a5_3 PS2_REG("$9");
    register int temp_a5_4 PS2_REG("$9");
    MnuRpk *rpk;
    MnuRpk *shiftRpk;

    switch (direction) {
    case 0:
        rpk = &self->m_rpk;
        rpk->m_sprTbl[self->m_unk10C4[8]].m_basePos[1] = 0x1110;
        func_0018C6C4(rpk, self->m_unk10C4[1], 9);
        func_0018C6C4(rpk, self->m_unk10C4[2], 1);
        func_0018C6C4(rpk, self->m_unk10C4[3], 2);
        func_0018C6C4(rpk, self->m_unk10C4[4], 3);
        func_0018C6C4(rpk, self->m_unk10C4[5], 4);
        func_0018C6C4(rpk, self->m_unk10C4[6], 5);
        func_0018C6C4(rpk, self->m_unk10C4[7], 6);
        func_0018C6C4(rpk, self->m_unk10C4[8], 7);
        rpk->m_sprTbl[self->m_unk10C4[1]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10C4[2]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10C4[3]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10C4[4]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10C4[5]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10C4[6]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10C4[7]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10C4[8]].m_mode = 5;
        temp_a4 = self->m_unk10C4[2];
        temp_a5 = self->m_unk10C4[1];
        self->m_unk10C4[2] = self->m_unk10C4[3];
        self->m_unk10C4[3] = self->m_unk10C4[4];
        self->m_unk10C4[4] = self->m_unk10C4[5];
        self->m_unk10C4[1] = temp_a4;
        temp_a1 = self->m_unk10C4[7];
        self->m_unk10C4[5] = self->m_unk10C4[6];
        temp_a3 = self->m_unk10C4[8];
        self->m_unk10C4[8] = temp_a5;
        self->m_unk10C4[7] = temp_a3;
        self->m_unk10C4[6] = temp_a1;
        rpk->m_sprTbl[self->m_unk10EC[7]].m_basePos[1] = 0x1110;
        func_0018C6C4(rpk, self->m_unk10EC[0], 9);
        func_0018C6C4(rpk, self->m_unk10EC[1], 1);
        func_0018C6C4(rpk, self->m_unk10EC[2], 2);
        func_0018C6C4(rpk, self->m_unk10EC[3], 3);
        func_0018C6C4(rpk, self->m_unk10EC[4], 4);
        func_0018C6C4(rpk, self->m_unk10EC[5], 5);
        func_0018C6C4(rpk, self->m_unk10EC[6], 6);
        func_0018C6C4(rpk, self->m_unk10EC[7], 7);
        rpk->m_sprTbl[self->m_unk10EC[0]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10EC[1]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10EC[2]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10EC[3]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10EC[4]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10EC[5]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10EC[6]].m_mode = 5;
        rpk->m_sprTbl[self->m_unk10EC[7]].m_mode = 5;
        temp_a5_2 = self->m_unk10EC[0];
        self->m_unk10EC[0] = self->m_unk10EC[1];
        self->m_unk10EC[1] = self->m_unk10EC[2];
        self->m_unk10EC[2] = self->m_unk10EC[3];
        self->m_unk10EC[3] = self->m_unk10EC[4];
        self->m_unk10EC[4] = self->m_unk10EC[5];
        self->m_unk10EC[5] = self->m_unk10EC[6];
        self->m_unk10EC[6] = self->m_unk10EC[7];
        self->m_unk10EC[7] = temp_a5_2;
        return;
    case 1:
        shiftRpk = &self->m_rpk;
        shiftRpk->m_sprTbl[self->m_unk10C4[8]].m_basePos[1] = 0x610;
        func_0018C6C4(shiftRpk, self->m_unk10C4[1], 2);
        func_0018C6C4(shiftRpk, self->m_unk10C4[2], 3);
        func_0018C6C4(shiftRpk, self->m_unk10C4[3], 4);
        func_0018C6C4(shiftRpk, self->m_unk10C4[4], 5);
        func_0018C6C4(shiftRpk, self->m_unk10C4[5], 6);
        func_0018C6C4(shiftRpk, self->m_unk10C4[6], 7);
        func_0018C6C4(shiftRpk, self->m_unk10C4[7], 8);
        func_0018C6C4(shiftRpk, self->m_unk10C4[8], 1);
        shiftRpk->m_sprTbl[self->m_unk10C4[1]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10C4[2]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10C4[3]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10C4[4]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10C4[5]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10C4[6]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10C4[7]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10C4[8]].m_mode = 5;
        temp_a4_2 = self->m_unk10C4[7];
        temp_a5_3 = self->m_unk10C4[8];
        self->m_unk10C4[7] = self->m_unk10C4[6];
        self->m_unk10C4[6] = self->m_unk10C4[5];
        self->m_unk10C4[5] = self->m_unk10C4[4];
        self->m_unk10C4[8] = temp_a4_2;
        temp_a1_2 = self->m_unk10C4[2];
        self->m_unk10C4[4] = self->m_unk10C4[3];
        temp_a3_2 = self->m_unk10C4[1];
        self->m_unk10C4[1] = temp_a5_3;
        self->m_unk10C4[2] = temp_a3_2;
        self->m_unk10C4[3] = temp_a1_2;
        shiftRpk->m_sprTbl[self->m_unk10EC[7]].m_basePos[1] = 0x610;
        func_0018C6C4(shiftRpk, self->m_unk10EC[0], 2);
        func_0018C6C4(shiftRpk, self->m_unk10EC[1], 3);
        func_0018C6C4(shiftRpk, self->m_unk10EC[2], 4);
        func_0018C6C4(shiftRpk, self->m_unk10EC[3], 5);
        func_0018C6C4(shiftRpk, self->m_unk10EC[4], 6);
        func_0018C6C4(shiftRpk, self->m_unk10EC[5], 7);
        func_0018C6C4(shiftRpk, self->m_unk10EC[6], 8);
        func_0018C6C4(shiftRpk, self->m_unk10EC[7], 1);
        shiftRpk->m_sprTbl[self->m_unk10EC[0]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10EC[1]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10EC[2]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10EC[3]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10EC[4]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10EC[5]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10EC[6]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_unk10EC[7]].m_mode = 5;
        temp_a5_4 = self->m_unk10EC[7];
        self->m_unk10EC[7] = self->m_unk10EC[6];
        self->m_unk10EC[6] = self->m_unk10EC[5];
        self->m_unk10EC[5] = self->m_unk10EC[4];
        self->m_unk10EC[4] = self->m_unk10EC[3];
        self->m_unk10EC[3] = self->m_unk10EC[2];
        self->m_unk10EC[2] = self->m_unk10EC[1];
        self->m_unk10EC[1] = self->m_unk10EC[0];
        self->m_unk10EC[0] = temp_a5_4;
        break;
    }
}

extern "C" int func_0019CEAC(MnuStock *arg0, BedPad *arg1)
{
    (void)arg1;
    func_0018C068(&arg0->m_rpk);
    func_001874AC((int)arg0->m_msgs);
    bool ok = func_00131550(&arg0->m_magSys->m_scene) >= 5;
    if (ok == 1) {
        int *p = &D_007B2060->m_flags;
        *p |= 0x40000000;
    }
    if (arg0->m_timer < 0x7FFF) {
        arg0->m_timer++;
        if (arg0->m_timer == 0xA) {
            arg0->m_unk1574 = 5;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019CF48);

extern "C" void func_0019DBC8(MnuStock *arg0, int arg1, int arg2)
{
    char *str = 0;
    MnuRpk *spr = &arg0->m_rpk;
    spr->m_sprTbl[arg1].m_color = &D_002A42C0;
    if (arg2 < arg0->m_listCount) {
        if (arg2 == 0) {
            str = (char *)arg0->m_stockItems[0]->m_unq;
        } else {
            func_001DC48C(gamUnq(), arg0->m_stockItems[arg2]->m_uid, 0xC, &str);
        }
        spr->setText(arg1, str);
    }
}

// NON_MATCHING: 118/120 differ, 4 relocs differ (size 0x1E0, game 0x220), 95 edits
#ifdef NON_MATCHING
inline int diaryDiv(int n,int d) { return n/d; }
inline int diaryMod(int n,int d) { return n%d; }
extern char D_006E9408[][4];

extern "C" void func_0019DCBC(MnuStock *self, int spr, int buf, int idx) {
    int temp_hi;
    int temp_hi_2;
    int temp_lo;
    const int hundred = 100;
    const int ten = 10;
    int temp_lo_2;
    unsigned short num;
    char *s;
    MnuRpk *rpk = &self->m_rpk;

    if (idx >= self->m_listCount) {
        s = D_006E9408[buf];
        s[0] = ' ';
        s[1] = ' ';
        s[2] = ' ';
        s[3] = 0;
        rpk->m_sprTbl[spr].m_unk144 = 0;
        rpk->m_sprTbl[spr].m_unk148 = 0;
        rpk->m_sprTbl[spr].m_text = s;
        return;
    }
    if (idx != 0) {
        GamItem *item = self->m_stockItems[idx];
        num = item->m_num;
        num = (func_001DD00C(gamUnq(), item->m_uid, 0x20000) == 0) ? 0 : num;
        num = ((int)num >= 100) ? 99 : num;
        temp_hi = diaryMod(num, hundred);
        temp_lo = diaryDiv(num, hundred);
        s = D_006E9408[buf];
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;
        temp_hi_2 = diaryMod(num, ten);
        temp_lo_2 = diaryDiv(temp_hi, ten);
        s[0] = ' ';
        if (temp_lo_2 == 0) {
            if (temp_lo == 0) {
                D_006E9408[buf][0] = ' ';
                if (temp_hi_2 == 0) {
                    D_006E9408[buf][1] = ' ';
                } else {
                    D_006E9408[buf][1] = temp_hi_2 + '0';
                }
            } else {
                D_006E9408[buf][0] = '0';
            }
        } else {
            s = D_006E9408[buf];
            s[0] = temp_lo_2 + '0';
            s[1] = temp_hi_2 + '0';
        }
        rpk->m_sprTbl[spr].m_unk144 = 0;
        rpk->m_sprTbl[spr].m_unk148 = 0;
        rpk->m_sprTbl[spr].m_text = D_006E9408[buf];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019DCBC);
#endif

extern "C" char *func_0019DEDC(MnuStock *arg0, unsigned short arg1)
{
    char *p = 0;
    void *base = gamUnq();
    (void)arg0;
    if (func_001DD00C(base, arg1, 4) != 0) {
        func_001DC48C(base, arg1, 0xC, &p);
    } else {
        p = D_002A42E0;
    }
    if (p == 0) {
        p = D_002F84B8;
    }
    return p;
}

extern "C" void func_0019DF78(char *dst, char *src)
{
    char *start = dst;
    while (*src != 0 && (unsigned int)(dst - start) < 0x100) {
        char c = *src;
        if (c == '#') {
            *dst++ = *src;
            src++;
            if (*src++ == 'n') {
                *dst++ = '0';
            } else {
                *dst++ = *src;
            }
        } else {
            *dst++ = *src;
            src++;
        }
    }
}

// NON_MATCHING: 181/263 differ, 20 relocs differ (size 0x41C, game 0x42C), 105 edits
#ifdef NON_MATCHING

extern char diaryEBlank[] asm("D_002A42D0");
inline char *diaryEUnq(char *p) { return p+0x22220; }
extern "C" void diaryE_func_0019DF78(char *,char *) asm("func_0019DF78");
extern "C" void diaryE_func_0018EBA4(int,char *,char *,int) asm("func_0018EBA4");
extern "C" char * diaryE_func_0019DEDC(int,int) asm("func_0019DEDC");
extern "C" void diaryE_func_0018EC58(int,char *) asm("func_0018EC58");
extern "C" void diaryE_func_0018C4D8(char *,int,int) asm("func_0018C4D8");
inline char *diaryESub(char *p) { return p+0x7D0; }
inline unsigned short diaryEId(char *p) { return *(unsigned short *)(p+8); }
extern "C" void func_0019E010(char *arg0, char *arg1) {
    short sp0;
    char *sp4;                                        /* compiler-managed */
    char sp10[256];
    char *temp_s0;
    char *temp_v0_2;
    char *temp_v0_3;
    char *temp_v0_4;
    unsigned short temp_v0;
    char *temp_s5;
    char *temp_s6;
    char *temp_s7;
    char *temp_s4;
    int one;

    temp_s4 = diaryESub(arg0);
    ((MnuRpk *)temp_s4)->m_sprTbl[0x3E].m_color = diaryEBlank;
    ((MnuRpk *)temp_s4)->m_sprTbl[0x3F].m_color = diaryEBlank;
    ((MnuRpk *)temp_s4)->m_sprTbl[0x40].m_color = diaryEBlank;
    ((MnuRpk *)temp_s4)->m_sprTbl[0x42].m_color = diaryEBlank;
    if (arg1 != 0) {
        temp_v0 = diaryEId(arg1);
        if (temp_v0 != 0xA00) {
            func_001DC48C(diaryEUnq((char *)&D_007812C0), (int) temp_v0, 0x25, &sp4);
            one = 1;
            memset(sp10, 0, 0x100);
            temp_s5 = arg0 + 0xE38;
            temp_s6 = arg0 + 0xEB8;
            temp_s7 = arg0 + 0xF38;
            func_0019DF78(sp10, sp4);
            diaryE_func_0018EBA4((int) temp_s4, (char *) sp10, arg0 + 0xCB8, 0);
            diaryE_func_0018EBA4((int) temp_s4, (char *) sp10, arg0 + 0xD38, 1);
            diaryE_func_0018EBA4((int) temp_s4, (char *) sp10, arg0 + 0xDB8, 2);
            func_001DC48C(diaryEUnq((char *)&D_007812C0), (int) diaryEId(arg1), 0x10, &sp0);
            if (((MnuStock *)arg0)->m_flg2B == one) {
                if (sp0 != 0xA00) {
                    temp_v0_2 = func_0019DEDC((MnuStock *)arg0, (unsigned short)sp0);
                    sp4 = temp_v0_2;
                    diaryE_func_0018EBA4((int)temp_s4, temp_v0_2, temp_s5, 0);
                } else {
                    diaryE_func_0018EBA4((int)temp_s4, (char *)" ", temp_s5, 0);
                }
                func_001DC48C(diaryEUnq((char *)&D_007812C0), (int) diaryEId(arg1), 17, &sp0);
                if (sp0 != 0xA00) {
                    temp_v0_3 = func_0019DEDC((MnuStock *)arg0, (unsigned short)sp0);
                    sp4 = temp_v0_3;
                    diaryE_func_0018EBA4((int)temp_s4, temp_v0_3, temp_s6, 0);
                } else {
                    diaryE_func_0018EBA4((int)temp_s4, (char *)" ", temp_s6, 0);
                }
                func_001DC48C(diaryEUnq((char *)&D_007812C0), (int) diaryEId(arg1), 18, &sp0);
                temp_s0 = diaryESub(arg0);
                if (sp0 != 0xA00) {
                    temp_v0_4 = func_0019DEDC((MnuStock *)arg0, (unsigned short)sp0);
                    sp4 = temp_v0_4;
                    diaryE_func_0018EBA4((int)temp_s0, temp_v0_4, temp_s7, 0);
                } else {
                    diaryE_func_0018EBA4((int)temp_s0, (char *)" ", temp_s7, 0);
                }
            } else {
                temp_s0 = (char *)" ";
                diaryE_func_0018EBA4((int)temp_s4, temp_s0, temp_s5, 0);
                diaryE_func_0018EBA4((int)temp_s4, temp_s0, temp_s6, 0);
                diaryE_func_0018EBA4((int)temp_s4, temp_s0, temp_s7, 0);
            }
            temp_s0 = diaryESub(arg0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3E].m_unk144 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3E].m_unk148 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3E].m_text = (char *) (arg0 + 0xE38);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3F].m_unk144 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3F].m_unk148 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3F].m_text = (char *) (arg0 + 0xEB8);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x40].m_unk144 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x40].m_unk148 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x40].m_text = (char *) (arg0 + 0xF38);
            func_001DC48C(diaryEUnq((char *)&D_007812C0), (int) diaryEId(arg1), 0xC, &sp4);
            diaryE_func_0018EC58((int) temp_s0, (char *) sp4);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x42].m_unk144 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x42].m_unk148 = 0;
            ((MnuRpk *)temp_s0)->m_sprTbl[0x42].m_text = sp4;
            diaryE_func_0018C4D8(temp_s0, 0x43, 0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x43].m_vis0C = one;
            diaryE_func_0018C4D8(temp_s0, 0x44, 0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x44].m_vis0C = one;
            diaryE_func_0018C4D8(temp_s0, 0x45, 0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x45].m_vis0C = one;
            diaryE_func_0018C4D8(temp_s0, 0x3E, 0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3E].m_vis0C = one;
            diaryE_func_0018C4D8(temp_s0, 0x3F, 0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x3F].m_vis0C = one;
            diaryE_func_0018C4D8(temp_s0, 0x40, 0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x40].m_vis0C = one;
            diaryE_func_0018C4D8(temp_s0, 0x42, 0);
            ((MnuRpk *)temp_s0)->m_sprTbl[0x42].m_vis0C = one;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019E010);
#endif

extern "C" int func_0019E43C(int arg0, int arg1, int arg2)
{
    int temp_a2;
    int var_v1;

    temp_a2 = arg2 - 1;
    var_v1 = 0x69;
    if (temp_a2 > 0) {
        var_v1 = ((int) (arg1 * 0x89) / temp_a2) + 0x69;
    }
    return var_v1;
}


INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019E474);

extern "C" void func_0019FADC(MnuStock *arg0, int arg1)
{
    switch (arg1) {
    case 0:
        ((MnuStockCursor *)&arg0->m_cursor[2])->snapRowStart();
        break;
    case 1:
        ((MnuStockCursor *)&arg0->m_cursor[2])->snapRowEnd();
        break;
    }
}

extern "C" int func_0019FB88(MnuStock *self, int uid, int arg2)
{
    register int ret PS2_REG("$2") = 0;
    (void)self;
    if (uid != 0xA00) {
        ret = func_001DD00C(gamUnq(), (unsigned short)uid, arg2);
    }
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/unk/MnuDiary", func_0019FBC8);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F84A8);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F84B8);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F84C0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F84D0);
