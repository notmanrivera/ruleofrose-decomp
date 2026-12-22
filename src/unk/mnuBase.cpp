#include "include_asm.h"
#include "unk/mnuBase.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogcamera.h"
#include "dog/dogtexinfo.h"
#include "sdk/stdlib.h"
#include "sdk/stddef.h"
#include "game/gamman.h"
#include "game/gamstat.h"
#include "mag/magsystem.h"
#include "unk/0018BD94.h"
#include "spr/sprtexture.h"
#include "snd/rxmpeg.h"
#include "sdk/string.h"
#include "game/gamtrg.h"
#include "unk/00106658.h"
#include "unk/WrdSrv.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
inline void *operator new(size_t, void *p) { return p; }

struct S2dMesBuf : public S2dMes {
    char m_text[0x200];
};
STATIC_ASSERT(sizeof(S2dMesBuf) == 0xB50, S2dMesBuf_size);

void vecRotateZ(UtlVector *theOut, const UtlVector *theIn, float theAngle);
float vecLength3(const float *v);
extern "C" void func_001937C0(MnuBase *arg0, float *arg1, float *arg2);

int i3dCallLocked(void *, void *, void *, void *, void *);
extern "C" void func_0019368C(MnuBase *, int, float (*)[4], int, int, int);
extern "C" void func_00131618(MagScene *, float);
extern "C" void func_001C621C(GamMan *);
extern "C" void func_001C5FFC(GamMan *);
extern "C" void func_001D3AC8(GamMan *, int);
extern "C" void func_00132784(MagScene *);
extern "C" void func_00132744(MagScene *);
extern "C" int func_00192794(S2dMan *);
extern "C" int func_0018BCC0(MnuRpk *, int);
extern "C" int func_0019280C(S2dMan *);
extern "C" int func_001927EC(S2dMan *);
extern "C" void func_0019279C(S2dMan *);
extern "C" int func_001926C0(S2dMan *);
extern "C" int func_001926A4(S2dMan *);
extern "C" int func_00192670(S2dMan *);
extern "C" int func_001943D8(MnuBase *, int);
extern "C" void func_00194370(MnuBase *, int);
extern "C" void func_00194280(MnuBase *, int);
extern "C" void func_00193F98(MnuBase *, int);
extern "C" int func_00191938(S2dMes *);
extern "C" int func_001918C8(S2dMes *);
extern "C" int func_001918A8(S2dMes *);
extern "C" void func_00191844(S2dMes *);
extern "C" void func_001946E4();
extern int D_0029BBA8[14];
extern int D_0029BBE0[14];
extern int D_0029BC18[14];
extern int D_0029BC50[14];
extern int D_0029BC88[14];
extern int D_0029BCC0[14];
extern "C" void func_001812A8(RxMpegPlayer *, int);
extern int D_0029BFB0[];
extern int D_0029A388;
extern MnuRpkInitEnt D_0029B7F8[];
extern int D_0029BD28;
extern MnuRpkInitEnt D_0029BF10[];
extern int D_0029BB70[14];
extern "C" void func_00181150(RxMpegPlayer *);
extern "C" int func_00181644(RxMpegPlayer *);
extern "C" int func_001816B0(RxMpegPlayer *);
extern "C" int func_0018173C(RxMpegPlayer *);
extern MnuRpkEntry D_0029BCF8[];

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

extern "C" int func_0019183C(S2dMes *)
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
    rpk->m_active = 1;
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
        WrdRoom *info = func_0017EA44(&D_00298EE0, mes->m_unk93C);
        if (info != 0) {
            name = info->m_strings[2];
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
        func_0018F338(rpk, 2, mes->m_unk94C, D_002999B0, D_00299990);
        break;
    }
    case 6:
        if (mes->m_unk944 != 1) {
            mes->m_unk40 = 0xF;
        }
        break;
    case 15:
        mes->m_unk940 = 0;
        func_0018F520(&mes->m_rpk, 2, mes->m_unk94C, D_002999B0, D_00299990);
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

