#include "ror.h"
#include "include_asm.h"
extern "C" int X_func_0010C17C__8DogActorPCcii(...) asm("func_0010C17C__8DogActorPCcii");
extern const char D_002EDD80[];
extern const char D_002EDF50[];
#undef ASSERT_FILE
#define ASSERT_FILE D_002EDC58
extern const char D_002EDC58[];
extern const char D_002EDF08[];
extern const char D_002EDED0[];
#include "mag/magscene.h"
#include "dog/dogtexinfo.h"
#include "bed/bedmemory.h"
#include "utl/filereader.h"
#include "sdk/string.h"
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
extern "C" void func_0012AB18(void *theCtrl);
extern "C" int Xiii_func_001388E8(int, int) asm("func_001388E8");
extern "C" int Xiii_func_00142B18(int, int) asm("func_00142B18");
extern "C" int Xiii_func_00142C88(int, int) asm("func_00142C88");
extern "C" int Xiiu_func_00138AC8(int, unsigned int) asm("func_00138AC8");
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern "C" int Xiii_func_00142FD0(int, int) asm("func_00142FD0");
extern "C" int Xiiii_ror_assert(int, int, int) asm("ror_assert");
extern "C" int Xiiiiii_func_001377F0__8MagSceneP7I3dDrawiii(int, int, int, int, int) asm("func_001377F0__8MagSceneP7I3dDrawiii");
extern BedMemory D_006E9800;
extern "C" void *func_00142FD0(void *theLoader, const char *theName);
extern "C" int func_00142C88(void *theLoader, int theID);
extern "C" void *func_00142B18(void *theLoader, int theIndex);
extern "C" void release__6SctMap(void *theA);
extern "C" int func_00138CE8(MagScene *self, I3dDraw *theDraw, int theID, void *thePtr, int theA);
extern "C" int func_001388E8(MagScene *self, int theID);
extern "C" int func_0013884C(MagScene *self);
extern "C" int func_00138AC8(MagScene *self, int theActorNo);
extern "C" int func_001377F0_0(MagScene *self, I3dDraw *theDraw, int theA, void *thePtr, int theB) asm("func_001377F0__8MagSceneP7I3dDrawiii");

extern "C" int func_001425DC(void *theLoader);
extern "C" int func_00142ED8(void *theLoader);
extern "C" void func_001386D4(MagScene *self, int theNo);
extern "C" void termWorld__9MagLifePC(void *thePC);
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
    func_0012AB18(&self->m_bwn_ctrl);
}

void MagScene::func_0013604C()
{
    *(int *)((char *)this + 0x2BD98) = 0;
    utlFindClear((UtlFind *)((char *)this + 0x2BD68));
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
struct MagPBookMenu {
    int m_unk00;
    int m_unk04;
    void *m_scene;
    unsigned char m_pad0C[0x100];
    virtual void vfunc01();
    virtual void vfunc02(int);
};
struct MagLifeMenuPBook {
    int m_mode;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    int m_unk10;                        // +0x10
    void *m_vtable;                     // +0x14
    int m_unk18;                        // +0x18
    int m_unk1C;                        // +0x1C
    void *m_scene20;                    // +0x20
    int m_hide;                         // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
    void *m_unk30;                      // +0x30
    int m_unk34;                        // +0x34
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    MagPBookMenu *m_unk40;              // +0x40
    unsigned char m_unk44[0xC];         // +0x44..+0x4F
    unsigned char m_pbook[0x8C0];       // +0x50..+0x90F
    unsigned char m_diary[0x8BC];       // +0x910..+0x11CB
};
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

inline MagWindowPage::~MagWindowPage()
{
    ((FntCanvas *)this)->~FntCanvas();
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
    return func_001425DC((char *)self + 0x215C);
}


extern "C" int func_00137318(MagScene *self)
{
    return func_00142ED8((char *)self + 0x224C);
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

// NON_MATCHING: 43/304 differ, 64 edits
#ifdef NON_MATCHING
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
    int align = 0x40 - (int)tmp % 0x40;

    if (fileExists("data/options.txt") != 0) {
        FileReadReq req;
        char *buf = tmp + align;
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
    req.m_name = "data/PREMIERE.RPK";
    req.m_buf = tmp + align;
    req.m_size = 0x800;
    reader.func_001BE524(&req, 0);

    BedPfh pfh_head(req.m_buf);
    (pfh_head.getFileOffset(0) == 2048 ? (void)0 : ror_assert(ASSERT_FILE, 0x11B, D_002EDC70));
    int filePackIdx = pfh_head.getIndex(D_00298B80[0]);
    (filePackIdx != -1 ? (void)0 : ror_assert(ASSERT_FILE, 0x12E, D_002EDC98));

    int filelen = pfh_head.getFileSize(filePackIdx);
    (filelen > 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x138, D_002EDCB0));
    int size = (filelen + 0x7FF) / 0x800 * 0x800;
    self->m_unk02908 = D_006E9800.alloc(size, ASSERT_FILE, 0x13B, 0, 1);
    (self->m_unk02908 != __null ? (void)0 : ror_assert(ASSERT_FILE, 0x13C, D_002EDCC0));

    req.m_offset = pfh_head.getFileOffset(filePackIdx);
    req.m_unk14 = 0;
    req.m_buf = self->m_unk02908;
    req.m_size = size;
    reader.func_001BE524(&req, 0);

    filelen = pfh_head.getFileSize(0);
    (filelen > 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x14A, D_002EDCB0));
    size = (filelen + 0x7FF) / 0x800 * 0x800;
    ((void **)self->m_unk0290C)[2] = D_006E9800.alloc(size, ASSERT_FILE, 0x14D, 0, 1);
    (self->m_unk02908 != __null ? (void)0 : ror_assert(ASSERT_FILE, 0x14E, D_002EDCC0));

    req.m_offset = pfh_head.getFileOffset(0);
    req.m_unk14 = 0;
    req.m_buf = ((void **)self->m_unk0290C)[2];
    req.m_size = size;
    req.m_unk20 = 1;
    reader.func_001BE524(&req, 0);

    BedPfh pfh_pack(((void **)self->m_unk0290C)[2]);
    self->m_tex_info.loadPack(&pfh_pack, 0, 0, 0);

    const char *commonNames[2] = { "r_shadow", "noise" };
    for (int i = 0; i < 2; i++) {
        ((int *)self->m_unk0290C)[i] = self->m_tex_info.find(commonNames[i]);
        (((int *)self->m_unk0290C)[i] >= 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x16B, D_002EDCF8));
        self->m_tex_info.setTcc(((int *)self->m_unk0290C)[i], 1);
    }

    const char *fontNames[5] = { "bit8a", "bit8b", "bit8c", "bit8d", "bit8e" };
    for (int i = 0; i < 4; i++) {
        self->m_font_tex[i] = self->m_tex_info.find(fontNames[i]);
        (self->m_font_tex[i] >= 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x17D, D_002EDD50));
        self->m_tex_info.setTcc(self->m_font_tex[i], 1);
    }

    func_00137318(self);
    func_00137300(self);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscene2", func_00137330);
