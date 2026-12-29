// mag/magscene.h (a guess): MagScene, the game world MagSystem owns
// (+0x12540): the actors, the lights, the camera and the player. The class
// name comes from mnuBase::setScene(MagScene *); its methods are still asm
// (mag/magscene*), so they are named by address. Only what decompiled code
// uses is declared, and the field names are ours.
#ifndef MAG_MAGSCENE_H
#define MAG_MAGSCENE_H

#include "ror.h"
#include "mag/magfog.h"
#include "dog/dogactor.h"
#include "dog/dogcamera.h"
struct S2dMan;
struct EffMan;
struct MagLifeBwnCtrl;
#include "dog/dogtexinfo.h"
#include "sdk/libgraph.h"
#include "bed/bedsubmode.h"
#include "mag/maglifeman.h"
#include "mag/maglifefader.h"
#include "mag/maglifenoise.h"
#include "mag/maglifepc.h"
#include "mag/maglifebwn.h"
#include "spr/sprtexture.h"
#include "unk/WrdSrv.h"
#include "mag/magloader.h"
#include "mag/magscenewin.h"
#include "mag/magsceneif.h"
#include "utl/fntcanvas.h"

class BedPad;
class MagLifeWindow;
#include "dog/doglightpool.h"

class MagLifeMenu : public MagLife {
public:
    virtual void init(DogTexInfo *);
    virtual void term();
};

// The 0x6C bytes MagScene keeps per window; fntSetFont fills them.
// A window's text page (MagScene::m_fnt_man).
struct MagWindowPage {
    FntCanvas m_canvas;
    MagWindowPage();
};

// One line of a parameter text, split by txtParse (unk/001056E8.cpp).
struct TxtToken {
    char *m_name;
    int m_type;
    union {
        int m_int;
        float m_float;
        char *m_str;
    };
};
int txtParse(TxtToken *theToken, int theMax, char *theText);
struct MagUnk437E0Sub {
    int m_pts;                    // +0x00
    int m_mat;                    // +0x04
    int m_life;                    // +0x08
    short m_count;                  // +0x0C (an assert names it)
    short m_kind;                  // +0x0E
}; // size 0x10

struct MagUnk437E0 {
    union {
        float m_r;              // +0x00
        int m_cols;
    };
    float m_g;                  // +0x04
    float m_b;                  // +0x08
    float m_a;                  // +0x0C
    MagUnk437E0Sub m_sub;           // +0x10..+0x1F
} ALIGNED(8); // size 0x20

struct MagPrivateColli {
    DogVector m_p1;
    DogVector m_p2;
};

// A map's "tenkyu" (sky dome) model: drawn by mag/magscenefocus.cpp, freed by
// mag/magscenetenkyu.cpp. Member names are ours.
struct MagTenkyu {
    tag_I3rRoot_s *m_root;          // +0x00: the model, in the global heap
    float (*m_mat)[4][4];           // +0x04: node matrices,
    float *m_speed;                 // +0x08: their turn per frame
    int m_num;                      // +0x0C: and their number
};
STATIC_ASSERT(sizeof(MagTenkyu) == 0x10, MagTenkyu_size);

// One of the maps loaded in the scene (m_map).
struct MagCamPathData;
struct MagSceneMapModels {
    void *m_data;                   // +0x000: the pack, when the map owns its copy
    unsigned char m_unk04[0xC];
    DogModel m_model0;
    DogModel m_model1;
    DogModel m_model2;
    int m_id;                   // +0x4F0
    int m_pathBuf;                   // +0x4F4
    int m_path_num;                 // +0x4F8
    MagCamPathData **m_path;        // +0x4FC
    int *m_lights;                  // +0x500: the pack's "_l.bin" (loadLights reads it)
    MagTenkyu m_tenkyu;             // +0x504
    unsigned char m_unk514[0xC];
};
STATIC_ASSERT(sizeof(MagSceneMapModels) == 0x520, MagSceneMapModels_size);

