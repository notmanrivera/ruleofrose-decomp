// S2dBg: the menus' full-screen background pictures ("data/mnurpk/s2dgen.rpk").
#include "spr/sprtexture.h"
#include "mag/magsystem.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogtexinfo.h"
#include "sdk/string.h"
extern "C" {
int func_0018BCC0(MnuRpk *, int);
int func_0018BD94(MnuRpk *);
int func_0018C068(MnuRpk *);
int func_0018C130(MnuRpk *);
void func_0018C190(MnuRpk *, MnuRpkInitEnt *);
void func_0018F1F4(MnuRpk *, int, int, int, int, int, int *, int *);
void func_0018F41C(MnuRpk *, int, int);
}
extern "C" {
int func_00191054(S2dBg *arg0);
void func_00191098(S2dBg *arg0);
int func_001910D0(S2dBg *arg0);
int func_00191124(S2dBg *arg0);
int func_00191158(S2dBg *arg0);
int func_00191174(S2dBg *arg0);
void func_00191248(S2dBg *arg0);
int func_00191258(S2dBg *arg0);
int func_00191278(S2dBg *arg0);
int func_001912A0(S2dBg *arg0);
int func_001913C4(S2dBg *arg0, int arg1, const char *arg2);
void func_0019143C(S2dBg *arg0, int arg1, int arg2);
void func_00191478(S2dBg *arg0, int arg1, int arg2);
}
extern int D_00299990[];
extern int D_002999B0[];

// Names of the pictures, set one by one before the file is read.
extern char D_0029A180[7][0x40];

// Sprite tables of the menu file: picture cells, key frames, tracks and the
// sprites they make up (mnu/mnucommon.h).
MnuRpkEntry D_00299C60[] = {
    { -1, D_0029A180[0], "sgbg00_tcc", 0, 1, 0 },
    { -1, D_0029A180[1], "sgbg01_tcc", 0, 1, 0 },
    { -1, D_0029A180[2], "sgbg02_tcc", 0, 1, 0 },
    { -1, D_0029A180[3], "sgbg03_tcc", 0, 1, 0 },
    { -1, D_0029A180[4], "sgbg04_tcc", 0, 1, 0 },
    { -1, D_0029A180[5], "sgbg05_tcc", 0, 1, 0 },
    { -1, D_0029A180[6], "sgbg06_tcc", 0, 1, 0 },
    { -1, "", "", 0, 0, 0 },
};

MnuSprCell D_00299D20[] = {
    { 0, 0x0, 0x0, 0x2000, 0x1C00 },
    { 1, 0x0, 0x0, 0x2000, 0x1C00 },
    { 2, 0x0, 0x0, 0x2000, 0x1C00 },
    { 3, 0x0, 0x0, 0x2000, 0x1C00 },
    { 4, 0x0, 0x0, 0x2000, 0x1C00 },
    { 5, 0x0, 0x0, 0x2000, 0x1C00 },
    { 6, 0x0, 0x0, 0x2000, 0x1C00 },
};

