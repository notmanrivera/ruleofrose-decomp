#include "include_asm.h"
#include "unk/mnuBase.h"
#include "dog/dogcamera.h"
#include "sdk/stddef.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "unk/0018BD94.h"
#include "spr/sprtexture.h"
#include "snd/rxmpeg.h"
#include "sdk/string.h"
#include "game/gamtrg.h"
#include "unk/00106658.h"
extern "C" GamTrgMapInfo *func_0017EA44(void *, int);
extern "C" int func_00134730(MagScene *, int, int, int, int);
extern "C" void func_001348B0(MagScene *, int);
extern "C" void func_00135088(MagScene *, int, int, int, int);
extern "C" void func_0013511C(MagScene *, int, int, int, int);
extern "C" void func_001351B0(MagScene *, int, int);
extern "C" int func_0013555C(MagScene *, int, const char *);
extern "C" void func_00135594(MagScene *, int);
inline void *operator new(size_t, void *p) { return p; }

struct S2dMesBuf : public S2dMes {
    char m_text[0x200];
};
STATIC_ASSERT(sizeof(S2dMesBuf) == 0xB50, S2dMesBuf_size);

void vecRotateZ(UtlVector *theOut, const UtlVector *theIn, float theAngle);
float vecLength3(const float *v);
extern "C" void func_001937C0(MnuBase *arg0, float *arg1, float *arg2);
extern "C" int func_0021E488(int, const float *);
extern "C" int func_0021E428(int, float (*)[4]);
extern "C" int func_0021E690(int, const float *, const float *);

int i3dCallLocked(void *, void *, void *, void *, void *);
extern "C" void func_0019368C(MnuBase *, int, float (*)[4], int, int, int);
extern "C" void func_002378B0(float (*)[4], float (*)[4], const float *);
extern "C" void func_00237A40(float (*)[4], float (*)[4], const float *);
extern "C" void func_00192850(S2dMan *, const char *, int, int);
extern "C" void func_00131618(MagScene *, float);
extern "C" void func_001C621C(GamMan *);
extern "C" void func_001C5FFC(GamMan *);
extern "C" void func_001D3AC8(GamMan *, int);
extern "C" void func_00132784(MagScene *);
extern "C" void func_00132744(MagScene *);
extern "C" int func_00192794(S2dMan *);
extern "C" int func_0018BCC0(MnuRpk *, int);
extern "C" int func_001925F0(S2dMan *, int, float);
extern "C" int func_0019280C(S2dMan *);
extern "C" int func_001927EC(S2dMan *);
extern "C" void func_0019279C(S2dMan *);
extern "C" int func_001926C0(S2dMan *);
extern "C" int func_001926A4(S2dMan *);
extern "C" int func_00192670(S2dMan *);
extern "C" void func_001923C4(S2dMan *);
extern "C" void func_0019237C(S2dMan *);
extern "C" void mnuBase__vfunc_03(MnuBase *);
extern "C" int func_001943D8(MnuBase *, int);
extern "C" void func_00194370(MnuBase *, int);
extern "C" void func_00194280(MnuBase *, int);
extern "C" void func_00193F98(MnuBase *, int);
extern "C" int func_00191938(S2dMes *);
extern "C" int func_001918C8(S2dMes *);
extern "C" int func_001918A8(S2dMes *);
extern "C" void func_00191844(S2dMes *);
extern "C" char *func_00194588(unsigned int);
extern "C" void func_00194688(char *);
extern "C" void func_001946E4();
extern "C" int func_0021B5A0(int, int);
extern "C" int func_0021E5A0(int, int, int);
extern "C" int func_00223298(int, float);
extern int D_0029BBA8[14];
extern int D_0029BBE0[14];
extern int D_0029BC18[14];
extern int D_0029BC50[14];
extern int D_0029BC88[14];
extern int D_0029BCC0[14];
extern "C" void func_00223228(int, int);
extern "C" int func_00223558(int, void *);
extern "C" int func_0021B550(int, int, unsigned long long);
extern "C" void func_00223240(int, int);
extern "C" void func_00223260(int, int);
extern "C" int func_00223378(int);
extern "C" void func_00223398(int, int);
extern "C" void func_001812A8(RxMpegPlayer *, int);
extern "C" void func_0018154C(RxMpegPlayer *, const char *, int, int);
extern int D_0029BFB0[];
extern int D_0029A388;
extern MnuRpkInitEnt D_0029B7F8[];
extern int D_0029BD28;
extern MnuRpkInitEnt D_0029BF10[];
extern int D_00299990;
extern int D_0029BB70[14];
extern "C" void func_00181150(RxMpegPlayer *);
extern "C" int func_00181644(RxMpegPlayer *);
extern "C" int func_001816B0(RxMpegPlayer *);
extern "C" int func_0018173C(RxMpegPlayer *);
extern "C" int func_0018176C(RxMpegPlayer *);
extern "C" int func_0021B260(int, int);
extern "C" int func_0021B4F8(int, int);
extern "C" int func_0021E688(int);
extern "C" int func_0021F7E0(int, float);
extern "C" void func_002232F0(int, int);
extern "C" int func_00226C58(int, float *, float (*)[4]);
extern int D_00298EE0;
extern int D_002999B0;
extern MnuRpkEntry D_0029BCF8[];
extern GamMan D_007812C0;
extern RxMpegPlayer D_007B40C0;

