#include "ror.h"
#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "unk/001B64C4.h"
#include "unk/0020ED9C.h"
#include "mag/magsystem.h"
#include "snd/sndman.h"
#include "game/gamflags.h"
#include "game/gamstat.h"
int cmpU16(unsigned short *, unsigned short *);   // unk/001BE2CC.cpp
extern int D_002B8870;
// Translated mechanically from m2c drafts: only what matches byte for byte.

extern "C" void func_0018F0EC(MnuRpk *, int, int, int);
extern "C" int func_001B070C(MnuItemView *, int, int);
struct MnuItem;
extern "C" void func_001AF5E0(MnuItem *) ASM_NOTHROW;
extern "C" void func_0018F41C(MnuRpk *, int, int);
extern "C" int func_0018C4D8(MnuRpk *, int, int);
extern "C" int func_001B64C4(MnuItemView *arg0, const BedPad *arg1) {
    int *choice;
    int temp_a1_2;
    int temp_s2;
    int temp_s2_3;
    int var_s3;
    unsigned short temp_a1;
    unsigned int temp_v1;
    MnuRpk *temp_s0;
    MagScene *scene;
    MagSystem *sys;
    MnuRpk *temp_s0_3;
    MnuRpk *rpk;
    int *indexPtr;

    temp_v1 = arg0->m_subState;
    var_s3 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_choice0 = 1;
        /* fallthrough */
    case 1:
        temp_s0 = &arg0->m_rpk0;
        arg0->m_subState = 6U;
        var_s3 = 2;
        func_0018F0EC(temp_s0, 0x26, 1, -1);
        func_0018F0EC(temp_s0, 0x27, 1, -1);
        func_0018F0EC(temp_s0, 0x28, 1, -1);
        func_0018F0EC(temp_s0, 0x29, 1, -1);
        arg0->m_choice0 = 1;
        break;
    case 6:
        if ((arg1->m_dpadRepeat & 0x10) && ((choice = &arg0->m_choice0, *choice) == 1)) {
            var_s3 = 1;
            func_0017F8FC(&D_007B2580, 1);
            *choice = 0;
        }
        if ((arg1->m_dpadRepeat & 0x40) && ((choice = &arg0->m_choice0, *choice) == 0)) {
            var_s3 |= 2;
            func_0017F8FC(&D_007B2580, 1);
            *choice = 1;
        }
        temp_a1 = arg1->m_trigger;
        if ((temp_a1 >> 14) & 1) {
            switch (arg0->m_choice0) {
            case 0: var_s3 |= 4; break;
            case 1: var_s3 |= 8; break;
            }
        }
        if ((temp_a1 >> 13) & 1) {
            var_s3 |= 8;
            arg0->m_choice0 = 1;
        }
        if (var_s3 & 4) {
            temp_s2 = arg0->m_unk2470;
            arg0->m_unk248C = 1;
            if (temp_s2 == 1) {
                if (arg0->m_unk246C == 0) {
                    sys = &D_006E9840;
                    scene = &sys->m_scene;
                    func_0013511C(scene, arg0->m_texHandle, 0, 0, 0x80);
                    func_001351B0(scene, arg0->m_texHandle, 0);
                    func_00135088(scene, arg0->m_texHandle, 0xF, 0, 0x80);
                    func_001C5094(&D_007812C0, 8, 1, 0);
                    func_001C5094(&D_007812C0, 4, 1, 0);
                    func_001C51E0(&D_007812C0, 8, 0xF);
                    func_001C51E0(&D_007812C0, 4, 0xF);
                    arg0->m_unk246C = temp_s2;
                }
            }
            func_0017F8FC(&D_007B2580, 4);
            arg0->m_subState = 7U;
        }
        if (var_s3 & 8) {
            func_0017F8FC(&D_007B2580, 3);
            goto block_35;
        }
        break;
    case 7:
        arg0->m_subState = 8U;
        break;
    case 8:
        arg0->m_subState = 9U;
        break;
    case 9:
        arg0->m_subState = 0xAU;
        break;
    case 10:
        indexPtr = &arg0->m_curSlot;
        temp_a1_2 = *indexPtr;
        if (arg0->m_slotPtrs[temp_a1_2]->m_item.m_uid != 0xA00) {
            if (func_001B070C(arg0, temp_a1_2, 0x01000000) != 1) {
                GamItemStock item;
                item = *arg0->m_slotPtrs[*indexPtr];
                func_001C9198(&D_007812C0, item);
            }
            func_001C8214(&D_007812C0, *indexPtr);
        }
        func_001AF5E0((MnuItem *)arg0);
block_35:
        arg0->m_subState = 0xCU;
        break;
    case 12:
        temp_s0_3 = &arg0->m_rpk0;
        func_0018F41C(temp_s0_3, 0x26, 6);
        func_0018F41C(temp_s0_3, 0x27, 6);
        func_0018F41C(temp_s0_3, 0x28, 6);
        func_0018F41C(temp_s0_3, 0x29, 6);
        func_0018F41C(temp_s0_3, 0x2A, 6);
        func_0018F41C(temp_s0_3, 0x2B, 6);
        {
            int st = arg0->m_state;
            temp_s2_3 = arg0->m_choice0;
            arg0->m_state = arg0->m_prevState[st];
        }
        if (temp_s2_3 == 1) {
            arg0->m_subState = 6U;
            func_0018C4D8(temp_s0_3, 0x20, 3);
            temp_s0_3->m_sprTbl[0x20].m_vis0C = temp_s2_3;
        }
        break;
    }
    if (var_s3 != 0) {
        if (var_s3 & 1) {
            rpk = &arg0->m_rpk0;
            func_0018F0EC(rpk, 0x2A, 1, -1);
            func_0018F0EC(rpk, 0x2B, 0, -1);
            rpk->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[3] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[3] = 0x28;
        }
        if (var_s3 & 2) {
            rpk = &arg0->m_rpk0;
            func_0018F0EC(rpk, 0x2A, 0, -1);
            func_0018F0EC(rpk, 0x2B, 1, -1);
            rpk->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[3] = 0x28;
            rpk->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[3] = 0x80;
        }
    }
    return 0;
}

