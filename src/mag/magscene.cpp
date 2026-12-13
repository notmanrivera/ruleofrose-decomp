#include "ror.h"
#include "include_asm.h"
#include "mag/magscene.h"
#include "mag/maglifewindow.h"
#include "dog/dogtexinfo.h"
#include "mw/i3dpicture.h"
#include "utl/utltm2.h"
#include "bed/bedmemory.h"
#include "unk/S2dMan.h"
#include "sdk/math.h"
struct MagLifePC;
extern "C" float func_002337E0(const float *, const float *, const float *, float *);
void vecNormalize(float *v);
extern "C" void func_00130258(MagLifeWindow *w, int a, int b, const char *str, int d);
extern const char D_002ED4B8[];
extern "C" void live__10MagLifeBwn(MagLifeBwn *);
extern "C" void MagLifeBwnCtrl__vfunc_02(void *);
extern "C" float func_00133454(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
extern BedMemory D_006E9800;
extern "C" void func_00176C50(void *);
extern "C" void func_00138804(MagScene *);
void pbookHeapDestroy();                 // unk/MnuPBook.cpp
class MagScene;
extern "C" void func_001311F4(MagScene *, int *);
struct MagLifeBase {
    unsigned char m_unk00[0x14];
    void *m_vtbl;
    unsigned char m_unk18[0x68];
};
struct MagLifeTest : public MagLifeBase {
    int m_unk80;
    int m_unk84;
    MagLifeTest() asm("func_0013114C");
};
extern "C" void func_0011A888(MagLifeTest *);
extern "C" char _vt$11MagLifeTest[];
extern const char D_002ED4A0[];
extern const char D_002ED680[];

#undef ASSERT_FILE
#define ASSERT_FILE D_002ED4A0
#define MAX_WINDOW 4

extern const char D_002ED4A0[];     // "mag/magscene.cpp"
extern const char D_002ED680[];     // "winNo >= 0 && winNo < MAX_WINDOW"
extern const char D_002ED6A8[];     // "theN >= 0 && theN < MAX_WINDOW"

extern "C" void func_00130214(MagLifeWindow *w, int a, int b);
extern "C" void func_00130230(MagLifeWindow *w, int a, int b, int c);
extern "C" void func_0012FCA8(MagLifeWindow *w, int a, int b, int c, int d);
extern "C" void func_0012FD30(MagLifeWindow *w, int a);
extern "C" void func_0012FD88(MagLifeWindow *w, int a);
extern "C" void func_0012FDDC(MagLifeWindow *w, int a);
extern "C" void func_0012FE68(MagLifeWindow *w, int a, int b, int c);
extern "C" void func_0012FEF8(MagLifeWindow *w, int a, int b, int c);
extern "C" void func_001BEBEC(void *thePage, void *theArg);
extern "C" void func_001BFF28(void *thePage, int theA);
extern "C" void func_001BFF5C(void *thePage, int theA);
extern "C" void func_001BFF64(void *thePage, int theA);
extern "C" void func_001C047C(void *thePage, int theA);
extern "C" void setActor__9MagLifePCP8DogActorii(MagLifePC *, DogActor *, int, int);
extern "C" void setActor__10MagLifeBwnP8DogActorii(void *theBwn, DogActor *theActor, int theNo, int theType);
extern "C" void func_0011DD40(MagLifePC *);
extern "C" void func_00132430(MagScene *self, int theNo);
extern "C" void transform__11DogEntityEx(void *theCamera);
extern const char D_002ED570[];
extern const char D_002ED580[];
extern "C" void func_00133144(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD);
extern "C" void func_001331F4(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD);
extern "C" void func_0012F790(void *theFader, void *theTexInfo);
extern "C" void func_0012FC80(void *theFader, float theMagnify, int theA);
extern "C" void func_0012F518(void *theFader, void *theTexInfo, const char *theName);
extern "C" void func_0012F7F4(void *theFader, int theA, int theB);
extern "C" void clear__9FntCanvas(void *thePage);
extern "C" void func_001BFE30(void *thePage, int theA);
extern "C" void func_0013F07C(MagScene *self);
// mw/i3d.h:76 declares func_00219A98 with 2 args for dog/dogtexinfo.cpp:742,
// while mw/i3d.cpp:178 and mag/magscene.cpp pass 1 arg (pPicture).
extern "C" void updatePicture(void *thePicture) asm("func_00219A98");
extern "C" void func_001305EC(MagLifeWindow *w, int a, int b);
extern "C" void func_0011AF04(void *thePC);
extern "C" void message__9MagLifePCiiPv(void *thePC, int theA, int theB, void *theC);
extern "C" void func_0012C9C0(void *thePC);

MagLifeTest::MagLifeTest()
{
    func_0011A888(this);
    m_vtbl = _vt$11MagLifeTest;
    m_unk80 = 0;
    m_unk84 = 0;
}

extern "C" void func_00131184(MagScene *arg0, int arg1, int arg2, int arg3)
{
    int arr[8];
    arr[0] = arg3 ? 4 : 0;
    arr[1] = 2;
    arr[2] = arg1;
    arr[5] = arg2;
    func_001311F4(arg0, arr);
}

extern "C" void func_001311BC(MagScene *arg0, int arg1, int arg2, int arg3)
{
    int arr[8];
    arr[0] = arg3 ? 4 : 0;
    arr[1] = 6;
    arr[2] = arg1;
    arr[5] = arg2;
    func_001311F4(arg0, arr);
}

// D_002ED478: the end of mag/maglifetest's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED4A0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED4B8);

extern "C" int func_00131550(MagScene *);
extern "C" void func_0012F060(void *, void *);
extern "C" void func_0012F080(void *);
extern "C" int func_0012F2F0(void *, DogTexInfo *, int);
extern "C" void func_0012F824(void *, void *);

struct MagFadeReq24 {
    int m_type;
    int m_cmd;
    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
};

struct MagFaderView : public MagLife {
    int m_time;
    int m_count;
    int m_unk38;
};

extern "C" void func_001311F4(MagScene *self, int *theParam)
{
    MagFadeReq24 *req = (MagFadeReq24 *)theParam;
    int curType = self->m_fade_type;
    switch (req->m_cmd) {
    case 2:
    case 3:
        if (func_00131550(self) == 3) {
            return;
        }
        break;
    case 6:
    case 7:
        if (func_00131550(self) == 4) {
            return;
        }
        break;
    }
    if (req->m_cmd == 0) {
        switch (curType) {
        case 0:
        case 4:
            func_0012F080(&self->m_color_fader);
            break;
        case 1:
        case 2:
            func_0012F790(&self->m_tex_fader, &self->m_tex_info);
            self->m_life_man.remove(&self->m_tex_fader);
            break;
        default:
#line 201
            ASSERT_S(0, D_002ED4B8);
            break;
        }
    } else {
        int type = curType;
        if (type >= 0 && type != req->m_type) {
            func_0012F790(&self->m_tex_fader, &self->m_tex_info);
            self->m_life_man.remove(&self->m_tex_fader);
            type = -1;
        }
        if (type < 0) {
            if (req->m_type >= 0) {
                switch (req->m_type) {
                case 0: {
                    MagFaderView *f = (MagFaderView *)&self->m_color_fader;
                    f->m_unk38 = 0;
                    f->m_unk10 = req->m_unk14;
                    break;
                }
                case 4: {
                    MagFaderView *f = (MagFaderView *)&self->m_color_fader;
                    f->m_unk38 = 0xFF;
                    f->m_unk10 = req->m_unk14;
                    break;
                }
                case 1: {
                    MagLife *f = &self->m_tex_fader;
                    func_0012F2F0(f, &self->m_tex_info, 0);
                    f->m_unk10 = req->m_unk14;
                    break;
                }
                case 2: {
                    MagLife *f = &self->m_tex_fader;
                    func_0012F2F0(f, &self->m_tex_info, 0);
                    f->m_unk10 = req->m_unk14;
                    break;
                }
                case 3: {
                    MagLife *f = &self->m_tex_fader;
                    func_0012F2F0(f, &self->m_tex_info, 0);
                    f->m_unk10 = req->m_unk14;
                    break;
                }
                default:
#line 247
                    ASSERT_S(0, D_002ED4B8);
                    break;
                }
            }
        }
        switch (req->m_type) {
        case 0:
        case 4:
            func_0012F060(&self->m_color_fader, req);
            break;
        case 1:
        case 2:
            func_0012F824(&self->m_tex_fader, req);
            if (self->m_life_man.indexOf(&self->m_tex_fader) < 0) {
                self->m_life_man.add(&self->m_tex_fader, 0x8003);
            }
            break;
        default:
#line 269
            ASSERT_S(0, D_002ED4B8);
            break;
        }
    }
    *(MagFadeReq24 *)&self->m_fade_type = *req;
    if (req->m_cmd == 0) {
        self->m_fade_type = -1;
    }
}

extern "C" int func_00131550(MagScene *self)
{
    int mode;
    switch (self->m_fade_type) {
    case 0:
    case 4:
        mode = self->m_color_fader.m_unk00;
        break;
    case 1:
    case 2:
        mode = self->m_tex_fader.m_unk00;
        break;
    default:
        return 0;
    }
    switch (mode) {
    case 1:
    case 5:
        return 2;
    case 2:
    case 3:
        return 3;
    case 6:
    case 7:
        return 4;
    case 4:
        return 5;
    case 8:
        return 6;
    }
    return 0;
}

extern "C" int func_00131608(MagScene *self)
{
    return self->m_unk41880;
}


extern "C" void func_00131618(MagScene *arg0, float fparg0)
{
    arg0->m_unk2AA4C = fparg0;
    arg0->m_unk2AA48 = arg0->m_unk2AA10;
    arg0->m_unk2AA14 = fparg0;
}

extern "C" void func_0013164C(MagScene *self)
{
    return func_0011AF04(&self->m_pc);
}


extern "C" void func_0013166C(MagScene *self, int theA, int theB)
{
    return message__9MagLifePCiiPv(&self->m_pc, theA, theB, 0);
}


extern "C" void func_00131690(MagScene *self)
{
    func_0012C9C0(&self->m_pc);
}


void MagScene::func_001316B8(int theNo, int theType)
{
    BedSubMode *sub = &m_sub_mode;
    m_pc_actor_no = theNo;
    m_pc_type = theType;
    if (theNo >= 0) {
        setActor__9MagLifePCP8DogActorii(&m_pc, &m_actor[theNo], theNo, theType);
        m_unk29120[theNo] |= 0x60;
        func_0011DD40(&m_pc);
        ((int *)sub)[0] = 1;
        ((int *)sub)[1] = -1;
    } else {
        setActor__9MagLifePCP8DogActorii(&m_pc, 0, theNo, theType);
        ((int *)sub)[1] = -1;
        ((int *)sub)[0] = 0;
    }
}


void MagScene::func_00131790(int theNo, int theType)
{
    m_bwn_actor_no = theNo;
    if (theNo >= 0) {
        setActor__10MagLifeBwnP8DogActorii(&m_bwn, &m_actor[theNo], theNo, theType);
        MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)&m_bwn_ctrl;
        ctrl->m_bwn = &m_bwn;
        ctrl->m_unk74 = &m_pc;
    } else {
        setActor__10MagLifeBwnP8DogActorii(&m_bwn, 0, -1, 0);
        MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)&m_bwn_ctrl;
        ctrl->m_bwn = 0;
        ctrl->m_unk74 = 0;
    }
}


INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED500);

// NON_MATCHING: 19/125 differ (size 0x1F4, game 0x1E8), 13 edits
#ifdef NON_MATCHING
extern "C" void func_0021A120(void *);
extern unsigned int D_002ED500[];
struct MagFog32 {
    long64 m_w[4];
};
// Offsets are within the block; it lives at MagScene +0x2AA90 (m_unk2AA90).
struct MagFogBlock {
    unsigned char m_unk00[0x40];    // +0x00 (MagScene +0x2AA90)
    unsigned char m_unk40;          // +0x40 (MagScene +0x2AAD0)
    unsigned char m_unk41;          // +0x41 (MagScene +0x2AAD1)
    unsigned char m_unk42[0xE];     // +0x42 (MagScene +0x2AAD2)
    MagFog32 m_fog[4];              // +0x50 (MagScene +0x2AAE0..+0x2AB5F)
    int m_unkD0;                    // +0xD0 (MagScene +0x2AB60)
    int m_unkD4;                    // +0xD4 (MagScene +0x2AB64)
};

void MagScene::func_00131840()
{
    func_0021A120(&((MagFogBlock *)m_unk2AA90)->m_fog[0]);
    ((MagFogBlock *)m_unk2AA90)->m_fog[1] = ((MagFogBlock *)m_unk2AA90)->m_fog[2] = ((MagFogBlock *)m_unk2AA90)->m_fog[3] = ((MagFogBlock *)m_unk2AA90)->m_fog[0];
    ((MagFogBlock *)m_unk2AA90)->m_unkD4 = 0;
    ((MagFogBlock *)m_unk2AA90)->m_unkD0 = 0;
    func_0013F4D0(-1);
    m_life_man.init();
    m_tex_info.create(0x100);
    m_tex_info.func_00116B5C(D_002ED500, "shadow01");
    ((MagFogBlock *)m_unk2AA90)->m_unk41 = 3;
    ((MagFogBlock *)m_unk2AA90)->m_unk40 = 1;
    struct MagMapElem {
        int m_unk00;
        int m_unk04;
        int m_unk08;
        int m_unk0C;
        unsigned char m_pad10[0x510];
    };
    struct MagSceneMapArr {
        unsigned char m_pad[0x29A30];
        MagMapElem m_map[4];
    };
    for (int i = 0; i < 4; i++) {
        ((MagSceneMapArr *)this)->m_map[i].m_unk00 = -1;
        ((MagSceneMapArr *)this)->m_map[i].m_unk08 =
            ((MagSceneMapArr *)this)->m_map[i].m_unk04 =
            ((MagSceneMapArr *)this)->m_map[i].m_unk0C = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscene", func_00131840__8MagScene);
#endif

extern "C" void func_00137330(MagScene *);
extern "C" Tm2Picture *func_00104E64(Tm2Header *h, int theN);
extern "C" int func_001BEDC0(MagWindowPage *arg0, void *arg1, int arg2, int arg3, int arg4);

void MagScene::func_00131A28()
{
    func_00137330(this);
    tag_I3dTexInfo_s *texInfo = m_tex_info.m_tex_info;
    for (int i = 0; i < 4; i++) {
        void *p = ((I3dPicture *)texInfo[m_font_tex[i]].pPicture)->m_pixels;
#line 554
        ASSERT(p);
        DogTexData *d = &m_tex_info.m_tex_data[m_font_tex[i]];
        Tm2Picture *pic = func_00104E64((Tm2Header *)d->m_data, 0);
        if (pic->ImageType == 5) {
            func_001BEDC0(&m_fnt_man[i], p, 0x200, 0x100, 8);
        } else {
            func_001BEDC0(&m_fnt_man[i], p, 0x200, 0x100, 4);
        }
    }
    m_unk854E0 = this;
    m_unk854E8 = this;
}

struct MagShadowParam {
    float m_v[14];
};
extern const MagShadowParam D_002ED538;
extern "C" int func_00191068(void *, DogTexInfo *);
extern "C" int func_00190B70(void *, DogTexInfo *);
extern "C" int func_00191588(S2dMes *, DogTexInfo *);
extern "C" int func_00176AFC(void *, I3dDraw *, MagScene *);
void pbookHeapCreate();                  // unk/MnuPBook.cpp

struct MagLife418F0 : public MagLife {
    int m_unk30;
    int m_unk34;
};

int MagScene::func_00131B90(I3dDraw *theDraw)
{
    *(MagShadowParam *)&m_unk2AA10 = D_002ED538;
    *(MagShadowParam *)&m_unk2AA48 = D_002ED538;
    ((float *)m_unk2AA68)[6] = -1.0f;
    m_unk2AA60 = D_002ED538.m_v[6] * m_opt_shadow_offset;
    m_unk2AA64 = D_002ED538.m_v[7] * m_opt_shadow_offset;
    func_0013F4D0(-1);
    m_pc.m_scene = this;
    m_menu_no = -1;
    m_menu_ret = -1;
    m_bwn.m_scene = this;
    ((MagLife *)&m_bwn_ctrl)->m_scene = this;
    MagLife *s1 = (MagLife *)&m_unk418C0[0x9A0];
    func_00191068(s1, &m_tex_info);
    s1->m_unk10 = 7;
    m_life_man.add(s1, 0x8000);
    MagLife418F0 *s418F0 = (MagLife418F0 *)&m_unk418C0[0x30];
    s418F0->m_unk34 = ((int *)m_unk0290C)[1];
    m_life_man.add(s418F0, 0x8004);
    MagLife *s3 = (MagLife *)&m_unk418C0[0x70];
    func_00190B70(s3, &m_tex_info);
    s3->m_unk10 = 7;
    m_life_man.add(s3, 0x8006);
    m_life_man.add(&m_color_fader, 0x8008);
    S2dMes *s4 = &m_s2dMes;
    func_00191588(s4, &m_tex_info);
    s4->m_unk10 = 7;
    m_life_man.add(s4, 0x800A);
    func_00176AFC(m_eff_man, theDraw, this);
    ((S2dMan *)m_s2d_man)->open(theDraw, this);
    BedSubMode *sub = &m_sub_mode;
    ((int *)sub)[1] = -1;
    ((int *)sub)[0] = 0;
    m_fade_type = -1;
    pbookHeapCreate();
    *(int *)m_unk0229C = 0;
    return 1;
}

void func_00131F6C(void) {
}

extern "C" void func_00131F74(MagScene *self)
{
    func_00176C50(self->m_eff_man);
    ((S2dMan *)self->m_s2d_man)->close();
    if (self->m_unk02908) {
        D_006E9800.free(self->m_unk02908);
        self->m_unk02908 = 0;
    }
    for (int i = 0; i < MAG_MAX_ACTOR; i++) {
        self->m_actor[i].release(0);
    }
    func_00138804(self);
    self->m_tex_info.release();
    self->m_life_man.remove(&self->m_color_fader);
    self->m_life_man.term();
    pbookHeapDestroy();
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED538);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED570);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED580);