extern "C" int func_001916C4(S2dMes *arg0)
{
    if (arg0->m_active == 1) {
        return -1;
    }
    arg0->m_active = 1;
    arg0->m_unk3C = 0;
    arg0->m_unk40 = 0;
    arg0->m_unk44 = 2;
    arg0->m_state = 0;
    return 0;
}

extern "C" int func_001916F8(S2dMes *arg0)
{
    if (arg0->m_active == 0) {
        return -1;
    }
    arg0->m_active = 0;
    arg0->m_unk93C = 0;
    return 0;
}

extern "C" int func_00191718(S2dMes *arg0)
{
    int temp_s1;
    int temp_v0;
    int temp_v0_2;
    int var_s2 = 0;
    unsigned int temp_v1;

    if (arg0->m_active == 0) {
        return -1;
    }
    temp_v1 = arg0->m_state;
    switch (temp_v1) {
    case 0:
        arg0->m_state = 3U;
    case 3:
        arg0->m_state = 4U;
        func_00191844(arg0);
        break;
    case 4:
        temp_s1 = arg0->m_unk3C;
        switch (temp_s1) {
        case 0:
            temp_v0 = func_001918C8(arg0);
            switch (temp_v0) {
            case 0:
                break;
            case 0x1:
                arg0->m_unk3C = temp_v0;
                break;
            case 0x3E7:
                arg0->m_state = 6U;
                break;
            }
            break;
        case 1:
            temp_v0_2 = func_00191938(arg0);
            if ((temp_v0_2 != 0) && (temp_v0_2 == temp_s1)) {
                arg0->m_unk3C = 0;
            }
            break;
        }
        func_001918A8(arg0);
        break;
    case 6:
        arg0->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        arg0->m_state = 0U;
        var_s2 = 1;
        arg0->m_unk40 = 0;
        break;
    }
    return var_s2;
}

extern "C" int func_0019183C()
{
    return 0;
}


extern "C" void func_00191844(S2dMes *arg0)
{
    MnuRpk *rpk;

    rpk = &arg0->m_rpk;
    arg0->m_system = MagSystem::m_current_system;
    rpk->m_tbl = &D_0029A388;
    func_0018C190(rpk, D_0029B7F8);
    rpk->m_unk04 = 1;
    arg0->m_unk94C = 0x1E;
}

extern "C" int func_001918A8(S2dMes *arg0)
{
    func_0018C068(&arg0->m_rpk);
    return 0;
}


extern "C" int func_001918C8(S2dMes *arg0)
{
    int temp_v1;
    int var_a2;

    temp_v1 = arg0->m_unk40;
    var_a2 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_unk40 = 6;
        arg0->m_unk944 = 0;
    case 6:
        if (arg0->m_unk944 == 1) {
            arg0->m_unk40 = 0xE;
        }
        break;
    case 0xE:
        arg0->m_unk40 = 0;
        var_a2 = 1;
        break;
    }
    return var_a2;
}

extern "C" int func_00191938(S2dMes *arg0)
{
    S2dMesBuf *mes = static_cast<S2dMesBuf *>(arg0);
    int ret = 0;

    switch (mes->m_unk40) {
    case 0: {
        mes->m_unk40 = 6;
        mes->m_text[0] = 0;
        const char *name = 0;
        GamTrgMapInfo *info = func_0017EA44(&D_00298EE0, mes->m_unk93C);
        if (info != 0) {
            name = (const char *)info->m_unk10;
        }
        if (name != 0) {
            strcpy(mes->m_text, name);
        }
        int win = func_00134730(&mes->m_system->m_scene, 0x200, 0x100, 0, -1);
        mes->m_unk948 = win;
        int w = func_0013555C(&mes->m_system->m_scene, win, mes->m_text);
        int x = 0x100 - w / 2;
        func_00135594(&mes->m_system->m_scene, mes->m_unk948);
        mes->m_system->func_00118980(mes->m_unk948, x, 0x168, 0xFFFF, 0x200, 0x100);
        func_001351B0(&mes->m_system->m_scene, mes->m_unk948, 0);
        mes->m_system->func_001189BC(mes->m_unk948, 0, 0, (int)mes->m_text, 0);
        func_00135088(&mes->m_system->m_scene, mes->m_unk948, mes->m_unk94C, 0, 0x80);
        MnuRpk *rpk = &mes->m_rpk;
        rpk->m_sprTbl[2].m_basePos[0] = 0x9C0;
        rpk->m_sprTbl[2].m_basePos[1] = 0x17C0;
        func_0018F338(rpk, 2, mes->m_unk94C, &D_002999B0, &D_00299990);
        break;
    }
    case 6:
        if (mes->m_unk944 != 1) {
            mes->m_unk40 = 0xF;
        }
        break;
    case 15:
        mes->m_unk940 = 0;
        func_0018F520(&mes->m_rpk, 2, mes->m_unk94C, &D_002999B0, &D_00299990);
        func_0013511C(&mes->m_system->m_scene, mes->m_unk948, mes->m_unk94C, 0, 0x80);
        mes->m_unk40 = 0xE;
        break;
    case 14:
        mes->m_unk940++;
        if (mes->m_unk940 > mes->m_unk94C) {
            ret = 1;
            func_001348B0(&mes->m_system->m_scene, mes->m_unk948);
            mes->m_unk40 = 0;
        }
        break;
    }
    return ret;
}

