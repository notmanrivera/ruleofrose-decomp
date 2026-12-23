#include "ror.h"
#include "include_asm.h"
extern const char D_002EDD80[];
extern const char D_002EDF50[];
extern const char D_002EDC58[];
extern const char D_002EDF08[];
extern const char D_002EDED0[];
#include "mag/magscene.h"
#include "dog/dogtexinfo.h"
#include "bed/bedmemory.h"
#include "utl/filereader.h"
#include "sdk/string.h"
#undef ASSERT_FILE
#define ASSERT_FILE D_002EDC58
extern const char D_002EDDA8[];
static inline int pfhGetNumFile(const BedPfh *pfh)
{
    extern const char D_002EDD68[];
    extern const char D_002EDD78[];
    (pfh->m_top ? (void)0 : ror_assert(D_002EDD68, 71, D_002EDD78));
    return pfh->m_top->m_num_file;
}
extern "C" int func_001BE768(const char *theName);
extern const char D_002EDD68[];
extern const char D_002EDD78[];
extern const char D_002EDEA8[];
extern const char D_002EDEB8[];
static inline int pfhGetSize(const BedPfh *pfh)
{
    (pfh->m_top ? (void)0 : ror_assert(D_002EDD68, 72, D_002EDD78));
    return pfh->m_top->m_size;
}
extern "C" void reset4MapJump__10MagLifeBwn(MagLifeBwn *theBwn);
extern BedMemory D_006E9800;
extern "C" void release__6SctMap(SctMap *self);
extern "C" int func_00138CE8(MagScene *self, I3dDraw *theDraw, int theID, void *thePtr, int theA);
extern "C" int func_001388E8(MagScene *self, int theID);
extern "C" int func_0013884C(MagScene *self);
extern "C" int func_00138AC8(MagScene *self, int theActorNo);

extern "C" void func_001386D4(MagScene *self, int theNo);
extern "C" void termWorld__9MagLifePC(MagLifePC *self);
extern "C" int sceGsSyncPath(int theMode, unsigned short theTimeout);
struct UtlFind;
void utlFindClear(UtlFind *theFind);

extern const char D_002EDDB0[];
extern const char D_002EDED8[];

static inline bool actorAlive(DogModel *theModel)
{
    if (theModel->m_i3r_root && I3rRoot__CheckIdString(theModel->m_i3r_root) != 0) {
        ror_assert(D_002EDDB0, 248, D_002EDED8);
    }
    return theModel->m_i3r_root != 0;
}

extern "C" void func_00135FA4(MagScene *self)
{
    for (int i = 0; i < 256; i++) {
        self->m_private_colli[i].m_p1.m_y = self->m_private_colli[i].m_p2.m_y = 0.0f;
    }
    for (int i = 0; i < MAG_MAX_ACTOR; i++) {
        self->m_actor[i].func_0010F298();
    }
    self->m_pc.reset4MapJump();
    reset4MapJump__10MagLifeBwn(&self->m_bwn);
    func_0012AB18(self->getBwnCtrl());
}

void MagScene::func_0013604C()
{
    MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)&m_bwn_ctrl;
    ctrl->m_unk78 = 0;
    utlFindClear(&ctrl->m_find);
    termWorld__9MagLifePC(&m_pc);
}


void func_00136098(void) {
}

INCLUDE_ASM("asm/nonmatchings/mag/magscene2", __8MagScene);

#ifdef NON_MATCHING
#include "dog/doglightpool.h"
#include "unk/EffMan.h"
#include "unk/S2dMan.h"
#include "utl/fntcanvas.h"
class MagSceneIF {
public:
    MagScene *m_scene;
    virtual ~MagSceneIF() {}
};
extern "C" void func_0017C14C(SctMap *, int);
class MagLifeMenuBoard3D;
#include "mag/maglifemenupbook.h"
extern "C" void MagLifeMenuBoard3D__vfunc_01(MagLifeMenuBoard3D *, int);
struct MnuDiary;
struct MnuPBook;
extern "C" void _$_8MnuDiary(MnuDiary *, int);
extern "C" void _$_8MnuPBook(MnuPBook *, int);
extern void *_vt$16MagLifeMenuPBook[];