// NON_MATCHING: only the jal's delay slot. The old assembler moves the last
// instruction of `lw $5, TABLE($3)` there only when the file has already
// defined TABLE: D_0029BB70 has to come from this file's C++ .data, which
// partial files keep in asm (the same for mag/maglifepc3's func_0011DD40).
#ifdef NON_MATCHING
extern "C" int func_00191DC8(S2dMes *arg0, int arg1, int arg2)
{
    if (arg1 >= 0xE) {
        return 0;
    }
    int id = D_0029BB70[arg1];
    func_0018C4D8(&arg0->m_rpk, id, arg2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/mnuBase", func_00191DC8);
#endif

extern "C" int func_00191E04(S2dMes *arg0, int arg1, int arg2)
{
    int var_v0;

    var_v0 = 0;
    if (arg1 < 0xE) {
        func_0018D7EC(&arg0->m_rpk, D_0029BB70[arg1], 1, arg2, D_002999B0, D_00299990);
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
        func_0018F520(sub, entry, arg2, D_002999B0, D_00299990);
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
    p->m_flags |= 2;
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
    p->m_flags &= ~2;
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
    D_0029BBA8[arg1] = rpk->m_sprTbl[temp_a0].m_flags & 2;
    D_0029BBE0[arg1] = rpk->m_sprTbl[temp_a0].m_unk58;
    D_0029BC18[arg1] = rpk->m_sprTbl[temp_a0].m_unk58;
    D_0029BC50[arg1] = rpk->m_sprTbl[temp_a0].m_basePos[0];
    D_0029BC88[arg1] = rpk->m_sprTbl[temp_a0].m_basePos[1];
    D_0029BCC0[arg1] = rpk->m_sprTbl[temp_a0].m_vis10;
    return 1;
}

extern "C" int func_00191DC8(S2dMes *, int, int);
static inline void sprSetFlag(MnuRpk *rpk, int no, int flag) { rpk->m_sprTbl[no].m_flags |= flag; }
static inline void sprClrFlag(MnuRpk *rpk, int no, int flag) { rpk->m_sprTbl[no].m_flags &= ~flag; }
static inline void sprUnk58(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_unk58 = v; }
static inline void sprX(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_basePos[0] = v; }
static inline void sprY(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_basePos[1] = v; }
static inline void sprVis(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_vis10 = v; }
extern "C" int func_001920C4(S2dMes *arg0, int arg1)
{
    if (arg1 >= 0xE) {
        return 0;
    }
    int idx = D_0029BB70[arg1];
    if (D_0029BBA8[arg1] == 2) {
        sprSetFlag(&arg0->m_rpk, idx, D_0029BBA8[arg1]);
    } else {
        sprClrFlag(&arg0->m_rpk, idx, 2);
    }
    sprUnk58(&arg0->m_rpk, idx, D_0029BBE0[arg1]);
    sprUnk58(&arg0->m_rpk, idx, D_0029BC18[arg1]);
    sprX(&arg0->m_rpk, idx, D_0029BC50[arg1]);
    sprY(&arg0->m_rpk, idx, D_0029BC88[arg1]);
    sprVis(&arg0->m_rpk, idx, D_0029BCC0[arg1]);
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

S2dMan::S2dMan()
{
    m_active = 0;
    func_00192794(this);
    m_open = 0;
}


S2dMan::~S2dMan()
{
    func_001926A4(this);
    if (m_open == 1) {
        close();
    }
}

void S2dMan::open(I3dDraw *theDraw, MagScene *theScene)
{
    m_scene = theScene;
    func_0018BCC0(&m_rpk, 2);
    m_rpk.m_loader.m_texInfo = &theScene->m_tex_info;
    func_00192670(this);
    loadRpk();
    m_open = 1;
}


void S2dMan::close()
{
    if (m_open != 0) {
        func_0018C130(&m_rpk);
        func_001926A4(this);
        m_open = 0;
    }
}


int S2dMan::isOpen()
{
    return m_open;
}


INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7C80);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7C90);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7CB0);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7CC0);

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7CD0);

void S2dMan::loadRpk()
{
    SprTexture *loader = &m_rpk.m_loader;
    func_0018F744(loader, D_0029BCF8, "data/mnurpk/s2dman.rpk");
    do {

    } while (func_0018FEBC(loader) == 0);
}


extern "C" int func_00192408(S2dMan *arg0)
{
    return func_001926C0(arg0);
}