extern "C" int func_00191BA8(S2dMes *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = D_0029BB70[arg1];
    sub->m_sprTbl[idx].m_unk58 = arg2;
    sub->m_sprTbl[idx].m_unk5C = arg3;
    return 1;
}

extern "C" int func_00191C00(S2dMes *arg0, int arg1, int arg2, int arg3, int arg4)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = D_0029BB70[arg1];
    sub->m_sprTbl[idx].m_unk58 = arg2;
    sub->m_sprTbl[idx].m_unk5C = arg3;
    sub->m_sprTbl[idx].m_unk60 = arg4;
    return 1;
}

extern "C" int func_00191C64(S2dMes *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = D_0029BB70[arg1];
    sub->m_sprTbl[idx].m_basePos[0] = arg2;
    sub->m_sprTbl[idx].m_basePos[1] = arg3;
    return 1;
}

extern "C" int func_00191CBC(S2dMes *arg0, int arg1, int arg2, int arg3, int arg4)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = D_0029BB70[arg1];
    sub->m_sprTbl[idx].m_basePos[0] = arg2;
    sub->m_sprTbl[idx].m_basePos[1] = arg3;
    sub->m_sprTbl[idx].m_basePos[2] = arg4;
    return 1;
}

extern "C" int func_00191D20(S2dMes *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 >= 0xE) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[D_0029BB70[arg1]].m_vis10 = flag;
    return 1;
}

extern "C" int func_00191D74(S2dMes *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 >= 0xE) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[D_0029BB70[arg1]].m_vis0C = flag;
    return 1;
}

// NON_MATCHING: 8/16 differ, 2 relocs differ (size 0x40, game 0x3C), 3 edits
#ifdef NON_MATCHING
extern "C" int func_00191DC8(S2dMes *arg0, int arg1, int arg2)
{
    int var_v0 = 0;

    if (arg1 < 0xE) {
        register int id PS2_REG("$5") = D_0029BB70[arg1];
        func_0018C4D8(&arg0->m_rpk, id, arg2);
        var_v0 = 1;
    }
    return var_v0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/mnuBase", func_00191DC8);
#endif

extern "C" int func_00191E04(S2dMes *arg0, int arg1, int arg2)
{
    int var_v0;

    var_v0 = 0;
    if (arg1 < 0xE) {
        func_0018D7EC(&arg0->m_rpk, D_0029BB70[arg1], 1, arg2, &D_002999B0, &D_00299990);
        var_v0 = 1;
    }
    return var_v0;
}

extern "C" int func_00191E58(S2dMes *arg0, int arg1, int arg2)
{
    MnuRpk *sub;
    int entry;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    entry = D_0029BB70[arg1];
    idx = entry;
    if (sub->m_sprTbl[idx].m_vis10 != 0) {
        func_0018F520(sub, entry, arg2, &D_002999B0, &D_00299990);
    }
    return 1;
}

extern "C" int func_00191ED0(S2dMes *arg0, int arg1)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = D_0029BB70[arg1];
    sub->m_sprTbl[idx].m_rgba[0] = 0x80;
    sub->m_sprTbl[idx].m_rgba[1] = 0x80;
    sub->m_sprTbl[idx].m_rgba[2] = 0x80;
    sub->m_sprTbl[idx].m_rgba[3] = 0x80;
    return 1;
}

extern "C" int func_00191F44(S2dMes *arg0, int arg1)
{
    MnuSprElem *p;

    if (arg1 >= 0xE) {
        return 0;
    }
    int offset = D_0029BB70[arg1] * sizeof(MnuSprElem);
    p = reinterpret_cast<MnuSprElem *>(offset + reinterpret_cast<int>(arg0->m_rpk.m_sprTbl));
    p->m_unk04 |= 2;
    return 1;
}

extern "C" int func_00191F98(S2dMes *arg0, int arg1)
{
    MnuSprElem *p;

    if (arg1 >= 0xE) {
        return 0;
    }
    int offset = D_0029BB70[arg1] * sizeof(MnuSprElem);
    p = reinterpret_cast<MnuSprElem *>(offset + reinterpret_cast<int>(arg0->m_rpk.m_sprTbl));
    p->m_unk04 &= ~2;
    return 1;
}

extern "C" int func_00191FF0(S2dMes *arg0, int arg1)
{
    int temp_a0;
    MnuRpk *rpk;

    rpk = &arg0->m_rpk;
    if (arg1 >= 0xE) {
        return 0;
    }
    temp_a0 = D_0029BB70[arg1];
    D_0029BBA8[arg1] = rpk->m_sprTbl[temp_a0].m_unk04 & 2;
    D_0029BBE0[arg1] = rpk->m_sprTbl[temp_a0].m_unk58;
    D_0029BC18[arg1] = rpk->m_sprTbl[temp_a0].m_unk58;
    D_0029BC50[arg1] = rpk->m_sprTbl[temp_a0].m_basePos[0];
    D_0029BC88[arg1] = rpk->m_sprTbl[temp_a0].m_basePos[1];
    D_0029BCC0[arg1] = rpk->m_sprTbl[temp_a0].m_vis10;
    return 1;
}