extern "C" void func_002372D0(float *, const float *);
void vecDirToRot(float *, float *);
static inline bool isAliveModel2048(const DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return m->m_i3r_root != 0;
}

extern "C" void func_00132048(MagScene *self)
{
    for (int i = 0; i < 4; i++) {
        DogModel *model = (DogModel *)&self->m_unk29540[0x10 + i * sizeof(MagUnk29890)];
        if (isAliveModel2048(model)) {
            DogVector dir;
            self->m_soundTransform.getAxisZ(&dir);
            DogVector rot;
            vecDirToRot(&dir.m_x, &rot.m_x);
            rot.m_x = -rot.m_x;
            if (rot.m_x >= DOG_PI) {
                rot.m_x -= DOG_PI2;
            }
            if (rot.m_x < -DOG_PI) {
                rot.m_x += DOG_PI2;
            }
            rot.m_y += DOG_PI;
            if (rot.m_y >= DOG_PI) {
                rot.m_y -= DOG_PI2;
            }
            if (rot.m_y < -DOG_PI) {
                rot.m_y += DOG_PI2;
            }
            if (!model->m_i3r_root) {
                ror_assert(D_002ED570, 0x129, "m_i3r_root");
            }
            int n = func_0022B370(model->m_i3r_root);
            int *pflag = model->getNodeFlag();
            float (*pmat)[4][4] = model->getModelMatrix();
#line 813
            ASSERT(pmat);
            for (int j = 0; j < n; j++) {
                if (pflag[j] == 1) {
                    float pos[4];
                    func_002372D0(pos, pmat[j][3]);
                    func_00237340(pmat[j]);
                    func_00237848(pmat[j], pmat[j], DOG_PI);
                    func_00237818(pmat[j], pmat[j], rot.m_x);
                    func_00237830(pmat[j], pmat[j], rot.m_y);
                    func_00237640(pmat[j], pmat[j], pos);
                } else if (pflag[j] == 2) {
                    float pos[4];
                    func_002372D0(pos, pmat[j][3]);
                    func_00237340(pmat[j]);
                    func_00237848(pmat[j], pmat[j], DOG_PI);
                    func_00237830(pmat[j], pmat[j], rot.m_y);
                    func_00237640(pmat[j], pmat[j], pos);
                }
            }
        }
    }
}

extern "C" void func_0013233C(MagScene *self)
{
    MagLifeBwn *bwn = &self->m_bwn;
    if (bwn->m_actor) {
        live__10MagLifeBwn(bwn);
        MagLifeBwnCtrl__vfunc_02(&self->m_bwn_ctrl);
        if (self->m_pc.m_actor) {
            DogVector bwnPos = bwn->m_actor->m_pos;
            DogVector pcPos = self->m_pc.m_actor->m_pos;
            float dy = bwnPos.m_y - pcPos.m_y;
            if (-250.0f <= dy && dy <= 250.0f) {
                self->m_unk29120[self->m_bwn_actor_no] |= 0x60;
            } else {
                self->m_unk29120[self->m_bwn_actor_no] &= ~0x60;
            }
        }
    }
}

extern "C" void func_0017C340(float, float, SctMap *, DogVector *, SctCell **, int);
extern "C" int func_0010254C(int, DogVector *);

static inline SctGroup *getSctGroup(SctLayer *layer, int idx)
{
    SctGroup *g = 0;
    if (layer->m_layer && layer->m_groups) {
        g = &layer->m_groups[idx];
    }
    return g;
}

extern "C" void func_00132430(MagScene *self, int theNo)
{
#line 887
    ASSERT_S(self->m_unk29120[theNo + 0x80], "m_actor_snd[theNo]");
    DogActor *actor = &self->m_actor[theNo];
    float f = actor->func_0010DA4C();
    if (f < 0.0f) {
        return;
    }
    float spd = actor->func_0010DAD8();
    if (spd > -0.1f && spd < 0.1f) {
        return;
    }
    if (actor->func_0010BCC8(-1, f, f + spd) & 1) {
        DogVector pos = actor->m_pos;
        SctCell *cell;
        func_0017C340(40.0f, 0.0f, &self->m_sctMap, &pos, &cell, 0);
        int sndid = -1;
        if (cell) {
            SctGroup *g = getSctGroup(&self->m_sctMap.m_layers[0], cell->m_groupId);
            if (g) {
                sndid = g->m_unk48;
            }
        }
        if (sndid < 0) {
            sndid = ((int *)self->m_unk85498)[3];
        }
        if (sndid > 0) {
#line 933
            ASSERT(sndid < 12);
            int se = ((int *)self->m_unk29120[theNo + 0x80])[sndid];
            if (se >= 0) {
                DogVector sePos = self->m_actor[theNo].m_pos;
                func_0010254C(se, &sePos);
            }
        }
    }
}

extern "C" void func_00132430(MagScene *self, int);
static inline bool isAliveModel2(const DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return m->m_i3r_root != 0;
}
extern "C" void func_0013262C(MagScene *self, int theA)
{
    for (int i = 0; i < 128; i++) {
        if (isAliveModel2(&self->m_actor[i])) {
            if (theA == 0) {
                if (!(self->m_unk29120[i] & 8)) {
                    self->m_actor[i].func_0010D388();
                    if (self->m_unk29120[i + 0x80]) {
                        func_00132430(self, i);
                    }
                }
            } else if (self->m_unk29120[i] & 8) {
                self->m_actor[i].func_0010D388();
            }
        }
    }
}


extern "C" void func_00132744(MagScene *self)
{
    BedSubMode *sub = &self->m_sub_mode;
    int mode = 8;
    sub->push();
    ((int *)sub)[0] = mode;
    ((int *)sub)[1] = -1;
}


