#include "ror.h"
#include "mag/maglifehead.h"
// Before the MagLife classes: the RTTI names at the end of .rodata follow the
// order of the class definitions.
#include "dog/dogcamera.h"
#include "mag/magsceneif.h"
#include "mag/magfadereq.h"
#include "utl/utlgame.h"
#include "include_asm.h"
#include "mag/magscene.h"
#include "mag/maglifewindow.h"
#include "dog/dogtexinfo.h"
#include "mw/i3dpicture.h"
#include "utl/utltm2.h"
#include "bed/bedmemory.h"
#include "unk/S2dMan.h"
#include "sdk/math.h"
#include "unk/001BE2CC.h"
#include "mag/maglifepc.h"
#include "spr/sprtexture.h"
#include "unk/EffMan.h"
#include "unk/WrdSrv.h"
#include "unk/001A6830.h"
#include "dog/doglightpool.h"
#include "mnu/mnusvld.h"
#include "utl/fntcanvas.h"
#include "mag/maglifemenupbook.h"
#include "sdk/string.h"

inline void *operator new(size_t, void *place) { return place; }
struct UtlFind;
void utlFindClear(UtlFind *theFind);
extern "C" void termWorld__9MagLifePC(MagLifePC *self);
extern "C" void reset4MapJump__10MagLifeBwn(MagLifeBwn *theBwn);
struct MagLifePC;
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" float i3dDistSqPointSegment(const float *, const float *, const float *, float *);
void vecNormalize(float *vec);
extern "C" void windowDrawText(MagLifeWindow *win, int posX, int posY, const char *str, int flags);
extern const char D_002ED4B8[];
extern "C" void live__10MagLifeBwn(MagLifeBwn *);
extern "C" void live__14MagLifeBwnCtrl(MagLifeBwnCtrl *);
extern "C" float sceneCollideSegment(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
extern BedMemory g_bedMemory;
extern "C" void sceneRemoveAllMaps(MagScene *);
void pbookHeapDestroy();                 // unk/MnuPBook.cpp
class MagScene;
extern "C" void processFadeRequest(MagScene *, int *);
struct MagLifeTest : public MagLifeHead {
    unsigned char m_unk30[0x50];
    int m_testState;
    int m_turnYaw;
    MagLifeTest();
};
extern "C" void __19MagLifeControlChara(MagLifeTest *);
extern "C" char _vt$11MagLifeTest[];
extern const char D_002ED4A0[];
extern const char D_002ED680[];

#undef ASSERT_FILE
#define ASSERT_FILE D_002ED4A0
#define MAX_WINDOW 4

extern const char D_002ED4A0[];     // "mag/magscene.cpp"
extern const char D_002ED680[];     // "winNo >= 0 && winNo < MAX_WINDOW"
extern const char D_002ED6A8[];     // "theN >= 0 && theN < MAX_WINDOW"

extern "C" void windowSetProportional(MagLifeWindow *win, int useProp);
extern "C" void windowSetFixedStep(MagLifeWindow *win, int fixedStep);
extern "C" void windowSetPropStep(MagLifeWindow *win, int propStep);
extern "C" void windowFadeIn(MagLifeWindow *win, int frames, int mode, int flags);
extern "C" void windowFadeOut(MagLifeWindow *win, int frames, int mode, int flags);
extern "C" void setActor__9MagLifePCP8DogActorii(MagLifePC *, DogActor *, int, int);
extern "C" void setActor__10MagLifeBwnP8DogActorii(MagLifeBwn *theBwn, DogActor *theActor, int theNo, int theType);
extern "C" void pcUpdateWeapon(MagLifePC *);
extern "C" void scenePlayFootstep(MagScene *self, int theNo);
extern "C" void transform__11DogEntityEx(void *theCamera);
extern const char D_002ED570[];
extern const char D_002ED580[];
extern "C" void sceneChangeMotion(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD);
extern "C" void pauseGame(MagScene *self, int theA);
// i3dPictureReleaseResource (mw/i3d.h) takes just the picture; the alias updatePicture
// that stood here was this file's own name for it.


MagLifeTest::MagLifeTest()
{
    __19MagLifeControlChara(this);
    m_vtable = _vt$11MagLifeTest;
    m_testState = 0;
    m_turnYaw = 0;
}

extern "C" void requestFadeIn(MagScene *scene, int frames, int mask, int colorMode)
{
    int arr[8];
    arr[0] = colorMode ? 4 : 0;
    arr[1] = 2;
    arr[2] = frames;
    arr[5] = mask;
    processFadeRequest(scene, arr);
}

extern "C" void requestFadeOut(MagScene *scene, int frames, int mask, int colorMode)
{
    int arr[8];
    arr[0] = colorMode ? 4 : 0;
    arr[1] = 6;
    arr[2] = frames;
    arr[5] = mask;
    processFadeRequest(scene, arr);
}

// D_002ED478: the end of mag/maglifetest's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED4A0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED4B8);


struct MagFadeReq24 {
    int m_type;
    int m_cmd;
    int m_count;
    int m_unk0C;
    int m_unk10;
    int m_mask;
};

extern "C" void processFadeRequest(MagScene *self, int *theParam)
{
    MagFadeReq24 *req = (MagFadeReq24 *)theParam;
    int curType = self->m_fade_type;
    switch (req->m_cmd) {
    case 2:
    case 3:
        if (getFadeState(self) == 3) {
            return;
        }
        break;
    case 6:
    case 7:
        if (getFadeState(self) == 4) {
            return;
        }
        break;
    }
    if (req->m_cmd == 0) {
        switch (curType) {
        case 0:
        case 4:
            faderReset((MagFader *)&self->m_color_fader);
            break;
        case 1:
        case 2:
            faderReleaseTex((MagFader *)&self->m_tex_fader, &self->m_tex_info);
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
            faderReleaseTex((MagFader *)&self->m_tex_fader, &self->m_tex_info);
            self->m_life_man.remove(&self->m_tex_fader);
            type = -1;
        }
        if (type < 0) {
            if (req->m_type >= 0) {
                switch (req->m_type) {
                case 0: {
                    MagLifeFader *fader = &self->m_color_fader;
                    fader->m_color = 0;
                    fader->m_mask = req->m_mask;
                    break;
                }
                case 4: {
                    MagLifeFader *fader = &self->m_color_fader;
                    fader->m_color = 0xFF;
                    fader->m_mask = req->m_mask;
                    break;
                }
                case 1: {
                    MagLife *fader = &self->m_tex_fader;
                    faderLoadTexNo((MagFader *)fader, &self->m_tex_info, 0);
                    fader->m_mask = req->m_mask;
                    break;
                }
                case 2: {
                    MagLife *fader = &self->m_tex_fader;
                    faderLoadTexNo((MagFader *)fader, &self->m_tex_info, 0);
                    fader->m_mask = req->m_mask;
                    break;
                }
                case 3: {
                    MagLife *fader = &self->m_tex_fader;
                    faderLoadTexNo((MagFader *)fader, &self->m_tex_info, 0);
                    fader->m_mask = req->m_mask;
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
            faderSetReq((MagFader *)&self->m_color_fader, (MagFadeReq *)req);
            break;
        case 1:
        case 2:
            keyHoleSetReq(&self->m_tex_fader, (MagFadeReq *)req);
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

extern "C" int getFadeState(MagScene *self)
{
    int mode;
    switch (self->m_fade_type) {
    case 0:
    case 4:
        mode = self->m_color_fader.m_no;
        break;
    case 1:
    case 2:
        mode = self->m_tex_fader.m_no;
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

extern "C" int sceneGetFadeTime(MagScene *self)
{
    return self->m_color_fader.m_time;
}


extern "C" void sceneSetFarClip(MagScene *scene, float fparg0)
{
    scene->m_shadow_view.m_farClip = fparg0;
    scene->m_shadow_view.m_dist = scene->m_view.m_dist;
    scene->m_view.m_farClip = fparg0;
}

extern "C" int scenePcIsAttackStance(MagScene *self)
{
    return pcIsAttackStance(&self->m_pc);
}


extern "C" int scenePcMessage(MagScene *self, int theA, int theB)
{
    return message__9MagLifePCiiPv(&self->m_pc, theA, theB, 0);
}


extern "C" void scenePcDamage(MagScene *self, int theA, int theB)
{
    pcDamage(&self->m_pc, theA, theB);
}


void MagScene::setPcActor(int theNo, int theType)
{
    BedSubMode *sub = &m_sub_mode;
    m_pc_actor_no = theNo;
    m_pc_type = theType;
    if (theNo >= 0) {
        setActor__9MagLifePCP8DogActorii(&m_pc, &m_actor[theNo], theNo, theType);
        m_actorFlags[theNo] |= 0x60;
        pcUpdateWeapon(&m_pc);
        sub->m_mode = 1;
        sub->m_step = -1;
    } else {
        setActor__9MagLifePCP8DogActorii(&m_pc, 0, theNo, theType);
        sub->m_step = -1;
        sub->m_mode = 0;
    }
}


void MagScene::setBwnActor(int theNo, int theType)
{
    m_bwn_actor_no = theNo;
    if (theNo >= 0) {
        setActor__10MagLifeBwnP8DogActorii(&m_bwn, &m_actor[theNo], theNo, theType);
        MagLifeBwnCtrl *ctrl = getBwnCtrl();
        ctrl->m_bwn = &m_bwn;
        ctrl->m_pc = &m_pc;
    } else {
        setActor__10MagLifeBwnP8DogActorii(&m_bwn, 0, -1, 0);
        MagLifeBwnCtrl *ctrl = getBwnCtrl();
        ctrl->m_bwn = 0;
        ctrl->m_pc = 0;
    }
}


INCLUDE_RODATA("asm/nonmatchings/mag/magscene", s_sceneShadowTmHeader);

extern "C" void i3dFogStateZeroFog(void *);
extern unsigned int s_sceneShadowTmHeader[];

void MagScene::initContext()
{
    i3dFogStateZeroFog(&m_fogBlock.m_cur);
    m_fogBlock.m_base = m_fogBlock.m_from = m_fogBlock.m_to = m_fogBlock.m_cur;
    m_fogBlock.m_frames = 0;
    m_fogBlock.m_frame = 0;
    clearLightSet(-1);
    m_life_man.init();
    m_tex_info.create(0x100);
    m_tex_info.addPicture(s_sceneShadowTmHeader, "shadow01");
    m_fogBlock.m_entityId = 3;
    m_fogBlock.m_unk40 = 1;
    for (int i = 0; i < 4; i++) {
        m_map[i].m_id = -1;
        m_map[i].m_pathBuf = 0;
        m_map[i].m_path_num = 0;
        m_map[i].m_path = 0;
    }
}

extern "C" int sceneLoadCommon(MagScene *);
extern "C" Tm2Picture *tm2GetPicture(Tm2Header *header, int theN);

void MagScene::initCommonResources()
{
    sceneLoadCommon(this);
    tag_I3dTexInfo_s *texInfo = m_tex_info.m_tex_info;
    for (int i = 0; i < 4; i++) {
        void *p = ((I3dPicture *)texInfo[m_font_tex[i]].pPicture)->m_pixels;
#line 554
        ASSERT(p);
        DogTexData *texData = &m_tex_info.m_tex_data[m_font_tex[i]];
        Tm2Picture *pic = tm2GetPicture((Tm2Header *)texData->m_data, 0);
        if (pic->ImageType == 5) {
            fntSetBuffer(&m_fnt_man[i].m_canvas, (unsigned char *)p, 0x200, 0x100, 8);
        } else {
            fntSetBuffer(&m_fnt_man[i].m_canvas, (unsigned char *)p, 0x200, 0x100, 4);
        }
    }
    m_if_map.m_scene_ptr = this;
    m_if_chara.m_scene_ptr = this;
}

// (MagViewParam is in mag/magscene.h.)


extern const MagViewParam s_magSceneDefaultView;
extern "C" int s2dMesOpen(S2dMes *, DogTexInfo *);
void pbookHeapCreate();                  // unk/MnuPBook.cpp

int MagScene::init(I3dDraw *theDraw)
{
    m_view = s_magSceneDefaultView;
    m_shadow_view = s_magSceneDefaultView;
    m_drawnFov = -1.0f;
    m_shadow_view.m_scrZNear = s_magSceneDefaultView.m_scrZNear * m_opt_shadow_offset;
    m_shadow_view.m_scrZFar = s_magSceneDefaultView.m_scrZFar * m_opt_shadow_offset;
    clearLightSet(-1);
    m_pc.m_scene = this;
    m_menu_no = -1;
    m_menu_ret = -1;
    m_bwn.m_scene = this;
    ((MagLife *)&m_bwn_ctrl)->m_scene = this;
    MagLife *bgLife = &m_bg;
    s2dBgOpen((S2dBg *)bgLife, &m_tex_info);
    bgLife->m_mask = 7;
    m_life_man.add(bgLife, 0x8000);
    MagLifeNoise *noise = &m_noise;
    noise->m_tex = m_common_tex[1];
    m_life_man.add(noise, 0x8004);
    MagLife *cineLife = &m_cineSco;
    cineScoOpen((S2dCineSco *)cineLife, &m_tex_info);
    cineLife->m_mask = 7;
    m_life_man.add(cineLife, 0x8006);
    m_life_man.add(&m_color_fader, 0x8008);
    S2dMes *mesLife = &m_s2dMes;
    s2dMesOpen(mesLife, &m_tex_info);
    mesLife->m_mask = 7;
    m_life_man.add(mesLife, 0x800A);
    effManInit((EffMan *)m_eff_man, theDraw, this);
    ((S2dMan *)m_s2d_man)->open(theDraw, this);
    BedSubMode *sub = &m_sub_mode;
    sub->m_step = -1;
    sub->m_mode = 0;
    m_fade_type = -1;
    pbookHeapCreate();
    *(int *)m_unk0229C = 0;
    return 1;
}

void func_00131F6C(void) {
}

extern "C" void sceneTerm(MagScene *self)
{
    effManTerm((EffMan *)self->m_eff_man);
    ((S2dMan *)self->m_s2d_man)->close();
    if (self->m_fnt_data) {
        g_bedMemory.free(self->m_fnt_data);
        self->m_fnt_data = 0;
    }
    for (int i = 0; i < MAG_MAX_ACTOR; i++) {
        self->m_actor[i].release(0);
    }
    sceneRemoveAllMaps(self);
    self->m_tex_info.release();
    self->m_life_man.remove(&self->m_color_fader);
    self->m_life_man.term();
    pbookHeapDestroy();
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", s_magSceneDefaultView);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED570);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED580);

extern "C" void i3dCopyPointQuad(float *, const float *);
void vecDirToRot(float *, float *);
static inline bool isAliveModel2048(const DogModel *model)
{
    if (model->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(model->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return model->m_i3r_root != 0;
}

extern "C" void sceneTurnBillboards(MagScene *self)
{
    for (int i = 0; i < 4; i++) {
        DogModel *model = &self->getMap(i)->m_model0;
        if (isAliveModel2048(model)) {
            DogVector dir;
            self->m_camera.getAxisZ(&dir);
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
            int nodeCount = i3rRootGetRootNodeCount(model->m_i3r_root);
            int *pflag = model->getNodeFlag();
            float (*pmat)[4][4] = model->getModelMatrix();
#line 813
            ASSERT(pmat);
            for (int j = 0; j < nodeCount; j++) {
                if (pflag[j] == 1) {
                    float pos[4];
                    i3dCopyPointQuad(pos, pmat[j][3]);
                    i3dVuIdentityMatrix(pmat[j]);
                    i3dVuRotateZ(pmat[j], pmat[j], DOG_PI);
                    i3dVuRotateX(pmat[j], pmat[j], rot.m_x);
                    i3dVuRotateY(pmat[j], pmat[j], rot.m_y);
                    i3dVuTranslateMatrix(pmat[j], pmat[j], pos);
                } else if (pflag[j] == 2) {
                    float pos[4];
                    i3dCopyPointQuad(pos, pmat[j][3]);
                    i3dVuIdentityMatrix(pmat[j]);
                    i3dVuRotateZ(pmat[j], pmat[j], DOG_PI);
                    i3dVuRotateY(pmat[j], pmat[j], rot.m_y);
                    i3dVuTranslateMatrix(pmat[j], pmat[j], pos);
                }
            }
        }
    }
}

extern "C" void sceneLiveBwn(MagScene *self)
{
    MagLifeBwn *bwn = &self->m_bwn;
    if (bwn->m_actor) {
        live__10MagLifeBwn(bwn);
        live__14MagLifeBwnCtrl(self->getBwnCtrl());
        if (self->m_pc.m_actor) {
            DogVector bwnPos = bwn->m_actor->m_pos;
            DogVector pcPos = self->m_pc.m_actor->m_pos;
            float deltaY = bwnPos.m_y - pcPos.m_y;
            if (-250.0f <= deltaY && deltaY <= 250.0f) {
                self->m_actorFlags[self->m_bwn_actor_no] |= 0x60;
            } else {
                self->m_actorFlags[self->m_bwn_actor_no] &= ~0x60;
            }
        }
    }
}


static inline SctGroup *getSctGroup(SctLayer *layer, int idx)
{
    SctGroup *grp = 0;
    if (layer->m_layer && layer->m_groups) {
        grp = &layer->m_groups[idx];
    }
    return grp;
}

extern "C" void scenePlayFootstep(MagScene *self, int theNo)
{
#line 887
    ASSERT_S(self->m_actor_snd[theNo], "m_actor_snd[theNo]");
    DogActor *actor = &self->m_actor[theNo];
    float motFrame = actor->getMotionFrame();
    if (motFrame < 0.0f) {
        return;
    }
    float motSpeed = actor->getMotionFrameSpeed();
    if (motSpeed > -0.1f && motSpeed < 0.1f) {
        return;
    }
    if (actor->getMotionEvents(-1, motFrame, motFrame + motSpeed) & 1) {
        DogVector pos = actor->m_pos;
        SctCell *cell;
        sctMapFindCells(&self->m_sctMap, (float *)&pos, &cell, 0, 40.0f, 0.0f);
        int sndid = -1;
        if (cell) {
            SctGroup *grp = getSctGroup(&self->m_sctMap.m_layers[0], cell->m_groupId);
            if (grp) {
                sndid = grp->m_soundId;
            }
        }
        if (sndid < 0) {
            sndid = self->m_defaultSndId;
        }
        if (sndid > 0) {
#line 933
            ASSERT(sndid < 12);
            int seId = self->m_actor_snd[theNo][sndid];
            if (seId >= 0) {
                DogVector sePos = self->m_actor[theNo].m_pos;
                utlPlaySe(seId, (EffVec4 *)&sePos);
            }
        }
    }
}

extern "C" void scenePlayFootstep(MagScene *self, int);
static inline bool isAliveModel2(const DogModel *model)
{
    if (model->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(model->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return model->m_i3r_root != 0;
}
extern "C" void sceneUpdateActors(MagScene *self, int theA)
{
    for (int i = 0; i < 128; i++) {
        if (isAliveModel2(&self->m_actor[i])) {
            if (theA == 0) {
                if (!(self->m_actorFlags[i] & 8)) {
                    self->m_actor[i].updateMotion();
                    if (self->m_actor_snd[i]) {
                        scenePlayFootstep(self, i);
                    }
                }
            } else if (self->m_actorFlags[i] & 8) {
                self->m_actor[i].updateMotion();
            }
        }
    }
}


extern "C" void scenePushMode8(MagScene *self)
{
    BedSubMode *sub = &self->m_sub_mode;
    int mode = 8;
    sub->push();
    sub->m_mode = mode;
    sub->m_step = -1;
}


extern "C" void scenePopMode(MagScene *self)
{
    self->m_sub_mode.pop();
}


extern "C" void sceneUpdateMode8(MagScene *self, BedPad *, BedPad *)
{
    self->m_life_man.live(4);
    transform__11DogEntityEx(&self->m_camera);
}


#include "bed/bedpad.h"
extern "C" int s2dManStep(S2dMan *);
extern "C" void sceneStepFog(MagScene *);
extern "C" void effManExec(EffMan *);
extern "C" void sceneUpdateCamera(MagScene *);
extern "C" void sceneTurnTenkyu(MagScene *);
extern "C" void sceneStepFocus(MagScene *);
extern "C" void camPathSwitch(MagScene *);
extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" void sceneOpenMenu(MagScene *, int);
extern "C" int sceneIsMenuRunning(MagScene *);
extern "C" void sceneCloseMenu(MagScene *);
extern "C" int func_0011AF10(MagLifePC *);
extern "C" void MagLifeBwnCtrl__vfunc_09(void *, BedPad *);

class MagLifeMenuPad : public MagLife {
public:
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
};

static inline void setEntityPos(DogEntity *entity, float x, float y, float z)
{
    entity->m_pos.m_x = x;
    entity->m_pos.m_y = y;
    entity->m_pos.m_z = z;
    entity->m_dirty = 1;
}

// One frame of the scene, by its mode: 0 waits for the player's actor, 1
// plays, 2 waits until no window is open, 3 opens a menu (7 runs it, 4 closes
// it), 5 waits for the system message, 6 follows func_0011AF10's count with
// the camera above the player, 9 is magscenedebug's mode.
void MagScene::update(BedPad *thePad0, BedPad *thePad1)
{
#ifdef ROR_ENHANCE
    if (ror_enhance_photo_frame(this) || ror_enhance_film_frame(this)) return;
#endif
    s2dManStep((S2dMan *)m_s2d_man);
    BedSubMode *sub = &m_sub_mode;
    int mode = sub->m_mode;
    if (mode == 9) {
        updateDebugWindows(*thePad0, *thePad1);
    } else if (mode == 8) {
        sceneUpdateMode8(this, thePad0, thePad1);
    } else if (mode == 0) {
        sceneStepFog(this);
        effManExec((EffMan *)m_eff_man);
        m_life_man.live(2);
        m_pc.live();
        sceneLiveBwn(this);
        sceneUpdateActors(this, 0);
        sceneUpdateCamera(this);
        transform__11DogEntityEx(&m_camera);
        sceneTurnBillboards(this);
        sceneTurnTenkyu(this);
        sceneStepFocus(this);
        if (m_pc.getActor()) {
            sub->set(1);
        }
    } else if (mode == 2) {
        int i;
        for (i = 0; i < 4; i++) {
            if (m_window[i]) {
                int lifeTimer = m_window[i]->m_lifeTimer;
                if (lifeTimer == 0) {
                    sceneCloseWindow(this, i);
                } else if (lifeTimer > 0 && (unsigned short)((thePad0->m_press >> BEDPAD_BIT_CROSS) & 1)) {
                    sceneCloseWindow(this, i);
                }
            }
        }
        int cnt = 0;
        for (i = 0; i < 4; i++) {
            if (m_window[i] && m_window[i]->m_lifeTimer > 0) {
                cnt++;
            }
        }
        if (cnt <= 0) {
            sub->set(1);
        }
        m_life_man.live(1);
    } else if (mode == 1) {
        sceneStepFog(this);
        effManExec((EffMan *)m_eff_man);
        m_life_man.live(1);
#line 1102
        ASSERT_S(m_pMenuBase == __null, "m_pMenuBase == __null");
        unsigned int repeat = thePad0->m_repeat;
        if ((repeat >> BEDPAD_BIT_START) & 1) {
            if (canOpenStartMenu()) {
                sceneClearCustomMenuFadeFlag();
                sceneRequestMenu(this, 0x10000, 0);
                return;
            }
        } else if ((repeat >> BEDPAD_BIT_SELECT) & 1) {
            if (canOpenMap()) {
                sceneClearCustomMenuFadeFlag();
                sceneRequestMenu(this, 0x10001, 0);
            }
        }
        unsigned int trigger = thePad0->m_trigger;
        if (((trigger >> BEDPAD_BIT_L2) & 1) || ((trigger >> BEDPAD_BIT_R2) & 1)) {
#ifdef ROR_ENHANCE
            if (!ror_enhance_camera_back())
#endif
            camPathSwitch(this);
        }
        if (m_pc.getActor()) {
            m_pc.vfunc16(thePad0);
            if (func_0011AF10(&m_pc) >= 0) {
                sub->set(6);
            }
        }
        m_pc.live();
        if (m_bwn.m_actor) {
            MagLifeBwnCtrl__vfunc_09(&m_bwn_ctrl, thePad1);
        }
        sceneLiveBwn(this);
        sceneUpdateActors(this, 0);
        sceneUpdateCamera(this);
#ifdef ROR_ENHANCE
        ror_enhance_camera(this);
#endif
        transform__11DogEntityEx(&m_camera);
#ifdef ROR_ENHANCE
        ror_enhance_find(this);
#endif
        sceneTurnBillboards(this);
        sceneTurnTenkyu(this);
        sceneStepFocus(this);
    } else if (mode == 3) {
        int done = 0;
        sceneStepFog(this);
        m_life_man.live(1);
        sceneTurnTenkyu(this);
        sceneStepFocus(this);
        if (m_sub_mode.m_menuNo == 0x10007) {
            done = 1;
        } else if (m_sub_mode.m_step <= 0) {
            int frameCount = getMenuFadeOutFrames(m_sub_mode.m_menuNo);
            if (frameCount > 0) {
                int arr[8];
                arr[0] = 0;
                arr[1] = 6;
                arr[2] = frameCount;
                arr[5] = 7;
                processFadeRequest(this, arr);
                m_sub_mode.m_step = 1;
            } else {
                done = 1;
            }
        }
        if (!done) {
            if (getFadeState(this) >= 5) {
                done = 1;
            }
        }
        if (done) {
            sceneOpenMenu(this, m_sub_mode.m_menuNo);
            sub->set(7);
        }
    } else if (mode == 7) {
        m_life_man.live(1);
        sceneUpdateActors(this, 1);
#line 1350
        ASSERT_S(m_pMenuBase, "m_pMenuBase");
        if (m_pMenuBase) {
            m_menu_ret = ((MagLifeMenuPad *)m_pMenuBase)->processPad(*thePad0);
            if (!sceneIsMenuRunning(this)) {
                sceneCloseMenu(this);
                if (m_menu_no != 0x10007) {
                    int arr[8];
                    arr[0] = 0;
                    arr[1] = 1;
                    arr[5] = 7;
                    processFadeRequest(this, arr);
                }
                if (m_menu_no == 0x1000B) {
                    func_0013F130();
                }
            }
        }
    } else if (mode == 4) {
        int done = 0;
        sceneStepFog(this);
        m_life_man.live(1);
        m_pc.live();
        sceneLiveBwn(this);
        sceneUpdateActors(this, 0);
        sceneTurnTenkyu(this);
        sceneStepFocus(this);
        if (m_sub_mode.m_menuNo == 0x10007) {
            done = 1;
        } else if (m_sub_mode.m_step <= 0) {
            int frameCount = getMenuFadeInFrames(m_sub_mode.m_menuNo);
            if (frameCount > 0) {
                int arr[8];
                arr[0] = 0;
                arr[1] = 2;
                arr[2] = frameCount;
                arr[5] = 7;
                processFadeRequest(this, arr);
                m_sub_mode.m_step = 1;
            } else {
                done = 1;
            }
            if (m_pc_actor_no >= 0) {
                pcUpdateWeapon(&m_pc);
            }
        }
        if (!done) {
            if (getFadeState(this) >= 5) {
                int arr[8];
                arr[0] = 0;
                arr[1] = 0;
                arr[5] = 7;
                processFadeRequest(this, arr);
                done = 1;
            }
        }
        if (done) {
            sub->set(1);
        }
    } else if (mode == 5) {
        sceneStepFog(this);
        effManExec((EffMan *)m_eff_man);
        m_life_man.live(1);
        sceneTurnTenkyu(this);
        sceneStepFocus(this);
        m_pc.live();
        sceneUpdateActors(this, 1);
#line 1445
        ASSERT_S(m_sys_msg_window >= 0, "m_sys_msg_window >= 0");
        unsigned int repeat = thePad0->m_repeat;
        if (((repeat >> BEDPAD_BIT_CIRCLE) & 1) || ((repeat >> BEDPAD_BIT_CROSS) & 1)) {
            closeSystemMessage(m_sys_msg_window);
        }
    } else if (mode == 6) {
        sceneStepFog(this);
        m_life_man.live(1);
        m_pc.live();
        int frameCount = func_0011AF10(&m_pc);
        if (frameCount >= 0) {
            if (frameCount == 0) {
                m_camera.setParent(&m_actor[m_pc_actor_no]);
                m_cam_actor = m_pc_actor_no;
            }
            float frameFloat = (float)frameCount;
            setEntityPos(&m_camera, 0.0f, -150.0f - frameFloat * 0.5f, 0.0f);
            m_camera.setRot(-1.5707963f, 0.0f, (frameFloat * DOG_PI2) / 2400.0f - DOG_PI);
        }
        sceneUpdateCamera(this);
        transform__11DogEntityEx(&m_camera);
        sceneTurnBillboards(this);
        sceneTurnTenkyu(this);
        sceneStepFocus(this);
    }
}

extern "C" int sceneGetActorNo(MagScene *self, DogActor *thePtr)
{
#line 1495
    ASSERT(thePtr);
    return (unsigned int)((char *)thePtr - (char *)self->m_actor) / sizeof(DogActor);
}


extern "C" int sceneGetMotionNo(MagScene *self, int theNo)
{
    DogMotionBlend *blend = &self->m_actor[theNo].m_motion_now;
    int motNo;
    if (blend->m_main.m_speed == 0.0f) {
        motNo = ~blend->getMainMotionNo();
    } else {
        motNo = blend->getMainMotionNo();
    }
    return motNo;
}


extern "C" void scenePlayMotion(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD)
{
    if (theA >= 0) {
        self->m_actor[theNo].setInterpolation(theA);
    }
    DogActor *actor = &self->m_actor[theNo];
    actor->playMotion(theID, 0, theD, -1, -1);
    actor->m_motion_flag[0] = theB >> 8;
    actor->m_motion_flag[1] = theB & 0xFF;
}

extern "C" void sceneChangeMotion(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD)
{
    if (theA >= 0) {
        self->m_actor[theNo].setInterpolation(theA);
    }
    self->m_actor[theNo].changeMotion(theID, theB >> 8, theD, theB & 0xFF, -1);
}

extern "C" void scenePlayMotionByName(MagScene *self, int theNo, const char *theName, int theA, int theB, int theC, float theD)
{
    int motNo = self->m_actor[theNo].getMotionNoByFullName(theName);
    if (motNo >= 0) {
        scenePlayMotion(self, theNo, motNo, theA, theB, theC, theD);
    }
}


extern "C" void sceneChangeMotionByName(MagScene *self, int theNo, const char *theName, int theA, int theB, int theC, float theD)
{
    int motNo = self->m_actor[theNo].getMotionNoByFullName(theName);
    if (motNo >= 0) {
        sceneChangeMotion(self, theNo, motNo, theA, theB, theC, theD);
    }
}


extern "C" void sceneSetMotionSpeed(MagScene *self, int theNo, float theSpeed)
{
    self->m_actor[theNo].m_motion_now.setMainSpeed(theSpeed * 0.016666694f);
}


extern "C" float sceneGetMotionLength(MagScene *self, int theNo, int theID)
{
    if (theID < 0) {
        theID = self->m_actor[theNo].m_motion_now.getMainMotionNo();
    }
    return self->m_actor[theNo].getMotionLength(theID);
}


extern "C" float sceneGetMotionSpeed(MagScene *self, int theNo)
{
    return self->m_actor[theNo].m_motion_now.m_main.m_speed;
}


extern "C" float privateColliSegment(MagScene *, DogModelHit *, const DogVector &, const DogVector &);
static inline bool isAliveModel3454(const DogModel *model)
{
    if (model->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(model->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return model->m_i3r_root != 0;
}

extern "C" float sceneCollideSegment(MagScene *self, DogModelHit *theHit, DogVector *theFrom, DogVector *theTo, int theNo)
{
    if (theTo->m_y == 0.0f) {
        float hitDist = privateColliSegment(self, theHit, *theFrom, *theTo);
        if (hitDist >= 0.0f) {
            return hitDist;
        }
    }
    if (theNo >= 0) {
        if (self->m_map[theNo].m_id < 0) {
            return -1.0f;
        }
        if (!isAliveModel3454(&self->m_map[theNo].m_model2)) {
            return -1.0f;
        }
        return self->m_map[theNo].m_model2.collide(theHit, &theFrom->m_x, &theTo->m_x);
    }
    for (int i = 0; i < 4; i++) {
        if (self->m_map[i].m_id >= 0) {
            if (isAliveModel3454(&self->m_map[i].m_model2)) {
                float hitDist = self->m_map[i].m_model2.collide(theHit, &theFrom->m_x, &theTo->m_x);
                if (hitDist >= 0.0f) {
                    return hitDist;
                }
            }
        }
    }
    return -1.0f;
}

extern "C" float privateColliSphere(MagScene *, DogModelHit *, const float *, float);
static inline bool modelIsAlive(DogModel *model)
{
    if (model->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(model->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return model->m_i3r_root != 0;
}

extern "C" float sceneCollideSphere(MagScene *self, DogModelHit *theHit, const float *theCenter, float fparg0)
{
    if (fparg0 <= 0.0f) {
        return -1.0f;
    }
    float hitDist = privateColliSphere(self, theHit, theCenter, fparg0);
    if (hitDist >= 0.0f) {
        return hitDist;
    }
    if (self->m_map[0].m_id < 0) {
        return -1.0f;
    }
    if (!modelIsAlive(&self->m_map[0].m_model2)) {
        return -1.0f;
    }
    return self->m_map[0].m_model2.collideSphere(theHit, theCenter, fparg0);
}

extern "C" float sceneGetHitY(MagScene *self, DogVector *theFrom, DogVector *theTo)
{
    DogModelHit hit;
    hit.m_node = -1;
    float hitDist = sceneCollideSegment(self, &hit, theFrom, theTo, 0);
    if (0.0f <= hitDist && hitDist <= 1.0f) {
        return theFrom->m_y + theTo->m_y * hitDist;
    }
    return 100000.0f;
}

extern "C" float fabsf(float);
extern "C" float privateColliCylinder(MagScene *self, DogModelHit *theHit, const float *thePos, float theH, float inR)
{
    // Preserve the radius input in f21; f22/f23 hold the two loop invariants.
    register float theR PS2_REG("$f21") = inR;
#line 1683
    ASSERT(theH < 0.0f);
    register float radiusSq PS2_REG("$f22") = theR * theR;
    float centerY = thePos[1] + theH * 0.5f;
    // Keep the absolute height in f23 without tying the radius input to f22.
    register float absH PS2_REG("$f23") = fabsf(theH);
    MagPrivateColli *colli = self->m_private_colli;
    for (int i = 0; i < 256; i++, colli++) {
        if (colli->m_p1.m_y == colli->m_p2.m_y) {
            continue;
        }
        if (fabsf((colli->m_p1.m_y + colli->m_p2.m_y) * 0.5f - centerY) > (fabsf(colli->m_p1.m_y - colli->m_p2.m_y) + absH) * 0.5f) {
            continue;
        }
        DogVector segStart = colli->m_p1;
        segStart.m_y = thePos[1];
        DogVector segVec = colli->m_p2;
        float *segPtr = &segVec.m_x;
        segPtr[0] -= colli->m_p1.m_x;
        segPtr[3] = 1.0f;
        segPtr[1] = 0.0f;
        segPtr[2] -= colli->m_p1.m_z;
        float segRatio;
        if (i3dDistSqPointSegment(thePos, &segStart.m_x, segPtr, &segRatio) <= radiusSq) {
            if (theHit) {
                theHit->m_normal.m_x = -segVec.m_z;
                theHit->m_normal.m_y = 0.0f;
                theHit->m_normal.m_z = segVec.m_x;
                vecNormalize(&theHit->m_normal.m_x);
            }
            return 1.0f;
        }
    }
    return -1.0f;
}

extern "C" float i3dDistSqSegmentSegment(const DogVector *, const DogVector *, const DogVector *, const DogVector *, float *, float *);
void vecNormalize(float *vec);
extern "C" float fabsf(float);
extern "C" float privateColliSegment(MagScene *self, DogModelHit *theHit, const DogVector &theP, const DogVector &theD)
{
#line 1740
    ASSERT(theD.m_y == 0.0f);
    MagPrivateColli *colli = self->m_private_colli;
    for (int i = 0; i < 256; i++, colli++) {
        if (colli->m_p1.m_y == colli->m_p2.m_y) {
            continue;
        }
        if (fabsf((colli->m_p1.m_y + colli->m_p2.m_y) * 0.5f - theP.m_y) > fabsf(colli->m_p1.m_y - colli->m_p2.m_y) * 0.5f) {
            continue;
        }
        DogVector segStart = colli->m_p1;
        segStart.m_y = theP.m_y;
        DogVector segVec = colli->m_p2;
        float *segPtr = &segVec.m_x;
        segPtr[0] -= colli->m_p1.m_x;
        segPtr[3] = 1.0f;
        segPtr[1] = 0.0f;
        segPtr[2] -= colli->m_p1.m_z;
        float hitRatio0, hitRatio1;
        if (i3dDistSqSegmentSegment(&theP, &theD, &segStart, &segVec, &hitRatio0, &hitRatio1) == 0.0f) {
            if (theHit) {
                theHit->m_normal.m_x = -segVec.m_z;
                theHit->m_normal.m_y = 0.0f;
                theHit->m_normal.m_z = segVec.m_x;
                vecNormalize(&theHit->m_normal.m_x);
            }
            return hitRatio0;
        }
    }
    return -1.0f;
}

extern "C" float fabsf(float);
extern "C" float privateColliSphere(MagScene *self, DogModelHit *theHit, const float *thePos, float theR)
{
#line 1794
    ASSERT(theR > 0.0f);
    MagPrivateColli *colli = self->m_private_colli;
    for (int i = 0; i < 256; i++, colli++) {
        if (colli->m_p1.m_y == colli->m_p2.m_y) {
            continue;
        }
        if (fabsf((colli->m_p1.m_y + colli->m_p2.m_y) * 0.5f - thePos[1]) > fabsf(colli->m_p1.m_y - colli->m_p2.m_y) * 0.5f) {
            continue;
        }
        DogVector segStart = colli->m_p1;
        segStart.m_y = thePos[1];
        DogVector segVec = colli->m_p2;
        float *segPtr = &segVec.m_x;
        segPtr[0] -= colli->m_p1.m_x;
        segPtr[3] = 1.0f;
        segPtr[1] = 0.0f;
        segPtr[2] -= colli->m_p1.m_z;
        float segRatio;
        if (sqrtf(i3dDistSqPointSegment(thePos, &segStart.m_x, segPtr, &segRatio)) <= theR) {
            if (theHit) {
                theHit->m_normal.m_x = -segVec.m_z;
                theHit->m_normal.m_y = 0.0f;
                theHit->m_normal.m_z = segVec.m_x;
                vecNormalize(&theHit->m_normal.m_x);
            }
            return 1.0f;
        }
    }
    return -1.0f;
}

extern "C" float privateColliCylinder(MagScene *, DogModelHit *, const float *, float, float);
static inline bool isAliveModel(const DogModel *model)
{
    if (model->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(model->m_i3r_root)) ? (void)0 : ror_assert(D_002ED570, 248, D_002ED580));
    }
    return model->m_i3r_root != 0;
}

extern "C" float sceneCollideWall(MagScene *self, const float *theFrom, const float *theTo, int theNo, float theRadius, DogModelHit *theHit)
{
    float hitDist = privateColliCylinder(self, theHit, theFrom, theTo[1], theRadius);
    if (hitDist >= 0.0f) {
        return hitDist;
    }
    if (theNo >= 0) {
        return self->m_map[theNo].m_model2.collideWall(theFrom, theTo, theRadius, theHit);
    }
    for (int i = 0; i < 4; i++) {
        if (self->m_map[i].m_id >= 0) {
            if (isAliveModel(&self->m_map[i].m_model2)) {
                hitDist = self->m_map[i].m_model2.collideWall(theFrom, theTo, theRadius, theHit);
                if (hitDist >= 0.0f) {
                    return hitDist;
                }
            }
        }
    }
    return -1.0f;
}

extern "C" int sceneAddStrip(MagScene *self, int count, int pts, int cols, int mat, int life)
{
    for (int i = 0; 0x2000 > i; i++) {
        switch (self->m_strip[i].m_sub.m_kind)
        {
            case -1:
                self->m_strip[i].m_sub.m_mat = mat;
                self->m_strip[i].m_sub.m_life = life;
                self->m_strip[i].m_sub.m_count = count;
                self->m_strip[i].m_sub.m_pts = pts;
                self->m_strip[i].m_sub.m_kind = 0;
                self->m_strip[i].m_cols = cols;
                return i;
        }
    }
    return -1;
}

extern "C" int sceneAddStripKind1(MagScene *self, int count, int pts, int cols, int mat)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_strip[i].m_sub.m_kind == -1) {
            self->m_strip[i].m_sub.m_kind = 1;
            self->m_strip[i].m_sub.m_count = count;
            self->m_strip[i].m_sub.m_pts = pts;
            self->m_strip[i].m_sub.m_mat = mat;
            self->m_strip[i].m_cols = cols;
            return i;
        }
    }
    return -1;
}

extern "C" int sceneAddLineStrip(MagScene *self, int count, int pts, unsigned int rgba, int mat)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_strip[i].m_sub.m_kind == -1) {
            self->m_strip[i].m_sub.m_mat = mat;
            self->m_strip[i].m_sub.m_count = count;
            self->m_strip[i].m_sub.m_pts = pts;
            self->m_strip[i].m_sub.m_kind = 2;
            self->m_strip[i].m_r = (float)(rgba & 0xFF) / 255.0f;
            self->m_strip[i].m_g = (float)((rgba >> 8) & 0xFF) / 255.0f;
            self->m_strip[i].m_b = (float)((rgba >> 16) & 0xFF) / 255.0f;
            self->m_strip[i].m_a = (float)((rgba >> 24) & 0xFF) / 128.0f;
            return i;
        }
    }
    return -1;
}

extern "C" int sceneAddStripKind3(MagScene *self, int pts, int mat, unsigned int rgba)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_strip[i].m_sub.m_kind == -1) {
            self->m_strip[i].m_sub.m_mat = mat;
            self->m_strip[i].m_sub.m_pts = pts;
            self->m_strip[i].m_sub.m_kind = 3;
            self->m_strip[i].m_r = (float)(rgba & 0xFF) / 255.0f;
            self->m_strip[i].m_g = (float)((rgba >> 8) & 0xFF) / 255.0f;
            self->m_strip[i].m_b = (float)((rgba >> 16) & 0xFF) / 255.0f;
            self->m_strip[i].m_a = (float)((rgba >> 24) & 0xFF) / 128.0f;
            return i;
        }
    }
    return -1;
}

extern "C" int sceneAddStripKind4(MagScene *self, int pts, unsigned int rgba)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_strip[i].m_sub.m_kind == -1) {
            self->m_strip[i].m_sub.m_kind = 4;
            self->m_strip[i].m_sub.m_pts = pts;
            self->m_strip[i].m_r = (float)(rgba & 0xFF) / 255.0f;
            self->m_strip[i].m_g = (float)((rgba >> 8) & 0xFF) / 255.0f;
            self->m_strip[i].m_b = (float)((rgba >> 16) & 0xFF) / 255.0f;
            self->m_strip[i].m_a = (float)((rgba >> 24) & 0xFF) / 128.0f;
            return i;
        }
    }
    return -1;
}

extern "C" int sceneAddStripKind5(MagScene *self, int mat, float fparg0)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_strip[i].m_sub.m_kind == -1) {
            self->m_strip[i].m_sub.m_kind = 5;
            self->m_strip[i].m_sub.m_mat = mat;
            self->m_strip[i].m_r = fparg0;
            return i;
        }
    }
    return -1;
}

extern "C" int sceneSetStripColor(MagScene *self, int stripIdx, unsigned int rgba)
{
    self->m_strip[stripIdx].m_r = (float)(rgba & 0xFF) / 255.0f;
    self->m_strip[stripIdx].m_g = (float)((rgba >> 8) & 0xFF) / 255.0f;
    self->m_strip[stripIdx].m_b = (float)((rgba >> 16) & 0xFF) / 255.0f;
    self->m_strip[stripIdx].m_a = (float)((rgba >> 24) & 0xFF) / 128.0f;
    return 1;
}

extern "C" int sceneCopyStrip(MagScene *self, const MagUnk437E0 *srcStrip)
{
    for (int i = 0; i < 0x2000; i++) {
        if (self->m_strip[i].m_sub.m_kind == -1) {
            self->m_strip[i] = *srcStrip;
            return i;
        }
    }
    return -1;
}

extern "C" void sceneClearStrip(MagScene *self, int stripIdx)
{
    if (stripIdx < 0) {
        for (int i = 0; i < 0x2000; i++) {
            self->m_strip[i].m_sub.m_kind = self->m_strip[i].m_sub.m_life = -1;
            self->m_strip[i].m_sub.m_count = 0;
            self->m_strip[i].m_sub.m_pts = 0;
            self->m_strip[i].m_cols = 0;
        }
    } else {
        self->m_strip[stripIdx].m_sub.m_kind = self->m_strip[stripIdx].m_sub.m_life = -1;
        self->m_strip[stripIdx].m_sub.m_count = 0;
        self->m_strip[stripIdx].m_sub.m_pts = 0;
        self->m_strip[stripIdx].m_cols = 0;
    }
}

extern "C" int sceneOpenWindow(MagScene *self, int theW, int theH, int theA, int theFlag)
{
    int winIdx;
    for (winIdx = 0; winIdx < 4; winIdx++) {
        if (!self->m_window[winIdx]) {
            break;
        }
    }
    if (winIdx >= 4) {
        return -1;
    }
    self->m_window[winIdx] = new MagLifeWindow;
#line 2110
    ASSERT_S(self->m_window[winIdx], "m_window[ n ]");
    self->m_window[winIdx]->initSize(theW, theH);
    fntSetFont(&self->m_fnt_man[winIdx].m_canvas, self->m_fnt_data);
    self->m_window[winIdx]->setFontManager(&self->m_fnt_man[winIdx].m_canvas);
    self->m_window[winIdx]->m_font_tex = self->m_font_tex[winIdx];
    self->m_window[winIdx]->m_lifeTimer = theFlag;
    if (theFlag > 0) {
        BedSubMode *sub = &self->m_sub_mode;
        sub->m_mode = 2;
        sub->m_step = -1;
    }
    self->m_life_man.add(self->m_window[winIdx], 0x800C);
    return winIdx;
}


extern "C" void sceneCloseWindow(MagScene *self, int winNo)
{
#line 2137
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        self->m_life_man.remove(self->m_window[winNo]);
        delete self->m_window[winNo];
        self->m_window[winNo] = 0;
    }
}