struct MnuSelectLanguage;
struct MnuBoard;
struct MnuNow;
struct MnuMcd;
struct MnuMovie;
struct MnuOpt;
struct MnuTitle;
struct MnuSvld;
struct MnuStock;
struct MnuMap;
struct MnuItem;
extern "C" void func_001BDB4C(MnuSelectLanguage *, int);
extern "C" void func_001AD72C(MnuBoard *, int);
extern "C" void func_001AE4AC(MnuNow *, int);
extern "C" void func_001A12A8(MnuMcd *, int);
extern "C" void func_001ADF3C(MnuMovie *, int);
extern "C" void func_001AB4E0(MnuOpt *, int);
extern "C" void func_001A9150(MnuTitle *, int);
extern "C" void func_001A5A34(MnuSvld *, int);
extern "C" void func_0019A598(MnuStock *, int);
extern "C" void _$_6MnuMap(MnuMap *, int);
extern "C" void func_001AE9F4(MnuItem *, int);

inline MagLifeMenuSelLang::~MagLifeMenuSelLang()
{
    func_001BDB4C((MnuSelectLanguage *)m_menu, 2);
}

inline MagLifeMenuBoard2D::~MagLifeMenuBoard2D()
{
    func_001AD72C((MnuBoard *)m_menu, 2);
}

inline MagLifeMenuNow::~MagLifeMenuNow()
{
    func_001AE4AC((MnuNow *)m_menu, 2);
}

inline MagLifeMenuMcd::~MagLifeMenuMcd()
{
    func_001A12A8((MnuMcd *)m_menu, 2);
}

inline MagLifeMenuMovie::~MagLifeMenuMovie()
{
    func_001ADF3C((MnuMovie *)m_menu, 2);
}

inline MagLifeMenuOpt::~MagLifeMenuOpt()
{
    func_001AB4E0((MnuOpt *)m_menu, 2);
}

inline MagLifeMenuTitle::~MagLifeMenuTitle()
{
    func_001A9150((MnuTitle *)m_menu, 2);
}

inline MagLifeMenuLoad::~MagLifeMenuLoad()
{
    func_001A5A34((MnuSvld *)m_menu, 2);
}

inline MagLifeMenuSave::~MagLifeMenuSave()
{
    func_001A5A34((MnuSvld *)m_menu, 2);
}

inline MagLifeMenuStock::~MagLifeMenuStock()
{
    func_0019A598((MnuStock *)m_menu, 2);
}

inline MagLifeMenuMap::~MagLifeMenuMap()
{
    _$_6MnuMap((MnuMap *)m_menu, 2);
}

inline MagLifeMenuItem::~MagLifeMenuItem()
{
    func_001AE9F4((MnuItem *)m_menu, 2);
}

extern "C" void func_00138804(MagScene *);

inline MagSceneMapPrefix::~MagSceneMapPrefix()
{
    register MagSceneMapModels *first PS2_REG("$2") = (MagSceneMapModels *)m_data;
    if (first != 0) {
        register MagSceneMapModels *entry PS2_REG("$21") = first + 4;
        while (entry != first) {
            --entry;
            entry->~MagSceneMapModels();
        }
    }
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
    MagLifeMenuBoard3D__vfunc_01((MagLifeMenuBoard3D *)m_data, 2);
}

inline MagScenePBookStorage::~MagScenePBookStorage()
{
    MagLifeMenuPBook *pbook = (MagLifeMenuPBook *)m_data;
    pbook->m_vtable = _vt$16MagLifeMenuPBook;
    _$_8MnuDiary((MnuDiary *)pbook->m_diary, 2);
    _$_8MnuPBook((MnuPBook *)pbook->m_pbook, 2);
    ((MagLife0 *)pbook)->MagLife0::~MagLife0();
}
#endif