// The scene's menu life objects own their menu implementation at +0x40
// (m_menu, reached through getMenu()); init in mag/maglifemenu.cpp
// hands it m_menuScene.
struct MnuItem;
struct MnuMap;
struct MnuStock;
struct MnuSvld;
struct MnuTitle;
struct MnuOpt;
struct MnuMovie;
struct MnuMcd;
struct MnuNow;
struct MnuSelectLanguage;
struct MnuBoard;
class MagLifeMenuBase : public MagLife {
public:
    MagScene *m_menuScene;
    int m_type;                     // +0x34: the menu type (maglifemenu's assert names it)
    int m_param;
    int m_unk3C;
    MagLifeMenuBase() { m_menuScene = 0; }
    virtual void init(DogTexInfo *) = 0;
    virtual void term() = 0;
    virtual int isInit() = 0;
    virtual int processPad(const BedPad &) = 0;
};

class MagLifeMenuItem : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x2710];
    MnuItem *getMenu() { return reinterpret_cast<MnuItem *>(m_menu); }
    MagLifeMenuItem();
    virtual ~MagLifeMenuItem();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuMap : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x8E0];
    MnuMap *getMenu() { return reinterpret_cast<MnuMap *>(m_menu); }
    MagLifeMenuMap();
    virtual ~MagLifeMenuMap();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuStock : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x15B0];
    MnuStock *getMenu() { return reinterpret_cast<MnuStock *>(m_menu); }
    MagLifeMenuStock();
    virtual ~MagLifeMenuStock();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuSave : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x2780];
    MnuSvld *getMenu() { return reinterpret_cast<MnuSvld *>(m_menu); }
    MagLifeMenuSave();
    virtual ~MagLifeMenuSave();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuLoad : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x2780];
    MnuSvld *getMenu() { return reinterpret_cast<MnuSvld *>(m_menu); }
    MagLifeMenuLoad();
    virtual ~MagLifeMenuLoad();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuTitle : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x5700];
    MnuTitle *getMenu() { return reinterpret_cast<MnuTitle *>(m_menu); }
    MagLifeMenuTitle();
    virtual ~MagLifeMenuTitle();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuOpt : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x10F0];
    MnuOpt *getMenu() { return reinterpret_cast<MnuOpt *>(m_menu); }
    MagLifeMenuOpt();
    virtual ~MagLifeMenuOpt();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuMovie : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x990];
    MnuMovie *getMenu() { return reinterpret_cast<MnuMovie *>(m_menu); }
    MagLifeMenuMovie();
    virtual ~MagLifeMenuMovie();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuMcd : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x1400];
    MnuMcd *getMenu() { return reinterpret_cast<MnuMcd *>(m_menu); }
    MagLifeMenuMcd();
    virtual ~MagLifeMenuMcd();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

class MagLifeMenuNow : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x920];
    MnuNow *getMenu() { return reinterpret_cast<MnuNow *>(m_menu); }
    MagLifeMenuNow();
    virtual ~MagLifeMenuNow();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

// Every method of this one is inline (mag/magscene.cpp has the bodies).
class MagLifeMenuBoard2D : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x10C0];
    MnuBoard *getMenu() { return reinterpret_cast<MnuBoard *>(m_menu); }
    MagLifeMenuBoard2D();
    virtual ~MagLifeMenuBoard2D();
    virtual const char *getName();
    virtual void render(tag_I3dRenderStage_s *theStage);
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
};

class MagLifeMenuSelLang : public MagLifeMenuBase {
public:
    unsigned char m_menu[0x1090];
    MnuSelectLanguage *getMenu() { return reinterpret_cast<MnuSelectLanguage *>(m_menu); }
    MagLifeMenuSelLang();
    virtual ~MagLifeMenuSelLang();
    virtual void init(DogTexInfo *);
    virtual void term();
    virtual int isInit();
    virtual int processPad(const BedPad &);
    virtual void render(tag_I3dRenderStage_s *);
};

struct MagScenePBookStorage {
    unsigned char m_data[0x1200];
    MagScenePBookStorage();
    ~MagScenePBookStorage();
};

struct MagSceneBoard3DStorage {
    unsigned char m_data[0x60];
    MagSceneBoard3DStorage();
    ~MagSceneBoard3DStorage();
};

// Keep byte indexing for the established menu-selection code.
struct MagSceneMenuStorage {
    MagLifeMenuItem m_item;
    MagLifeMenuMap m_map;
    MagLifeMenuStock m_stock;
    MagLifeMenuSave m_save;
    MagLifeMenuLoad m_load;
    MagScenePBookStorage m_pbook;
    MagLifeMenuTitle m_title;
    MagLifeMenuOpt m_opt;
    MagLifeMenuMovie m_movie;
    MagLifeMenuMcd m_mcd;
    MagLifeMenuNow m_now;
    MagLifeMenuBoard2D m_board2D;
    MagSceneBoard3DStorage m_board3D;
    MagLifeMenuSelLang m_selLang;
    unsigned char &operator[](int n) { return ((unsigned char *)this)[n]; }
};
STATIC_ASSERT(sizeof(MagSceneMenuStorage) == 0x159F0, MagSceneMenuStorage_size);