MnuSpriteKey D_00299DB0[] = {
    { { 0x6 }, { 0, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299DE8[] = {
    { { 0x6 }, { 1, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299E20[] = {
    { { 0x6 }, { 2, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299E58[] = {
    { { 0x6 }, { 3, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299E90[] = {
    { { 0x6 }, { 4, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299EC8[] = {
    { { 0x6 }, { 5, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_00299F00[] = {
    { { 0x6 }, { 6, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteTrack D_00299F38[] = {
    { 0, -1, D_00299DB0 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F50[] = {
    { 0, -1, D_00299DE8 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F68[] = {
    { 0, -1, D_00299E20 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F80[] = {
    { 0, -1, D_00299E58 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299F98[] = {
    { 0, -1, D_00299E90 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299FB0[] = {
    { 0, -1, D_00299EC8 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_00299FC8[] = {
    { 0, -1, D_00299F00 },
    { -1, -1, 0 },
};

MnuRpkInitEnt D_00299FE0[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F38 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F50 },
    { 2, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F68 },
    { 3, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F80 },
    { 4, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299F98 },
    { 5, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299FB0 },
    { 6, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 32000 }, D_00299FC8 },
    { -1, 0, 0, 0, 0, 1, 0, 1, 0, { 0, 0, 0 }, 0 },
};

char D_0029A180[7][0x40];

S2dBg::S2dBg()
{
    func_00191054(this);
}

S2dBg::~S2dBg()
{
    func_00191158(this);
    if (m_open == 1) {
        func_00191098(this);
    }
}

extern "C" int func_00191054(S2dBg *arg0)
{
    arg0->m_active = 0;
    arg0->m_open = 0;
    arg0->m_loadState = 0;
    return 0;
}

extern "C" int func_00191068(S2dBg *arg0, DogTexInfo *arg1)
{
    arg0->m_texInfo = arg1;
    func_00191124(arg0);
    arg0->m_open = 1;
    return 1;
}

extern "C" void func_00191098(S2dBg *arg0)
{
    if (arg0->m_open != 0) {
        func_00191158(arg0);
        arg0->m_open = 0;
    }
}

extern "C" int func_001910D0(S2dBg *arg0)
{
    return arg0->m_open;
}

void S2dBg::live()
{
    this->m_frame = (int) (this->m_frame + 1);
    func_00191174(this);
}

void S2dBg::render(tag_I3dRenderStage_s *arg1)
{
    if (arg1) {
        MnuRpk *rpk = &this->m_rpk;
        rpk->m_renderCtx[0] = arg1;
        func_0018BD94(rpk);
    }
}

extern "C" int func_00191124(S2dBg *arg0)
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

extern "C" int func_00191158(S2dBg *arg0)
{
    if (arg0->m_active == 0) {
        return -1;
    }
    arg0->m_active = 0;
    return 0;
}

extern "C" int func_00191174(S2dBg *arg0)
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
        func_00191248(arg0);
        break;
    case 4:
        if (arg0->m_unk3C == 0) {
            temp_v0 = func_00191278(arg0);
            switch (temp_v0) {
            case 0:
                break;
            case 1:
                arg0->m_state = 6U;
                break;
            }
        }
        func_00191258(arg0);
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
        arg0->m_unk40 = 0;
        break;
    }
    return var_s1;
}

extern "C" void func_00191248(S2dBg *arg0)
{
    arg0->m_system = MagSystem::m_current_system;
}

extern "C" int func_00191258(S2dBg *arg0)
{
    func_001912A0(arg0);
    return 0;
}

extern "C" int func_00191278(S2dBg *arg0)
{
    int v = arg0->m_unk40;

    if (v != 3) {
        if (v < 4) {
            if (v == 0) {
                arg0->m_unk40 = 3;
            }
        }
    }
    return 0;
}

extern "C" int func_001912A0(S2dBg *arg0)
{
    int i;
    unsigned int temp_v1;
    MnuRpk *temp_s1;

    temp_v1 = arg0->m_loadState;
    switch (temp_v1) {
    case 0:
        break;
    case 1:
        for (i = 0; i < 7; i++) {
            D_00299C60[i].m_id = -1;
        }
        arg0->m_loadState = 2U;
        break;
    case 2:
        break;
    case 3:
    {
        func_0018BCC0(&arg0->m_rpk, 7);
        DogTexInfo *val = arg0->m_texInfo;
        SprTexture *sub = (SprTexture *)&arg0->m_rpk.m_loader;
        sub->m_texInfo = val;
        func_0018F808(sub, D_00299C60, "data/mnurpk/s2dgen.rpk", 1);
        arg0->m_loadState = 4U;
        break;
    }
    case 4:
        temp_s1 = &arg0->m_rpk;
        if (func_0018FEBC((SprTexture *)&arg0->m_rpk.m_loader) != 0) {
            temp_s1->m_tbl = D_00299D20;
            func_0018C190(temp_s1, D_00299FE0);
            temp_s1->m_active = 1;
            arg0->m_loadState = 5U;
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        arg0->m_loadState = 8U;
    case 8:
        func_0018C130(&arg0->m_rpk);
        arg0->m_loadState = 0U;
        break;
    default:
        break;
    }
    func_0018C068(&arg0->m_rpk);
    return 0;
}

extern "C" int func_001913C4(S2dBg *arg0, int arg1, const char *arg2)
{
    if (arg1 >= 7) {
        return -1;
    }
    char *dst = D_0029A180[arg1];
    *dst = 0;
    strcpy(dst, arg2);
    D_00299C60[arg1].m_id = arg1;
    D_00299C60[arg1 + 1].m_id = -1;
    return 0;
}

extern "C" void func_0019143C(S2dBg *arg0, int arg1, int arg2)
{
    func_0018F1F4(&arg0->m_rpk, arg1, 1, arg2, 0, -1, D_002999B0, D_00299990);
}

extern "C" void func_00191478(S2dBg *arg0, int arg1, int arg2)
{
    func_0018F41C(&arg0->m_rpk, arg1, arg2);
}