void MagScene::setWindowRect(int theN, int *theParam)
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


extern "C" void sceneSetWindowPos(MagScene *self, int winNo, int theX, int theY, int theZ)
{
#line 2179
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    MagLifeWindow *win = self->m_window[winNo];
    if (win) {
        register float x PS2_REG("$f3") = (float)theX;
        register float y PS2_REG("$f1") = (float)theY;
        register float z PS2_REG("$f2") = (float)theZ;
        register float weight PS2_REG("$f0") = 1.0f;
        float pos[4] __attribute__((aligned(16)));
        pos[3] = weight;
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
        *(u_long128 *)&win->m_pos = *(u_long128 *)pos;
    }
}


extern "C" void sceneSetWindowSize(MagScene *self, int winNo, int theW, int theH)
{
#line 2194
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    MagLifeWindow *win = self->m_window[winNo];
    if (win) {
        win->m_w = theW;
        win->m_h = theH;
    }
}


extern "C" void sceneGetWindowPosXY(MagScene *self, int winNo, int outX, int outY)
{
#line 2205
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        windowGetPosXY(self->m_window[winNo], (int *)outX, (int *)outY);
    }
}


extern "C" void sceneGetWindowPos(MagScene *self, int winNo, int *theX, int *theY, int *theZ)
{
#line 2215
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        windowGetPosXYZ(self->m_window[winNo], theX, theY, theZ);
    }
}