struct MagSceneLightPoolStorage {
    unsigned char m_data[0x10C];
    MagSceneLightPoolStorage();
    ~MagSceneLightPoolStorage();
    operator DogLightPool *() { return (DogLightPool *)m_data; }
    operator const DogLightPool *() const { return (const DogLightPool *)m_data; }
};

// Interpolation of one focus value (mag/magscenefocus.cpp).
struct MagSceneFocusLerp {
    float m_from;                   // +0x00: start value
    float m_to;                     // +0x04: end value
    int m_count;                    // +0x08: frame counter
    int m_len;                      // +0x0C: duration (0 = inactive)
};

// MagScene's fog block at +0x2AA90 (initContext sets it up;
// unk/MagLifeWindowDebug.cpp's sceneFadeFog and sceneStepFog fade it).
struct MagFogBlock {
    unsigned char m_unk00[0x40];    // +0x00
    unsigned char m_unk40;          // +0x40
    unsigned char m_entityId;          // +0x41
    unsigned char m_unk42[0xE];     // +0x42
    MagFogParam m_cur;              // +0x50: the fog drawn now
    MagFogParam m_base;             // +0x70: EffFire1's fog starts from it
    MagFogParam m_from;             // +0x90: a fade's start
    MagFogParam m_to;               // +0xB0: a fade's end
    int m_frame;                    // +0xD0: frames of the fade so far
    int m_frames;                   // +0xD4: the fade's length (0: none)
    int m_unkD8[2];                 // +0xD8
}; // size 0xE0

// MagScene's depth-of-field state at +0x853BC (mag/magscenefocus.cpp).
struct MagSceneFocusState {
    int m_mode;                     // +0x00: mode flags
    int m_tex;                      // +0x04: texture index (-1 unloaded)
    float m_zbias;                  // +0x08
    float m_strength;               // +0x0C
    float m_far1;                   // +0x10
    float m_far2;                   // +0x14
    int m_scriptBuf;                // +0x18: focus script
    int m_scriptSize;               // +0x1C
    int m_scriptPos;                // +0x20
    int m_waitCount;                // +0x24
    int m_waitMax;                  // +0x28
    int m_unk2C[5];                 // +0x2C
    MagSceneFocusLerp m_lerpStrength; // +0x40
    MagSceneFocusLerp m_lerpFar1;   // +0x50
    MagSceneFocusLerp m_lerpFar2;   // +0x60
}; // size 0x70

struct MagSceneBwnCtrlStorage {
    int m_mode;
    unsigned char m_data[0x12C];
    MagSceneBwnCtrlStorage();
    ~MagSceneBwnCtrlStorage();
    operator int() const { return m_mode; }
};

struct MagSceneEffManStorage {
    unsigned char m_data[0x12C8];
    MagSceneEffManStorage();
    ~MagSceneEffManStorage();
    operator EffMan *() { return (EffMan *)m_data; }
};

struct MagSceneS2dManStorage {
    unsigned char m_data[0x90C];
    MagSceneS2dManStorage();
    ~MagSceneS2dManStorage();
    operator S2dMan *() { return (S2dMan *)m_data; }
};

struct MagSceneTexInfo : public DogTexInfo {
    MagSceneTexInfo() { clear(); }
    ~MagSceneTexInfo() { release(); }
};

struct MagSceneLifeManager : public MagLifeManager {
    MagSceneLifeManager() { init(); }
    ~MagSceneLifeManager() { term(); }
};

struct MagSceneCharaLoader : public MagCharaLoader {
    ~MagSceneCharaLoader() { m_list.releaseNames(); }
};

struct MagSceneMapLoader : public MagMapLoader {
    MagSceneMapLoader() { m_list.clearNames(); }
    ~MagSceneMapLoader() { m_list.releaseNames(); }
};

struct I3dDraw;

// The scene's actors (the characters, the dog...).
#define MAG_MAX_ACTOR 128