// NON_MATCHING: 86/102 differ, 13 relocs differ (size 0x198, game 0x1A8), 73 edits
#ifdef NON_MATCHING
extern "C" int func_00191DC8(S2dMes *, int, int);
extern "C" int func_001920C4(S2dMes *arg0, int arg1)
{
    if (arg1 >= 0xE) {
        return 0;
    }
    int idx = D_0029BB70[arg1];
    if (D_0029BBA8[arg1] == 2) {
        arg0->m_rpk.m_sprTbl[idx].m_unk04 |= 2;
    } else {
        arg0->m_rpk.m_sprTbl[idx].m_unk04 &= ~2;
    }
    arg0->m_rpk.m_sprTbl[idx].m_unk58 = D_0029BBE0[arg1];
    arg0->m_rpk.m_sprTbl[idx].m_unk58 = D_0029BC18[arg1];
    arg0->m_rpk.m_sprTbl[idx].m_basePos[0] = D_0029BC50[arg1];
    arg0->m_rpk.m_sprTbl[idx].m_basePos[1] = D_0029BC88[arg1];
    arg0->m_rpk.m_sprTbl[idx].m_vis10 = D_0029BCC0[arg1];
    if (D_0029BCC0[arg1] == 0) {
        func_00191D20(arg0, arg1, 0);
        func_00191D74(arg0, arg1, 0);
        return 1;
    } else {
        func_00191ED0(arg0, arg1);
        func_00191D20(arg0, arg1, 1);
        func_00191D74(arg0, arg1, 1);
        func_00191DC8(arg0, arg1, 0);
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/mnuBase", func_001920C4);
#endif

extern "C" void func_0019226C(S2dMan *arg0)
{
    new (&arg0->m_rpk) MnuRpk;
    arg0->m_active = 0;
    func_00192794(arg0);
    arg0->m_open = 0;
}


extern "C" void func_001922A4(S2dMan *arg0, int arg1)
{
    func_001926A4(arg0);
    if (arg0->m_open == 1) {
        func_0019237C(arg0);
    }
    arg0->m_rpk.~MnuRpk();
    if (arg1 & 1) {
        return operator delete((void *)arg0);
    }
}

extern "C" void func_00192318(S2dMan *arg0, int arg1, MagScene *arg2)
{
    arg0->m_scene = arg2;
    func_0018BCC0(&arg0->m_rpk, 2);
    arg0->m_rpk.m_loader.m_texInfo = &arg2->m_tex_info;
    func_00192670(arg0);
    func_001923C4(arg0);
    arg0->m_open = 1;
}


extern "C" void func_0019237C(S2dMan *arg0)
{
    if (arg0->m_open != 0) {
        func_0018C130(&arg0->m_rpk);
        func_001926A4(arg0);
        arg0->m_open = 0;
    }
}


extern "C" int func_001923BC(S2dMan *arg0)
{
    return arg0->m_open;
}


INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7C80);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7C90);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7CB0);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7CC0);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7CD0);

extern "C" void func_001923C4(S2dMan *arg0)
{
    SprTexture *loader = &arg0->m_rpk.m_loader;
    func_0018F744(loader, D_0029BCF8, "data/mnurpk/s2dman.rpk");
    do {

    } while (func_0018FEBC(loader) == 0);
}


extern "C" int func_00192408(S2dMan *arg0)
{
    return func_001926C0(arg0);
}


extern "C" void func_0019241C(S2dMan *arg0, int arg1, int arg2, int arg3)
{
    int temp_v0;
    RxMpegPlayer *p = &D_007B40C0;

    if (p->m_unk04 == 1) {
        temp_v0 = func_001925F0(arg0, arg1, 890.0f);
        if (temp_v0 != 0) {
            func_00223240(temp_v0, arg2);
            func_00223260(temp_v0, arg3);
            func_00223398(temp_v0, func_0021B550(func_00223378(temp_v0), 0x47, 0x5000D));
            func_001812A8(p, temp_v0);
        }
    }
}

extern "C" void func_001924D8(void) {
}

extern "C" void func_001924E0(S2dMan *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *rpk;
    int temp_s0;
    int temp_s1;

    temp_s1 = func_001925F0(arg0, arg1, 900.0f);
    temp_s0 = func_001925F0(arg0, arg1, 1000.0f);
    if ((temp_s1 != 0) && (temp_s0 != 0)) {
        func_00223240(temp_s1, arg2);
        func_00223260(temp_s1, arg3);
        func_00223398(temp_s1, func_0021B550(func_00223378(temp_s1), 0x47, 0x5000D));
        func_00223240(temp_s0, arg2);
        func_00223260(temp_s0, arg3);
        func_00223398(temp_s0, func_0021B550(func_00223378(temp_s0), 0x47, 0x5000D));
        rpk = &arg0->m_rpk;
        rpk->m_renderCtx[0] = reinterpret_cast<void *>(temp_s1);
        rpk->m_renderCtx[1] = reinterpret_cast<void *>(temp_s0);
        func_0018BD94(rpk);
    }
}

extern "C" int func_001925F0(S2dMan *arg0, int arg1, float fparg0)
{
    MagScene *scene;
    int temp_s2;

    temp_s2 = func_0021F7E0(arg1, fparg0);
    scene = arg0->m_scene;
    float *projection = &scene->m_unk2AA10;
    func_00223260(temp_s2, func_00226C58(arg1, projection, scene->getCamera()->getViewMatrix()));
    return temp_s2;
}