extern "C" void sceneGetWindowSize(MagScene *self, int theN, int *theW, int *theH)
{
#line 2225
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *win = self->m_window[theN];
    if (win) {
        *theW = win->m_w;
        *theH = win->m_h;
    }
}


extern "C" void sceneSetWindowTexRect(MagScene *self, int theN, int theX, int theY, int theW, int theH)
{
#line 2242
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *win = self->m_window[theN];
    if (win) {
        win->m_tex_u0 = theX;
        win->m_tex_v0 = theY;
        win->m_tex_u1 = theW;
        win->m_tex_v1 = theH;
    }
}


extern "C" void sceneGetWindowTexRect(MagScene *self, int theN, int *theX, int *theY, int *theW, int *theH)
{
#line 2252
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *win = self->m_window[theN];
    if (win) {
        *theX = win->m_tex_u0;
        *theY = win->m_tex_v0;
        *theW = win->m_tex_u1;
        *theH = win->m_tex_v1;
    }
}


extern "C" void sceneGetWindowCharH(MagScene *self, int theN, int *theOut)
{
#line 2262
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    MagLifeWindow *win = self->m_window[theN];
    if (win) {
        *theOut = win->m_ch_h;
    }
}


extern "C" void sceneGetWindowCharMetrics(MagScene *self, int winNo, int colIdx, int outW, int outH, int outAdvance)
{
#line 2272
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        windowGetCharMetrics(self->m_window[winNo], colIdx, (int *)outW, (int *)outH, (int *)outAdvance);
    }
}