// A view i3dDrawBuildPerspectiveView builds a frame's view state from (names ours; the
// four bounds as mw/i3ditem.h's I3dViewBounds names them). MagScene keeps
// one for the scene and one for the shadow pass, both copied from
// s_magSceneDefaultView at start.
struct MagViewParam {
    float m_dist;                   // +0x00: the projection distance
    float m_farClip;                  // +0x04: mnuBase saves it as m_savedFov
    float m_minX;                   // +0x08: -m_maxX, from the camera's fov
    float m_maxX;                   // +0x0C
    float m_minY;                   // +0x10: -m_maxY, 3/4 of the x extent
    float m_maxY;                   // +0x14
    float m_scrZNear;                  // +0x18: shadow pass: 65530 * its offset
    float m_scrZFar;                  // +0x1C: shadow pass: the offset
    float m_scrBounds[6];               // +0x20
};
STATIC_ASSERT(sizeof(MagViewParam) == 0x38, MagViewParam_size);

class MagScene {
public:
    MagPrivateColli m_private_colli[256]; // +0x00000
    union {                         // the shadow's own light, by m_shadow_type
        DogLightDirect m_shadow_as_direct;
        DogLightSpot m_shadow_as_spot;
        unsigned char m_shadowBuf[0x40];
    };
    int m_shadow_type;              // +0x02040
    void *m_shadow_light;           // +0x02044
    unsigned char m_unk02048[8];
    MagSceneLightPoolStorage m_light_pool; // +0x02050: DogLightPool
    MagSceneCharaLoader m_chara_loader;  // +0x0215C..+0x0224B
    MagSceneMapLoader m_map_loader;      // +0x0224C..+0x0229B
    unsigned char m_unk0229C[4];    // +0x0229C..+0x0229F
    float m_opt_shadow_blackness;   // +0x022A0
    float m_opt_shadow_offset;      // +0x022A4
    float m_opt_ambient_extra;      // +0x022A8
    int m_pc_type;                  // +0x022AC
    float m_shadow_fade;            // +0x022B0
    int m_dbgCamMode;                 // +0x022B4
    int m_noMoveClip;                 // +0x022B8
    int m_dbg_window[4];            // +0x022BC
    int m_sepiaOn;                 // +0x022CC
    BedSubMode m_sub_mode;          // +0x022D0
    MagSceneLifeManager m_life_man;      // +0x02330
    MagLifeWindow *m_window[4];     // +0x02734
    MagWindowPage m_fnt_man[4];     // +0x02744
    int m_font_tex[4];              // +0x028F4
    int m_unk02904;                 // +0x02904
    FntDataHdr *m_fnt_data;         // +0x02908: the font file m_fnt_man[] draw with
    int m_common_tex[2];            // +0x0290C: texture numbers of "r_shadow" and "noise"
    void *m_common_pack;            // +0x02914: the common texture pack they come from
    unsigned char m_unk02918[8];    // +0x02918..+0x0291F
    DogActor m_actor[MAG_MAX_ACTOR]; // +0x02920
    int m_actorFlags[0x80];           // +0x29120: per model (addCharaByID's result)
    int *m_actor_snd[0x80];         // +0x29320: each actor's sound table (an assert names it)
    MagSceneTexInfo m_tex_info;     // +0x29520
    MagSceneMapModels m_map[4];     // +0x29540..+0x2A9BF
    int m_unk2A9C0;                 // +0x2A9C0
    int m_picActorNo;                 // +0x2A9C4
    int m_renderFlags;                 // +0x2A9C8: render tests bit 1
    float m_shadowAlpha;               // +0x2A9CC
    int m_shadow[4];                // +0x2A9D0
    int m_shadow_direct_on;         // +0x2A9E0
    void *m_shadow_direct;          // +0x2A9E4
    int m_unk2A9E8[2];
    int m_shadow_point_on;          // +0x2A9F0
    void *m_shadow_point;           // +0x2A9F4
    unsigned char m_unk2A9F8[0x18];
    MagViewParam m_view;            // +0x2AA10: the scene's
    MagViewParam m_shadow_view;     // +0x2AA48: the shadow pass's
    float m_drawnFov;               // +0x2AA80
    int m_fogOn;                 // +0x2AA84
    unsigned char m_unk2AA88[0x8];
    MagFogBlock m_fogBlock;         // +0x2AA90..+0x2AB6F
    DogCamera m_camera;             // +0x2AB70..+0x2AD4F: the scene camera, also the sound listener
    int m_cam_mode;                 // +0x2AD50
    int m_cam_slide_count;          // +0x2AD54
    int m_cam_actor;                // +0x2AD58
    float m_cam_max_dist;           // +0x2AD5C
    float m_cam_min_dist;           // +0x2AD60
    int m_cam_path_no;              // +0x2AD64
    int m_cam_map_no;               // +0x2AD68
    unsigned char m_unk2AD6C[0x14];
    int m_cam_save_cnt;             // +0x2AD80
    int m_cam_save_mode;            // +0x2AD84
    int m_cam_save_act;             // +0x2AD88
    float m_cam_save_max;           // +0x2AD8C
    float m_cam_save_min;           // +0x2AD90
    int m_cam_save_path;            // +0x2AD94
    int m_cam_save_map;             // +0x2AD98
    int m_unk2AD9C;                 // +0x2AD9C
    DogVector m_unk2ADA0;           // +0x2ADA0
    DogVector m_unk2ADB0;           // +0x2ADB0
    MagLifePC m_pc;                 // +0x2ADC0..+0x2AFDF (size 0x220)
    MagLifeBwn m_bwn;               // +0x2AFE0..+0x2BD1B (size 0xD3C)
    unsigned char m_pad2BD1C[4];
    MagSceneBwnCtrlStorage m_bwn_ctrl; // +0x2BD20
    int m_menu_no;                  // +0x2BE50
    int m_menu_param;               // +0x2BE54
    int m_menu_ret;                 // +0x2BE58
    MagLifeMenu *m_pMenuBase;       // +0x2BE5C
    MagSceneMenuStorage m_menu_buf; // +0x2BE60: the menus sceneOpenMenu points m_pMenuBase at
    MagLifeFader m_color_fader;     // +0x41850
    MagLifeFadeKeyHole m_tex_fader; // +0x41890
    unsigned char m_unk418E8[8];    // +0x418E8
    MagLifeNoise m_noise;           // +0x418F0: the screen noise
    unsigned char m_unk41928[8];    // +0x41928
    S2dCineSco m_cineSco;           // +0x41930
    unsigned char m_unk4225C[4];    // +0x4225C
    S2dBg m_bg;                     // +0x42260
    unsigned char m_unk42BA0[0x10]; // +0x42BA0
    S2dMes m_s2dMes;                 // +0x42BB0: message sprites
    unsigned char m_unk43500[0x200];
    int m_fade_type;                // +0x43700
    unsigned char m_unk43704[0x14];
    int m_sys_msg_window;           // +0x43718 (an assert names it)
    TxtToken m_option_bucket[16];   // +0x4371C
    unsigned char m_unk437DC[4];
    MagUnk437E0 m_strip[0x2000];    // +0x437E0 (an assert names it)
    MagSceneEffManStorage m_eff_man; // +0x837E0
    MagSceneS2dManStorage m_s2d_man; // +0x84AA8
    int m_bwn_actor_no;             // +0x853B4
    int m_pc_actor_no;              // +0x853B8
    MagSceneFocusState m_focus;     // +0x853BC..+0x8542B: depth-of-field state
    SctMap m_sctMap;                // +0x8542C
    int m_mirrorAxis;               // +0x85494
    float m_mirrorPos;              // +0x85498: a coordinate on axis m_mirrorAxis; magscenerender
                                    // compares actor and listener positions with it
    int m_unk8549C;                 // +0x8549C
    int m_unk854A0;                 // +0x854A0
    int m_defaultSndId;             // +0x854A4: sound id when the map cell's group has none
    unsigned char m_unk854A8[8];    // +0x854A8
    float m_unk854B0;               // +0x854B0
    float m_unk854B4;               // +0x854B4
    float m_unk854B8;               // +0x854B8
    float m_unk854BC;               // +0x854BC
    float m_unk854C0;               // +0x854C0
    float m_unk854C4;               // +0x854C4
    float m_unk854C8;               // +0x854C8
    float m_unk854CC;               // +0x854CC
    float m_unk854D0;               // +0x854D0
    unsigned char m_unk854D4;       // +0x854D4
    unsigned char m_unk854D5;       // +0x854D5
    unsigned char m_unk854D6[0xA];  // +0x854D6
    MagSceneIFMap m_if_map;         // +0x854E0
    MagSceneIFChara m_if_chara;     // +0x854E8
    unsigned char m_unk854F0[0x10];