extern "C" void func_0019241C(S2dMan *arg0, I3dDraw *arg1, I3dLightState *arg2, I3dViewState *arg3)
{
    I3dRenderStage *temp_v0;
    RxMpegPlayer *p = &D_007B40C0;

    if (p->m_unk04 == 1) {
        temp_v0 = func_001925F0(arg0, arg1, 890.0f);
        if (temp_v0 != 0) {
            func_00223240(temp_v0, arg2);
            func_00223260(temp_v0, arg3);
            func_00223398(temp_v0, func_0021B550(func_00223378(temp_v0), 0x47, 0x5000D));
            func_001812A8(p, (int)temp_v0);
        }
    }
}

extern "C" void func_001924D8(void) {
}

extern "C" void func_001924E0(S2dMan *arg0, I3dDraw *arg1, I3dLightState *arg2, I3dViewState *arg3)
{
    MnuRpk *rpk;
    I3dRenderStage *temp_s0;
    I3dRenderStage *temp_s1;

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
        rpk->m_renderCtx[0] = temp_s1;
        rpk->m_renderCtx[1] = temp_s0;
        func_0018BD94(rpk);
    }
}

extern "C" I3dRenderStage *func_001925F0(S2dMan *arg0, I3dDraw *arg1, float fparg0)
{
    MagScene *scene;
    I3dRenderStage *temp_s2;

    temp_s2 = func_0021F7E0(arg1, fparg0);
    scene = arg0->m_scene;
    MagViewParam *projection = &scene->m_view;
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
    rpk->m_active = 1;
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

void S2dMan::playMovie(const char *thePath)
{
    return playMovieSized(thePath, 0x200, 0x180);
}

void S2dMan::playMovieSized(const char *arg1, int arg2, int arg3)
{
    RxMpegPlayer *base;
    char *p;

    base = &D_007B40C0;
    p = (char *)base->m_unk44;
    strcpy(p, arg1);
    func_00181150(base);
    return (void)func_0018154C(base, p, arg2, arg3);
}

extern "C" int func_001928B8(S2dMan *self)
{
    return func_0018176C(&D_007B40C0);
}


int S2dMan::startMovie()
{
    func_00132744(&m_system->m_scene);
    return func_00181644(&D_007B40C0);
}


extern "C" int func_00192904(S2dMan *)
{
    return func_0018173C(&D_007B40C0);
}


int S2dMan::closeMovie()
{
    int temp_v0;

    temp_v0 = func_001816B0(&D_007B40C0);
    if (temp_v0 >= 0) {
        func_00132784(&m_system->m_scene);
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
    arg0->m_texInfo = 0;
    arg0->m_resSlots = 0;
    arg0->m_resNum = 0;
    arg0->m_resUsed = 0;
    arg0->m_readBuf = 0;
    arg0->m_rpkPath[0] = 0;
    arg0->m_models = 0;
    arg0->m_modelNum = 0;
    arg0->m_animSlots = 0;
    arg0->m_animSlotNum = 0;
    arg0->m_texSlots = 0;
    arg0->m_texSlotNum = 0;
}

extern "C" void dtor_7mnuBase(MnuBase *arg0, int arg1)
{
    *(void **)((char *)arg0 + 0x10C) = _vt$7mnuBase;
    term__7mnuBase(arg0);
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
    arg0->m_texInfo = (DogTexInfo *)arg1;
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
    arg0->m_modelNum = arg3;
    memset(arg0->m_models, 0, temp_s3);
    arg0->m_animSlotNum = arg4;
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
    if (arg0->m_modelNum == 0) {
        arg0->m_models = 0;
    }
    if (arg0->m_animSlotNum == 0) {
        arg0->m_animSlots = 0;
    }
    if (arg0->m_texSlotNum == 0) {
        arg0->m_texSlots = 0;
    }
}

extern "C" void term__7mnuBase(MnuBase *arg0)
{
    MnuResSlot *temp_a0;

    if (arg0->m_models != 0) {
        for (int i = 0; i < arg0->m_modelNum; i++) {
            func_00193F98(arg0, i);
        }
        arg0->m_models = 0;
        arg0->m_modelNum = 0;
    }
    if (arg0->m_animSlots != 0) {
        for (int i = 0; i < arg0->m_animSlotNum; i++) {
            func_00194280(arg0, i);
        }
        arg0->m_animSlots = 0;
        arg0->m_animSlotNum = 0;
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
    arg0->m_texInfo = 0;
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
    cam->m_dirty = 1;
    cam->m_pos.m_x = zero;
    cam->m_pos.m_y = zero;
    cam->m_pos.m_z = zero;
    cam->setRot(zero, zero, zero);
    cam->m_fov = fparg1;
    scene = reinterpret_cast<MagScene *>(arg0->m_scene);
    arg0->m_savedFov = scene->m_view.m_unk04;
    func_00131618(scene, fparg0);
}

// Name: Duet 2026-12.
void MnuBase::restoreCamera()
{
    func_00131618(reinterpret_cast<MagScene *>(m_scene), m_savedFov);
    func_001C621C(&D_007812C0);
}

extern "C" void func_00192F68(MnuBase *arg0, I3dRenderStage *arg1)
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
    unsigned long long *temp_v0_3;
    unsigned long long *temp_v0_4;
    unsigned long long *temp_v0_5;
    MagScene *scene;
    DogEntityEx *transform;
    MagViewParam *projection;

    scene = reinterpret_cast<MagScene *>(arg0->m_scene);
    transform = &scene->m_camera;
    transform->transform();
    *reinterpret_cast<Mat64 *>(arg0->m_camMat) = *reinterpret_cast<const Mat64 *>(transform->m_mat);
    projection = &reinterpret_cast<MagScene *>(arg0->m_scene)->m_view;
    temp_f2 = projection->m_unk04 / projection->m_dist;
    arg0->m_projW = (projection->m_maxX - projection->m_minX) * temp_f2;
    arg0->m_projH = (projection->m_maxY - projection->m_minY) * temp_f2;
    func_00237340(mat.m);
    long long a = reinterpret_cast<const Mat64 *>(arg0->m_camMat)->q[6];
    long long b = reinterpret_cast<const Mat64 *>(arg0->m_camMat)->q[7];
    mat.s.r3.p[0] = a;
    mat.s.r3.p[1] = b;
    float y = projection->m_unk04;
    mat.s.r3.f[2] += y;
    func_002377D0(arg0->m_camMat, mat.m, arg0->m_camMat);
    arg0->vfunc07((int)arg1);
    temp_v0_3 = func_00223298(arg1, 0.0f);
    arg0->m_pkt = temp_v0_3;
    temp_v0_4 = func_0021B5A0(temp_v0_3, arg1);
    arg0->m_pkt = temp_v0_4;
    temp_v0_5 = func_0021B550(temp_v0_4, 0x47, 0x5000D);
    arg0->m_pkt = temp_v0_5;
    arg0->m_pkt = func_0021E5A0(temp_v0_5, arg1, 1);
}

extern "C" void func_001930F8(MnuBase *arg0, I3dRenderStage *arg1)
{
    func_002232F0(arg1, func_0021E688(arg0->m_pkt));
    arg0->m_pkt = 0;
    arg0->m_unkAC = 0;
}


extern "C" void mnuBase__vfunc_07(MnuBase *arg0, I3dRenderStage *arg1)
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
    I3dRenderNode *v = func_00223558(arg1, (const Arg223558 *)&q);
    arg0->m_unkAC = v;
    func_00223228(arg1, v);
}

extern "C" void func_00193210(MnuBase *arg0, int arg1)
{
    arg0->m_pkt = func_0021B4F8(arg0->m_pkt, func_0021B260(arg0->m_unkAC, arg0->m_texSlots[arg1].m_unk0C));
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
        arg0->m_pkt = func_0021E488(arg0->m_pkt, arg1->m_uv);
        arg0->m_pkt = func_0021E428(arg0->m_pkt, mat);
        arg0->m_pkt = func_0021E690(arg0->m_pkt, (const u_long128 *)mat[3], (const u_long128 *)arg1->m_color);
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
        arg0->m_pkt = func_0021E488(arg0->m_pkt, arg1->m_uv);
        arg0->m_pkt = func_0021E428(arg0->m_pkt, mat);
        arg0->m_pkt = func_0021E690(arg0->m_pkt, (const u_long128 *)mat[3], (const u_long128 *)arg1->m_color);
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
    if (~manager->m_noiseSaved == 0) {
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

extern "C" void openRpk__7mnuBase(MnuBase *arg0)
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

extern "C" void closeRpk__7mnuBase(MnuBase *arg0)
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


// The loader queue, the model/texture slots and the menu heap. MnuMap::exec
// (unk/MnuPBook.cpp) only matches when these come from another file.
extern "C" void *memmove(void *, const void *, size_t);
struct PBookHeap;
extern PBookHeap *D_0029BFB4;

extern "C" void func_0019397C(MnuBase *arg0, char *arg1, int arg2, int arg3)
{
    MnuResSlot *p;
    int i;
    int count;

    count = arg0->m_resUsed;
    if (count == arg0->m_resNum) {
        return;
    }
    p = arg0->m_resSlots;
    for (i = 0; i < count; i++) {
        if ((p->m_type & 0xF) == (arg2 & 0xF)) {
            if (p->m_slotIdx == arg3) {
                return;
            }
        }
        p++;
    }
    strcpy(p->m_name, arg1);
    p->m_type = arg2;
    p->m_slotIdx = arg3;
    arg0->m_resUsed = arg0->m_resUsed + 1;
}

extern "C" void func_00193E20(MnuBase *, int);
extern "C" void func_00193A1C(MnuBase *arg0)
{
    MnuResSlot *slot;

    for (;;) {
        slot = arg0->m_resSlots;
        if (arg0->m_flags & 4) {
            if (func_001BE564(&arg0->m_fileReader, 1) != 0) {
                return;
            }
            if (arg0->m_flags & 8) {
                func_00193E20(arg0, 0);
                arg0->m_flags &= ~8;
            } else {
                switch (slot->m_type & 0xFU) {
                case 1: {
                    MnuModelSlot *model = &arg0->m_models[slot->m_slotIdx];
                    model->m_data = (char *)slot->m_unk00;
                    func_0022B330((tag_I3rRoot_s *)model->m_data);
                    model->m_size = slot->m_unk04;
                    int n = func_0022B370((tag_I3rRoot_s *)model->m_data);
                    model->allocBuffers(n);
                    func_0021A5B0((tag_I3rRoot_s *)model->m_data, arg0->m_texInfo->m_tex_info, arg0->m_texInfo->m_num_tex);
                    func_0021A700((tag_I3rRoot_s *)model->m_data, (void *)model->m_unk08);
                    break;
                }
                case 2: {
                    MnuAnimSlot *anim = &arg0->m_animSlots[slot->m_slotIdx];
                    anim->m_unk00 = slot->m_unk00;
                    func_0022B518((void *)anim->m_unk00);
                    anim->m_len = (int)(func_0022E958((void *)anim->m_unk00) * 30.0f);
                    break;
                }
                case 4: {
                    MnuTexSlot *tex = &arg0->m_texSlots[slot->m_slotIdx];
                    tex->m_texId = arg0->m_texInfo->loadTM2(slot->m_name, (void *)slot->m_unk00, 0, -1);
                    tex->m_unk00 = slot->m_unk00;
                    tex->m_unk04 = slot->m_unk04;
                    break;
                }
                }
            }
            slot->m_unk00 = 0;
            func_00193E20(arg0, 0);
            memmove(arg0->m_resSlots, arg0->m_resSlots + 1, (arg0->m_resUsed - 1) * sizeof(MnuResSlot));
            arg0->m_resUsed--;
            arg0->m_flags &= ~4;
        }
        if (arg0->m_resUsed == 0) {
            return;
        }
        BedPfh pfh;
        slot = arg0->m_resSlots;
        pfh.setTop(arg0->m_readBuf);
        int idx = pfh.getIndex(slot->m_name);
        slot->m_unk04 = pfh.getFileSize(idx);
        slot->m_unk00 = (int)func_00194588(slot->m_unk04);
        arg0->m_fileReq.m_unk14 = 0;
        arg0->m_fileReq.m_offset = pfh.getFileOffset(idx);
        arg0->m_fileReq.m_size = slot->m_unk04;
        arg0->m_fileReq.m_buf = (void *)slot->m_unk00;
        if (slot->m_type & 0x10) {
            arg0->m_fileReader.func_001BE524(&arg0->m_fileReq, 0);
            arg0->m_flags |= 4;
        } else {
            arg0->m_fileReader.func_001BE524(&arg0->m_fileReq, 1);
            arg0->m_flags |= 4;
            return;
        }
    }
}

extern "C" void func_00193D1C(MnuBase *arg0, int arg1, int arg2)
{
    register MnuResSlot *p PS2_REG("$3");
    register int count PS2_REG("$4");
    int i;

    count = arg0->m_resUsed;
    if (count <= 0) {
        return;
    }
    p = arg0->m_resSlots;
    arg1 &= 0xF;
    i = 1;
    if ((p->m_type & 0xF) == arg1) {
        if (p->m_slotIdx == arg2) {
            arg0->m_flags |= 8;
            return;
        }
    }
    goto test;
    do {
        if ((p->m_type & 0xF) == arg1) {
            if (p->m_slotIdx == arg2) {
                func_00193E20(arg0, i);
                p = &arg0->m_resSlots[i];
                memmove(p, p + 1, (arg0->m_resUsed - i) * 0x30 - 0x30);
                arg0->m_resUsed = arg0->m_resUsed - 1;
                return;
            }
        }
        i++;
    test:
        bool more = i < count;
        p++;
        if (!more) break;
    } while (true);
}

extern "C" void func_00193DFC(MnuBase *arg0)
{
    if (arg0->m_resUsed > 0) {
        arg0->m_resUsed = 1;
        arg0->m_flags = arg0->m_flags | 8;
    }
}


extern "C" void func_00193E20(MnuBase *arg0, int arg1)
{
    MnuResSlot *temp_s0;
    int temp_v0;

    temp_s0 = &arg0->m_resSlots[arg1];
    temp_v0 = temp_s0->m_unk00;
    if (temp_v0 != 0) {
        func_00194688((char *)temp_v0);
        temp_s0->m_unk00 = 0;
    }
    temp_s0->m_unk04 = 0;
    temp_s0->m_name[0] = 0;
    temp_s0->m_type = 0;
    temp_s0->m_slotIdx = -1;
}

extern "C" int func_00193E7C(MnuBase *arg0, int arg1, int *arg2)
{
    if (arg0->m_readBuf == 0) {
        return 0;
    }
    if (arg0->m_flags & 4) {
        return 0;
    }

    BedPfh pfh;
    pfh.setTop(arg0->m_readBuf);
    int idx = pfh.getIndex((const char *)arg1);
    int size = pfh.getFileSize(idx);
    int result = (int)func_00194588(size);
    arg0->m_fileReq.m_unk14 = 0;
    arg0->m_fileReq.m_offset = pfh.getFileOffset(idx);
    arg0->m_fileReq.m_size = size;
    arg0->m_fileReq.m_buf = (void *)result;
    arg0->m_fileReader.func_001BE524(&arg0->m_fileReq, 0);
    if (arg2 != 0) {
        *arg2 = size;
    }
    return result;
}

extern "C" void func_00193F74(int arg0, int arg1)
{
    if (arg1 != 0) {
        func_00194688((char *)arg1);
    }
}


extern "C" void func_00193F98(MnuBase *arg0, int arg1)
{
    MnuModelSlot *temp_s0;
    char *temp_v0;

    temp_s0 = (MnuModelSlot *)((arg1 << 5) + (int)arg0->m_models);
    temp_v0 = temp_s0->m_data;
    if (temp_v0 != 0) {
        func_00193F74((int)arg0, (int)temp_v0);
        func_00194688((char *)temp_s0->m_unk04);
        memset((void *)temp_s0, 0, 0x20);
    }
}

extern "C" void func_00193FEC(MnuBase *arg0, int arg1, int arg2)
{
    register int temp_a1 PS2_REG("$5");
    register int temp_a2 PS2_REG("$6");
    MnuAnimSlot *temp_s3;
    MnuModelSlot *temp_s1;
    int temp_v0;
    int temp_a0;
    int var_s2;

    var_s2 = 0;
    temp_a1 = arg1 << 5;
    temp_a2 = arg2 << 4;
    temp_s3 = (MnuAnimSlot *)((char *)arg0->m_animSlots + temp_a2);
    temp_s1 = (MnuModelSlot *)((char *)arg0->m_models + temp_a1);
    temp_v0 = func_0022B6F8((void *)temp_s3->m_unk00);
    *(short *)temp_s1->m_unk10 = temp_v0;
    if (temp_v0 > 0) {
        do {
            short *out;
            temp_a0 = func_0022B3D8(temp_s1->m_data,
                                      func_0022B730((void *)temp_s3->m_unk00, var_s2));
            out = (short *)(var_s2 * 2 + temp_s1->m_unk10 + 2);
            var_s2++;
            if (temp_a0 >= 0) {
                out[0] = temp_a0;
            } else {
                out[0] = -1;
            }
        } while (var_s2 < temp_v0);
    }
}

extern "C" int func_001940A4(MnuBase *arg0, int arg1, int arg2)
{
    MnuResSlot *p;
    int i;
    int cap;
    int limit;

    cap = arg0->m_modelNum;
    limit = arg2 + 1;
    if (cap < limit) {
        limit = cap;
    }
    for (; arg1 < limit; arg1++) {
        if (arg0->m_models[arg1].m_data != 0) {
            continue;
        }
        i = 0;
        p = arg0->m_resSlots;
        for (; i < arg0->m_resUsed; i++) {
            if ((p->m_type & 0xF) == 1) {
                if (p->m_slotIdx == arg1) {
                    break;
                }
            }
            p++;
        }
        if (i == arg0->m_resUsed) {
            return arg1;
        }
    }
    return -1;
}

extern "C" int func_00194148(MnuBase *arg0, int arg1, int arg2)
{
    MnuModelSlot *src;
    MnuModelSlot *dst;

    if (arg0->m_models[arg2].m_data == 0) {
        return 0;
    }
    if (func_001940A4(arg0, arg1, arg1) != arg1) {
        return 0;
    }
    src = &arg0->m_models[arg2];
    dst = &arg0->m_models[arg1];
    func_0022B350((tag_I3rRoot_s *)src->m_data);
    dst->m_data = (char *)func_00194588(src->m_size);
    memcpy(dst->m_data, src->m_data, (unsigned int)src->m_size);
    func_0022B330((tag_I3rRoot_s *)dst->m_data);
    dst->m_size = src->m_size;
    int n = func_0022B370((tag_I3rRoot_s *)dst->m_data);
    dst->allocBuffers(n);

    func_0021A5B0((tag_I3rRoot_s *)dst->m_data, arg0->m_texInfo->m_tex_info, arg0->m_texInfo->m_num_tex);
    func_0021A700((tag_I3rRoot_s *)dst->m_data, (void *)dst->m_unk08);
    func_0022B330((tag_I3rRoot_s *)src->m_data);
    return 1;
}

extern "C" void func_00194280(MnuBase *arg0, int arg1)
{
    MnuAnimSlot *temp_s0;
    int temp_v0;

    temp_s0 = (MnuAnimSlot *)((arg1 * 0x10) + (int)arg0->m_animSlots);
    temp_v0 = temp_s0->m_unk00;
    if (temp_v0 != 0) {
        func_00193F74((int)arg0, temp_v0);
        memset((void *)temp_s0, 0, 0x10);
    }
}

extern "C" int func_001942CC(MnuBase *arg0, int arg1, int arg2)
{
    MnuResSlot *p;
    int i;
    int cap;
    int limit;

    cap = arg0->m_animSlotNum;
    limit = arg2 + 1;
    if (cap < limit) {
        limit = cap;
    }
    for (; arg1 < limit; arg1++) {
        if (arg0->m_animSlots[arg1].m_unk00 != 0) {
            continue;
        }
        i = 0;
        p = arg0->m_resSlots;
        for (; i < arg0->m_resUsed; i++) {
            if ((p->m_type & 0xF) == 2) {
                if (p->m_slotIdx == arg1) {
                    break;
                }
            }
            p++;
        }
        if (i == arg0->m_resUsed) {
            return arg1;
        }
    }
    return -1;
}

extern "C" void func_00194370(MnuBase *arg0, int arg1)
{
    MnuTexSlot *temp_s0;

    if (func_001943D8(arg0, arg1) != 0) {
        temp_s0 = &arg0->m_texSlots[arg1];
        arg0->m_texInfo->releaseTex(temp_s0->m_texId);
        func_00193F74((int)arg0, temp_s0->m_unk00);
        temp_s0->m_unk00 = 0;
        temp_s0->m_unk04 = 0;
        temp_s0->m_texId = -1;
    }
}


extern "C" int func_001943D8(MnuBase *arg0, int arg1)
{
    int var_a0;
    MnuTexSlot *temp_v1;

    temp_v1 = &arg0->m_texSlots[arg1];
    var_a0 = 0;
    if (temp_v1->m_unk00 != 0) {
        var_a0 = ~temp_v1->m_texId != 0;
    }
    return var_a0;
}


extern "C" int func_00194404(MnuBase *arg0, int arg1, int arg2)
{
    register MnuBase *self PS2_REG("$17");
    register int limit PS2_REG("$18");
    register int i PS2_REG("$5");
    register int count PS2_REG("$6");
    MnuResSlot *p;
    int idx;

    idx = arg1;
    self = arg0;
    limit = arg2 + 1;
    if (self->m_texSlotNum < limit) {
        limit = self->m_texSlotNum;
    }
    while (idx < limit) {
        if (func_001943D8(self, idx) == 0) {
            count = self->m_resUsed;
            i = 0;
            p = self->m_resSlots;
            while (i < count) {
                if ((p->m_type & 0xF) == 4) {
                    if (p->m_slotIdx == idx) {
                        break;
                    }
                }
                i++;
                p++;
            }
            if (i == self->m_resUsed) {
                return idx;
            }
        }
        idx++;
    }
    return -1;
}

struct PBookHeapEnt {
    char *top;
    unsigned int size;
    int flags;
    int unk;
};

struct PBookHeap {
    PBookHeapEnt entries[0x80];
    char data[0x100000];
};

void pbookHeapCreate()
{
    PBookHeap *temp_v0;

    temp_v0 = (PBookHeap *)((BedMemory *)&D_006E9800)->alloc(sizeof(PBookHeap), -1);
    D_0029BFB4 = temp_v0;
    memset(temp_v0, 0, sizeof(PBookHeap));
    D_0029BFB4->entries[0].top = D_0029BFB4->data;
    D_0029BFB4->entries[0].size = 0x100000;
    D_0029BFB4->entries[0].flags = 1;
}


void pbookHeapDestroy()
{
    if (D_0029BFB4 != 0) {
        ((BedMemory *)&D_006E9800)->free(D_0029BFB4);
        D_0029BFB4 = 0;
    }
}

extern "C" char *func_00194588(unsigned int size)
{
    PBookHeapEnt *p;
    PBookHeapEnt *best;
    unsigned int bestdiff;
    int i;

    size = (size + 0xF) >> 4 << 4;
    p = D_0029BFB4->entries;
    best = 0;
    bestdiff = -1;
    for (i = 0x7F; i >= 0; i--, p++) {
        if ((p->flags & 3) == 1 && p->size >= size && (best == 0 || p->size - size < bestdiff)) {
            bestdiff = p->size - size;
            best = p;
        }
    }
    if (best == 0) {
        return 0;
    }
    if (bestdiff != 0) {
        p = D_0029BFB4->entries;
        i = 0;
        if (((p->flags ^ 1) & 1) == 0) {
            do {
                i++;
                p++;
                if (i >= 0x80) {
                    break;
                }
            } while (((p->flags ^ 1) & 1) == 0);
        }
        if (i == 0x80) {
            return 0;
        }
        p->top = best->top;
        p->flags = 3;
        p->size = size;
        best->top += size;
        best->size -= size;
    } else {
        p = best;
        p->flags |= 2;
    }
    return p->top;
}

extern "C" void func_00194688(char *arg0)
{
    PBookHeapEnt *p = D_0029BFB4->entries;
    for (int i = 0; i < 0x80; i++, p++) {
        if ((p->flags & 3) == 3 && p->top == arg0) {
            p->flags &= ~2;
            break;
        }
    }
}

extern "C" void func_001946E4()
{
    PBookHeapEnt *p;
    PBookHeapEnt *q;
    int i;
    int j;

    i = 0;
    p = D_0029BFB4->entries;
    do {
        if ((p->flags & 3) == 1) {
            do {
                j = i + 1;
                q = p + 1;
                while (j < 0x80) {
                    if ((q->flags & 3) == 1) {
                        if ((unsigned int)p->top + p->size == (unsigned int)q->top) {
                            p->size += q->size;
                            q->flags = 0;
                            break;
                        }
                        if ((unsigned int)q->top + q->size == (unsigned int)p->top) {
                            p->top = q->top;
                            p->size += q->size;
                            q->flags = 0;
                            break;
                        }
                    }
                    j++;
                    q++;
                }
            } while (j < 0x80);
        }
        i++;
        p++;
    } while (i < 0x7F);
}

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7D20);