extern "C" void func_00132784(MagScene *self)
{
    self->m_sub_mode.pop();
}


extern "C" void func_001327A0(MagScene *self, BedPad *, BedPad *)
{
    self->m_life_man.live(4);
    transform__11DogEntityEx(&self->m_soundTransform);
}


// NON_MATCHING: 300/560 differ, 43 relocs differ (size 0x8C0, game 0x8B4), 38 edits
#ifdef NON_MATCHING
#include "bed/bedpad.h"
extern "C" int func_00192408(void *);
extern "C" void func_00143FD0(MagScene *);
extern "C" void func_0017772C(void *);
extern "C" void func_0013E548(MagScene *);
extern "C" void func_0014062C(MagScene *);
extern "C" void func_00140C68(MagScene *);
extern "C" void func_0013D5E4(MagScene *);
extern "C" void func_001348B0(MagScene *, int);
extern "C" void func_001357B0(MagScene *, int, int);
extern "C" void func_0013580C(MagScene *, int);
extern "C" int func_00135B64(MagScene *);
extern "C" void func_00135B78(MagScene *);
extern "C" int func_0011AF10(MagLifePC *);
extern "C" void MagLifeBwnCtrl__vfunc_09(void *, BedPad *);
extern "C" int func_0013F114(MagScene *);

class MagLifeMenuPad : public MagLife {
public:
    virtual void vfunc09(DogTexInfo *);
    virtual void vfunc10();
    virtual int vfunc11();
    virtual int vfunc12(BedPad *);
};

static inline void setEntityPos(DogEntity *e, float x, float y, float z)
{
    e->m_pos.m_x = x;
    e->m_pos.m_y = y;
    e->m_pos.m_z = z;
    e->m_dirty = 1;
}