extern "C" void sceneSetWindowUseProp(MagScene *self, int winNo, int useProp)
{
#line 2282
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        windowSetProportional(self->m_window[winNo], useProp);
    }
}


extern "C" void sceneSetWindowFixedStep(MagScene *self, int winNo, int fixedStep)
{
#line 2292
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        windowSetFixedStep(self->m_window[winNo], fixedStep);
    }
}


extern "C" void sceneSetWindowPropStep(MagScene *self, int winNo, int propStep)
{
#line 2302
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        windowSetPropStep(self->m_window[winNo], propStep);
    }
}


extern "C" void sceneFadeInWindow(MagScene *self, int theN, int frames, int mode, int flags)
{
#line 2318
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    if (self->m_window[theN]) {
        windowFadeIn(self->m_window[theN], frames, mode, flags);
    }
}


extern "C" void sceneFadeOutWindow(MagScene *self, int theN, int frames, int mode, int flags)
{
#line 2333
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    if (self->m_window[theN]) {
        windowFadeOut(self->m_window[theN], frames, mode, flags);
    }
}


extern "C" void sceneHideWindow(MagScene *self, int winNo, int theHide)
{
#line 2349
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        self->m_window[winNo]->setHide(theHide != 0);
    }
}


INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED680);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene", D_002ED6A8);