    MagScene();
    ~MagScene();
    DogActor *getActor(int n) { return &m_actor[n]; }
    DogCamera *getCamera() { return &m_camera; }
    SctMap *getSctMap() { return &m_sctMap; }
    S2dMes *getS2dMes() { return &m_s2dMes; }
    S2dMan *getS2dMan() { return (S2dMan *)m_s2d_man.m_data; }
    EffMan *getEffMan() { return (EffMan *)m_eff_man.m_data; }
    MagLifeBwnCtrl *getBwnCtrl() { return (MagLifeBwnCtrl *)&m_bwn_ctrl; }
    MagSceneMapModels *getMap(int n) { return &m_map[n]; }
    void setModelFlag(int n, int f) { m_actorFlags[n] |= f; }
    void initContext();
    void initCommonResources();
    int init(I3dDraw *theDraw);
    void setPcActor(int theNo, int theType);
    void setBwnActor(int theA, int theB);
    void update(BedPad *thePad0, BedPad *thePad1);
    void setWindowRect(int theA, int *theParam);
    void drawWindowText(int theA, int theB, int theC, int theD, int theE);
    void termWorld();
    // Builds a model from the loaded pack theData as number theNo (9999: the
    // next free one; mag/magscene2.cpp) and returns its number.
    int addMap(I3dDraw *theDraw, int theNo, int theData, int theCopy);
    int addCharaByName(I3dDraw *theDraw, int theA, int theB, const char *thePack);
    int addCharaByID(I3dDraw *theDraw, int theA, const char *thePack);
    void loadPcMotion(int theA, int theB, int theC);
    void loadActorMotion(int theA, int theB, int theC);
    void render(I3dDraw *theDraw, sceGsDBuff *theDb, int theFrame);
    MagLifeWindow *getDebugWindow(int theLevel) asm("getDebugWindow");
    void updateDebugWindows(const BedPad &thePad0, const BedPad &thePad1) asm("updateDebugWindows");
    int openDebugWindow(int theLevel) asm("openDebugWindow");
    void closeDebugWindow(int theLevel) asm("closeDebugWindow");
    void renderPostProcess();
    void func_0013C2EC(const DogVector &thePos, const DogVector &theDir);
    void setOptions(char *theText) asm("setOptions");
    void setCameraMode(int theA, int theB, int *theOpt);
    void getCameraMode(int *theOut);
    void pauseGame(int theA = 0) asm("pauseGame");
    void resumeGame() asm("resumeGame");
    int canOpenStartMenu() asm("canOpenStartMenu");
    int canOpenMap() asm("canOpenMap");
    void func_0013F130() asm("func_0013F130");
    int getMenuFadeOutFrames(int theMenuNo) asm("getMenuFadeOutFrames");
    int getMenuFadeInFrames(int theMenuNo) asm("getMenuFadeInFrames");
    void sceneClearCustomMenuFadeFlag() asm("sceneClearCustomMenuFadeFlag");
    void func_0013F208() asm("func_0013F208");
    int sceneRunPauseState(int, const int *, int) asm("sceneRunPauseState");
    int openSystemMessage(int theType, const int *theParam, int theA) asm("openSystemMessage");
    int isWindowOpen(int theWindowNo);
    void closeSystemMessage(int theNo) asm("closeSystemMessage");
    void func_0013F49C(int theNo) asm("func_0013F49C");
    void clearLightSet(int theNo) asm("clearLightSet");
    void setLightSet(int *theNum, int theNo);
    void loadLights(int *theData) asm("loadLights");
    void makeAmbientSet() asm("makeAmbientSet");
    void copyLightSet(int theD, int theS) asm("copyLightSet");
    void setShadowLight(int theLight, int theNo) asm("setShadowLight");
    void setLightParam(int theType, int theNo, int theMode, float *theColor, int theA);
    void getLightParam(int theType, int theNo, int theMode, float *theColor, int theA);
    int addLight(int theType, int theMask);
    void removeTenkyu(int theNo);
};
STATIC_ASSERT(sizeof(MagScene) == 0x85500, MagScene_size);

// Defined in mag/magscene.cpp.
extern "C" void scenePlayMotion(MagScene *self, int theNo, int theID, int theA, int theB, int theC, float theD);

#endif