void MagScene::func_001327DC(BedPad *thePad0, BedPad *thePad1)
{
    func_00192408(m_s2d_man);
    BedSubMode *sub = &m_sub_mode;
    int mode = ((int *)sub)[0];
    if (mode == 9) {
        func_0014313C(*thePad0, *thePad1);
    } else if (mode == 8) {
        func_001327A0(this, thePad0, thePad1);
    } else if (mode == 0) {
        func_00143FD0(this);
        func_0017772C(m_eff_man);
        m_life_man.live(2);
        m_pc.live();
        func_0013233C(this);
        func_0013262C(this, 0);
        func_0013E548(this);
        transform__11DogEntityEx(&m_soundTransform);
        func_00132048(this);
        func_0014062C(this);
        func_00140C68(this);
        if (m_pc.getActor()) {
            ((int *)sub)[1] = -1;
            ((int *)sub)[0] = 1;
        }
    } else if (mode == 2) {
        for (int i = 0; i < 4; i++) {
            if (m_window[i]) {
                int w80 = m_window[i]->m_unk80;
                if (w80 == 0) {
                    func_001348B0(this, i);
                } else if (w80 > 0 && (unsigned short)((thePad0->m_press >> BEDPAD_BIT_CROSS) & 1)) {
                    func_001348B0(this, i);
                }
            }
        }
        int cnt = 0;
        for (int i = 0; i < 4; i++) {
            if (m_window[i] && m_window[i]->m_unk80 > 0) {
                cnt++;
            }
        }
        if (cnt <= 0) {
            ((int *)sub)[1] = -1;
            ((int *)sub)[0] = 1;
        }
        m_life_man.live(1);
    } else if (mode == 1) {
        func_00143FD0(this);
        func_0017772C(m_eff_man);
        m_life_man.live(1);
#line 1102
        ASSERT_S(m_pMenuBase == __null, "m_pMenuBase == __null");
        unsigned int repeat = thePad0->m_repeat;
        if ((repeat >> BEDPAD_BIT_START) & 1) {
            if (func_0013F0C0()) {
                func_0013F1E4();
                func_001357B0(this, 0x10000, 0);
                return;
            }
        } else if ((repeat >> BEDPAD_BIT_SELECT) & 1) {
            if (::func_0013F114(this)) {
                func_0013F1E4();
                func_001357B0(this, 0x10001, 0);
            }
        }
        unsigned int trigger = thePad0->m_trigger;
        if (((trigger >> BEDPAD_BIT_L2) & 1) || ((trigger >> BEDPAD_BIT_R2) & 1)) {
            func_0013D5E4(this);
        }
        if (m_pc.getActor()) {
            m_pc.vfunc16(thePad0);
            if (func_0011AF10(&m_pc) >= 0) {
                ((int *)sub)[1] = -1;
                ((int *)sub)[0] = 6;
            }
        }
        m_pc.live();
        if (m_bwn.m_actor) {
            MagLifeBwnCtrl__vfunc_09(&m_bwn_ctrl, thePad1);
        }
        func_0013233C(this);
        func_0013262C(this, 0);
        func_0013E548(this);
        transform__11DogEntityEx(&m_soundTransform);
        func_00132048(this);
        func_0014062C(this);
        func_00140C68(this);
    } else if (mode == 3) {
        int done = 0;
        func_00143FD0(this);
        m_life_man.live(1);
        func_0014062C(this);
        func_00140C68(this);
        if (((int *)&m_sub_mode)[2] == 0x10007) {
            done = 1;
        } else if (((int *)&m_sub_mode)[1] <= 0) {
            int t = func_0013F144();
            if (t > 0) {
                int arr[8];
                arr[0] = 0;
                arr[1] = 6;
                arr[2] = t;
                arr[5] = 7;
                func_001311F4(this, arr);
                ((int *)&m_sub_mode)[1] = 1;
            } else {
                done = 1;
            }
        }
        if (!done) {
            if (func_00131550(this) >= 5) {
                done = 1;
            }
        }
        if (done) {
            func_0013580C(this, ((int *)&m_sub_mode)[2]);
            ((int *)sub)[1] = -1;
            ((int *)sub)[0] = 7;
        }
    } else if (mode == 7) {
        m_life_man.live(1);
        func_0013262C(this, 1);
#line 1350
        ASSERT_S(m_pMenuBase, "m_pMenuBase");
        if (m_pMenuBase) {
            m_menu_ret = ((MagLifeMenuPad *)m_pMenuBase)->vfunc12(thePad0);
            if (!func_00135B64(this)) {
                func_00135B78(this);
                if (m_menu_no != 0x10007) {
                    int arr[8];
                    arr[0] = 0;
                    arr[1] = 1;
                    arr[5] = 7;
                    func_001311F4(this, arr);
                }
                if (m_menu_no == 0x1000B) {
                    func_0013F130();
                }
            }
        }
    } else if (mode == 4) {
        int done = 0;
        func_00143FD0(this);
        m_life_man.live(1);
        m_pc.live();
        func_0013233C(this);
        func_0013262C(this, 0);
        func_0014062C(this);
        func_00140C68(this);
        if (((int *)&m_sub_mode)[2] == 0x10007) {
            done = 1;
        } else if (((int *)&m_sub_mode)[1] <= 0) {
            int t = func_0013F194();
            if (t > 0) {
                int arr[8];
                arr[0] = 0;
                arr[1] = 2;
                arr[2] = t;
                arr[5] = 7;
                func_001311F4(this, arr);
                ((int *)&m_sub_mode)[1] = 1;
            } else {
                done = 1;
            }
            if (m_pc_actor_no >= 0) {
                func_0011DD40(&m_pc);
            }
        }
        if (!done) {
            if (func_00131550(this) >= 5) {
                int arr[8];
                arr[0] = 0;
                arr[1] = 0;
                arr[5] = 7;
                func_001311F4(this, arr);
                done = 1;
            }
        }
        if (done) {
            ((int *)sub)[1] = -1;
            ((int *)sub)[0] = 1;
        }
    } else if (mode == 5) {
        func_00143FD0(this);
        func_0017772C(m_eff_man);
        m_life_man.live(1);
        func_0014062C(this);
        func_00140C68(this);
        m_pc.live();
        func_0013262C(this, 1);
#line 1445
        ASSERT_S(m_sys_msg_win >= 0, "m_sys_msg_window >= 0");
        unsigned int repeat = thePad0->m_repeat;
        if (((repeat >> BEDPAD_BIT_CIRCLE) & 1) || ((repeat >> BEDPAD_BIT_CROSS) & 1)) {
            func_0013F458(m_sys_msg_win);
        }
    } else if (mode == 6) {
        func_00143FD0(this);
        m_life_man.live(1);
        m_pc.live();
        int t = func_0011AF10(&m_pc);
        if (t >= 0) {
            if (t == 0) {
                m_soundTransform.setParent(&m_actor[m_pc_actor_no]);
                m_cam_actor = m_pc_actor_no;
            }
            float ft = (float)t;
            setEntityPos(&m_soundTransform, 0.0f, -150.0f - ft * 0.5f, 0.0f);
            m_soundTransform.setRot(-1.5707963f, 0.0f, (ft * DOG_PI2) / 2400.0f - DOG_PI);
        }
        func_0013E548(this);
        transform__11DogEntityEx(&m_soundTransform);
        func_00132048(this);
        func_0014062C(this);
        func_00140C68(this);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscene", func_001327DC__8MagSceneP6BedPadT1);
#endif

extern "C" int func_00133090(MagScene *self, DogActor *thePtr)
{
#line 1495
    ASSERT(thePtr);
    return (unsigned int)((char *)thePtr - (char *)self - 0x2920) / sizeof(DogActor);
}


extern "C" int func_001330F4(MagScene *self, int theNo)
{
    DogMotionBlend *m = &self->m_actor[theNo].m_motion_now;
    int r;
    if (m->m_main.m_speed == 0.0f) {
        r = ~m->getMainMotionNo();
    } else {
        r = m->getMainMotionNo();
    }
    return r;
}


extern "C" void func_00133144(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD)
{
    if (theA >= 0) {
        self->m_actor[theNo].func_0010BF00(theA);
    }
    DogActor *actor = &self->m_actor[theNo];
    actor->func_0010AF18(theID, 0, theD, -1, -1);
    actor->m_motion_flag[0] = theB >> 8;
    actor->m_motion_flag[1] = theB & 0xFF;
}

extern "C" void func_001331F4(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD)
{
    if (theA >= 0) {
        self->m_actor[theNo].func_0010BF00(theA);
    }
    self->m_actor[theNo].func_0010B1B0(theID, theB >> 8, theD, theB & 0xFF, -1);
}

extern "C" void func_00133288(MagScene *self, int theNo, const char *theName, int theA, int theB, int theC, float theD)
{
    int id = self->m_actor[theNo].func_0010AA9C(theName);
    if (id >= 0) {
        func_00133144(self, theNo, id, theA, theB, theC, theD);
    }
}


extern "C" void func_00133324(MagScene *self, int theNo, const char *theName, int theA, int theB, int theC, float theD)
{
    int id = self->m_actor[theNo].func_0010AA9C(theName);
    if (id >= 0) {
        func_001331F4(self, theNo, id, theA, theB, theC, theD);
    }
}


extern "C" void func_001333C0(MagScene *self, int theNo, float theSpeed)
{
    self->m_actor[theNo].m_motion_now.setMainSpeed(theSpeed * 0.016666694f);
}


extern "C" float func_001333E4(MagScene *self, int theNo, int theID)
{
    if (theID < 0) {
        theID = self->m_actor[theNo].m_motion_now.getMainMotionNo();
    }
    return self->m_actor[theNo].func_0010D0E8(theID);
}


extern "C" float func_00133440(MagScene *self, int theNo)
{
    return *(float *)((char *)&self->m_actor[theNo] + 0x1E8);
}


extern "C" float func_00133A0C(MagScene *, DogModelHit *, const DogVector &, const DogVector &);
static inline bool isAliveModel3454(const DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return m->m_i3r_root != 0;
}

extern "C" float func_00133454(MagScene *self, DogModelHit *theHit, DogVector *theFrom, DogVector *theTo, int theNo)
{
    if (theTo->m_y == 0.0f) {
        float ret = func_00133A0C(self, theHit, *theFrom, *theTo);
        if (ret >= 0.0f) {
            return ret;
        }
    }
    if (theNo >= 0) {
        if (self->m_map_data[theNo].m_unk1A0 < 0) {
            return -1.0f;
        }
        if (!isAliveModel3454(&self->m_map_data[theNo].m_model)) {
            return -1.0f;
        }
        return self->m_map_data[theNo].m_model.collide(theHit, &theFrom->m_x, &theTo->m_x);
    }
    for (int i = 0; i < 4; i++) {
        if (self->m_map_data[i].m_unk1A0 >= 0) {
            if (isAliveModel3454(&self->m_map_data[i].m_model)) {
                float ret = self->m_map_data[i].m_model.collide(theHit, &theFrom->m_x, &theTo->m_x);
                if (ret >= 0.0f) {
                    return ret;
                }
            }
        }
    }
    return -1.0f;
}

extern "C" float func_00133B80(MagScene *, DogModelHit *, const float *, float);
static inline bool modelIsAlive(DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return m->m_i3r_root != 0;
}

extern "C" float func_00133658(MagScene *self, DogModelHit *arg1, const float *arg2, float fparg0)
{
    if (fparg0 <= 0.0f) {
        return -1.0f;
    }
    float ret = func_00133B80(self, arg1, arg2, fparg0);
    if (ret >= 0.0f) {
        return ret;
    }
    if (self->m_map_data[0].m_unk1A0 < 0) {
        return -1.0f;
    }
    if (!modelIsAlive(&self->m_map_data[0].m_model)) {
        return -1.0f;
    }
    return self->m_map_data[0].m_model.collideSphere(arg1, arg2, fparg0);
}

extern "C" float func_0013377C(MagScene *self, DogVector *arg1, DogVector *arg2)
{
    DogModelHit hit;
    hit.m_node = -1;
    float r = func_00133454(self, &hit, arg1, arg2, 0);
    if (0.0f <= r && r <= 1.0f) {
        return arg1->m_y + arg2->m_y * r;
    }
    return 100000.0f;
}

extern "C" float fabsf(float);
extern "C" float func_0013386C(MagScene *self, DogModelHit *theHit, const float *thePos, float theH, float inR)
{
    // Preserve the radius input in f21; f22/f23 hold the two loop invariants.
    register float theR PS2_REG("$f21") = inR;
#line 1683
    ASSERT(theH < 0.0f);
    register float rr PS2_REG("$f22") = theR * theR;
    float cy = thePos[1] + theH * 0.5f;
    // Keep the absolute height in f23 without tying the radius input to f22.
    register float h PS2_REG("$f23") = fabsf(theH);
    MagPrivateColli *p = self->m_private_colli;
    for (int i = 0; i < 256; i++, p++) {
        if (p->m_p1.m_y == p->m_p2.m_y) {
            continue;
        }
        if (fabsf((p->m_p1.m_y + p->m_p2.m_y) * 0.5f - cy) > (fabsf(p->m_p1.m_y - p->m_p2.m_y) + h) * 0.5f) {
            continue;
        }
        DogVector p1 = p->m_p1;
        p1.m_y = thePos[1];
        DogVector d = p->m_p2;
        float *pd = &d.m_x;
        pd[0] -= p->m_p1.m_x;
        pd[3] = 1.0f;
        pd[1] = 0.0f;
        pd[2] -= p->m_p1.m_z;
        float t;
        if (func_002337E0(thePos, &p1.m_x, pd, &t) <= rr) {
            if (theHit) {
                theHit->m_normal.m_x = -d.m_z;
                theHit->m_normal.m_y = 0.0f;
                theHit->m_normal.m_z = d.m_x;
                vecNormalize(&theHit->m_normal.m_x);
            }
            return 1.0f;
        }
    }
    return -1.0f;
}

extern "C" float func_00234050(const DogVector *, const DogVector *, const DogVector *, const DogVector *, float *, float *);
void vecNormalize(float *v);
extern "C" float fabsf(float);
extern "C" float func_00133A0C(MagScene *self, DogModelHit *theHit, const DogVector &theP, const DogVector &theD)
{
#line 1740
    ASSERT(theD.m_y == 0.0f);
    MagPrivateColli *p = self->m_private_colli;
    for (int i = 0; i < 256; i++, p++) {
        if (p->m_p1.m_y == p->m_p2.m_y) {
            continue;
        }
        if (fabsf((p->m_p1.m_y + p->m_p2.m_y) * 0.5f - theP.m_y) > fabsf(p->m_p1.m_y - p->m_p2.m_y) * 0.5f) {
            continue;
        }
        DogVector p1 = p->m_p1;
        p1.m_y = theP.m_y;
        DogVector d = p->m_p2;
        float *pd = &d.m_x;
        pd[0] -= p->m_p1.m_x;
        pd[3] = 1.0f;
        pd[1] = 0.0f;
        pd[2] -= p->m_p1.m_z;
        float t0, t1;
        if (func_00234050(&theP, &theD, &p1, &d, &t0, &t1) == 0.0f) {
            if (theHit) {
                theHit->m_normal.m_x = -d.m_z;
                theHit->m_normal.m_y = 0.0f;
                theHit->m_normal.m_z = d.m_x;
                vecNormalize(&theHit->m_normal.m_x);
            }
            return t0;
        }
    }
    return -1.0f;
}

extern "C" float fabsf(float);
extern "C" float func_00133B80(MagScene *self, DogModelHit *theHit, const float *thePos, float theR)
{
#line 1794
    ASSERT(theR > 0.0f);
    MagPrivateColli *p = self->m_private_colli;
    for (int i = 0; i < 256; i++, p++) {
        if (p->m_p1.m_y == p->m_p2.m_y) {
            continue;
        }
        if (fabsf((p->m_p1.m_y + p->m_p2.m_y) * 0.5f - thePos[1]) > fabsf(p->m_p1.m_y - p->m_p2.m_y) * 0.5f) {
            continue;
        }
        DogVector p1 = p->m_p1;
        p1.m_y = thePos[1];
        DogVector d = p->m_p2;
        float *pd = &d.m_x;
        pd[0] -= p->m_p1.m_x;
        pd[3] = 1.0f;
        pd[1] = 0.0f;
        pd[2] -= p->m_p1.m_z;
        float t;
        if (sqrtf(func_002337E0(thePos, &p1.m_x, pd, &t)) <= theR) {
            if (theHit) {
                theHit->m_normal.m_x = -d.m_z;
                theHit->m_normal.m_y = 0.0f;
                theHit->m_normal.m_z = d.m_x;
                vecNormalize(&theHit->m_normal.m_x);
            }
            return 1.0f;
        }
    }
    return -1.0f;
}

// NON_MATCHING: 6/97 differ, 10 edits
#ifdef NON_MATCHING
extern "C" float func_0013386C(MagScene *, DogModelHit *, const float *, float, float);
static inline bool isAliveModel(const DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return m->m_i3r_root != 0;
}

struct MagSceneMapOverlay {
    unsigned char pad[0x29890];
    MagUnk29890 m_map[4];
};

extern "C" float func_00133D10(MagScene *self, const float *theFrom, const float *theTo, int theNo, DogModelHit *theHit, float theRadius)
{
    MagSceneMapOverlay *ov = (MagSceneMapOverlay *)self;
    DogModelHit *hit = theHit;
    float ret = func_0013386C(self, hit, theFrom, theTo[1], theRadius);
    if (ret >= 0.0f) {
        return ret;
    }
    if (theNo >= 0) {
        return ov->m_map[theNo].m_model.collideWall(theFrom, theTo, hit, theRadius);
    }
    for (int i = 0; i < 4; i++) {
        if (ov->m_map[i].m_unk1A0 >= 0) {
            if (isAliveModel(&ov->m_map[i].m_model)) {
                ret = ov->m_map[i].m_model.collideWall(theFrom, theTo, hit, theRadius);
                if (ret >= 0.0f) {
                    return ret;
                }
            }
        }
    }
    return -1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscene", func_00133D10);
#endif

extern "C" int func_00133E94(MagScene *self, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    for (int i = 0; 0x2000 > i; i++) {
        switch (self->m_unk437E0[i].m_sub.m_unk0E)
        {
            case -1:
                self->m_unk437E0[i].m_sub.m_unk04 = arg4;
                self->m_unk437E0[i].m_sub.m_unk08 = arg5;
                self->m_unk437E0[i].m_sub.m_unk0C = arg1;
                self->m_unk437E0[i].m_sub.m_unk00 = arg2;
                self->m_unk437E0[i].m_sub.m_unk0E = 0;
                self->m_unk437E0[i].m_unk00_i = arg3;
                return i;
        }
    }
    return -1;
}

extern "C" int func_00133EFC(MagScene *self, int arg1, int arg2, int arg3, int arg4)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_unk437E0[i].m_sub.m_unk0E == -1) {
            self->m_unk437E0[i].m_sub.m_unk0E = 1;
            self->m_unk437E0[i].m_sub.m_unk0C = arg1;
            self->m_unk437E0[i].m_sub.m_unk00 = arg2;
            self->m_unk437E0[i].m_sub.m_unk04 = arg4;
            self->m_unk437E0[i].m_unk00_i = arg3;
            return i;
        }
    }
    return -1;
}