void MagScene::drawWindowText(int winNo, int theB, int theC, int str, int theE)
{
#line 2369
    ASSERT(str != __null);
#line 2371
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (m_window[winNo]) {
        windowDrawText(m_window[winNo], theB, theC, (const char *)str, theE);
        tag_I3dTexInfo_s *pti = m_tex_info.getTexInfo(m_font_tex[winNo]);
#line 2381
        ASSERT(pti);
        ASSERT(pti->pPicture);
        i3dPictureReleaseResource(pti->pPicture);
    }
}

extern "C" void sceneAddWindowText(MagScene *self, int winNo, int theA, int theB)
{
#line 2395
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    if (self->m_window[winNo]) {
        windowAddText(self->m_window[winNo], (const char *)theA, theB);
        tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
        i3dPictureReleaseResource(tab[self->m_font_tex[winNo]].pPicture);
    }
}


extern "C" void sceneSetPageBgColor(MagScene *self, int winNo, int theA)
{
#line 2409
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    fntSetBgColor(&self->m_fnt_man[winNo].m_canvas, theA);
}


extern "C" void sceneSetPageAlpha(MagScene *self, int winNo, int theA)
{
#line 2417
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    fntSetAlphaFlag(&self->m_fnt_man[winNo].m_canvas, theA);
    sceneSetPageBgColor(self, winNo, 0);
}