extern "C" void func_001BD028(MnuItemView *, int);
extern "C" void func_0018D7EC(MnuRpk *, int, int, int, int *, int *);
extern "C" void func_0018F1F4(MnuRpk *, int, int, int, int, int, int *, int *);
extern int D_002B6D60[];
extern int D_002B6D70[];
extern int D_002B6D90[];
static inline void sprShow(MnuRpk *rpk, int no, int frame)
{
    func_0018C4D8(rpk, no, frame);
    rpk->setSprVis0C(no, 1);
}
static inline void sprSaveColor(MnuRpk *rpk, int no)
{
    *(MnuColor *)rpk->m_sprTbl[no].m_unk48 = *(MnuColor *)rpk->m_sprTbl[no].m_rgba;
}
static inline void sprLoadColor(MnuRpk *rpk, int no)
{
    *(MnuColor *)rpk->m_sprTbl[no].m_rgba = *(MnuColor *)rpk->m_sprTbl[no].m_unk48;
}
static inline void sprSetColor(MnuRpk *rpk, int no, int r, int g, int b, int a)
{
    rpk->m_sprTbl[no].m_rgba[0] = r;
    rpk->m_sprTbl[no].m_rgba[1] = g;
    rpk->m_sprTbl[no].m_rgba[2] = b;
    rpk->m_sprTbl[no].m_rgba[3] = a;
}
static inline void sprSetY(MnuRpk *rpk, int no, int y) { rpk->m_sprTbl[no].m_basePos[1] = y; }
static inline bool sprIsOn(MnuRpk *rpk, int no) { return rpk->m_sprTbl[no].m_vis10 != 0; }
// The colour is kept in the second set, which is then handed to the fade.
static inline int *sprKeepColor(MnuRpk *rpk, int no)
{
    *(MnuColor *)rpk->m_sprTbl[no].m_unk48 = *(MnuColor *)rpk->m_sprTbl[no].m_rgba;
    int *kept = rpk->m_sprTbl[no].m_unk48;
    return kept;
}
static inline void sprFade(MnuRpk *rpk, int no, int mode, int time)
{
    rpk->m_sprTbl[no].m_vis10 = mode;
    rpk->m_sprTbl[no].m_time = time;
}
extern "C" int func_001B69D0(MnuItemView *self, int mode)
{
    switch (mode) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk0;
        func_0018D7EC(rpk, 0xA, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0xA));
        func_0018D7EC(rpk, 0xB, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0xB));
        func_0018D7EC(rpk, 0xC, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0xC));
        func_0018D7EC(rpk, 0xF, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0xF));
        func_0018D7EC(rpk, 0x10, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x10));
        func_0018D7EC(rpk, 0x49, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x49));
        func_0018D7EC(rpk, 0x4A, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x4A));
        func_0018D7EC(rpk, 0x4B, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x4B));
        func_0018D7EC(rpk, 0x4C, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x4C));
        func_0018D7EC(rpk, 0x52, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x52));
        func_0018D7EC(rpk, 0x53, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x53));
        func_0018D7EC(rpk, 0x54, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x54));
        func_0018D7EC(rpk, 0x56, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x56));
        func_0018D7EC(rpk, 0x11, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x11));
        func_0018D7EC(rpk, 0x12, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x12));
        func_0018D7EC(rpk, 0x30, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x30));
        func_0018D7EC(rpk, 0x31, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x31));
        func_0018D7EC(rpk, 0x32, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x32));
        func_0018D7EC(rpk, 0x33, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x33));
        func_0018D7EC(rpk, 0x34, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x34));
        func_0018D7EC(rpk, 0x35, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x35));
        func_0018D7EC(rpk, 0x36, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x36));
        func_0018D7EC(rpk, 0x37, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x37));
        func_0018D7EC(rpk, 0x38, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x38));
        func_0018D7EC(rpk, 0x39, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x39));
        func_0018D7EC(rpk, 0x3A, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3A));
        func_0018D7EC(rpk, 0x3B, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3B));
        func_0018D7EC(rpk, 0x3D, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3D));
        func_0018D7EC(rpk, 0x3E, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3E));
        func_0018D7EC(rpk, 0x3F, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3F));
        func_0018D7EC(rpk, 0x40, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x40));
        func_0018D7EC(rpk, 0x41, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x41));
        func_0018D7EC(rpk, 0x42, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x42));
        func_0018D7EC(rpk, 0x43, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x43));
        func_0018D7EC(rpk, 0x44, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x44));
        func_0018D7EC(rpk, 0x45, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x45));
        func_0018D7EC(rpk, 0x46, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x46));
        func_0018D7EC(rpk, 0x47, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x47));
        func_0018D7EC(rpk, 0x48, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x48));
        func_0018D7EC(rpk, 0x3, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3));
        func_0018D7EC(rpk, 0x4, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x4));
        func_0018D7EC(rpk, 0x5, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x5));
        func_0018D7EC(rpk, 0x6, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x6));
        func_0018D7EC(rpk, 0x7, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x7));
        func_0018D7EC(rpk, 0x8, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x8));
        func_0018D7EC(rpk, 0x9, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x9));
        func_0018D7EC(rpk, 0x63, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x63));
        func_0018D7EC(rpk, 0x64, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x64));
        func_0018D7EC(rpk, 0x65, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x65));
        func_0018D7EC(rpk, 0x3C, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3C));
        func_0018D7EC(rpk, 0x4F, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x4F));
        func_0018D7EC(rpk, 0x50, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x50));
        func_0018D7EC(rpk, 0x51, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x51));
        func_0018D7EC(rpk, 0x13, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x13));
        func_0018D7EC(rpk, 0x14, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x14));
        func_0018D7EC(rpk, 0x15, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x15));
        func_0018D7EC(rpk, 0x16, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x16));
        func_0018D7EC(rpk, 0x17, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x17));
        func_0018D7EC(rpk, 0x18, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x18));
        func_0018D7EC(rpk, 0x19, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x19));
        func_0018D7EC(rpk, 0x1A, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x1A));
        func_0018D7EC(rpk, 0x1B, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x1B));
        func_0018D7EC(rpk, 0x1C, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x1C));
        func_0018D7EC(rpk, 0x1D, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x1D));
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[0]);
            func_0018D7EC(rpk, self->m_optSpr[0], 2, 0xA, D_002B6D70, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[1]);
            func_0018D7EC(rpk, self->m_optSpr[1], 2, 0xA, D_002B6D70, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[2]);
            func_0018D7EC(rpk, self->m_optSpr[2], 2, 0xA, D_002B6D70, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[3]);
            func_0018D7EC(rpk, self->m_optSpr[3], 2, 0xA, D_002B6D70, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[4]);
            func_0018D7EC(rpk, self->m_optSpr[4], 2, 0xA, D_002B6D70, kept);
        }
        if (sprIsOn(rpk, 0x6A)) {
            func_0018D7EC(rpk, 0x6A, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x6A));
            int *kept = sprKeepColor(rpk, 0x6B);
            MnuRpk *view = &self->m_rpk0;
            func_0018D7EC(view, 0x6B, 2, 0xA, D_002B6D70, kept);
            func_0018D7EC(view, 0x6C, 2, 0xA, D_002B6D70, sprKeepColor(view, 0x6C));
            func_0018D7EC(view, 0x6D, 2, 0xA, D_002B6D70, sprKeepColor(view, 0x6D));
            func_0018D7EC(view, 0x6E, 2, 0xA, D_002B6D70, sprKeepColor(view, 0x6E));
            func_0018D7EC(view, 0x6F, 2, 0xA, D_002B6D70, sprKeepColor(view, 0x6F));
            func_0018D7EC(view, 0x70, 2, 0xA, D_002B6D70, sprKeepColor(view, 0x70));
            func_0018D7EC(view, 0x71, 2, 0xA, D_002B6D70, sprKeepColor(view, 0x71));
        }
        self->m_unk2420 = 0;
        break;
    }
    case 1: {
        MnuRpk *rpk = &self->m_rpk0;
        rpk->m_sprTbl[2].m_basePos[1] = 0x320;
        rpk->setSprVis10(0x58, 1);
        sprShow(rpk, 0x58, 1);
        sprSetColor(rpk, 0x58, 0x80, 0x80, 0x80, 0x80);
        rpk->setSprVis10(0x59, 1);
        sprShow(rpk, 0x59, 1);
        sprSetColor(rpk, 0x59, 0x80, 0x80, 0x80, 0x80);
        rpk->setSprVis10(0x5A, 1);
        sprShow(rpk, 0x5A, 1);
        sprSetColor(rpk, 0x5A, 0x80, 0x80, 0x80, 0x80);
        rpk->setSprVis10(0x5B, 1);
        sprShow(rpk, 0x5B, 1);
        sprSetColor(rpk, 0x5B, 0x80, 0x80, 0x80, 0x80);
        func_0018F0EC(rpk, 0x6A, 3, -1);
        func_0018F0EC(rpk, 0x6C, 1, -1);
        func_0018F0EC(rpk, 0x6D, 1, -1);
        func_0018F0EC(rpk, 0x6E, 1, -1);
        rpk->setSprVis10(0x6F, 1);
        rpk->setSprVis10(0x70, 1);
        rpk->setSprVis10(0x71, 1);
        func_0018D7EC(rpk, 0x6F, 1, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x70, 1, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x71, 1, 0xA, D_002B6D70, D_002B6D60);
        func_0018C4D8(rpk, 0x6F, 1);
        func_0018C4D8(rpk, 0x70, 1);
        func_0018C4D8(rpk, 0x71, 1);
        rpk->setSprVis0C(0x6F, 1);
        rpk->setSprVis0C(0x70, 1);
        rpk->setSprVis0C(0x71, 1);
        rpk->setSprVis10(0x60, 1);
        sprSetColor(rpk, 0x60, 0x80, 0x80, 0x80, 0x80);
        sprShow(rpk, 0x60, 1);
        rpk->setSprVis10(0x5C, 1);
        rpk->setSprVis10(0x5D, 1);
        rpk->setSprVis10(0x5E, 1);
        rpk->setSprVis10(0x5F, 1);
        func_0018D7EC(rpk, 0x5C, 1, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x5D, 1, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x5E, 1, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x5F, 1, 0xA, D_002B6D70, D_002B6D60);
        for (int i = 0; i < 12; i++) {
            if (self->m_slotPtrs[i]->m_item.m_uid != 0xA00) {
                func_0018F1F4(&self->m_rpk0, i + 0x30, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
                func_0018F1F4(&self->m_rpk0, i + 0x3D, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            }
        }
        {
            MnuRpk *rpk = &self->m_rpk0;
            if (sprIsOn(rpk, 0x4F)) {
                func_0018F1F4(rpk, 0x4F, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            }
            if (sprIsOn(rpk, 0x50)) {
                func_0018F1F4(rpk, 0x50, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            }
            func_0018F1F4(rpk, 0x51, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            sprLoadColor(rpk, 3);
            sprLoadColor(rpk, 4);
            sprLoadColor(rpk, 5);
            sprLoadColor(rpk, 6);
            sprLoadColor(rpk, 7);
            sprLoadColor(rpk, 8);
            sprLoadColor(rpk, 9);
            func_0018C4D8(rpk, 3, 2);
            func_0018C4D8(rpk, 4, 2);
            func_0018C4D8(rpk, 5, 2);
            func_0018C4D8(rpk, 6, 2);
            func_0018C4D8(rpk, 7, 2);
            func_0018C4D8(rpk, 8, 2);
            func_0018C4D8(rpk, 9, 2);
            sprLoadColor(rpk, 0x63);
            func_0018C4D8(rpk, 0x63, 2);
            sprLoadColor(rpk, 0x64);
            func_0018C4D8(rpk, 0x64, 2);
            sprLoadColor(rpk, 0x65);
            func_0018C4D8(rpk, 0x65, 2);
            func_0018F1F4(rpk, 0x3C, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            func_0018F0EC(rpk, 0x13, 2, -1);
            func_0018F0EC(rpk, 0x14, 2, -1);
            func_0018F0EC(rpk, 0x15, 2, -1);
            func_0018F0EC(rpk, 0x16, 2, -1);
            func_0018F0EC(rpk, 0x17, 2, -1);
            rpk->setSprVis10(0x1F, 2);
            rpk->m_sprTbl[0x1F].m_time = 0x1E;
            func_0018D7EC(rpk, 0x1F, 1, 0xA, sprKeepColor(rpk, 0x1F), D_002B6D90);
            sprSetY(rpk, 0x1F, 0xF30);
            sprSetY(rpk, 0x13, 0xD40);
            sprSetY(rpk, 0x14, 0xDE0);
            sprSetY(rpk, 0x15, 0xE30);
            sprSetY(rpk, 0x16, 0xEE0);
            sprSetY(rpk, 0x17, 0x1080);
        }
        break;
    }
    case 2: {
        MnuRpk *rpk = &self->m_rpk0;
        func_0018D7EC(rpk, 0x58, 2, 0xA, D_002B6D70, D_002B6D60);
        sprFade(rpk, 0x58, 4, 0xA);
        func_0018D7EC(rpk, 0x59, 2, 0xA, D_002B6D70, D_002B6D60);
        sprFade(rpk, 0x59, 4, 0xA);
        func_0018D7EC(rpk, 0x60, 2, 0xA, D_002B6D70, D_002B6D60);
        sprFade(rpk, 0x60, 4, 0xA);
        func_0018D7EC(rpk, 0x5A, 2, 0xA, D_002B6D70, D_002B6D60);
        sprFade(rpk, 0x5A, 4, 0xA);
        func_0018D7EC(rpk, 0x5B, 2, 0xA, D_002B6D70, D_002B6D60);
        sprFade(rpk, 0x5B, 4, 0xA);
        func_0018D7EC(rpk, 0x6A, 2, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x6C, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x6C));
        func_0018D7EC(rpk, 0x6D, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x6D));
        func_0018D7EC(rpk, 0x6E, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x6E));
        func_0018D7EC(rpk, 0x6F, 2, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x70, 2, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x71, 2, 0xA, D_002B6D70, D_002B6D60);
        sprFade(rpk, 0x5C, 4, 0xA);
        sprFade(rpk, 0x5D, 4, 0xA);
        sprFade(rpk, 0x5E, 4, 0xA);
        sprFade(rpk, 0x5F, 4, 0xA);
        func_0018D7EC(rpk, 0x5C, 2, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x5D, 2, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x5E, 2, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x5F, 2, 0xA, D_002B6D70, D_002B6D60);
        func_0018D7EC(rpk, 0x30, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x30));
        func_0018D7EC(rpk, 0x31, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x31));
        func_0018D7EC(rpk, 0x32, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x32));
        func_0018D7EC(rpk, 0x33, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x33));
        func_0018D7EC(rpk, 0x34, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x34));
        func_0018D7EC(rpk, 0x35, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x35));
        func_0018D7EC(rpk, 0x36, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x36));
        func_0018D7EC(rpk, 0x37, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x37));
        func_0018D7EC(rpk, 0x38, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x38));
        func_0018D7EC(rpk, 0x39, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x39));
        func_0018D7EC(rpk, 0x3A, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3A));
        func_0018D7EC(rpk, 0x3B, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3B));
        func_0018D7EC(rpk, 0x3D, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3D));
        func_0018D7EC(rpk, 0x3E, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3E));
        func_0018D7EC(rpk, 0x3F, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3F));
        func_0018D7EC(rpk, 0x40, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x40));
        func_0018D7EC(rpk, 0x41, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x41));
        func_0018D7EC(rpk, 0x42, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x42));
        func_0018D7EC(rpk, 0x43, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x43));
        func_0018D7EC(rpk, 0x44, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x44));
        func_0018D7EC(rpk, 0x45, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x45));
        func_0018D7EC(rpk, 0x46, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x46));
        func_0018D7EC(rpk, 0x47, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x47));
        func_0018D7EC(rpk, 0x48, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x48));
        func_0018D7EC(rpk, 0x3, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3));
        func_0018D7EC(rpk, 0x4, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x4));
        func_0018D7EC(rpk, 0x5, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x5));
        func_0018D7EC(rpk, 0x6, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x6));
        func_0018D7EC(rpk, 0x7, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x7));
        func_0018D7EC(rpk, 0x8, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x8));
        func_0018D7EC(rpk, 0x9, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x9));
        func_0018D7EC(rpk, 0x63, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x63));
        func_0018D7EC(rpk, 0x64, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x64));
        func_0018D7EC(rpk, 0x65, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x65));
        func_0018D7EC(rpk, 0x3C, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x3C));
        func_0018D7EC(rpk, 0x4F, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x4F));
        func_0018D7EC(rpk, 0x50, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x50));
        func_0018D7EC(rpk, 0x51, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x51));
        func_0018D7EC(rpk, 0x13, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x13));
        func_0018D7EC(rpk, 0x14, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x14));
        func_0018D7EC(rpk, 0x15, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x15));
        func_0018D7EC(rpk, 0x16, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x16));
        func_0018D7EC(rpk, 0x17, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x17));
        func_0018D7EC(rpk, 0x1F, 2, 0xA, D_002B6D70, sprKeepColor(rpk, 0x1F));
        break;
    }
    case 3: {
        MnuRpk *rpk = &self->m_rpk0;
        rpk->m_sprTbl[2].m_basePos[1] = 0;
        func_0018D7EC(rpk, 0xA, 1, 0xA, sprKeepColor(rpk, 0xA), D_002B6D90);
        func_0018D7EC(rpk, 0xB, 1, 0xA, sprKeepColor(rpk, 0xB), D_002B6D90);
        func_0018D7EC(rpk, 0xC, 1, 0xA, sprKeepColor(rpk, 0xC), D_002B6D90);
        func_0018D7EC(rpk, 0xF, 1, 0xA, sprKeepColor(rpk, 0xF), D_002B6D90);
        func_0018D7EC(rpk, 0x10, 1, 0xA, sprKeepColor(rpk, 0x10), D_002B6D90);
        func_0018D7EC(rpk, 0x49, 1, 0xA, sprKeepColor(rpk, 0x49), D_002B6D90);
        func_0018D7EC(rpk, 0x4A, 1, 0xA, sprKeepColor(rpk, 0x4A), D_002B6D90);
        func_0018D7EC(rpk, 0x4B, 1, 0xA, sprKeepColor(rpk, 0x4B), D_002B6D90);
        func_0018D7EC(rpk, 0x4C, 1, 0xA, sprKeepColor(rpk, 0x4C), D_002B6D90);
        func_0018D7EC(rpk, 0x52, 1, 0xA, sprKeepColor(rpk, 0x52), D_002B6D90);
        func_0018D7EC(rpk, 0x53, 1, 0xA, sprKeepColor(rpk, 0x53), D_002B6D90);
        func_0018D7EC(rpk, 0x54, 1, 0xA, sprKeepColor(rpk, 0x54), D_002B6D90);
        func_0018D7EC(rpk, 0x56, 1, 0xA, sprKeepColor(rpk, 0x56), D_002B6D90);
        func_0018D7EC(rpk, 0x12, 1, 0xA, sprKeepColor(rpk, 0x12), D_002B6D60);
        func_0018C4D8(rpk, 0x11, 1);
        rpk->m_sprTbl[0x11].m_rgba[0] = 0x80;
        rpk->m_sprTbl[0x11].m_rgba[1] = 0x80;
        rpk->m_sprTbl[0x11].m_rgba[2] = 0x80;
        rpk->m_sprTbl[0x11].m_rgba[3] = 0x80;
        for (int i = 0; i < 12; i++) {
            if (self->m_slotPtrs[i]->m_item.m_uid != 0xA00) {
                func_0018F1F4(&self->m_rpk0, i + 0x30, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
                func_0018F1F4(&self->m_rpk0, i + 0x3D, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            }
        }
        {
            MnuRpk *rpk = &self->m_rpk0;
            if (sprIsOn(rpk, 0x4F)) {
                func_0018F1F4(rpk, 0x4F, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            }
            if (sprIsOn(rpk, 0x50)) {
                func_0018F1F4(rpk, 0x50, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            }
            func_0018F1F4(rpk, 0x51, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            sprLoadColor(rpk, 3);
            sprLoadColor(rpk, 4);
            sprLoadColor(rpk, 5);
            sprLoadColor(rpk, 6);
            sprLoadColor(rpk, 7);
            sprLoadColor(rpk, 8);
            sprLoadColor(rpk, 9);
            func_0018C4D8(rpk, 3, 1);
            func_0018C4D8(rpk, 4, 1);
            func_0018C4D8(rpk, 5, 1);
            func_0018C4D8(rpk, 6, 1);
            func_0018C4D8(rpk, 7, 1);
            func_0018C4D8(rpk, 8, 1);
            func_0018C4D8(rpk, 9, 1);
            func_001BD028(self, self->m_curSlot);
            sprLoadColor(rpk, 0x63);
            func_0018C4D8(rpk, 0x63, 1);
            sprLoadColor(rpk, 0x64);
            func_0018C4D8(rpk, 0x64, 1);
            sprLoadColor(rpk, 0x65);
            func_0018C4D8(rpk, 0x65, 1);
            func_0018F1F4(rpk, 0x3C, 0xA, 0x1E, 0, -1, D_002B6D70, D_002B6D90);
            sprSetY(rpk, 0x1F, 0x1060);
            sprSetY(rpk, 0x13, 0xA00);
            sprSetY(rpk, 0x14, 0xAA0);
            sprSetY(rpk, 0x15, 0xAF0);
            sprSetY(rpk, 0x16, 0xBA0);
            sprSetY(rpk, 0x17, 0xD40);
        }
        break;
    }
    }
}

// NON_MATCHING: 308/317 differ, 55 relocs differ (size 0x4F4, game 0x544), 167 edits
#ifdef NON_MATCHING
extern char boardName[] asm("D_002B8878");
extern char boardPack[] asm("D_002B8598");
extern char boardTable[] asm("D_002B8810");
extern char boardItems[] asm("D_002B8740");
extern "C" int ba3_func_001CF7D0(...) asm("func_001CF7D0");
extern "C" int ba3_func_001AEE8C(...) asm("func_001AEE8C");
extern "C" int ba3_func_0018BCC0(...) asm("func_0018BCC0");
extern "C" int ba3_func_001DC48C(...) asm("func_001DC48C");
extern "C" int ba3_func_001B1B34(...) asm("func_001B1B34");
extern "C" int ba3_strcpy(...) asm("strcpy");
extern "C" int ba3_func_001AD7D4(...) asm("func_001AD7D4");
extern "C" int ba3_strlen(...) asm("strlen");
extern "C" int ba3_func_0018F808(...) asm("func_0018F808");
extern "C" int ba3_func_001CF95C(...) asm("func_001CF95C");
extern "C" int ba3_func_001311BC(...) asm("func_001311BC");
extern "C" int ba3_func_0013511C(...) asm("func_0013511C");
extern "C" int ba3_func_001C5240(...) asm("func_001C5240");
extern "C" int ba3_func_0018FEBC(...) asm("func_0018FEBC");
extern "C" int ba3_func_00131184(...) asm("func_00131184");
extern "C" int ba3_func_0018C190(...) asm("func_0018C190");
extern "C" int ba3_func_001CF854(...) asm("func_001CF854");
extern "C" int ba3_func_0018C068(...) asm("func_0018C068");
extern "C" int ba3_func_00135088(...) asm("func_00135088");
extern "C" int ba3_func_0018C130(...) asm("func_0018C130");
extern "C" int func_001BA3A0(MnuItemView *arg0, const BedPad *arg1) {
    int sp0;
    int sp4;
    int params[8];
    int temp_s0_2;
    int temp_v1_3;
    unsigned short temp_a1;
    unsigned int temp_v1;
    int temp_s1;
    unsigned char *temp_s5;
    int temp_s0;
    int temp_s0_3;
    MnuRpk *temp_s2;
    MnuRpk *temp_s2_2;
    MnuRpk *temp_v1_2;
    MnuRpk *temp_v1_4;

    params[0] = 0x20;
    params[1] = 0x140;
    params[2] = 0x8001;
    params[3] = 0x1C0;
    params[4] = 0x50;
    sp0 = 0;
    params[5] = 0;
    params[6] = 0;
    params[7] = 0;
    ba3_func_001CF7D0((int)&D_007812C0, (int)&params[0]);
    temp_v1 = arg0->m_subState;
    switch (temp_v1) {
    case 0:
        temp_s5 = (unsigned char *)&arg0->m_rpk2.m_loader;
        ba3_func_001AEE8C(arg0);
        ba3_func_0018BCC0(&arg0->m_rpk2, 3);
        temp_v1_2 = &arg0->m_rpk0;
        arg0->m_rpk2.m_loader.m_texInfo = (DogTexInfo *)arg0->m_unk23E0;
        temp_v1_2->m_sprTbl[0x6F].m_vis10 = 4;
        temp_v1_2->m_sprTbl[0x70].m_vis10 = 4;
        temp_v1_2->m_sprTbl[0x71].m_vis10 = 4;
        ba3_func_001DC48C((int)D_007812C0.m_unq, ba3_func_001B1B34(arg0, arg0->m_curSlot) & 0xFFFF, 0x42, (int)&sp0);
        if (sp0 == 0) {
            sp0 = 0x40000;
        }
        ba3_strcpy((int)boardName, ba3_func_001AD7D4(sp0));
        ba3_strcpy(ba3_strlen((int)boardName) + (int)boardName, ".tm2");
        ba3_func_0018F808(temp_s5, (int)boardPack, "data/mnurpk/mnuboard.rpk", 1);
        arg0->m_subState = 1U;
        temp_s0 = (int)&D_006E9840.m_scene;
        ba3_func_001CF95C((int)&D_007812C0);
        ba3_func_001311BC((int) temp_s0, 0xA, 7, 0);
        ba3_func_0013511C((int) temp_s0, arg0->m_texHandle, 0xA, 0, 0x80);
        ba3_func_001C5240((int)&D_007812C0, 8, 10);
        ba3_func_001C5240((int)&D_007812C0, 4, 10);
        break;
    case 1:
        temp_s2 = &arg0->m_rpk2;
        if (ba3_func_0018FEBC(&arg0->m_rpk2.m_loader) != 0) {
            ba3_func_00131184((int) ((int)&D_006E9840.m_scene), 0xA, 7, 0);
            func_001C5094(&D_007812C0, 2, 1, 3);
            func_001C5168(&D_007812C0, 2, 0x100, 0x180);
            func_001C51E0(&D_007812C0, 2, 0xA);
            arg0->m_subState = 2U;
            temp_s2->m_tbl = (void *)boardTable;
            ba3_func_0018C190(temp_s2, (int)boardItems);
            temp_s2->m_active = 1;
            temp_s2->m_sprTbl[0].m_vis10 = 2;
        }
        break;
    case 2:
        arg0->m_subState = 3U;
        temp_s1 = (int)D_007812C0.m_unq;
        ba3_func_00131184((int)&((MagSystem *)arg0->m_unk1B5C)->m_scene, D_007B205C->m_unk164, 7, 0);
        temp_s0_2 = ba3_func_001B1B34(arg0, arg0->m_curSlot) & 0xFFFF;
        ba3_func_001DC48C(temp_s1, temp_s0_2, 0x42, (int)&sp0);
        ba3_func_001DC48C(temp_s1, temp_s0_2, 0x25, (int)&sp4);
        ba3_func_001CF854((int)&D_007812C0, sp4, 0, 0xB4);
        break;
    case 3:
        temp_a1 = arg1->m_trigger;
        if (((temp_a1 >> 0xD) & 1 & 0xFFFF) || ((temp_a1 >> 0xE) & 1 & 0xFFFF)) {
            arg0->m_subState = 0xCU;
            arg0->m_rpk2.m_sprTbl[0].m_vis10 = 4;
            ba3_func_001311BC((int) ((int)&D_006E9840.m_scene), 0xA, 7, 0);
            ba3_func_001C5240((int)&D_007812C0, 2, 10);
            ba3_func_001CF95C((int)&D_007812C0);
            arg0->m_fadeTimer = 0xA;
        }
        ba3_func_0018C068(&arg0->m_rpk2);
        break;
    case 12:
        temp_s2_2 = &arg0->m_rpk2;
        temp_v1_3 = arg0->m_fadeTimer;
        arg0->m_fadeTimer = temp_v1_3 - 1;
        if (temp_v1_3 <= 0) {
            temp_s0_3 = (int)&D_006E9840.m_scene;
            func_001C5094(&D_007812C0, 2, 0, 0);
            ba3_func_00131184((int) temp_s0_3, 0xA, 7, 0);
            ba3_func_00135088((int) temp_s0_3, arg0->m_texHandle, 0xA, 0, 0x80);
            if (!(D_007B2060->m_flags & 0x10000000) || (arg0->m_unk246C == 1)) {
                func_001C5094(&D_007812C0, 8, 1, 0);
                func_001C5094(&D_007812C0, 4, 1, 0);
            }
            func_001C51E0(&D_007812C0, 8, 0xA);
            func_001C51E0(&D_007812C0, 4, 0xA);
            ba3_func_0018C130(temp_s2_2);
            temp_v1_4 = &arg0->m_rpk0;
            temp_v1_4->m_sprTbl[0x6F].m_vis10 = 1;
            temp_v1_4->m_sprTbl[0x70].m_vis10 = 1;
            temp_v1_4->m_sprTbl[0x71].m_vis10 = 1;
            arg0->m_subState = 1U;
            arg0->m_state = arg0->m_prevState[arg0->m_state];
        } else {
            ba3_func_0018C068(temp_s2_2);
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001B64C4", func_001BA3A0);
#endif

extern "C" int func_001B1B34(MnuItemView *, int) ASM_NOTHROW;
extern "C" void func_001BCC08(MnuItemView *, int, int);
extern "C" void func_001BC790(MnuItemView *, int);
extern "C" void func_001C7A4C(GamMan *, unsigned short);
extern MnuFixedVec3 D_002B6E88[];
extern MnuFixedVec3 D_002B6EA0[];
extern int D_002999B0[];
extern int D_002999C0[];
extern int D_00299990[];
static inline void sprSetPos(MnuRpk *rpk, int no, const MnuFixedVec3 &pos)
{
    rpk->m_sprTbl[no].m_basePos[0] = pos.x;
    rpk->m_sprTbl[no].m_basePos[1] = pos.y;
    rpk->m_sprTbl[no].m_basePos[2] = pos.z;
}
static inline void sprSetXy(MnuRpk *rpk, int no, int x, int y)
{
    rpk->m_sprTbl[no].m_basePos[0] = x;
    rpk->m_sprTbl[no].m_basePos[1] = y;
}
static inline void sprSetLayer(MnuRpk *rpk, int no, int layer) { rpk->m_sprTbl[no].m_layer = layer; }
static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline int padRepeat(const BedPad *pad, int mask) { return pad->m_dpadRepeat & mask; }
static inline void sprSetXyz(MnuRpk *rpk, int no, int x, int y, int z)
{
    rpk->m_sprTbl[no].m_basePos[0] = x;
    rpk->m_sprTbl[no].m_basePos[1] = y;
    rpk->m_sprTbl[no].m_basePos[2] = z;
}
// NON_MATCHING: only the 1 of case 1's sprites: the game loads it again, ours
// takes it from menu (the second cse pass follows the jump over case 0; an
// "if" in case 0 that is gone by the end would stop it, as in func_001B1CD4).
#ifdef NON_MATCHING
extern "C" int func_001BA8E4(MnuItemView *self, const BedPad *pad)
{
    int changed = 0;
    int result = 0;
    int list = 0;
    int menu = 1;

    switch ((int)self->m_subState) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk0;
        self->m_cursor[list] = 2;
        sprSetLayer(rpk, 3, 2);
            func_0018C4D8(rpk, 0x3, 1);
            func_0018C4D8(rpk, 0x4, 1);
            func_0018C4D8(rpk, 0x5, 1);
            func_0018C4D8(rpk, 0x6, 1);
            func_0018C4D8(rpk, 0x7, 1);
            func_0018C4D8(rpk, 0x8, 1);
            func_0018C4D8(rpk, 0x9, 1);
        self->m_subState = 1;
    }
        /* fallthrough */
    case 1: {
        MnuRpk *rpk = &self->m_rpk0;
        sprShow(rpk, 0xA, 0);
        sprShow(rpk, 0xB, 0);
        sprSetLayer(rpk, 0x51, 2);
        if (self->m_equipIdx < 0) {
            rpk->setSprVis10(0x49, 0);
        }
        if (self->m_weaponIdx < 0) {
            rpk->setSprVis10(0x4B, 0);
        }
            sprShow(rpk, 0x51, 0);
            sprSetPos(rpk, 0x51, D_002B6EA0[self->m_cursor[menu]]);
            func_0018D7EC(rpk, 0x51, 0x100, 0xA, D_002999C0, D_00299990);
            changed |= 1;
        self->m_subState = 6;
        break;
    }
    case 6:
        break;
    }
    if (padRepeat(pad, 0x10) || padRepeat(pad, 0x40) || padRepeat(pad, 0x80) || padRepeat(pad, 0x20)) {
        func_0017F8FC(&D_007B2580, 1);
        if (self->m_cursor[list] == 2) {
            MnuRpk *rpk = &self->m_rpk0;
            func_0018C4D8(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
    }
    if ((padTriggerU(pad) >> 12) & 1) {
        if (self->m_equipIdx >= 0) {
            func_001C7A4C(&D_007812C0, 0xA00);
            func_0017F8FC(&D_007B2580, 4);
            if (self->m_weaponIdx != -1 && self->m_equipIdx == self->m_weaponIdx) {
                sprShow(&self->m_rpk0, 0x50, 0);
            }
            MnuRpk *rpk = &self->m_rpk0;
            sprShow(rpk, 0xA, 0);
            func_0018F41C(rpk, 0x49, 6);
            sprSetLayer(rpk, 0x4F, 2);
            rpk->setSprVis10(0x4F, 0);
            sprShow(rpk, 0x4F, 1);
            sprSetXyz(rpk, 0x4F, D_002B6E88[self->m_equipIdx + 2].x, D_002B6E88[self->m_equipIdx + 2].y, D_002B6E88[self->m_equipIdx + 2].z);
            self->m_equipIdx = -1;
        } else if (func_001B1B34(self, self->m_cursor[menu]) != 0xA00) {
            func_0017F8FC(&D_007B2580, 3);
        }
    }
    if (pad->m_dpadRepeat & 0x10) {
        changed |= 3;
        if (self->m_cursor[menu] >= 4) {
            self->m_cursor[menu] -= 4;
        } else {
            self->m_cursor[menu] += 8;
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        changed |= 3;
        if (self->m_cursor[menu] < 8) {
            self->m_cursor[menu] += 4;
        } else {
            self->m_cursor[menu] -= 8;
        }
    }
    if (pad->m_dpadRepeat & 0x80) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 0) {
            self->m_cursor[menu] += 3;
        } else {
            self->m_cursor[menu] -= 1;
        }
    }
    if (pad->m_dpadRepeat & 0x20) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 3) {
            self->m_cursor[menu] -= 3;
        } else {
            self->m_cursor[menu] += 1;
        }
    }
    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        if (func_001B1B34(self, self->m_cursor[menu]) != 0xA00) {
            MnuRpk *rpk = &self->m_rpk0;
            func_0018C4D8(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            self->m_state = 4;
            self->m_prevState[4] = 9;
            self->m_subState = 0;
            func_0017F8FC(&D_007B2580, 4);
            func_0018D7EC(rpk, 0x51, 3, 0xA, D_002999C0, D_00299990);
        }
    }
    if (((padTriggerU(pad) >> 13) & 1) || ((padTriggerU(pad) >> 3) & 1)) {
        if (self->m_unk248C == 1) {
            func_0017F8FC(&D_007B2580, 4);
            result = 1;
        } else {
            func_0017F8FC(&D_007B2580, 3);
        }
    }
    if (changed != 0) {
        if (changed & 1) {
            MnuRpk *rpk = &self->m_rpk0;
            sprShow(rpk, 0xA, 0);
            sprShow(rpk, 0xB, 0);
            func_001BCC08(self, self->m_cursor[menu], 0);
            func_001BD028(self, self->m_cursor[menu]);
            func_001BC790(self, self->m_cursor[menu]);
            sprShow(rpk, 0x49, 0);
            sprShow(rpk, 0x4B, 0);
            func_0018C4D8(rpk, self->m_cursor[menu] + 0x30, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
        if (changed & 2) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetLayer(rpk, 0x51, 2);
            func_0018C4D8(rpk, 0x51, 1);
            rpk->setSprVis0C(0x51, 1);
            const MnuFixedVec3 &pos = D_002B6E88[self->m_cursor[list] + self->m_cursor[menu]];
            sprSetPos(rpk, 0x51, pos);
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001B64C4", func_001BA8E4);
#endif

#include "sdk/string.h"
#include "msg/msgman.h"
#include "sdk/stdio.h"
extern "C" int func_001D83D0(GamMan *, int, int, int);
extern "C" void func_001BAFF4(MnuItemView *self)
{
    int i;
    int n = 0;

    self->m_selItems[0] = -1;
    self->m_selLines[0] = 0;
    for (i = 0; func_001D83D0(&D_007812C0, 0x63, i, 0) != -1; i++) {
        unsigned int bit = func_001D83D0(&D_007812C0, 0x63, i, 3);
        if (bit != (unsigned int)-1) {
            // m_words[bit >> 5], written as pointer + index: the indexed form
            // swaps the operands of the add.
            int mask = *(D_007B2060->m_words + (bit >> 5)) & (1 << (bit & 0x1F));
            int ok = mask != 0;
            int cond = (i != 0) ? ok : 1;
            if (cond) {
                self->m_selItems[n++] = i;
                self->m_selItems[n] = -1;
                char *lines = (char *)self->m_selLines;
                const char *s = func_001832E8(func_001D83D0(&D_007812C0, 0x63, i, 5));
                strcpy(lines + strlen(lines), s);
            }
        }
    }
}
#line 427

extern "C" void func_0018F4A0(MnuRpk *, int, int, int *, int *);
extern "C" int func_001A06D4(MnuSub104 *, int);
extern "C" int func_001A06E8(MnuSub104 *);
extern "C" int func_001A074C(MnuSub104 *);
extern "C" int func_001A0BA0(MnuSub104 *);
extern "C" void func_001A0BB8(MnuSub104 *);
extern "C" void func_001BAFF4(MnuItemView *);
extern int D_00299950[];
extern int D_00299970[];
extern ScrMan D_007A4440;
extern "C" int func_001BB12C(MnuItemView *self, int pad)
{
    int result = 0;

    switch ((int)self->m_subState) {
    case 0: {
        self->m_subState = 1;
        self->m_selRes = -1;
        MnuSub104 *sel = &self->m_select;
        func_001A06E8(sel);
        func_001BAFF4(self);
        int buttons = 0;
        for (int i = 0;; i++) {
            const MnuItemViewBase2 &items = *self;
            if (items.m_selItems[i] == -1) {
                break;
            }
            buttons |= 1 << i;
        }
        sel->m_unk54 = 0x82;
        sel->m_unk58 = 0x64;
        sel->m_unk5C = 0x7FF8;
        MnuRpk *rpk = &self->m_rpk0;
        func_001A09B8(sel, (const char *)self->m_selLines, buttons | 0x40000);
        rpk->m_sprTbl[0x73].m_rgba[0] = 0;
        rpk->m_sprTbl[0x73].m_rgba[1] = 0;
        rpk->m_sprTbl[0x73].m_rgba[2] = 0;
        rpk->m_sprTbl[0x73].m_rgba[3] = 0;
        func_0018F1F4(rpk, 0x73, 1, 0xA, 0, -1, D_00299950, D_00299970);
        func_0018F1F4(rpk, 0x74, 1, 0xA, 0, -1, D_002B6D70, D_002B6D90);
        func_0018F1F4(rpk, 0x75, 1, 0xA, 1, -1, D_002B6D70, D_002B6D90);
        func_0018F1F4(rpk, 0x76, 1, 0xA, 2, -1, D_002B6D70, D_002B6D90);
        func_0018F1F4(rpk, 0x77, 1, 0xA, 3, -1, D_002B6D70, D_002B6D90);
        rpk->setSprVis0C(0x10, 2);
        rpk->setSprVis0C(0x0F, 2);
        rpk->setSprVis0C(0x52, 2);
        break;
    }
    case 1:
        self->m_subState = 6;
        break;
    case 6: {
        MnuSub104 *sel = &self->m_select;
        func_001A06D4(sel, pad);
        int res = func_001A0BA0(sel);
        self->m_selRes = res;
        if (res >= 0) {
            func_0017F8FC(&D_007B2580, 4);
            self->m_subState = 0xC;
        } else if (res == -3) {
            func_0017F8FC(&D_007B2580, 2);
            self->m_subState = 0xC;
        }
        break;
    }
    case 12: {
        const MnuItemViewBase2 &view = *self;
        int res = self->m_selRes;
        if (res >= 0) {
            ((GamSysWork *)D_007A4440.m_varBufA)->m_unk44 = func_001D83D0(&D_007812C0, 0x63, view.m_selItems[res], 2);
            ((GamSysWork *)D_007A4440.m_varBufA)->m_unk54 = 3;
            ((GamSysWork *)D_007A4440.m_varBufA)->m_unk58 = 1;
            result = 1;
        } else {
            int prev = self->m_prevState[self->m_state];
            self->m_subState = 1;
            self->m_state = prev;
        }
        MnuSub104 *sel = &self->m_select;
        MnuRpk *rpk = &self->m_rpk0;
        func_001A0BB8(sel);
        func_001A06D4(sel, pad);
        func_001A074C(sel);
        func_0018F4A0(rpk, 0x73, 6, D_00299950, D_00299970);
        func_0018F41C(rpk, 0x74, 6);
        func_0018F41C(rpk, 0x75, 6);
        func_0018F41C(rpk, 0x76, 6);
        func_0018F41C(rpk, 0x77, 6);
        rpk->setSprVis0C(0x10, 1);
        rpk->setSprVis0C(0x0F, 1);
        rpk->setSprVis0C(0x52, 1);
        break;
    }
    }
    return result;
}

// NON_MATCHING: only the 1 of case 1's sprites: the game loads it again, ours
// takes it from menu (the second cse pass follows the jump over case 0; an
// "if" in case 0 that is gone by the end would stop it, as in func_001B1CD4).
#ifdef NON_MATCHING
extern "C" int func_001BB4F0(MnuItemView *self, const BedPad *pad)
{
    int changed = 0;
    int result = 0;
    int list = 0;
    int menu = 1;

    switch ((int)self->m_subState) {
    case 0: {
        self->m_giftWin = func_00134730(&((MagSystem *)self->m_unk1B5C)->m_scene, 0x200, 0x100, 0, -1);
        func_00135594(&((MagSystem *)self->m_unk1B5C)->m_scene, self->m_giftWin);
        MnuRpk *rpk = &self->m_rpk0;
        ((MagSystem *)self->m_unk1B5C)->func_00118980(self->m_giftWin, 0xA0, 0x82, 0x32767, 0x200, 0x100);
        func_001351B0(&((MagSystem *)self->m_unk1B5C)->m_scene, self->m_giftWin, 0);
        ((MagSystem *)self->m_unk1B5C)->func_001189BC(self->m_giftWin, 0, 0, (int)"Choose a gift to offer.", 0);
        func_00135088(&((MagSystem *)self->m_unk1B5C)->m_scene, self->m_giftWin, 0xA, 0, 0x80);
        self->m_cursor[list] = 2;
        self->m_cursor[menu] = 0;
        sprSetLayer(rpk, 3, 2);
            func_0018C4D8(rpk, 0x3, 1);
            func_0018C4D8(rpk, 0x4, 1);
            func_0018C4D8(rpk, 0x5, 1);
            func_0018C4D8(rpk, 0x6, 1);
            func_0018C4D8(rpk, 0x7, 1);
            func_0018C4D8(rpk, 0x8, 1);
            func_0018C4D8(rpk, 0x9, 1);
        self->m_subState = 1;
        rpk->m_sprTbl[0x4D].m_iconId = 0x5C;
        func_0018F1F4(rpk, 0x74, 1, 0xA, 0, -1, D_002B6D70, D_002B6D90);
        func_0018F1F4(rpk, 0x77, 1, 0xA, 3, -1, D_002B6D70, D_002B6D90);
        sprSetXy(rpk, 0x74, 0x870, 0x640);
        sprSetXy(rpk, 0x77, 0x1690, 0xA40);
    }
        /* fallthrough */
    case 1: {
        MnuRpk *rpk = &self->m_rpk0;
        sprShow(rpk, 0xA, 0);
        sprShow(rpk, 0xB, 0);
        sprSetLayer(rpk, 0x51, 2);
        if (self->m_equipIdx < 0) {
            rpk->setSprVis10(0x49, 0);
        }
        if (self->m_weaponIdx < 0) {
            rpk->setSprVis10(0x4B, 0);
        }
            sprShow(rpk, 0x51, 0);
            sprSetPos(rpk, 0x51, D_002B6EA0[self->m_cursor[menu]]);
            func_0018D7EC(rpk, 0x51, 0x100, 0xA, D_002999C0, D_00299990);
            changed |= 1;
        self->m_subState = 6;
        rpk->setSprVis10(0xA, 0);
        rpk->setSprVis10(0xB, 0);
        rpk->setSprVis10(0xC, 0);
        rpk->setSprVis10(0xD, 0);
        rpk->setSprVis10(0xE, 0);
        rpk->setSprVis10(0xF, 0);
        rpk->setSprVis10(0x10, 0);
        rpk->setSprVis10(0x49, 0);
        rpk->setSprVis10(0x4A, 0);
        rpk->setSprVis10(0x4B, 0);
        rpk->setSprVis10(0x4C, 0);
        rpk->setSprVis10(0x52, 0);
        rpk->setSprVis10(0x53, 0);
        rpk->setSprVis10(0x54, 0);
        rpk->setSprVis10(0x55, 0);
        rpk->setSprVis10(0x56, 0);
        rpk->setSprVis10(0x57, 0);
        rpk->setSprVis10(0x4F, 0);
        rpk->setSprVis10(0x50, 0);
        rpk->setSprVis10(0x3C, 0);
        rpk->setSprVis10(0x63, 0);
        break;
    }
    case 6:
        break;
    }
    if (padRepeat(pad, 0x10) || padRepeat(pad, 0x40) || padRepeat(pad, 0x80) || padRepeat(pad, 0x20)) {
        func_0017F8FC(&D_007B2580, 1);
        if (self->m_cursor[list] == 2) {
            MnuRpk *rpk = &self->m_rpk0;
            func_0018C4D8(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
    }
    if (pad->m_dpadRepeat & 0x10) {
        changed |= 3;
        if (self->m_cursor[menu] >= 4) {
            self->m_cursor[menu] -= 4;
        } else {
            self->m_cursor[menu] += 8;
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        changed |= 3;
        if (self->m_cursor[menu] < 8) {
            self->m_cursor[menu] += 4;
        } else {
            self->m_cursor[menu] -= 8;
        }
    }
    if (pad->m_dpadRepeat & 0x80) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 0) {
            self->m_cursor[menu] += 3;
        } else {
            self->m_cursor[menu] -= 1;
        }
    }
    if (pad->m_dpadRepeat & 0x20) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 3) {
            self->m_cursor[menu] -= 3;
        } else {
            self->m_cursor[menu] += 1;
        }
    }
    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        if (func_001B1B34(self, self->m_cursor[menu]) != 0xA00) {
            MnuRpk *rpk = &self->m_rpk0;
            func_0018C4D8(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            self->m_state = 0xD;
            self->m_prevState[0xD] = 0xB;
            self->m_subState = 0;
            func_0017F8FC(&D_007B2580, 4);
            func_0018D7EC(rpk, 0x51, 4, 0xA, D_002999C0, D_00299990);
        }
    }
    if (((padTriggerU(pad) >> 13) & 1) || ((padTriggerU(pad) >> 3) & 1)) {
        func_0017F8FC(&D_007B2580, 4);
        result = 1;
        func_0013511C(&((MagSystem *)self->m_unk1B5C)->m_scene, self->m_giftWin, 0xA, 0, 0x80);
        ((GamSysWork *)D_007A4440.m_varBufA)->m_unk54 = 1;
        ((GamSysWork *)D_007A4440.m_varBufA)->m_unk44 = 0xA00;
    }
    if (changed != 0) {
        if (changed & 1) {
            MnuRpk *rpk = &self->m_rpk0;
            sprShow(rpk, 0xA, 0);
            sprShow(rpk, 0xB, 0);
            func_001BCC08(self, self->m_cursor[menu], 0);
            func_001BD028(self, self->m_cursor[menu]);
            func_001BC790(self, self->m_cursor[menu]);
            sprShow(rpk, 0x49, 0);
            sprShow(rpk, 0x4B, 0);
            func_0018C4D8(rpk, self->m_cursor[menu] + 0x30, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
        if (changed & 2) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetLayer(rpk, 0x51, 2);
            func_0018C4D8(rpk, 0x51, 1);
            rpk->setSprVis0C(0x51, 1);
            const MnuFixedVec3 &pos = D_002B6E88[self->m_cursor[list] + self->m_cursor[menu]];
            sprSetPos(rpk, 0x51, pos);
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001B64C4", func_001BB4F0);
#endif

extern "C" int func_001BBCFC(MnuItemView *self, const BedPad *pad)
{
    int changed = 0;

    switch (self->m_subState) {
    case 0:
    case 1: {
        self->m_unk24 = 4;
        self->m_subState = 6;
        if (func_001B1B34(self, self->m_curSlot) == 0xA00) {
            self->m_subState = 0xC;
            break;
        }
        self->m_optSpr[0] = 0x21;
        self->m_optSpr[1] = 0x1E;
        self->m_optSpr[2] = 0x22;
        self->m_optSpr[3] = 0x1F;
        self->m_optSpr[4] = 0x25;
        self->m_optSpr[5] = -1;
        MnuRpk *rpk = &self->m_rpk0;
        func_0018F0EC(rpk, 0x13, 1, -1);
        func_0018F0EC(rpk, 0x14, 1, -1);
        func_0018F0EC(rpk, 0x15, 1, -1);
        func_0018F0EC(rpk, 0x16, 1, -1);
        func_0018F0EC(rpk, 0x17, 1, -1);
        func_0018F0EC(rpk, 0x18, 1, -1);
        func_0018F0EC(rpk, 0x19, 1, -1);
        func_0018F0EC(rpk, 0x1A, 1, -1);
        func_0018F0EC(rpk, 0x1B, 1, -1);
        func_0018F0EC(rpk, 0x1C, 1, -1);
        func_0018F0EC(rpk, 0x1D, 1, -1);
        func_0018F1F4(rpk, 0x1E, 1, 0xA, 0, -1, D_002999B0, D_002999C0);
        func_0018F1F4(rpk, 0x22, 1, 0xA, 0, -1, D_002999B0, D_002999C0);
        func_0018F1F4(rpk, 0x21, 1, 0xA, 0, -1, D_002999B0, D_002999C0);
        func_0018F1F4(rpk, 0x1F, 1, 0xA, 0, -1, D_002999B0, D_002999C0);
        func_0018F1F4(rpk, 0x25, 1, 0xA, 0, -1, D_002999B0, D_00299990);
        changed = 1;
        break;
    }
    case 12: {
        MnuRpk *rpk = &self->m_rpk0;
        func_0018F41C(rpk, 0x13, 6);
        func_0018F41C(rpk, 0x14, 6);
        func_0018F41C(rpk, 0x15, 6);
        func_0018F41C(rpk, 0x16, 6);
        func_0018F41C(rpk, 0x17, 6);
        func_0018F41C(rpk, 0x18, 6);
        func_0018F41C(rpk, 0x19, 6);
        func_0018F41C(rpk, 0x1A, 6);
        func_0018F41C(rpk, 0x1B, 6);
        func_0018F41C(rpk, 0x1C, 6);
        func_0018F41C(rpk, 0x1D, 6);
        func_0018F41C(rpk, self->m_optSpr[0], 6);
        func_0018F41C(rpk, self->m_optSpr[1], 6);
        func_0018F41C(rpk, self->m_optSpr[2], 6);
        func_0018F41C(rpk, self->m_optSpr[3], 6);
        func_0018F41C(rpk, self->m_optSpr[4], 6);
        int prev = self->m_prevState[self->m_state];
        self->m_subState = 1;
        self->m_state = prev;
        break;
    }
    case 6:
        break;
    case 16: {
        MnuRpk *rpk = &self->m_rpk0;
        rpk->setSprVis0C(self->m_optSpr[0], 0);
        rpk->setSprVis0C(self->m_optSpr[1], 0);
        rpk->setSprVis0C(self->m_optSpr[2], 0);
        rpk->setSprVis0C(self->m_optSpr[3], 0);
        rpk->setSprVis0C(self->m_optSpr[4], 0);
        self->m_state = 0xD;
        self->m_prevState[0xD] = 0xC;
        self->m_subState = 0;
        break;
    }
    }
    if (pad->m_dpadRepeat & 0x10) {
        const MnuItemViewBase2 &view = *self;
        if (self->m_unk24 > 0) {
            func_0018C4D8(&self->m_rpk0, view.m_optSpr[self->m_unk24], 0);
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        const MnuItemViewBase2 &view = *self;
        if (view.m_optSpr[self->m_unk24 + 1] != -1) {
            func_0018C4D8(&self->m_rpk0, view.m_optSpr[self->m_unk24], 0);
        }
    }
    if (pad->m_dpadRepeat & 0x10) {
        int *cur = &self->m_unk24;
        if (*cur > 0) {
            *cur = *cur - 1;
            func_0017F8FC(&D_007B2580, 1);
            changed |= 1;
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        int *cur = &self->m_unk24;
        if (self->nextOptSpr(*cur) != -1) {
            *cur = *cur + 1;
            func_0017F8FC(&D_007B2580, 1);
            changed |= 1;
        }
    }
    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        switch (self->optSpr(self->m_unk24)) {
        case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
            func_0017F8FC(&D_007B2580, 3);
            break;
        case 0x25:
            self->m_subState = 0x10;
            func_0017F8FC(&D_007B2580, 4);
            break;
        }
    }
    if ((padTriggerU(pad) >> 13) & 1) {
        self->m_subState = 0xC;
        func_0017F8FC(&D_007B2580, 2);
        changed |= 2;
    }
    if (changed != 0) {
        if (changed & 1) {
            MnuRpk *rpk = &self->m_rpk0;
            const int *cur = &self->m_unk24;
            const MnuItemViewBase2 &view = *self;
            func_0018C4D8(rpk, view.m_optSpr[*cur], 3);
            rpk->setSprVis0C(view.m_optSpr[*cur], 1);
        }
    }
    return 0;
}

extern "C" int func_001BC370(MnuItemView *arg0, const BedPad *arg1)
{
    int *choice;
    int var_s3;
    int var_s4;
    unsigned short temp_a1;
    unsigned int temp_v1;
    MnuRpk *temp_s0;
    MnuRpk *temp_s0_2;
    MnuRpk *temp_s0_3;
    MnuRpk *temp_s0_4;

    temp_v1 = arg0->m_subState;
    var_s3 = 0;
    var_s4 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_choice1 = 0;
        /* fallthrough */
    case 1:
        temp_s0 = &arg0->m_rpk0;
        arg0->m_subState = 6U;
        var_s3 = 1;
        func_0018F0EC(temp_s0, 0x26, 1, -1);
        func_0018F0EC(temp_s0, 0x27, 1, -1);
        func_0018F0EC(temp_s0, 0x28, 1, -1);
        func_0018F0EC(temp_s0, 0x29, 1, -1);
        arg0->m_choice1 = 0;
        break;
    case 6:
        if ((arg1->m_dpadRepeat & 0x10) && ((choice = &arg0->m_choice1, *choice) == 1)) {
            var_s3 = 1;
            func_0017F8FC(&D_007B2580, 1);
            *choice = 0;
        }
        if ((arg1->m_dpadRepeat & 0x40) && ((choice = &arg0->m_choice1, *choice) == 0)) {
            var_s3 |= 2;
            func_0017F8FC(&D_007B2580, 1);
            *choice = 1;
        }
        temp_a1 = arg1->m_trigger;
        if ((temp_a1 >> 14) & 1) {
            switch (arg0->m_choice1) {
            case 0:
                var_s3 |= 4;
                break;
            case 1:
                var_s3 |= 8;
                break;
            }
        }
        if ((temp_a1 >> 13) & 1) {
            var_s3 |= 8;
            arg0->m_choice1 = 1;
        }
        if (var_s3 & 4) {
            func_0017F8FC(&D_007B2580, 4);
            arg0->m_subState = 7U;
        }
        if (var_s3 & 8) {
            func_0017F8FC(&D_007B2580, 3);
            goto block_35;
        }
        break;
    case 7:
        arg0->m_subState = 8U;
        break;
    case 8:
        arg0->m_subState = 9U;
        break;
    case 9:
        arg0->m_subState = 0xAU;
        break;
    case 10:
block_35:
        arg0->m_subState = 0xCU;
        break;
    case 12:
        temp_s0_2 = &arg0->m_rpk0;
        func_0018F41C(temp_s0_2, 0x26, 6);
        func_0018F41C(temp_s0_2, 0x27, 6);
        func_0018F41C(temp_s0_2, 0x28, 6);
        func_0018F41C(temp_s0_2, 0x29, 6);
        func_0018F41C(temp_s0_2, 0x2A, 6);
        func_0018F41C(temp_s0_2, 0x2B, 6);
        if (arg0->m_choice1 == 1) {
            int st = arg0->m_state;
            int prev = arg0->m_prevState[st];
            arg0->m_subState = 1;
            arg0->m_state = prev;
        } else {
            ((GamSysWork *)D_007A4440.m_varBufA)->m_unk44 = func_001B1B34(arg0, arg0->m_curSlot);
            ((GamSysWork *)D_007A4440.m_varBufA)->m_unk54 = 3;
            ((GamSysWork *)D_007A4440.m_varBufA)->m_unk58 = 1;
            var_s4 = 1;
        }
        break;
    }
    if (var_s3 != 0) {
        if (var_s3 & 1) {
            temp_s0_3 = &arg0->m_rpk0;
            func_0018F0EC(temp_s0_3, 0x2A, 1, -1);
            func_0018F0EC(temp_s0_3, 0x2B, 0, -1);
            temp_s0_3->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            temp_s0_3->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            temp_s0_3->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            temp_s0_3->m_sprTbl[0x2A].m_rgba[3] = 0x80;
            temp_s0_3->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            temp_s0_3->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            temp_s0_3->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            temp_s0_3->m_sprTbl[0x2B].m_rgba[3] = 0x28;
        }
        if (var_s3 & 2) {
            temp_s0_4 = &arg0->m_rpk0;
            func_0018F0EC(temp_s0_4, 0x2A, 0, -1);
            func_0018F0EC(temp_s0_4, 0x2B, 1, -1);
            temp_s0_4->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            temp_s0_4->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            temp_s0_4->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            temp_s0_4->m_sprTbl[0x2A].m_rgba[3] = 0x28;
            temp_s0_4->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            temp_s0_4->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            temp_s0_4->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            temp_s0_4->m_sprTbl[0x2B].m_rgba[3] = 0x80;
        }
    }
    return var_s4;
}

extern "C" int func_001BC760()
{
    int r = -1;

    if (D_007B205C->m_unk54 == 2) {
        r = D_007B205C->m_unk44;
        if (r == 0xA00) {
            r = -1;
        }
    }
    return r;
}

extern "C" int func_0018C4D8(MnuRpk *, int, int);
extern "C" int func_0018EC58(MnuRpk *, const char *theText);
extern "C" void func_0018EBA4(MnuRpk *, unsigned char *, unsigned char *, int);
extern int D_002B8848;
extern int D_002B8850;
extern "C" void func_001BC790(MnuItemView *self, int arg1)
{
    char *str;
    MnuRpk *rpk = &self->m_rpk0;
    int item = 0xA00;
    str = 0;
    rpk->m_sprTbl[0x12].m_color = &D_002B8850;
    if (arg1 >= 0) {
        if (arg1 < 12) {
            item = func_001B1B34(self, arg1);
        } else if (arg1 == 12) {
            item = self->m_item12;
        } else if (arg1 == 13) {
            item = self->m_item13;
        }
        if (item != 0xA00) {
            int id = item & 0xFFFF;
            GamUnqMan *unq = D_007812C0.getUnqMan();
            func_001DC48C(unq, id, 0xB, (int *)&str);
            if (str == 0) {
                str = *(char **)&D_002B8848;
            }
            func_0018EC58(rpk, str);
            func_001DC48C(unq, id, 0xC, (int *)&str);
            if (str == 0) {
                str = *(char **)&D_002B8848;
            }
            int w = func_0018EC58(rpk, str);
            char *value = str;
            rpk->m_sprTbl[0x12].m_unk144 = 0;
            rpk->m_sprTbl[0x12].m_unk148 = 0;
            rpk->m_sprTbl[0x12].m_text = value;
            rpk->m_sprTbl[0x12].m_basePos[0] = (0x100 - (w >> 1)) * 0x10;
            func_0018C4D8(rpk, 0x12, 0);
            rpk->setSprVis0C(0x12, 1);
        }
    }
}

static inline int BC8F8_game(GamMan *p) { return (int)p->getUnqMan(); }
extern int D_002B8848;
extern int D_002B8850;
extern int D_002B8920;
extern "C" void func_001BC8F8(MnuItemView *arg0, int arg1, int arg2)
{
    struct { char *sp0; } stack;
    char *temp_s2;
    char *temp_s3;
    int temp_s0;
    int temp_s1_2;
    int var_a2;
    int temp_s1;
    MnuRpk *temp_s4;

    temp_s4 = &arg0->m_rpk0;
    var_a2 = 0xA00;
    temp_s4->m_sprTbl[0x5C].m_color = &D_002B8850;
    temp_s4->m_sprTbl[0x5D].m_color = &D_002B8850;
    temp_s4->m_sprTbl[0x5E].m_color = &D_002B8850;
    temp_s4->m_sprTbl[0x5F].m_color = &D_002B8850;
    if (arg1 >= 0) {
        if (arg1 < 12) var_a2=func_001B1B34(arg0,arg1);
        else if (arg1==12) var_a2=arg0->m_item12;
        else if (arg1==13) var_a2=arg0->m_item13;
        if (var_a2 != 0xA00) {
            temp_s0 = var_a2 & 0xFFFF;
            temp_s1 = BC8F8_game(&D_007812C0);
            func_001DC48C((GamUnqMan *)temp_s1, temp_s0, 0xB, (int *)&stack);
            if (stack.sp0 == 0) {
                stack.sp0 = (*(char **)&D_002B8848);
            }
            func_0018EC58(temp_s4, stack.sp0);
            func_001DC48C((GamUnqMan *)temp_s1, temp_s0, 0xC, (int *)&stack);
            if (stack.sp0 == 0) {
                stack.sp0 = (*(char **)&D_002B8848);
            }
            func_0018EC58(temp_s4, stack.sp0);
            char *value = stack.sp0;
            temp_s4->m_sprTbl[0x5C].m_unk144 = 0;
            temp_s4->m_sprTbl[0x5C].m_unk148 = 0;
            temp_s4->m_sprTbl[0x5C].m_text = value;
            func_0018C4D8(temp_s4, 0x5C, 0);
            temp_s4->m_sprTbl[0x5C].m_vis0C = 1;
            func_001DC48C((GamUnqMan *)temp_s1, temp_s0, 0x25, (int *)&stack);
            if (stack.sp0 == 0) {
                stack.sp0 = (*(char **)&D_002B8848);
            }
            temp_s1_2 = arg2 * 3;
            func_0018EBA4(temp_s4, (unsigned char *)stack.sp0, (unsigned char *)&D_002B8920, temp_s1_2);
            temp_s4->m_sprTbl[0x5D].m_unk144 = 0;
            temp_s2 = (char *)&D_002B8920 + 0x40;
            temp_s3 = (char *)&D_002B8920 + 0x80;
            temp_s4->m_sprTbl[0x5D].m_unk148 = 0;
            temp_s4->m_sprTbl[0x5D].m_text = (char *)&D_002B8920;
            func_0018C4D8(temp_s4, 0x5D, 0);
            temp_s4->m_sprTbl[0x5D].m_vis0C = 1;
            func_0018EBA4(temp_s4, (unsigned char *)stack.sp0, (unsigned char *)temp_s2, temp_s1_2 + 1);
            temp_s4->m_sprTbl[0x5E].m_unk144 = 0;
            temp_s4->m_sprTbl[0x5E].m_unk148 = 0;
            temp_s4->m_sprTbl[0x5E].m_text = temp_s2;
            func_0018C4D8(temp_s4, 0x5E, 0);
            temp_s4->m_sprTbl[0x5E].m_vis0C = 1;
            func_0018EBA4(temp_s4, (unsigned char *)stack.sp0, (unsigned char *)temp_s3, temp_s1_2 + 2);
            temp_s4->m_sprTbl[0x5F].m_unk144 = 0;
            temp_s4->m_sprTbl[0x5F].m_unk148 = 0;
            temp_s4->m_sprTbl[0x5F].m_text = temp_s3;
            func_0018C4D8(temp_s4, 0x5F, 0);
            temp_s4->m_sprTbl[0x5F].m_vis0C = 1;
        }
    }
}

static inline GamUnqMan *gamSub22220() {
    return D_007812C0.getUnqMan();
}

extern "C" int func_001BCB84(int unused, unsigned int arg1)
{
    int sp0;
    GamUnqMan *temp_s0 = gamSub22220();
    unsigned short temp_s1 = arg1 & 0xFFFF;
    sp0 = 0;
    if (func_001DD00C(temp_s0, temp_s1, 4) != 0) {
        func_001DC48C(temp_s0, temp_s1, 0xC, &sp0);
    } else {
        sp0 = D_002B8870;
    }
    return sp0;
}

extern int D_002B8860;
extern "C" int func_001BCB84(int, unsigned int);
static inline void sprSetWidth(MnuRpk *rpk, int no, int w)
{
    rpk->m_sprTbl[no].m_unkD0 = 0xA00;
    if (w > 120) {
        rpk->m_sprTbl[no].m_unkD0 = (int)(120.0f / (float)w * 160.0f) * 16;
    }
}
static inline void sprSetText(MnuRpk *rpk, int no, char *text)
{
    rpk->m_sprTbl[no].m_unk144 = 0;
    rpk->m_sprTbl[no].m_unk148 = 0;
    rpk->m_sprTbl[no].m_text = text;
}
extern "C" void func_001BCC08(MnuItemView *self, int slot, int mode)
{
    int item = 0xA00;
    int track;
    switch (mode) {
    case 0:
    default:
        track = 0;
        break;
    case 1:
        track = 1;
        break;
    }
    MnuRpk *rpk = &self->m_rpk0;
    rpk->m_sprTbl[0x6F].m_color = &D_002B8860;
    rpk->m_sprTbl[0x70].m_color = &D_002B8860;
    rpk->m_sprTbl[0x71].m_color = &D_002B8860;
    if (self->m_unk2418 != 0 && slot >= 0) {
        if (slot < 12) {
            item = func_001B1B34(self, slot);
        } else if (slot == 12) {
            item = self->m_item12;
        } else if (slot == 13) {
            item = self->m_item13;
        }
        if (item != 0xA00) {
            short v;
            int id = item & 0xFFFF;
            func_001DC48C(D_007812C0.getUnqMan(), id, 0x10, &v);
            if (v != 0xA00) {
                char *text = (char *)func_001BCB84((int)self, v);
                if (text == 0) {
                    text = *(char **)&D_002B8848;
                }
                MnuRpk *rpk = &self->m_rpk0;
                sprSetWidth(rpk, 0x6F, func_0018EC58(rpk, text));
                sprSetText(rpk, 0x6F, text);
                func_0018C4D8(rpk, 0x6F, track);
                rpk->setSprVis0C(0x6F, 1);
            }
            func_001DC48C(D_007812C0.getUnqMan(), id, 0x11, &v);
            if (v != 0xA00) {
                char *text = (char *)func_001BCB84((int)self, v);
                if (text == 0) {
                    text = *(char **)&D_002B8848;
                }
                MnuRpk *rpk = &self->m_rpk0;
                sprSetWidth(rpk, 0x70, func_0018EC58(rpk, text));
                sprSetText(rpk, 0x70, text);
                func_0018C4D8(rpk, 0x70, track);
                rpk->setSprVis0C(0x70, 1);
            }
            func_001DC48C(D_007812C0.getUnqMan(), id, 0x12, &v);
            if (v != 0xA00) {
                char *text = (char *)func_001BCB84((int)self, v);
                if (text == 0) {
                    text = *(char **)&D_002B8848;
                }
                MnuRpk *rpk = &self->m_rpk0;
                sprSetWidth(rpk, 0x71, func_0018EC58(rpk, text));
                sprSetText(rpk, 0x71, text);
                func_0018C4D8(rpk, 0x71, track);
                rpk->setSprVis0C(0x71, 1);
            }
        }
    }
}

extern int D_002B6D80[];
// A sprite's colour kept in its spare one, to fade from or to it.
extern "C" void func_001BD028(MnuItemView *self, int slot)
{
    int found = 0;

    if (self->m_unk2418 != 0) {
        if ((unsigned int)slot < 12) {
            int uid = func_001B1B34(self, slot);
            if (uid != 0xA00) {
                short v;
                GamUnqMan *unq = D_007812C0.getUnqMan();
                int id = uid & 0xFFFF;
                func_001DC48C(unq, id, 0x10, &v);
                found = v != 0xA00;
                func_001DC48C(unq, id, 0x11, &v);
                if (v != 0xA00) {
                    found = 1;
                }
                func_001DC48C(unq, id, 0x12, &v);
                if (v != 0xA00) {
                    found = 1;
                }
            }
        }
        if (found == 1) {
            if (self->m_unk2420 == 0) {
                MnuRpk *rpk = &self->m_rpk0;
                func_0018F0EC(rpk, 0x6A, 2, -1);
                sprSaveColor(rpk, 0x6A);
                func_0018D7EC(rpk, 0x6A, 1, 1, rpk->m_sprTbl[0x6A].m_unk48, D_002B6D60);
                func_0018F0EC(rpk, 0x6B, 1, -1);
                func_0018F0EC(rpk, 0x6C, 1, -1);
                func_0018F0EC(rpk, 0x6D, 1, -1);
                func_0018F0EC(rpk, 0x6E, 1, -1);
                sprSaveColor(rpk, 0x6B);
                func_0018D7EC(rpk, 0x6B, 1, 2, rpk->m_sprTbl[0x6B].m_unk48, D_002B6D80);
                sprSaveColor(rpk, 0x6C);
                func_0018D7EC(rpk, 0x6C, 1, 2, rpk->m_sprTbl[0x6C].m_unk48, D_002B6D80);
                sprSaveColor(rpk, 0x6D);
                func_0018D7EC(rpk, 0x6D, 1, 2, rpk->m_sprTbl[0x6D].m_unk48, D_002B6D80);
                sprSaveColor(rpk, 0x6E);
                func_0018D7EC(rpk, 0x6E, 1, 2, rpk->m_sprTbl[0x6E].m_unk48, D_002B6D80);
                sprSaveColor(rpk, 0x6F);
                func_0018D7EC(rpk, 0x6F, 1, 0xA, rpk->m_sprTbl[0x6F].m_unk48, D_002B6D60);
                sprSaveColor(rpk, 0x70);
                func_0018D7EC(rpk, 0x70, 1, 0xA, rpk->m_sprTbl[0x70].m_unk48, D_002B6D60);
                sprSaveColor(rpk, 0x71);
                func_0018D7EC(rpk, 0x71, 1, 0xA, rpk->m_sprTbl[0x71].m_unk48, D_002B6D60);
                func_0018F0EC(rpk, 0x6F, 0, -1);
                func_0018F0EC(rpk, 0x70, 0, -1);
                func_0018F0EC(rpk, 0x71, 0, -1);
                func_0018C4D8(rpk, 0x6F, 0);
                func_0018C4D8(rpk, 0x70, 0);
                func_0018C4D8(rpk, 0x71, 0);
                rpk->setSprVis0C(0x6F, 1);
                rpk->setSprVis0C(0x70, 1);
                rpk->setSprVis0C(0x71, 1);
                self->m_unk2420 = 1;
            }
        } else if (self->m_unk2420 == 1) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSaveColor(rpk, 0x6A);
            func_0018D7EC(rpk, 0x6A, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x6A].m_unk48);
            sprSaveColor(rpk, 0x6B);
            func_0018D7EC(rpk, 0x6B, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x6B].m_unk48);
            sprSaveColor(rpk, 0x6C);
            func_0018D7EC(rpk, 0x6C, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x6C].m_unk48);
            sprSaveColor(rpk, 0x6D);
            func_0018D7EC(rpk, 0x6D, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x6D].m_unk48);
            sprSaveColor(rpk, 0x6E);
            func_0018D7EC(rpk, 0x6E, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x6E].m_unk48);
            sprSaveColor(rpk, 0x6F);
            func_0018D7EC(rpk, 0x6F, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x6F].m_unk48);
            sprSaveColor(rpk, 0x70);
            func_0018D7EC(rpk, 0x70, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x70].m_unk48);
            sprSaveColor(rpk, 0x71);
            func_0018D7EC(rpk, 0x71, 2, 0xA, D_002B6D70, rpk->m_sprTbl[0x71].m_unk48);
            self->m_unk2420 = 0;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/001B64C4", D_002FB188);

INCLUDE_RODATA("asm/nonmatchings/unk/001B64C4", D_002FB190);