extern "C" int func_00133F68(MagScene *self, int arg1, int arg2, unsigned int arg3, int arg4)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_unk437E0[i].m_sub.m_unk0E == -1) {
            self->m_unk437E0[i].m_sub.m_unk04 = arg4;
            self->m_unk437E0[i].m_sub.m_unk0C = arg1;
            self->m_unk437E0[i].m_sub.m_unk00 = arg2;
            self->m_unk437E0[i].m_sub.m_unk0E = 2;
            self->m_unk437E0[i].m_unk00 = (float)(arg3 & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk04 = (float)((arg3 >> 8) & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk08 = (float)((arg3 >> 16) & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk0C = (float)((arg3 >> 24) & 0xFF) / 128.0f;
            return i;
        }
    }
    return -1;
}

extern "C" int func_00134114(MagScene *self, int arg1, int arg2, unsigned int arg3)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_unk437E0[i].m_sub.m_unk0E == -1) {
            self->m_unk437E0[i].m_sub.m_unk04 = arg2;
            self->m_unk437E0[i].m_sub.m_unk00 = arg1;
            self->m_unk437E0[i].m_sub.m_unk0E = 3;
            self->m_unk437E0[i].m_unk00 = (float)(arg3 & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk04 = (float)((arg3 >> 8) & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk08 = (float)((arg3 >> 16) & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk0C = (float)((arg3 >> 24) & 0xFF) / 128.0f;
            return i;
        }
    }
    return -1;
}

extern "C" int func_001342BC(MagScene *self, int arg1, unsigned int arg2)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_unk437E0[i].m_sub.m_unk0E == -1) {
            self->m_unk437E0[i].m_sub.m_unk0E = 4;
            self->m_unk437E0[i].m_sub.m_unk00 = arg1;
            self->m_unk437E0[i].m_unk00 = (float)(arg2 & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk04 = (float)((arg2 >> 8) & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk08 = (float)((arg2 >> 16) & 0xFF) / 255.0f;
            self->m_unk437E0[i].m_unk0C = (float)((arg2 >> 24) & 0xFF) / 128.0f;
            return i;
        }
    }
    return -1;
}

extern "C" int func_00134460(MagScene *self, int arg1, float fparg0)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_unk437E0[i].m_sub.m_unk0E == -1) {
            self->m_unk437E0[i].m_sub.m_unk0E = 5;
            self->m_unk437E0[i].m_sub.m_unk04 = arg1;
            self->m_unk437E0[i].m_unk00 = fparg0;
            return i;
        }
    }
    return -1;
}