// NON_MATCHING: 125/375 differ, 14 relocs differ (size 0x5DC, game 0x5EC), 45 edits
#ifdef NON_MATCHING
MagScene::~MagScene()
{
    func_0013F49C(-1);
    func_00138804(this);
    ((MagSceneIF *)&m_unk854E8)->MagSceneIF::~MagSceneIF();
    ((MagSceneIF *)&m_unk854E0)->MagSceneIF::~MagSceneIF();
    func_0017C14C(&m_sctMap, 2);
    ((S2dMan *)m_s2d_man)->~S2dMan();
    ((EffMan *)m_eff_man)->~EffMan();
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscene2", _$_8MagScene);
#endif

extern "C" int func_00137300(MagScene *self)
{
    return self->m_chara_loader.func_001425DC();
}


extern "C" int func_00137318(MagScene *self)
{
    return self->m_map_loader.func_00142ED8();
}


INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED800);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED810);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED820);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED830);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED858);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED898);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED8A8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED8B8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED8C8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED8D8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED8E8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED8F8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED908);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED918);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED928);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED938);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED948);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED958);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED968);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED978);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED988);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED998);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED9A8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED9B8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED9C8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED9D8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED9E8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002ED9F8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDA08);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDA28);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDA48);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDA60);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDA78);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDA90);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDAA8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDAC0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDAD8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDAF0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDB08);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDB20);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDB38);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDB50);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDB68);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDB80);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDB98);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDBB0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDBC8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDBE0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDBF8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDC10);

struct CommonTextureNames {
    const char *names[2];
};
struct FontTextureNames {
    const char *names[5];
};
extern const CommonTextureNames D_002EDCF0;
extern const FontTextureNames D_002EDD38;
int fileExists(const char *theName);
extern const char *D_00298B80[];
extern const char D_002EDC98[];
extern const char D_002EDCC0[];
extern const char D_002EDCF8[];
extern const char D_002EDD50[];
extern const char D_002EDC70[];
extern const char D_002EDCB0[];
extern "C" int func_00137330(MagScene *self)
{
    char tmp[0x840];
    FileReader reader;
    memset(tmp, 0, sizeof(tmp));
    int i = 0x40 - (int)tmp % 0x40;

    if (fileExists("data/options.txt") != 0) {
        FileReadReq req;
        req.init();
        char *buf = tmp + i;
        req.m_unk08 = 1;
        req.m_name = "data/options.txt";
        req.m_buf = buf;
        req.m_size = 0x800;
        req.m_unk20 = 1;
        if (reader.func_001BE524(&req, 0) >= 0) {
            self->func_0013C328(buf);
        }
    }

    FileReadReq req;
    req.init();
    req.m_name = "data/PREMIERE.RPK";
    req.m_buf = tmp + i;
    req.m_size = 0x800;
    reader.func_001BE524(&req, 0);

    BedPfh pfh_head(req.m_buf);
    (pfh_head.getFileOffset(0) == 2048 ? (void)0 : ror_assert(ASSERT_FILE, 0x11B, D_002EDC70));
    i = pfh_head.getIndex(D_00298B80[0]);
    (i != -1 ? (void)0 : ror_assert(ASSERT_FILE, 0x12E, D_002EDC98));

    int filelen = pfh_head.getFileSize(i);
    (filelen > 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x138, D_002EDCB0));
    int size = (filelen + 0x7FF) / 0x800 * 0x800;
    self->m_fnt_data = (FntDataHdr *)D_006E9800.alloc(size, ASSERT_FILE, 0x13B, 0, 1);
    (self->m_fnt_data != __null ? (void)0 : ror_assert(ASSERT_FILE, 0x13C, D_002EDCC0));

    register int *fileOffsets PS2_REG("$3") = pfh_head.m_file_offset;
    register int fileOffset PS2_REG("$3");
    if (fileOffsets) {
        fileOffset = fileOffsets[i];
    } else {
        fileOffset = -1;
    }
    req.m_offset = fileOffset;
    req.m_unk14 = 0;
    req.m_buf = self->m_fnt_data;
    req.m_size = size;
    reader.func_001BE524(&req, 0);

    filelen = pfh_head.getFileSize(0);
    (filelen > 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x14A, D_002EDCB0));
    size = (filelen + 0x7FF) / 0x800 * 0x800;
    self->m_common_pack = D_006E9800.alloc(size, ASSERT_FILE, 0x14D, 0, 1);
    (self->m_fnt_data != __null ? (void)0 : ror_assert(ASSERT_FILE, 0x14E, D_002EDCC0));

    req.m_offset = pfh_head.getFileOffset(0);
    req.m_unk14 = 0;
    req.m_buf = self->m_common_pack;
    req.m_size = size;
    req.m_unk20 = 1;
    reader.func_001BE524(&req, 0);

    BedPfh pfh_pack(self->m_common_pack);
    self->m_tex_info.loadPack(&pfh_pack, 0, 0, 0);

    CommonTextureNames commonNames = D_002EDCF0;
    for (i = 0; i < 2; i++) {
        self->m_common_tex[i] = self->m_tex_info.find(commonNames.names[i]);
        (self->m_common_tex[i] >= 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x16B, D_002EDCF8));
        self->m_tex_info.setTcc(self->m_common_tex[i], 1);
    }

    FontTextureNames fontNames = D_002EDD38;
    for (i = 0; i < 4; i++) {
        self->m_font_tex[i] = self->m_tex_info.find(fontNames.names[i]);
        (self->m_font_tex[i] >= 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x17D, D_002EDD50));
        self->m_tex_info.setTcc(self->m_font_tex[i], 1);
    }

    func_00137318(self);
    func_00137300(self);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDC58);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDC70);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDC98);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCB0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCC0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCD8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCE8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCF0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCF8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD10);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD18);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD20);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD28);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD30);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD38);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD50);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD68);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD78);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD80);