extern "C" int func_00192670(S2dMan *arg0)
{
    if (arg0->m_active == 1) {
        return -1;
    }
    arg0->m_active = 1;
    arg0->m_unk0C = 0;
    arg0->m_unk10 = 0;
    arg0->m_unk14 = 2;
    arg0->m_state = 0;
    return 0;
}

extern "C" int func_001926A4(S2dMan *arg0)
{
    if (arg0->m_active == 0) {
        return -1;
    }
    arg0->m_active = 0;
    return 0;
}

extern "C" int func_001926C0(S2dMan *arg0)
{
    int temp_v0;
    int var_s1 = 0;
    unsigned int temp_v1;

    if (arg0->m_active == 0) {
        return -1;
    }
    temp_v1 = arg0->m_state;
    switch (temp_v1) {
    case 0:
        arg0->m_state = 3U;
    case 3:
        arg0->m_state = 4U;
        func_0019279C(arg0);
        break;
    case 4:
        if (arg0->m_unk0C == 0) {
            temp_v0 = func_0019280C(arg0);
            switch (temp_v0) {
            case 0:
                break;
            case 1:
                arg0->m_state = 6U;
                break;
            }
        }
        func_001927EC(arg0);
        break;
    case 6:
        arg0->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        arg0->m_state = 0U;
        var_s1 = 1;
        arg0->m_unk10 = 0;
        break;
    }
    return var_s1;
}

extern "C" int func_00192794(S2dMan *)
{
    return 0;
}


extern "C" void func_0019279C(S2dMan *arg0)
{
    MnuRpk *rpk = &arg0->m_rpk;
    arg0->m_system = MagSystem::m_current_system;
    rpk->m_tbl = &D_0029BD28;
    func_0018C190(rpk, D_0029BF10);
    rpk->m_unk04 = 1;
}

extern "C" int func_001927EC(S2dMan *arg0)
{
    func_0018C068(&arg0->m_rpk);
    return 0;
}


extern "C" int func_0019280C(S2dMan *arg0)
{
    int v = arg0->m_unk10;

    if (v != 3) {
        if (v < 4) {
            if (v == 0) {
                arg0->m_unk10 = 3;
            }
        }
    }
    return 0;
}

extern "C" void func_00192834(S2dMan *arg0, const char *arg1)
{
    return func_00192850(arg0, arg1, 0x200, 0x180);
}

extern "C" void func_00192850(S2dMan *, const char *arg1, int arg2, int arg3)
{
    RxMpegPlayer *base;
    char *p;

    base = &D_007B40C0;
    p = (char *)base->m_unk44;
    strcpy(p, arg1);
    func_00181150(base);
    return func_0018154C(base, p, arg2, arg3);
}

extern "C" int func_001928B8()
{
    return func_0018176C(&D_007B40C0);
}


extern "C" int func_001928D4(S2dMan *arg0)
{
    func_00132744(&arg0->m_system->m_scene);
    return func_00181644(&D_007B40C0);
}


extern "C" int func_00192904()
{
    return func_0018173C(&D_007B40C0);
}


extern "C" int func_00192920(S2dMan *arg0)
{
    int temp_v0;

    temp_v0 = func_001816B0(&D_007B40C0);
    if (temp_v0 >= 0) {
        func_00132784(&arg0->m_system->m_scene);
    }
    return temp_v0;
}


extern "C" int func_00192978(S2dMan *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 > 0) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = D_0029BFB0[arg1];
    sub->m_sprTbl[idx].m_unk58 = arg2;
    sub->m_sprTbl[idx].m_unk5C = arg3;
    return 1;
}

extern "C" int func_001929CC(S2dMan *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 > 0) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = D_0029BFB0[arg1];
    sub->m_sprTbl[idx].m_basePos[0] = arg2;
    sub->m_sprTbl[idx].m_basePos[1] = arg3;
    return 1;
}

extern "C" int func_00192A20(S2dMan *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 > 0) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[D_0029BFB0[arg1]].m_vis10 = flag;
    return 1;
}

extern "C" int func_00192A70(S2dMan *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 > 0) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[D_0029BFB0[arg1]].m_vis0C = flag;
    return 1;
}

extern "C" void func_00192AC0(MnuBase *arg0)
{
    *(void **)((char *)arg0 + 0x10C) = _vt$7mnuBase;
    new (&arg0->m_fileReader) FileReader;
    arg0->m_type = 0;
    arg0->m_state = -1;
    arg0->m_unk10 = -1;
    arg0->m_flags = 0;
    arg0->m_scene = 0;
    arg0->m_unk0C = 0;
    arg0->m_resSlots = 0;
    arg0->m_resNum = 0;
    arg0->m_resUsed = 0;
    arg0->m_readBuf = 0;
    arg0->m_rpkPath[0] = 0;
    arg0->m_models = 0;
    arg0->m_unk98 = 0;
    arg0->m_animSlots = 0;
    arg0->m_unkA0 = 0;
    arg0->m_texSlots = 0;
    arg0->m_texSlotNum = 0;
}