extern "C" int func_001344C4(MagScene *self, int arg1, unsigned int arg2)
{
    self->m_unk437E0[arg1].m_unk00 = (float)(arg2 & 0xFF) / 255.0f;
    self->m_unk437E0[arg1].m_unk04 = (float)((arg2 >> 8) & 0xFF) / 255.0f;
    self->m_unk437E0[arg1].m_unk08 = (float)((arg2 >> 16) & 0xFF) / 255.0f;
    self->m_unk437E0[arg1].m_unk0C = (float)((arg2 >> 24) & 0xFF) / 128.0f;
    return 1;
}

extern "C" int func_00134624(MagScene *self, const MagUnk437E0 *arg1)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_unk437E0[i].m_sub.m_unk0E == -1) {
            self->m_unk437E0[i] = *arg1;
            return i;
        }
    }
    return -1;
}

extern "C" void func_00134698(MagScene *self, int arg1)
{
    if (arg1 < 0) {
        for (int i = 0; i < 0x2000; i++) {
            self->m_unk437E0[i].m_sub.m_unk0E = self->m_unk437E0[i].m_sub.m_unk08 = -1;
            self->m_unk437E0[i].m_sub.m_unk0C = 0;
            self->m_unk437E0[i].m_sub.m_unk00 = 0;
            self->m_unk437E0[i].m_unk00_i = 0;
        }
    } else {
        self->m_unk437E0[arg1].m_sub.m_unk0E = self->m_unk437E0[arg1].m_sub.m_unk08 = -1;
        self->m_unk437E0[arg1].m_sub.m_unk0C = 0;
        self->m_unk437E0[arg1].m_sub.m_unk00 = 0;
        self->m_unk437E0[arg1].m_unk00_i = 0;
    }
}

extern "C" int func_00134730(MagScene *self, int theW, int theH, int theA, int theFlag)
{
    int n;
    for (n = 0; n < 4; n++) {
        if (!self->m_window[n]) {
            break;
        }
    }
    if (n >= 4) {
        return -1;
    }
    self->m_window[n] = new MagLifeWindow;
#line 2110
    ASSERT_S(self->m_window[n], "m_window[ n ]");
    self->m_window[n]->func_0012FE30(theW, theH);
    func_001BEBEC(&self->m_fnt_man[n], self->m_unk02908);
    self->m_window[n]->func_00130778((MagFntMan *)&self->m_fnt_man[n]);
    self->m_window[n]->m_font_tex = self->m_font_tex[n];
    self->m_window[n]->m_unk80 = theFlag;
    if (theFlag > 0) {
        BedSubMode *sub = &self->m_sub_mode;
        ((int *)sub)[0] = 2;
        ((int *)sub)[1] = -1;
    }
    self->m_life_man.add(self->m_window[n], 0x800C);
    return n;
}


extern "C" void func_001348B0(MagScene *self, int winNo)
{
#line 2137
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        self->m_life_man.remove(self->m_window[winNo]);
        delete self->m_window[winNo];
        self->m_window[winNo] = 0;
    }
}


void MagScene::func_00134944(int theN, int *theParam)
{
#line 2156
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    if (m_window[theN]) {
        DogVector pos;
        pos.m_x = (float)theParam[0];
        pos.m_y = (float)theParam[1];
        pos.m_z = (float)theParam[2];
        m_window[theN]->m_pos = pos;
        m_window[theN]->setSize(theParam[3], theParam[4]);
    }
}


extern "C" void func_00134A00(MagScene *self, int winNo, int theX, int theY, int theZ)
{
#line 2179
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    MagLifeWindow *w = self->m_window[winNo];
    if (w) {
        register float x PS2_REG("$f3") = (float)theX;
        register float y PS2_REG("$f1") = (float)theY;
        register float z PS2_REG("$f2") = (float)theZ;
        register float weight PS2_REG("$f0") = 1.0f;
        float pos[4] __attribute__((aligned(16)));
        pos[3] = weight;
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
        *(u_long128 *)&w->m_pos = *(u_long128 *)pos;
    }
}


extern "C" void func_00134AB8(MagScene *self, int winNo, int theW, int theH)
{
#line 2194
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    MagLifeWindow *w = self->m_window[winNo];
    if (w) {
        w->m_w = theW;
        w->m_h = theH;
    }
}


extern "C" void func_00134B34(MagScene *self, int winNo, int a, int b)
{
#line 2205
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        func_00130214(self->m_window[winNo], a, b);
    }
}


extern "C" void func_00134BB8(MagScene *self, int winNo, int a, int b, int c)
{
#line 2215
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        func_00130230(self->m_window[winNo], a, b, c);
    }
}


extern "C" void func_00134C4C(MagScene *self, int theN, int *theW, int *theH)
{
#line 2225
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *w = self->m_window[theN];
    if (w) {
        *theW = w->m_w;
        *theH = w->m_h;
    }
}


extern "C" void func_00134CD0(MagScene *self, int theN, int theX, int theY, int theW, int theH)
{
#line 2242
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *w = self->m_window[theN];
    if (w) {
        w->m_unk84 = theX;
        w->m_unk88 = theY;
        w->m_unk8C = theW;
        w->m_unk90 = theH;
    }
}


extern "C" void func_00134D6C(MagScene *self, int theN, int *theX, int *theY, int *theW, int *theH)
{
#line 2252
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *w = self->m_window[theN];
    if (w) {
        *theX = w->m_unk84;
        *theY = w->m_unk88;
        *theW = w->m_unk8C;
        *theH = w->m_unk90;
    }
}


extern "C" void func_00134E18(MagScene *self, int theN, int *theOut)
{
#line 2262
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *w = self->m_window[theN];
    if (w) {
        *theOut = w->m_ch_h;
    }
}


extern "C" void func_00134E88(MagScene *self, int winNo, int a, int b, int c, int d)
{
#line 2272
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        func_0012FCA8(self->m_window[winNo], a, b, c, d);
    }
}


extern "C" void func_00134F2C(MagScene *self, int winNo, int a)
{
#line 2282
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        func_0012FD30(self->m_window[winNo], a);
    }
}


extern "C" void func_00134FA0(MagScene *self, int winNo, int a)
{
#line 2292
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        func_0012FD88(self->m_window[winNo], a);
    }
}


extern "C" void func_00135014(MagScene *self, int winNo, int a)
{
#line 2302
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        func_0012FDDC(self->m_window[winNo], a);
    }
}


extern "C" void func_00135088(MagScene *self, int theN, int a, int b, int c)
{
#line 2318
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    if (self->m_window[theN]) {
        func_0012FE68(self->m_window[theN], a, b, c);
    }
}


extern "C" void func_0013511C(MagScene *self, int theN, int a, int b, int c)
{
#line 2333
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    if (self->m_window[theN]) {
        func_0012FEF8(self->m_window[theN], a, b, c);
    }
}


extern "C" void func_001351B0(MagScene *self, int winNo, int theHide)
{
#line 2349
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        self->m_window[winNo]->setHide(theHide != 0);
    }
}


INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED680);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED6A8);

void MagScene::func_00135234(int winNo, int theB, int theC, int str, int theE)
{
#line 2369
    ASSERT(str != __null);
#line 2371
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (m_window[winNo]) {
        func_00130258(m_window[winNo], theB, theC, (const char *)str, theE);
        tag_I3dTexInfo_s *pti = m_tex_info.getTexInfo(m_font_tex[winNo]);
#line 2381
        ASSERT(pti);
        ASSERT(pti->pPicture);
        updatePicture(pti->pPicture);
    }
}

extern "C" void func_00135364(MagScene *self, int winNo, int theA, int theB)
{
#line 2395
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        func_001305EC(self->m_window[winNo], theA, theB);
        tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
        updatePicture(tab[self->m_font_tex[winNo]].pPicture);
    }
}


extern "C" void func_00135418(MagScene *self, int winNo, int theA)
{
#line 2409
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    func_001BFF28(&self->m_fnt_man[winNo], theA);
}


extern "C" void func_00135494(MagScene *self, int winNo, int theA)
{
#line 2417
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    func_001BFF5C(&self->m_fnt_man[winNo], theA);
    func_00135418(self, winNo, 0);
}