// Loads a map's pack into a free entry of the map array: models, collision,
// camera paths ("_c.bin"), "mapparam.bbb" (view distance, fog, sounds),
// lights ("_l.bin") and "sector.sec". theCopy: keep a copy of theData.
// NON_MATCHING: 2/733 differ: the last func_0021A828 call sets $a2 before
// $a1. The game's scheduler sees &radius live after that call; nothing found
// uses it there. MapView stands for the map array MagScene should have.
#ifdef NON_MATCHING
#include "mag/magscenecamera.h"
extern "C" void func_00215BB4(float *);
extern "C" void func_00131618(MagScene *, float);
extern "C" void func_00143D7C(MagScene *, MagFogParam *, int);
extern "C" int func_0017C1F4(SctMap *, SctMapHeader *, int);
extern "C" void func_00140030(MagScene *, int, BedPfh *, I3dDraw *);
void utlStrCopy(char *, int, const char *);
void utlStrJoin(char *, int, const char *, const char *);
struct MapView { char pad[0x29540]; MagSceneMapModels m_map[4]; };
extern "C" int func_001377F0__8MagSceneP7I3dDrawiii(MagScene *self, I3dDraw *theDraw, int theNo, int theData, int theCopy)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (((MapView *)self)->m_map[i].m_unk4F0 < 0) break;
    }
    MagSceneMapModels *map = self->getMap(i);
    int no = i;
    BedPfh pack((void *)theData);
    void *p = (void *)theData;
    if (theCopy) {
        int size = pack.getSize();
#line 424
        p = D_006E9800.alloc(size, ASSERT_FILE, __LINE__, 0, 1);
        ASSERT(p);
        memcpy(p, (void *)theData, size);
    }
    BedPfh pfh(p);
    void *top = pfh.getFileTop(0);
    BedPfh models(top);
    char name[0x100];
    utlStrCopy(name, sizeof(name), pfh.getName(0));
    for (int k = 0; k < 0x100; k++) {
        if (name[k] == 0) break;
        if (name[k] == '.') {
            name[k] = 0;
            break;
        }
    }
    {
        BedPfh model(top);
        if (map->m_model0.DogModel::vfunc14(&self->m_tex_info, &model, self->m_unk022CC, 0) != 0) {
#line 456
            ASSERT(0);
            return -5;
        }
    }
    map->m_model0.setMatFlag();
    {
        float center[4];
        float radius;
        func_0021A828(map->m_model0.getI3rRootPtr(), center, &radius);
        func_00215BB4(center);
    }
    if (models.getNumFile() >= 3) {
        if (map->m_model1.DogModel::vfunc15(&self->m_tex_info, models.getFileTop(2), 0) != 0) {
#line 497
            ASSERT(0);
            return -7;
        }
        int r = map->m_model1.setMapEntity((tag_I3rStqMapEntity_s *)&self->m_fogBlock);
#line 505
        ASSERT(r == I3D_OK);
    }
    {
        float center[4];
        float radius;
        func_0021A828(map->m_model1.getI3rRootPtr(), center, &radius);
        func_00215BB4(center);
    }
    ((MapView *)self)->m_map[no].m_unk4F0 = theNo;

    char file[0x100];
    utlStrJoin(file, sizeof(file), name, "_c.bin");
    i = pfh.getIndex(file);
    if (i >= 0) {
        int *path = (int *)pfh.getFileTop(i);
        int kind = path[0] >> 16;
        map->m_path_num = path[0] & 0xFFFF;
        map->m_path = (MagCamPathData **)(path + 1);
        map->m_unk4F4 = (int)path;
        for (int k = 0; k < map->m_path_num; k++) {
            MagCamPathData *cam = (MagCamPathData *)((char *)path + path[k + 1]);
            map->m_path[k] = cam;
            cam->m_unk02 = kind;
            cam->m_unk03 = 0;
            cam->m_unk20 = cam->m_pos_num / 2;
            cam->m_unk24 = 0;
            cam->m_unk28 = 0.0f;
            cam->m_unk2C = 0.0f;
        }
    }

    self->m_unk2A9CC = 1.0f;
    i = pfh.getIndex("mapparam.bbb");
    if (i >= 0) {
        int *param = (int *)pfh.getFileTop(i);
        if (param[0] > 0 && param[0] <= 0xFFFF) {
            func_00131618(self, (float)param[0]);
            self->m_fogBlock.m_base.m_color[0] = (float)param[1] / 255.0f;
            self->m_fogBlock.m_base.m_color[1] = (float)param[2] / 255.0f;
            self->m_fogBlock.m_base.m_color[2] = (float)param[3] / 255.0f;
            self->m_fogBlock.m_base.m_color[3] = 0.0f;
            self->m_fogBlock.m_base.m_near = (float)param[4];
            self->m_fogBlock.m_base.m_min = (float)param[5] / 100.0f;
            self->m_fogBlock.m_base.m_far = (float)param[6];
            self->m_fogBlock.m_base.m_max = (float)param[7] / 100.0f;
            func_00143D7C(self, &self->m_fogBlock.m_base, 0);
            self->m_unk2AA84 = 1;
            if (pfh.getFileSize(i) > 0x20) {
                self->m_defaultSndId = param[8];
                self->m_unk85494 = param[9];
                self->m_unk85498 = ((float *)param)[10];
            }
            self->m_unk2A9CC = (float)param[11] / 100.0f;
            if (self->m_unk2A9CC == 0.0f) {
                self->m_unk2A9CC = 1.0f;
            } else if (self->m_unk2A9CC < 0.0f) {
                self->m_unk2A9CC = 0.0f;
            } else if (self->m_unk2A9CC > 1.0f) {
                self->m_unk2A9CC = 1.0f;
            }
        }
    }

    utlStrJoin(file, sizeof(file), name, "_col.i3s.i3r");
    i = pfh.getIndex(file);
    if (i >= 0) {
        void *a = pfh.getFileTop(i);
        void *b = pfh.getFileTop(i + 1);
        map->m_model2.DogModel::vfunc15(&self->m_tex_info, a, b);
    }

    utlStrJoin(file, sizeof(file), name, "_l.bin");
    i = pfh.getIndex(file);
    if (i >= 0 && pfh.getFileSize(i) > 0) {
        map->m_lights = (int *)pfh.getFileTop(i);
    } else {
        map->m_lights = 0;
    }

    if (theDraw) {
        self->m_tex_info.func_0011756C(theDraw);
    }
    if (theDraw) {
        func_00140030(self, no, &pack, theDraw);
    }

    i = pack.getIndex("sector.sec");
    if (i >= 0 && pack.getFileSize(i) > 0) {
        i = func_0017C1F4(&self->m_sctMap, (SctMapHeader *)pack.getFileTop(i), theCopy != 0);
#line 651
        ASSERT(i != 0);
    }
    {
        float center[4];
        float radius;
        func_0021A828(map->m_model2.getI3rRootPtr(), center, &radius);
        func_00215BB4(center);
    }
    map->m_data = theCopy ? p : 0;
    if (map->m_lights) {
        self->func_0013F658(map->m_lights);
    }
    self->func_0013F8E4();
    func_00135FA4(self);
    return no;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscene2", func_001377F0__8MagSceneP7I3dDrawiii);