extern "C" void mnuBase__vfunc_01(MnuBase *arg0, int arg1)
{
    *(void **)((char *)arg0 + 0x10C) = _vt$7mnuBase;
    mnuBase__vfunc_03(arg0);
    arg0->m_fileReader.~FileReader();
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void func_00192BA4(MnuBase *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    char *temp_s0_2;
    int temp_s3;
    int temp_v1;
    int var_a1_2;
    int temp_s0;
    char *temp_v0_2;
    int var_a0;
    int temp_s6;
    char *temp_v0;
    temp_s6 = arg4 * sizeof(MnuAnimSlot);

    int var_a1;
    arg0->m_unk0C = arg1;
    temp_s3 = arg3 * sizeof(MnuModelSlot);
    func_001946E4();
    register int sz2 PS2_REG("$2") = arg4 * sizeof(MnuAnimSlot) + arg5 * sizeof(MnuTexSlot);
    temp_s0 = arg2 * sizeof(MnuResSlot);
    temp_v0 = func_00194588(sz2 + (temp_s0 + temp_s3));
    arg0->m_resNum = arg2;
    temp_s0_2 = temp_v0 + temp_s0;
    arg0->m_resSlots = reinterpret_cast<MnuResSlot *>(temp_v0);
    temp_v0_2 = temp_s0_2 + temp_s3;
    arg0->m_models = reinterpret_cast<MnuModelSlot *>(temp_s0_2);
    arg0->m_animSlots = reinterpret_cast<MnuAnimSlot *>(temp_v0_2);
    arg0->m_texSlots = reinterpret_cast<MnuTexSlot *>(temp_v0_2 + temp_s6);
    var_a1 = 0;
    if (arg2 > 0) {
        var_a0 = 0;
        do {
            var_a1 += 1;
            arg0->m_resSlots[var_a0].m_type = 0;
            arg0->m_resSlots[var_a0].m_name[0] = 0;
            arg0->m_resSlots[var_a0].m_unk00 = 0;
            arg0->m_resSlots[var_a0].m_unk04 = 0;
            arg0->m_resSlots[var_a0].m_slotIdx = -1;
            ++var_a0;
        } while (var_a1 < arg0->m_resNum);
    }
    arg0->m_unk98 = arg3;
    memset(arg0->m_models, 0, temp_s3);
    arg0->m_unkA0 = arg4;
    memset(arg0->m_animSlots, 0, temp_s6);
    arg0->m_texSlotNum = arg5;
    var_a1_2 = 0;
    if (arg5 > 0) {
        do {
            temp_v1 = var_a1_2 * sizeof(MnuTexSlot);
            var_a1_2 += 1;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_unk00 = 0;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_unk04 = 0;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_texId = -1;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_unk0C = -1;
        } while (var_a1_2 < arg0->m_texSlotNum);
    }
    if (arg0->m_unk98 == 0) {
        arg0->m_models = 0;
    }
    if (arg0->m_unkA0 == 0) {
        arg0->m_animSlots = 0;
    }
    if (arg0->m_texSlotNum == 0) {
        arg0->m_texSlots = 0;
    }
}

extern "C" void mnuBase__vfunc_03(MnuBase *arg0)
{
    MnuResSlot *temp_a0;

    if (arg0->m_models != 0) {
        for (int i = 0; i < arg0->m_unk98; i++) {
            func_00193F98(arg0, i);
        }
        arg0->m_models = 0;
        arg0->m_unk98 = 0;
    }
    if (arg0->m_animSlots != 0) {
        for (int i = 0; i < arg0->m_unkA0; i++) {
            func_00194280(arg0, i);
        }
        arg0->m_animSlots = 0;
        arg0->m_unkA0 = 0;
    }
    if (arg0->m_texSlots != 0) {
        for (int i = 0; i < arg0->m_texSlotNum; i++) {
            func_00194370(arg0, i);
        }
        arg0->m_texSlots = 0;
        arg0->m_texSlotNum = 0;
    }
    temp_a0 = arg0->m_resSlots;
    if (temp_a0 != 0) {
        func_00194688(reinterpret_cast<char *>(temp_a0));
        arg0->m_resSlots = 0;
    }
    arg0->m_resNum = 0;
    arg0->m_resUsed = 0;
    arg0->vfunc11();
    arg0->m_unk0C = 0;
    arg0->m_flags = 0;
    arg0->m_state = -1;
    arg0->m_unk10 = -1;
}

extern "C" void func_00192E94(MnuBase *arg0, float fparg0, float fparg1)
{
    MagScene *scene;
    DogCamera *cam;

    func_001C5FFC(&D_007812C0);
    cam = reinterpret_cast<MagScene *>(arg0->m_scene)->getCamera();
    register float zero PS2_REG("$f0") = 0.0f;
    cam->m_unk90 = 1;
    cam->m_unk40.m_x = zero;
    cam->m_unk40.m_y = zero;
    cam->m_unk40.m_z = zero;
    cam->setRot(zero, zero, zero);
    cam->m_fov = fparg1;
    scene = reinterpret_cast<MagScene *>(arg0->m_scene);
    arg0->m_savedFov = scene->m_unk2AA14;
    func_00131618(scene, fparg0);
}

extern "C" void func_00192F3C(MnuBase *arg0)
{
    func_00131618(reinterpret_cast<MagScene *>(arg0->m_scene), arg0->m_savedFov);
    func_001C621C(&D_007812C0);
}

extern "C" void func_00192F68(MnuBase *arg0, int arg1)
{
    struct Mat64 { long long q[8]; };
    union {
        float m[4][4];
        struct {
            float m3[3][4];
            union {
                long long p[2];
                float f[4];
            } r3;
        } s;
    } mat;
    float temp_f2;
    int temp_v0_3;
    int temp_v0_4;
    int temp_v0_5;
    MagScene *scene;
    DogEntityEx *transform;
    float *projection;

    scene = reinterpret_cast<MagScene *>(arg0->m_scene);
    transform = &scene->m_soundTransform;
    transform->transform();
    *reinterpret_cast<Mat64 *>(arg0->m_camMat) = *reinterpret_cast<const Mat64 *>(transform->m_unk00);
    projection = &reinterpret_cast<MagScene *>(arg0->m_scene)->m_unk2AA10;
    temp_f2 = projection[1] / projection[0];
    arg0->m_projW = (projection[3] - projection[2]) * temp_f2;
    arg0->m_projH = (projection[5] - projection[4]) * temp_f2;
    func_00237340(mat.m);
    long long a = reinterpret_cast<const Mat64 *>(arg0->m_camMat)->q[6];
    long long b = reinterpret_cast<const Mat64 *>(arg0->m_camMat)->q[7];
    mat.s.r3.p[0] = a;
    mat.s.r3.p[1] = b;
    float y = projection[1];
    mat.s.r3.f[2] += y;
    func_002377D0(arg0->m_camMat, mat.m, arg0->m_camMat);
    arg0->vfunc07(arg1);
    temp_v0_3 = func_00223298(arg1, 0.0f);
    arg0->m_unkB0 = temp_v0_3;
    temp_v0_4 = func_0021B5A0(temp_v0_3, arg1);
    arg0->m_unkB0 = temp_v0_4;
    temp_v0_5 = func_0021B550(temp_v0_4, 0x47, 0x5000D);
    arg0->m_unkB0 = temp_v0_5;
    arg0->m_unkB0 = func_0021E5A0(temp_v0_5, arg1, 1);
}

extern "C" void func_001930F8(MnuBase *arg0, int arg1)
{
    func_002232F0(arg1, func_0021E688(arg0->m_unkB0));
    arg0->m_unkB0 = 0;
    arg0->m_unkAC = 0;
}


extern "C" void mnuBase__vfunc_07(MnuBase *arg0, int arg1)
{
    int arr[64];
    struct {
        int unk00;
        int *unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
    } q;
    int count = 0;
    int i = 0;
    if (arg0->m_texSlotNum > 0) {
        int *dst = arr;
        do {
            if (func_001943D8(arg0, i) != 0) {
                MnuTexSlot *p = (MnuTexSlot *)(i * sizeof(MnuTexSlot) + reinterpret_cast<int>(arg0->m_texSlots));
                *dst++ = p->m_texId;
                p->m_unk0C = count++;
            }
            i++;
        } while (i < arg0->m_texSlotNum);
    }
    q.unk08 = count;
    q.unk00 = 0;
    q.unk04 = arr;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    int v = func_00223558(arg1, &q);
    arg0->m_unkAC = v;
    func_00223228(arg1, v);
}

extern "C" void func_00193210(MnuBase *arg0, int arg1)
{
    arg0->m_unkB0 = func_0021B4F8(arg0->m_unkB0, func_0021B260(arg0->m_unkAC, arg0->m_texSlots[arg1].m_unk0C));
}


extern "C" void func_00193258(MnuBase *arg0, float x, float y, const MnuQuad *arg1)
{
    float mat[4][4];
    UtlVector vec;
    memset(&vec, 0, sizeof(vec));
    UtlVector scale = { 1.0f, 1.0f, 1.0f, 0.0f };
    UtlVector pos;
    UtlVector v1;
    UtlVector v2;

    func_00237340(mat);

    if (arg1->m_rot == 0.0f) {
        mat[3][0] = arg0->m_projW * (((x - arg1->m_x) + (arg1->m_w * 0.5f)) - 256.0f) / 512.0f;
        mat[3][1] = (arg0->m_projH * (((y - arg1->m_y) + (arg1->m_h * 0.5f)) - 224.0f)) / 448.0f;
        func_002377D0(mat, mat, arg0->m_camMat);
        vec.x = arg0->m_projW * arg1->m_w / 512.0f;
        vec.y = (arg0->m_projH * arg1->m_h) / 448.0f;
        vec.z = 1.0f;
        func_00237A78(mat, mat, &vec.x);
        arg0->m_unkB0 = func_0021E488(arg0->m_unkB0, arg1->m_uv);
        arg0->m_unkB0 = func_0021E428(arg0->m_unkB0, mat);
        arg0->m_unkB0 = func_0021E690(arg0->m_unkB0, mat[3], arg1->m_color);
    } else {
        vec.x = arg1->m_w;
        vec.y = 0.0f;
        vecRotateZ(&vec, &vec, arg1->m_rot);
        v1.x = arg0->m_projW * vec.x / 512.0f;
        v1.y = (arg0->m_projH * vec.y) / 448.0f;

        vec.x = 0.0f;
        vec.y = arg1->m_h;
        vecRotateZ(&vec, &vec, arg1->m_rot);
        v2.x = arg0->m_projW * vec.x / 512.0f;
        v2.y = (arg0->m_projH * vec.y) / 448.0f;

        vec.x = arg1->m_w * 0.5f - arg1->m_x;
        vec.y = arg1->m_h * 0.5f - arg1->m_y;
        vecRotateZ(&vec, &vec, arg1->m_rot);

        pos.x = x + vec.x;
        pos.y = y + vec.y;
        func_001937C0(arg0, &pos.x, &pos.x);

        func_00237848(mat, mat, arg1->m_rot);
        mat[3][0] = pos.x;
        mat[3][1] = pos.y;
        func_002377D0(mat, mat, arg0->m_camMat);

        vec.x = v1.x;
        vec.y = v1.y;
        scale.x = vecLength3(&vec.x);
        vec.x = v2.x;
        vec.y = v2.y;
        scale.y = vecLength3(&vec.x);
        func_00237A78(mat, mat, &scale.x);
        arg0->m_unkB0 = func_0021E488(arg0->m_unkB0, arg1->m_uv);
        arg0->m_unkB0 = func_0021E428(arg0->m_unkB0, mat);
        arg0->m_unkB0 = func_0021E690(arg0->m_unkB0, mat[3], arg1->m_color);
    }
}

extern "C" void func_001935C4(MnuBase *arg0, int arg1, const float *arg2, const float *arg3, const float *arg4, int arg5, int arg6, int arg7)
{
    union Mat {
        float m[4][4];
        struct {
            float m3[3][4];
            long long p[2];
        } s;
    } mat;
    func_00237340(mat.m);
    func_002378B0(mat.m, mat.m, arg3);
    func_00237A40(mat.m, mat.m, arg4);
    long long a = reinterpret_cast<const long long *>(arg2)[0];
    long long b = reinterpret_cast<const long long *>(arg2)[1];
    mat.s.p[0] = a;
    mat.s.p[1] = b;
    func_0019368C(arg0, arg1, mat.m, arg5, arg6, arg7);
}

extern "C" void func_0019368C(MnuBase *arg0, int arg1, float (*arg2)[4], int arg3, int arg4, int arg5)
{
    int temp_s1;
    int temp_s2;
    MnuAnimSlot *temp_s0;
    MnuModelSlot *temp_s3;

    temp_s3 = &arg0->m_models[arg3];
    if (arg4 == -1) {
        i3dCallLocked(reinterpret_cast<void *>(arg1), temp_s3->m_data, 0, arg2, 0);
        return;
    }
    temp_s2 = temp_s3->m_unk04;
    temp_s0 = &arg0->m_animSlots[arg4];
    temp_s1 = temp_s0->m_unk00;
    func_0022E960(reinterpret_cast<void *>(temp_s1), reinterpret_cast<tag_I3mPosture_s *>(temp_s2), 0x111, (func_0022E958(reinterpret_cast<void *>(temp_s1)) * (float)arg5) / (float)temp_s0->m_len);
    func_0022F7A0(reinterpret_cast<tag_I3mPosture_s *>(temp_s3->m_unk04),
                   reinterpret_cast<void *>(temp_s3->m_unk08), reinterpret_cast<short *>(temp_s3->m_unk10));
    func_0021A760(temp_s3->m_data, reinterpret_cast<const void *>(temp_s3->m_unk0C),
                  reinterpret_cast<const void *>(temp_s3->m_unk08));
    i3dCallLocked(reinterpret_cast<void *>(arg1), temp_s3->m_data, reinterpret_cast<void *>(temp_s3->m_unk0C), arg2, 0);
}

extern "C" void func_001937C0(MnuBase *arg0, float *arg1, float *arg2)
{
    arg1[0] = arg0->m_projW * (arg2[0] - 256.0f) * 0.001953125f;
    arg1[1] = (arg0->m_projH * (arg2[1] - 224.0f)) / 448.0f;
}

extern "C" void func_0019381C(MnuBase *arg0)
{
    GamMan *manager = &D_007812C0;
    if (~manager->m_unk22214 == 0) {
        arg0->m_flags = arg0->m_flags | 0x10;
        func_001D3AC8(manager, 0);
    }
}

extern "C" void func_00193868(MnuBase *arg0)
{
    int temp_v1;

    temp_v1 = arg0->m_flags;
    if (temp_v1 & 0x10) {
        arg0->m_flags = temp_v1 & ~0x10;
        func_001D3AC8(&D_007812C0, 1);
    }
}

extern "C" void mnuBase__vfunc_10(MnuBase *arg0)
{
    FileReadReq *temp_s1;

    temp_s1 = &arg0->m_fileReq;
    arg0->m_readBuf = func_00194588(0x1000);
    new (temp_s1) FileReadReq;
    arg0->m_fileReq.m_name = arg0->m_rpkPath;
    arg0->m_fileReq.m_size = 0x1000;
    arg0->m_fileReq.m_buf = arg0->m_readBuf;
    arg0->m_fileReq.m_unk14 = 0;
    arg0->m_fileReq.m_offset = 0;
    arg0->m_fileReq.m_unk20 = 0;
    arg0->m_fileReader.func_001BE524(temp_s1, 0);
    arg0->m_fileReq.m_buf = 0;
}

extern "C" void mnuBase__vfunc_11(MnuBase *arg0)
{
    if (arg0->m_readBuf != 0) {
        arg0->m_fileReq.m_unk14 = 0;
        arg0->m_fileReq.m_offset = 0;
        arg0->m_fileReq.m_size = 0;
        arg0->m_fileReq.m_buf = 0;
        arg0->m_fileReq.m_unk20 = 1;
        arg0->m_fileReader.func_001BE524(&arg0->m_fileReq, 0);
        func_00194688(static_cast<char *>(arg0->m_readBuf));
        arg0->m_readBuf = 0;
    }
}


INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7D20);