#endif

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

INCLUDE_ASM("asm/nonmatchings/mag/magscene2", func_001377F0__8MagSceneP7I3dDrawiii);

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
    return func_001377F0_0(self, theDraw, theNo, p, 0);
}

extern "C" int func_00138610(MagScene *self, I3dDraw *theDraw, const char *theName)
{
#line 763
    ASSERT_S(theName, D_002EDED0);
    void *p = func_00142FD0((char *)self + 0x224C, theName);
#line 768
    ASSERT_S(p, D_002EDD80);
    int no = func_001377F0_0(self, theDraw, 9999, p, 0);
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
        release__6SctMap((char *)self + 0x8542C);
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
    self->m_unk29120[no + 0x80] = 0;
    return actor->vfunc21(&self->m_actor[theActorNo]) ? -200 : no;
}


void MagScene::func_00138BC4(I3dDraw *theDraw, int theCharaName, int theB, const char *thePack)
{
#line 993
    ASSERT(theCharaName);
    int no = func_001389C4(this, (const char *)theCharaName);
    if (no >= 0) {
        return (void)func_00138AC8(this, no);
    }
    MagCharaLoader *loader = &m_chara_loader;
    no = loader->m_list.func_00142500((const char *)theCharaName);
#line 1019
    ASSERT_S(no >= 0, D_002EDF50);
    void *p = loader->func_00142B18(no);
#line 1021
    ASSERT_S(p, D_002EDD80);
    return (void)func_00138CE8(this, theDraw, loader->func_00142DAC(no), p, 0);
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
    self->m_unk29120[no + 0x80] = 0;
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
    self->m_unk29120[no + 0x80] = 0;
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
    void *loader = (char *)this + 0x215C;
    no = func_00142C88(loader, theID);
#line 1302
    ASSERT_S(no >= 0, D_002EDF50);
    void *p = func_00142B18(loader, no);
#line 1304
    ASSERT_S(p, D_002EDD80);
    return func_00138CE8(this, theDraw, theID, p, 0);
}


extern "C" void func_00139010(MagScene *self, int theN)
{
    sceGsSyncPath(0, 0);
#line 1383
    ASSERT(theN >= 0 && theN < 128);;
    self->m_actor[theN].release((int)self + 0x29520);
    self->m_unk29120[theN] = 0;
    self->m_unk29120[theN + 0x80] = 0;
    if (theN == *(int *)((char *)self + 0x853B8)) {
        self->func_001316B8(-1, 0);
    }
}


extern "C" int func_001390D4__8MagSceneiii(int arg0, int arg1, int arg2, int arg3)
{
    return X_func_0010C17C__8DogActorPCcii((arg1 * 0x4D0) + arg0 + 0x2920, "data/ch/pc/pc/MOTIONPK.RPK", arg3, arg2);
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