#endif

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDDA8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDDB0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDDD0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDDE0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDDF0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDDF8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDE08);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDE18);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDE20);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDE30);

extern "C" int func_0013836C(MagScene *self, I3dDraw *theDraw, int theNo)
{
#line 705
    ASSERT(theNo >= 0);
    const int SIZE_HEADER = 0x2000;
    char buf[SIZE_HEADER + 0x40];
    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_unk08 = 1;
    req.m_name = "data/bg/mapunit.bin";
    req.m_buf = (void *)((int)buf / 64 * 64 + 0x40);
    req.m_size = SIZE_HEADER;
    reader.func_001BE524(&req, 0);
    BedPfh pfh1(req.m_buf);
#line 726
    ASSERT(pfh1.getFileOffset(0) <= SIZE_HEADER);
#line 728
    ASSERT_S(theNo < pfhGetNumFile(&pfh1), "theNo < pfh1.getNumFile()");
    int size = pfh1.getFileSize(theNo);
    if (size <= 0) {
#line 734
        ASSERT_S(0, D_002EDDA8);
        return -6;
    }
    int bytes = (size + 0x7FF) / 0x800 * 0x800;
#line 739
    void *p = D_006E9800.alloc(bytes, ASSERT_FILE, __LINE__, 0, 1);
    ASSERT_S(p != __null, D_002EDEA8);
    ASSERT_S((((int)p) % 64) == 0, D_002EDEB8);
    int ofs = pfh1.getFileOffset(theNo);
    req.m_buf = p;
    req.m_offset = ofs;
    req.m_size = bytes;
    req.m_unk20 = 1;
    req.m_unk14 = 0;
    reader.func_001BE524(&req, 0);
    return self->func_001377F0(theDraw, theNo, (int)p, 0);
}