extern "C" void sceneSetPageFgColor(MagScene *self, int theN, int theA)
{
    fntSetTextColor(&self->m_fnt_man[theN].m_canvas, theA);
}


extern "C" int sceneGetTextWidth(MagScene *self, int theN, const char *theText)
{
    return fntGetTextWidth(&self->m_fnt_man[theN].m_canvas, (const unsigned char *)theText);
}


extern "C" void sceneClearPage(MagScene *self, int winNo)
{
#line 2452
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    clear__9FntCanvas(&self->m_fnt_man[winNo].m_canvas);
    tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
    i3dPictureReleaseResource(tab[self->m_font_tex[winNo]].pPicture);
}


extern "C" void sceneSendPage(MagScene *self, int winNo)
{
#line 2469
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
    i3dPictureReleaseResource(tab[self->m_font_tex[winNo]].pPicture);
}


extern "C" void sceneScrollPage(MagScene *self, int theN, int theA)
{
#line 2478
    ASSERT_S(theN >= 0 && theN < MAX_WINDOW, D_002ED6A8);
    fntScroll(&self->m_fnt_man[theN].m_canvas, theA);
    tag_I3dTexInfo_s *tab = self->m_tex_info.m_tex_info;
    i3dPictureReleaseResource(tab[self->m_font_tex[theN]].pPicture);
}