extern "C" void func_00135520(MagScene *self, int theN, int theA)
{
    func_001BFF64(&self->m_fnt_man[theN], theA);
}


extern "C" void func_0013555C(MagScene *self, int theN, int theA)
{
    return func_001C047C(&self->m_fnt_man[theN], theA);
}


extern "C" void func_00135594(MagScene *self, int winNo)
{
#line 2452
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    clear__9FntCanvas(&self->m_fnt_man[winNo]);
    tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
    updatePicture(tab[self->m_font_tex[winNo]].pPicture);
}


extern "C" void func_00135628(MagScene *self, int winNo)
{
#line 2469
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
    updatePicture(tab[self->m_font_tex[winNo]].pPicture);
}


extern "C" void func_0013569C(MagScene *self, int theN, int theA)
{
#line 2478
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    func_001BFE30(&self->m_fnt_man[theN], theA);
    tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
    updatePicture(tab[self->m_font_tex[theN]].pPicture);
}


extern "C" void func_00135740(MagScene *self, int winNo)
{
#line 2489
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    func_001BEBEC(&self->m_fnt_man[winNo], self->m_unk02908);
}


extern "C" void func_001357B0(MagScene *self, int theA, int theB)
{
    BedSubMode *sub = &self->m_sub_mode;
    ((int *)sub)[0] = 3;
    register int next PS2_REG("$3") = -1;
    ((int *)sub)[1] = next;
    self->m_menu_param = theB;
    ((int *)&self->m_sub_mode)[2] = theA;
    ((int *)&self->m_sub_mode)[3] = *(unsigned short *)&self->m_pc_actor_no | (*(unsigned short *)&self->m_pc_type << 16);
    func_0013F07C(self);
}


class MagLifeMenuEx : public MagLife {
public:
    MagScene *m_menu_scene;         // +0x30
    int m_unk34;                    // +0x34
    int m_unk38;                    // +0x38

    virtual void vfunc09(DogTexInfo *theTex);
    virtual void vfunc10();
    virtual int vfunc11();

    void setSceneParam(MagScene *theScene, int theParam) {
        m_menu_scene = theScene;
        m_unk38 = theParam;
    }
};

struct MagMenuSp1 : public MagLifeMenuEx {
    unsigned char m_sp1_pad[0x80 - sizeof(MagLifeMenuEx)];
    MagMenuSp1() asm("func_0012E23C");
};
struct MagMenuSp2 : public MagLifeMenuEx {
    unsigned char m_sp2_pad[0x70 - sizeof(MagLifeMenuEx)];
    MagMenuSp2() asm("func_0012EEF0");
};

extern "C" void func_0013580C(MagScene *self, int theNo)
{
    switch (theNo) {
    case 0x10000:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x2BE60 - 0x2BE60];
        break;
    case 0x10001:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x2E5B0 - 0x2BE60];
        break;
    case 0x10002:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x2EED0 - 0x2BE60];
        break;
    case 0x10003:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x304C0 - 0x2BE60];
        break;
    case 0x10004:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x32C80 - 0x2BE60];
        break;
    case 0x10005:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x36640 - 0x2BE60];
        break;
    case 0x10006:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x3BD80 - 0x2BE60];
        break;
    case 0x10007:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x3CEB0 - 0x2BE60];
        break;
    case 0x10008:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x3D880 - 0x2BE60];
        break;
    case 0x10009:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x3ECC0 - 0x2BE60];
        break;
    case 0x1000B:
        self->m_pMenuBase = (MagLifeMenu *)new MagMenuSp1;
        break;
    case 0x1000C:
    case 0x1000D:
    case 0x1000E:
    case 0x1000F:
        self->m_pMenuBase = (MagLifeMenu *)new MagMenuSp2;
        ((MagLifeMenuEx *)self->m_pMenuBase)->m_unk34 = theNo - 0x1000C;
        break;
    case 0x10010:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x40780 - 0x2BE60];
        break;
    default:
        if (theNo > 0x20000 && theNo < 0x800000) {
            if (theNo & 0x40000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x3F620 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_unk34 = theNo;
            } else if (theNo & 0x80000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x40720 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_unk34 = theNo;
            } else if (theNo & 0x100000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x35440 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_unk34 = theNo;
            } else if (theNo & 0x200000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x35440 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_unk34 = theNo;
            } else {
#line 2602
                ASSERT_S(0, D_002ED4B8);
            }
        } else {
#line 2606
            ASSERT_S(0, D_002ED4B8);
        }
        break;
    }
    if (((MagLifeMenuEx *)self->m_pMenuBase)->vfunc11() == 0) {
        ((MagLifeMenuEx *)self->m_pMenuBase)->setSceneParam(self, self->m_menu_param);
        ((MagLifeMenuEx *)self->m_pMenuBase)->vfunc09(&self->m_tex_info);
    }
    self->m_life_man.add(self->m_pMenuBase, 0x8002);
    self->m_menu_no = theNo;
    self->m_menu_ret = 0;
}

extern "C" int func_00135B64(MagScene *self)
{
    return self->m_menu_ret == 0;
}


extern "C" void func_00135B78(MagScene *self)
{
    if (self->m_pMenuBase) {
        int kind = self->m_menu_no;
        if (kind != 0x10000) {
            self->m_pMenuBase->vfunc10();
        }
        self->m_life_man.remove(self->m_pMenuBase);
        if (self->m_menu_no >= 0x1000B && self->m_menu_no <= 0x1000F) {
            delete self->m_pMenuBase;
        }
        self->m_pMenuBase = 0;
        self->m_menu_no = -1;
        self->func_0013F09C();
        BedSubMode *sub = &self->m_sub_mode;
        ((int *)sub)[1] = -1;
        ((int *)sub)[0] = 4;
        if (kind == 0x10010) {
            self->func_0013F1E4();
            func_001357B0(self, 0x10005, 0);
        }
    }
}

extern "C" void func_00135CAC(MagScene *self, const char *theTexName)
{
#line 2711
    ASSERT(theTexName);
    MagLife *fader = &self->m_tex_fader;
    func_0012F518(fader, &self->m_tex_info, theTexName);
    MagLifeManager *man = &self->m_life_man;
    func_0012F7F4(fader, 5, 0);
    if (man->indexOf(fader) < 0) {
        man->add(fader, 0x8003);
    }
}


extern "C" void func_00135D58(MagScene *self, float theMagnify, int theA)
{
#line 2725
    ASSERT(theMagnify > 0.0f);
    func_0012FC80(&self->m_tex_fader, theMagnify, theA);
}


extern "C" void func_00135DCC(MagScene *self)
{
    MagLife *fader = &self->m_tex_fader;
    self->m_life_man.remove(fader);
    func_0012F790(fader, &self->m_tex_info);
}


extern "C" int func_00135E20(MagPrivateColli *theColli, const float *theP1, const float *theP2)
{
#line 2740
    ASSERT(theP1);
    ASSERT(theP2);
    ASSERT(theP1[1] != theP2[1]);
    MagPrivateColli *p = theColli;
    for (int i = 0; i < 256; i++, p++) {
        if (p->m_p1.m_y == p->m_p2.m_y) {
            p->m_p1.m_x = theP1[0];
            p->m_p1.m_y = theP1[1];
            p->m_p1.m_z = theP1[2];
            p->m_p1.m_w = 0.0f;
            p->m_p2.m_x = theP2[0];
            p->m_p2.m_y = theP2[1];
            p->m_p2.m_z = theP2[2];
            p->m_p2.m_w = 0.0f;
            return i;
        }
    }
#line 2764
    ASSERT_S(0, D_002ED4B8);
    return -1;
}

#define MAX_PRIVATE_COLLI 256
extern "C" void func_00135F44(MagPrivateColli *theColli, int theID)
{
#line 2773
    ASSERT(theID >= 0 && theID < MAX_PRIVATE_COLLI);
    MagPrivateColli *p = &theColli[theID];
    p->m_p1.m_y = p->m_p2.m_y = 0.0f;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED7B0);