extern "C" int func_00138610(MagScene *self, I3dDraw *theDraw, const char *theName)
{
#line 763
    ASSERT_S(theName, D_002EDED0);
    void *p = self->m_map_loader.func_00142FD0(theName);
#line 768
    ASSERT_S(p, D_002EDD80);
    int no = self->func_001377F0(theDraw, 9999, (int)p, 0);
    *(void **)((char *)self + no * 0x520 + 0x29540) = p;
    return no;
}


// NON_MATCHING: other registers.
#ifdef NON_MATCHING
extern "C" void func_001386D4(MagScene *self, int theNo)
{
    int *t = (int *)((char *)self + theNo * 0x520 + 0x29A30);
    if (t[0] >= 0) {
        char *base = (char *)self + theNo * 0x520;
        sceGsSyncPath(0, 0);
        ((DogModel *)(base + 0x29550))->vfunc06(0);
        ((DogModel *)(base + 0x296F0))->vfunc06(0);
        ((DogModel *)(base + 0x29890))->vfunc06(0);
        t[1] = 0;
        t[2] = 0;
        t[3] = 0;
        void **root = (void **)((char *)self + theNo * 0x520 + 0x29540);
        *(int *)((char *)self + theNo * 0x520 + 0x29A40) = 0;
        if (*root) {
            D_006E9800.free(*root);
            *root = 0;
        }
        t[0] = -1;
        self->func_0013FF00(theNo);
        release__6SctMap(&self->m_sctMap);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscene2", func_001386D4);
#endif


extern "C" void func_00138804(MagScene *self)
{
    for (int i = 0; i < 4; i++) {
        func_001386D4(self, i);
    }
}


extern "C" int func_0013884C(MagScene *self)
{
    int i;
    for (i = 0; i < 128 && actorAlive(&self->m_actor[i]); i++) {
    }
    return i < 128 ? i : -1;
}


extern "C" int func_001388E8(MagScene *self, int theID)
{
    if (theID < 0) {
#line 867
        ASSERT_S(theID >= 0, D_002EDF08);
    } else {
        for (int i = 0; i < 128; i++) {
            if (actorAlive(&self->m_actor[i]) && self->m_actor[i].m_id == theID) {
                return i;
            }
        }
    }
    return -1;
}


extern "C" int func_001389C4(MagScene *self, const char *theName)
{
    if (!theName) {
#line 891
        ASSERT_S(theName, D_002EDED0);
    } else {
        for (int i = 0; i < 128; i++) {
            if (actorAlive(&self->m_actor[i]) && self->m_actor[i].func_0010F2DC(theName)) {
                return i;
            }
        }
    }
    return -1;
}


extern "C" int func_00138AA8(MagScene *self, int theID)
{
    return theID % 1024 & 0x3FF;
}


extern "C" int func_00138AB0(MagScene *self, int theID)
{
    return theID / 1024;
}


INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDEA8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDEB8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDED0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDED8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDF08);

extern "C" int func_00138AC8(MagScene *self, int theActorNo)
{
    if (!(theActorNo >= 0 && theActorNo < 128)) {
#line 965
        ASSERT(theActorNo >= 0 && theActorNo < 128);
        return -300;
    }
    int no = func_0013884C(self);
    if (no < 0) {
        return -100;
    }
    DogActor *actor = &self->m_actor[no];
    actor->reset();
    self->m_unk29120[no] = 0;
    self->m_actor_snd[no] = 0;
    return actor->vfunc21(&self->m_actor[theActorNo]) ? -200 : no;
}


int MagScene::func_00138BC4(I3dDraw *theDraw, int theCharaName, int theB, const char *thePack)
{
#line 993
    ASSERT(theCharaName);
    int no = func_001389C4(this, (const char *)theCharaName);
    if (no >= 0) {
        return func_00138AC8(this, no);
    }
    MagCharaLoader *loader = &m_chara_loader;
    no = loader->m_list.func_00142500((const char *)theCharaName);
#line 1019
    ASSERT_S(no >= 0, D_002EDF50);
    void *p = loader->func_00142B18(no);
#line 1021
    ASSERT_S(p, D_002EDD80);
    return func_00138CE8(this, theDraw, loader->func_00142DAC(no), p, 0);
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDF50);

extern "C" int func_00138CE8(MagScene *self, I3dDraw *theDraw, int theID, void *thePtr, int theA)
{
    int no = func_0013884C(self);
    if (no < 0) {
        return -1;
    }
    DogActor *actor = &self->m_actor[no];
    actor->reset();
    self->m_unk29120[no] = 0;
    self->m_actor_snd[no] = 0;
    if (theID >= 0) {
        int src = func_001388E8(self, theID);
        if (src >= 0) {
            if (actor->vfunc21(&self->m_actor[src]) != 0) {
                return -2;
            }
            if (theA == 0 && thePtr != 0) {
                D_006E9800.free(thePtr);
            }
            return no;
        }
    }
    int mode = theA ? 2 : 1;
#line 1222
    ASSERT(thePtr);
    BedPfh pfh(thePtr);
    if (actor->func_0010CD5C(&pfh, &self->m_tex_info, mode, self->m_unk022CC) != 0) {
        return -4;
    }
    self->m_unk29120[no] = 0;
    self->m_actor_snd[no] = 0;
    actor->m_id = theID;
    actor->func_0010BF00(5);
    DogSubMode *sm = actor->getSubMode();
    sm->m_mode = 0;
    sm->m_step = -1;
    if (theDraw) {
        self->m_tex_info.func_0011756C(theDraw);
    }
    return no;
}

int MagScene::func_00138ED0(I3dDraw *theDraw, int theID, const char *thePack)
{
    if (theID < 0) {
#line 1281
        ASSERT_S(theID >= 0, D_002EDF08);
        return -999;
    }
    int no = func_001388E8(this, theID);
    if (no >= 0) {
        return func_00138AC8(this, no);
    }
    MagCharaLoader *loader = &m_chara_loader;
    no = loader->func_00142C88(theID);
#line 1302
    ASSERT_S(no >= 0, D_002EDF50);
    void *p = loader->func_00142B18(no);
#line 1304
    ASSERT_S(p, D_002EDD80);
    return func_00138CE8(this, theDraw, theID, p, 0);
}


extern "C" void func_00139010(MagScene *self, int theN)
{
    sceGsSyncPath(0, 0);
#line 1383
    ASSERT(theN >= 0 && theN < 128);;
    self->m_actor[theN].release((int)&self->m_tex_info);
    self->m_unk29120[theN] = 0;
    self->m_actor_snd[theN] = 0;
    if (theN == self->m_pc_actor_no) {
        self->func_001316B8(-1, 0);
    }
}


extern "C" int func_001390D4__8MagSceneiii(MagScene *self, int theActor, int theLevel, int theIndex)
{
    return self->m_actor[theActor].func_0010C17C("data/ch/pc/pc/MOTIONPK.RPK", theIndex, theLevel);
}


extern "C" int func_0013910C__8MagSceneiii(MagScene *self, int theA, int theB, int theC)
{
    if (!theC) {
        return -1;
    }
    if (func_001BE768((const char *)theC) <= 0) {
        return -2;
    }
    char buf[0x800 + 0x40];
    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_name = (const char *)theC;
    req.m_buf = (void *)((int)buf / 64 * 64 + 0x40);
    req.m_size = 0x800;
    req.m_unk08 = 1;
    reader.func_001BE524(&req, 0);
    BedPfh pfh(req.m_buf);
    int bytes = (pfhGetSize(&pfh) + 0x7FF) / 0x800 * 0x800;
#line 1484
    void *p = D_006E9800.alloc(bytes, ASSERT_FILE, __LINE__, 0, 1);
    ASSERT_S(p != __null, D_002EDEA8);
    ASSERT_S((((int)p) % 64) == 0, D_002EDEB8);
    req.m_buf = p;
    req.m_size = bytes;
    req.m_unk20 = 1;
    req.m_offset = 0;
    req.m_unk14 = 0;
    reader.func_001BE524(&req, 0);
    pfh.setTop(p);
    return self->m_actor[theA].func_0010C568(&pfh, theB);
}

extern const char D_002EDC70[];
extern const char D_002EDCB0[];
extern "C" int func_00139308(MagScene *self, const char *thePack, const char *theTexName)
{
    char tmp[0x840];
    memset(tmp, 0, sizeof(tmp));
    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_name = thePack;
    req.m_buf = (void *)((int)tmp / 0x40 * 0x40 + 0x40);
    req.m_size = 0x800;
    reader.func_001BE524(&req, 0);
    BedPfh pfh_head(req.m_buf);
#line 1548
    ASSERT_S(pfh_head.getFileOffset(0) == (2048), D_002EDC70);
    int n = pfh_head.getIndex(theTexName);
#line 1553
    ASSERT(n >= 0);
    int filelen = pfh_head.getFileSize(n);
#line 1557
    ASSERT_S(filelen > 0, D_002EDCB0);
    int size = (filelen + 0x7FF) / 0x800 * 0x800;
    void *p = D_006E9800.alloc(size, 1);
#line 1563
    ASSERT_S(p != __null, D_002EDEA8);
    int ofs = pfh_head.getFileOffset(n);
    req.m_size = size;
    req.m_buf = p;
    req.m_offset = ofs;
    req.m_unk14 = 0;
    reader.func_001BE524(&req, 0);
    int ret = self->m_tex_info.loadTM2(theTexName, p, 1, -1);
    D_006E9800.free(p);
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDFA0);