extern "C" void sceneSetPageFont(MagScene *self, int winNo)
{
#line 2489
    ASSERT_S(winNo >= 0 && winNo < MAX_WINDOW, D_002ED680);
    fntSetFont(&self->m_fnt_man[winNo].m_canvas, self->m_fnt_data);
}


extern "C" void sceneRequestMenu(MagScene *self, int theA, int theB)
{
    BedSubMode *sub = &self->m_sub_mode;
    sub->m_mode = 3;
    register int next PS2_REG("$3") = -1;
    sub->m_step = next;
    self->m_menu_param = theB;
    self->m_sub_mode.m_menuNo = theA;
    self->m_sub_mode.m_unk0C = *(unsigned short *)&self->m_pc_actor_no | (*(unsigned short *)&self->m_pc_type << 16);
    pauseGame(self, theA);
}


class MagLifeMenuEx : public MagLife {
public:
    MagScene *m_menu_scene;         // +0x30
    int m_menuKind;                    // +0x34
    int m_param;                    // +0x38

    virtual void init(DogTexInfo *theTex);
    virtual void term();
    virtual int isInit();

    void setSceneParam(MagScene *theScene, int theParam) {
        m_menu_scene = theScene;
        m_param = theParam;
    }
};

struct MagMenuSp1 : public MagLifeMenuEx {
    unsigned char m_sp1_pad[0x80 - sizeof(MagLifeMenuEx)];
    MagMenuSp1() asm("__18MagLifeMenuSpecial");
};
struct MagMenuSp2 : public MagLifeMenuEx {
    unsigned char m_sp2_pad[0x70 - sizeof(MagLifeMenuEx)];
    MagMenuSp2() asm("__19MagLifeMenuSpecial2");
};

extern "C" void sceneOpenMenu(MagScene *self, int theNo)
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
        ((MagLifeMenuEx *)self->m_pMenuBase)->m_menuKind = theNo - 0x1000C;
        break;
    case 0x10010:
        self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x40780 - 0x2BE60];
        break;
    default:
        if (theNo > 0x20000 && theNo < 0x800000) {
            if (theNo & 0x40000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x3F620 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_menuKind = theNo;
            } else if (theNo & 0x80000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x40720 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_menuKind = theNo;
            } else if (theNo & 0x100000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x35440 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_menuKind = theNo;
            } else if (theNo & 0x200000) {
                self->m_pMenuBase = (MagLifeMenu *)&self->m_menu_buf[0x35440 - 0x2BE60];
                ((MagLifeMenuEx *)self->m_pMenuBase)->m_menuKind = theNo;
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
    if (((MagLifeMenuEx *)self->m_pMenuBase)->isInit() == 0) {
        ((MagLifeMenuEx *)self->m_pMenuBase)->setSceneParam(self, self->m_menu_param);
        ((MagLifeMenuEx *)self->m_pMenuBase)->init(&self->m_tex_info);
    }
    self->m_life_man.add(self->m_pMenuBase, 0x8002);
    self->m_menu_no = theNo;
    self->m_menu_ret = 0;
}

extern "C" int sceneIsMenuRunning(MagScene *self)
{
    return self->m_menu_ret == 0;
}


extern "C" void sceneCloseMenu(MagScene *self)
{
    if (self->m_pMenuBase) {
        int kind = self->m_menu_no;
        if (kind != 0x10000) {
            self->m_pMenuBase->term();
        }
        self->m_life_man.remove(self->m_pMenuBase);
        if (self->m_menu_no >= 0x1000B && self->m_menu_no <= 0x1000F) {
            delete self->m_pMenuBase;
        }
        self->m_pMenuBase = 0;
        self->m_menu_no = -1;
        self->resumeGame();
        BedSubMode *sub = &self->m_sub_mode;
        sub->m_step = -1;
        sub->m_mode = 4;
        if (kind == 0x10010) {
            self->sceneClearCustomMenuFadeFlag();
            sceneRequestMenu(self, 0x10005, 0);
        }
    }
}

extern "C" void sceneOpenKeyHole(MagScene *self, const char *theTexName)
{
#line 2711
    ASSERT(theTexName);
    MagLife *fader = &self->m_tex_fader;
    faderLoadTexName((MagFader *)fader, &self->m_tex_info, theTexName);
    MagLifeManager *man = &self->m_life_man;
    keyHoleSet((MagLifeFadeKeyHole *)fader, 5, 0);
    if (man->indexOf(fader) < 0) {
        man->add(fader, 0x8003);
    }
}


extern "C" void sceneSetKeyHoleZoom(MagScene *self, float theMagnify, int theA)
{
#line 2725
    ASSERT(theMagnify > 0.0f);
    keyHoleZoom(&self->m_tex_fader, theMagnify, theA);
}


extern "C" void sceneCloseKeyHole(MagScene *self)
{
    MagLife *fader = &self->m_tex_fader;
    self->m_life_man.remove(fader);
    faderReleaseTex((MagFader *)fader, &self->m_tex_info);
}


extern "C" int addPrivateColli(MagPrivateColli *theColli, const float *theP1, const float *theP2)
{
#line 2740
    ASSERT(theP1);
    ASSERT(theP2);
    ASSERT(theP1[1] != theP2[1]);
    MagPrivateColli *colli = theColli;
    for (int i = 0; i < 256; i++, colli++) {
        if (colli->m_p1.m_y == colli->m_p2.m_y) {
            colli->m_p1.m_x = theP1[0];
            colli->m_p1.m_y = theP1[1];
            colli->m_p1.m_z = theP1[2];
            colli->m_p1.m_w = 0.0f;
            colli->m_p2.m_x = theP2[0];
            colli->m_p2.m_y = theP2[1];
            colli->m_p2.m_z = theP2[2];
            colli->m_p2.m_w = 0.0f;
            return i;
        }
    }
#line 2764
    ASSERT_S(0, D_002ED4B8);
    return -1;
}

#define MAX_PRIVATE_COLLI 256
extern "C" void removePrivateColli(MagPrivateColli *theColli, int theID)
{
#line 2773
    ASSERT(theID >= 0 && theID < MAX_PRIVATE_COLLI);
    MagPrivateColli *colli = &theColli[theID];
    colli->m_p1.m_y = colli->m_p2.m_y = 0.0f;
}

extern "C" void sceneResetForMap(MagScene *self)
{
    for (int i = 0; i < 256; i++) {
        self->m_private_colli[i].m_p1.m_y = self->m_private_colli[i].m_p2.m_y = 0.0f;
    }
    for (int i = 0; i < MAG_MAX_ACTOR; i++) {
        self->m_actor[i].resetForMap();
    }
    self->m_pc.reset4MapJump();
    reset4MapJump__10MagLifeBwn(&self->m_bwn);
    func_0012AB18(self->getBwnCtrl());
}

void MagScene::termWorld()
{
    MagLifeBwnCtrl *ctrl = getBwnCtrl();
    ctrl->setMission(MISSION_NONE);
    utlFindClear(&ctrl->m_find);
    termWorld__9MagLifePC(&m_pc);
}


void func_00136098(void) {
}

// The scene's constructor and destructor. The members magscene.h keeps as
// bytes (it does not include the menus' headers) build their objects here.
class MagLifeMenuBoard3D;
extern "C" int menuBoardGetMotionId(MagLifeMenuBoard3D *);
struct MnuDiary;
struct MnuPBook;
extern "C" void _$_8MnuDiary(MnuDiary *, int);
extern "C" void _$_8MnuPBook(MnuPBook *, int);
extern void *_vt$16MagLifeMenuPBook[];

extern "C" void selectLanguageDtor(MnuSelectLanguage *, int);
extern "C" void mnuBoardDtor(MnuBoard *, int);
extern "C" void mnuNowDtor(MnuNow *, int);
extern "C" void mnuMcdDtor(MnuMcd *, int);
extern "C" void mnuMovieDtor(MnuMovie *, int);
extern "C" void mnuOptDtor(MnuOpt *, int);
extern "C" void mnuTitleDtor(MnuTitle *, int);
extern "C" void mnuSvldDtor(MnuSvld *, int);
extern "C" void mnuStockDtor(MnuStock *, int);
extern "C" void _$_6MnuMap(MnuMap *, int);
extern "C" void mnuItemDtor(MnuItem *, int);

inline MagLifeMenuSelLang::~MagLifeMenuSelLang()
{
    selectLanguageDtor(getMenu(), 2);
}

inline MagLifeMenuBoard2D::~MagLifeMenuBoard2D()
{
    mnuBoardDtor(getMenu(), 2);
}

inline MagLifeMenuNow::~MagLifeMenuNow()
{
    mnuNowDtor(getMenu(), 2);
}

inline MagLifeMenuMcd::~MagLifeMenuMcd()
{
    mnuMcdDtor(getMenu(), 2);
}

inline MagLifeMenuMovie::~MagLifeMenuMovie()
{
    mnuMovieDtor(getMenu(), 2);
}

inline MagLifeMenuOpt::~MagLifeMenuOpt()
{
    mnuOptDtor(getMenu(), 2);
}

inline MagLifeMenuTitle::~MagLifeMenuTitle()
{
    mnuTitleDtor(getMenu(), 2);
}

inline MagLifeMenuLoad::~MagLifeMenuLoad()
{
    mnuSvldDtor(getMenu(), 2);
}

inline MagLifeMenuSave::~MagLifeMenuSave()
{
    mnuSvldDtor(getMenu(), 2);
}

inline MagLifeMenuStock::~MagLifeMenuStock()
{
    mnuStockDtor(getMenu(), 2);
}

inline MagLifeMenuMap::~MagLifeMenuMap()
{
    _$_6MnuMap(getMenu(), 2);
}

inline MagLifeMenuItem::~MagLifeMenuItem()
{
    mnuItemDtor(getMenu(), 2);
}

inline MagSceneLightPoolStorage::~MagSceneLightPoolStorage()
{
    ((DogLightPool *)m_data)->release();
}

inline MagSceneBwnCtrlStorage::~MagSceneBwnCtrlStorage()
{
    ((MagLifeBwnCtrl *)this)->MagLife0::~MagLife0();
}

inline MagSceneBoard3DStorage::~MagSceneBoard3DStorage()
{
    dtor_18MagLifeMenuBoard3D((MagLifeMenuBoard3D *)m_data, 2);
}

inline MagScenePBookStorage::~MagScenePBookStorage()
{
    MagLifeMenuPBook *pbook = (MagLifeMenuPBook *)m_data;
    pbook->m_vtable = _vt$16MagLifeMenuPBook;
    _$_8MnuDiary((MnuDiary *)pbook->m_diary, 2);
    _$_8MnuPBook((MnuPBook *)pbook->m_pbook, 2);
    ((MagLife0 *)pbook)->MagLife0::~MagLife0();
}

extern "C" void sceneInitFocus(MagScene *);
extern "C" void mnuItemClear(MnuItem *);
extern "C" void __6MnuMap(MnuMap *);
extern "C" void mnuStockCtor(MnuStock *);
extern "C" void mnuSvldCtor(MnuSvld *);
extern "C" void __16MagLifeMenuPBook(MagLifeMenuPBook *);
extern "C" void mnuTitleClear(MnuTitle *);
extern "C" void mnuOptClear(MnuOpt *);
extern "C" void mnuMovieClear(MnuMovie *);
extern "C" void mnuMcdCtor(MnuMcd *);
extern "C" void mnuNowClear(MnuNow *);
extern "C" void mnuBoardClear(MnuBoard *);
extern "C" void __18MagLifeMenuBoard3D(MagLifeMenuBoard3D *);
extern "C" void mnuBoardInit(MnuBoard *, int);
extern "C" void mnuBoardTerm(MnuBoard *);
extern "C" int mnuBoardIsActive(MnuBoard *);
extern "C" int mnuBoardStep(MnuBoard *, const BedPad *);
extern "C" void mnuBoardDraw(MnuBoard *, int);
extern "C" void selectLanguageCtor(MnuSelectLanguage *);
extern "C" void fntCanvasInit(FntCanvas *);
extern "C" void bwnCtrlCtor(MagLifeBwnCtrl *);

inline MagLifeMenuItem::MagLifeMenuItem()
{
    mnuItemClear(getMenu());
}

inline MagLifeMenuMap::MagLifeMenuMap()
{
    __6MnuMap(getMenu());
}

inline MagLifeMenuStock::MagLifeMenuStock()
{
    mnuStockCtor(getMenu());
}

inline MagLifeMenuSave::MagLifeMenuSave()
{
    mnuSvldCtor(getMenu());
    getMenu()->m_isLoad = 1;
}

inline MagLifeMenuLoad::MagLifeMenuLoad()
{
    mnuSvldCtor(getMenu());
    getMenu()->m_isLoad = 0;
}

inline MagLifeMenuTitle::MagLifeMenuTitle()
{
    mnuTitleClear(getMenu());
}

inline MagLifeMenuOpt::MagLifeMenuOpt()
{
    mnuOptClear(getMenu());
}

inline MagLifeMenuMovie::MagLifeMenuMovie()
{
    mnuMovieClear(getMenu());
}

inline MagLifeMenuMcd::MagLifeMenuMcd()
{
    mnuMcdCtor(getMenu());
}

inline MagLifeMenuNow::MagLifeMenuNow()
{
    mnuNowClear(getMenu());
}

inline MagLifeMenuBoard2D::MagLifeMenuBoard2D()
{
    mnuBoardClear(getMenu());
}

inline const char *MagLifeMenuBoard2D::getName()
{
    return 0;
}

inline void MagLifeMenuBoard2D::render(tag_I3dRenderStage_s *theStage)
{
    mnuBoardDraw(getMenu(), (int)theStage);
}

inline void MagLifeMenuBoard2D::init(DogTexInfo *theTex)
{
    MnuBoard *menu = getMenu();
    menu->m_boardId = menuBoardGetMotionId((MagLifeMenuBoard3D *)this);
    mnuBoardInit(menu, (int)theTex);
}

inline void MagLifeMenuBoard2D::term()
{
    mnuBoardTerm(getMenu());
}

inline int MagLifeMenuBoard2D::isInit()
{
    return mnuBoardIsActive(getMenu());
}

inline int MagLifeMenuBoard2D::processPad(const BedPad &thePad)
{
    return mnuBoardStep(getMenu(), &thePad);
}

inline MagLifeMenuSelLang::MagLifeMenuSelLang()
{
    selectLanguageCtor(getMenu());
}

inline MagScenePBookStorage::MagScenePBookStorage()
{
    __16MagLifeMenuPBook((MagLifeMenuPBook *)m_data);
}

inline MagSceneBoard3DStorage::MagSceneBoard3DStorage()
{
    __18MagLifeMenuBoard3D((MagLifeMenuBoard3D *)m_data);
}

inline MagSceneLightPoolStorage::MagSceneLightPoolStorage()
{
    ((DogLightPool *)m_data)->clear();
}

inline MagSceneBwnCtrlStorage::MagSceneBwnCtrlStorage()
{
    bwnCtrlCtor((MagLifeBwnCtrl *)this);
}

inline MagWindowPage::MagWindowPage()
{
    fntCanvasInit(&m_canvas);
}

inline MagSceneEffManStorage::MagSceneEffManStorage()
{
    new (m_data) EffMan;
}

inline MagSceneEffManStorage::~MagSceneEffManStorage()
{
    ((EffMan *)m_data)->~EffMan();
}

inline MagSceneS2dManStorage::MagSceneS2dManStorage()
{
    new (m_data) S2dMan;
}

inline MagSceneS2dManStorage::~MagSceneS2dManStorage()
{
    ((S2dMan *)m_data)->~S2dMan();
}

MagScene::MagScene()
    : m_opt_shadow_blackness(0.8f), m_opt_shadow_offset(1.03f), m_opt_ambient_extra(0.4f),
      m_shadow_fade(1.0f), m_dbgCamMode(1), m_noMoveClip(0), m_sepiaOn(0), m_unk2A9C0(0)
{
    memset(m_shadowBuf, 0, 0x50);
    m_shadow_type = -1;
    m_sub_mode.set(0);
    m_pc_actor_no = 0;
    int i;
    for (i = 0; i < 0x2000; i++) {
        m_strip[i].m_sub.m_pts = 0;
        m_strip[i].m_sub.m_life = -1;
        m_strip[i].m_sub.m_count = 0;
        m_strip[i].m_sub.m_kind = -1;
        m_strip[i].m_cols = 0;
    }
    m_cam_min_dist = 500.0f;
    m_cam_max_dist = 600.0f;
    m_fnt_data = 0;
    m_pMenuBase = 0;
    m_cam_path_no = 0;
    m_cam_map_no = 0;
    m_cam_save_cnt = 0;
    for (i = 0; i < 4; i++) {
        m_map[i].m_id = -1;
        m_map[i].m_pathBuf = 0;
        m_map[i].m_path_num = 0;
        m_map[i].m_path = 0;
        m_map[i].m_lights = 0;
        memset(&m_map[i].m_tenkyu, 0, sizeof(MagTenkyu));
    }
    sceneInitFocus(this);
    m_defaultSndId = 0;
    m_picActorNo = -1;
    m_renderFlags = 3;
    m_fogOn = 1;
    m_mirrorAxis = 0;
    for (int i = 0; i < 4; i++) {
        m_dbg_window[i] = -1;
    }
    m_unk854D5 = m_unk854D4 = 1;
    m_unk854BC = 1.0f;
    m_unk854D0 = m_unk854C0 = m_unk854C4 = m_unk854C8 = m_unk854CC = 0.0f;
    m_unk854B0 = m_unk854B4 = m_unk854B8 = 0.1f;
}

MagScene::~MagScene()
{
    func_0013F49C(-1);
    sceneRemoveAllMaps(this);
}
