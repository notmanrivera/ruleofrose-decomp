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
#include "unk/EffMan.h"
#include "unk/S2dMan.h"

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
extern "C" int fileGetSize(const char *theName);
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
extern BedMemory g_bedMemory;
extern "C" void release__6SctMap(SctMap *self);
extern "C" void sceneResetForMap(MagScene *self);         // mag/magscene.cpp
extern "C" void sceneRemoveAllMaps(MagScene *);
extern "C" int sceneBindActor(MagScene *self, I3dDraw *theDraw, int theID, void *thePtr, int theA);
extern "C" int sceneFindActorByID(MagScene *self, int theID);
extern "C" int sceneFindFreeActor(MagScene *self);
extern "C" int sceneCopyActor(MagScene *self, int theActorNo);

extern "C" void sceneRemoveMap(MagScene *self, int theNo);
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

extern "C" int sceneLoadCharaList(MagScene *self)
{
    return self->m_chara_loader.readCharaList();
}


extern "C" int sceneLoadMapList(MagScene *self)
{
    return self->m_map_loader.readMapList();
}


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
extern const CommonTextureNames s_sceneCommonTexNames;
extern const FontTextureNames s_sceneFontTexNames;
int fileExists(const char *theName);
extern const char *s_sceneFontFileNames[];
extern const char D_002EDC98[];
extern const char D_002EDCC0[];
extern const char D_002EDCF8[];
extern const char D_002EDD50[];
extern const char D_002EDC70[];
extern const char D_002EDCB0[];
extern "C" int sceneLoadCommon(MagScene *self)
{
    char tmp[0x840];
    FileReader reader;
    memset(tmp, 0, sizeof(tmp));
    int i = 0x40 - (ADDRESS_INT)tmp % 0x40;

    if (fileExists("data/options.txt") != 0) {
        FileReadReq req;
        req.init();
        char *buf = tmp + i;
        req.m_unk08 = 1;
        req.m_name = "data/options.txt";
        req.m_buf = buf;
        req.m_size = 0x800;
        req.m_closeOnEnd = 1;
        if (reader.beginRead(&req, 0) >= 0) {
            self->setOptions(buf);
        }
    }

    FileReadReq req;
    req.init();
    req.m_name = "data/PREMIERE.RPK";
    req.m_buf = tmp + i;
    req.m_size = 0x800;
    reader.beginRead(&req, 0);

    BedPfh pfh_head(req.m_buf);
    (pfh_head.getFileOffset(0) == 2048 ? (void)0 : ror_assert(ASSERT_FILE, 0x11B, D_002EDC70));
    i = pfh_head.getIndex(s_sceneFontFileNames[0]);
    (i != -1 ? (void)0 : ror_assert(ASSERT_FILE, 0x12E, D_002EDC98));

    int filelen = pfh_head.getFileSize(i);
    (filelen > 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x138, D_002EDCB0));
    int size = (filelen + 0x7FF) / 0x800 * 0x800;
    self->m_fnt_data = (FntDataHdr *)g_bedMemory.alloc(size, ASSERT_FILE, 0x13B, 0, 1);
    (self->m_fnt_data != __null ? (void)0 : ror_assert(ASSERT_FILE, 0x13C, D_002EDCC0));

    register int *fileOffsets PS2_REG("$3") = pfh_head.m_file_offset;
    register int fileOffset PS2_REG("$3");
    if (fileOffsets) {
        fileOffset = fileOffsets[i];
    } else {
        fileOffset = -1;
    }
    req.m_offset = fileOffset;
    req.m_seekMode = 0;
    req.m_buf = self->m_fnt_data;
    req.m_size = size;
    reader.beginRead(&req, 0);

    filelen = pfh_head.getFileSize(0);
    (filelen > 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x14A, D_002EDCB0));
    size = (filelen + 0x7FF) / 0x800 * 0x800;
    self->m_common_pack = g_bedMemory.alloc(size, ASSERT_FILE, 0x14D, 0, 1);
    (self->m_fnt_data != __null ? (void)0 : ror_assert(ASSERT_FILE, 0x14E, D_002EDCC0));

    req.m_offset = pfh_head.getFileOffset(0);
    req.m_seekMode = 0;
    req.m_buf = self->m_common_pack;
    req.m_size = size;
    req.m_closeOnEnd = 1;
    reader.beginRead(&req, 0);

    BedPfh pfh_pack(self->m_common_pack);
    self->m_tex_info.loadPack(&pfh_pack, 0, 0, 0);

    CommonTextureNames commonNames = s_sceneCommonTexNames;
    for (i = 0; i < 2; i++) {
        self->m_common_tex[i] = self->m_tex_info.find(commonNames.names[i]);
        (self->m_common_tex[i] >= 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x16B, D_002EDCF8));
        self->m_tex_info.setTcc(self->m_common_tex[i], 1);
    }

    FontTextureNames fontNames = s_sceneFontTexNames;
    for (i = 0; i < 4; i++) {
        self->m_font_tex[i] = self->m_tex_info.find(fontNames.names[i]);
        (self->m_font_tex[i] >= 0 ? (void)0 : ror_assert(ASSERT_FILE, 0x17D, D_002EDD50));
        self->m_tex_info.setTcc(self->m_font_tex[i], 1);
    }

    sceneLoadMapList(self);
    sceneLoadCharaList(self);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDC58);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDC70);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDC98);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCB0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCC0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCD8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCE8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", s_sceneCommonTexNames);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDCF8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD10);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD18);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD20);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD28);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD30);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", s_sceneFontTexNames);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDD50);

// Loads a map's pack into a free entry of the map array: models, collision,
// camera paths ("_c.bin"), "mapparam.bbb" (view distance, fog, sounds),
// lights ("_l.bin") and "sector.sec". theCopy: keep a copy of theData.
#include "mag/magmapparam.h"
#include "mag/magscenecamera.h"
extern "C" void mimuPrintVec(float *);
extern "C" void sceneSetFarClip(MagScene *, float);
extern "C" void sceneFadeFog(MagScene *, MagFogParam *, int);
extern "C" int sctMapSetData(SctMap *, SctMapHeader *, int);
extern "C" void sceneLoadTenkyu(MagScene *, int, BedPfh *, I3dDraw *);
void utlStrCopy(char *, int, const char *);
void utlStrJoin(char *, int, const char *, const char *);
extern "C" int addMap__8MagSceneP7I3dDrawiii(MagScene *self, I3dDraw *theDraw, int theNo, int theData, int theCopy)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (self->m_map[i].m_id < 0) break;
    }
    MagSceneMapModels *map = self->getMap(i);
    int no = i;
    BedPfh pack((void *)theData);
    void *p = (void *)theData;
    if (theCopy) {
        int size = pack.getSize();
#line 424
        p = g_bedMemory.alloc(size, ASSERT_FILE, __LINE__, 0, 1);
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
        if (map->m_model0.DogModel::vfunc14(&self->m_tex_info, &model, self->m_sepiaOn, 0) != 0) {
#line 456
            ASSERT(0);
            return -5;
        }
    }
    map->m_model0.setMatFlag();
    {
        float center[4];
        float radius;
        map->m_model0.copyClipSphere(center, &radius);
        mimuPrintVec(center);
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
        map->m_model1.copyClipSphere(center, &radius);
        mimuPrintVec(center);
    }
    self->m_map[no].m_id = theNo;

    char file[0x100];
    utlStrJoin(file, sizeof(file), name, "_c.bin");
    i = pfh.getIndex(file);
    if (i >= 0) {
        int *path = (int *)pfh.getFileTop(i);
        int kind = path[0] >> 16;
        map->m_path_num = path[0] & 0xFFFF;
        map->m_path = (MagCamPathData **)(path + 1);
        map->m_pathBuf = (int)path;
        for (int k = 0; k < map->m_path_num; k++) {
            MagCamPathData *cam = (MagCamPathData *)((char *)path + path[k + 1]);
            map->m_path[k] = cam;
            cam->m_switchMode = kind;
            cam->m_pathIdx = 0;
            cam->m_segIdx = cam->m_pos_num / 2;
            cam->m_slideSegIdx = 0;
            cam->m_segFrac = 0.0f;
            cam->m_slideSegFrac = 0.0f;
        }
    }

    self->m_shadowAlpha = 1.0f;
    i = pfh.getIndex("mapparam.bbb");
    if (i >= 0) {
        MagMapParam *param = (MagMapParam *)pfh.getFileTop(i);
        if (param->m_viewDist > 0 && param->m_viewDist <= 0xFFFF) {
            sceneSetFarClip(self, (float)param->m_viewDist);
            self->m_fogBlock.m_base.m_color[0] = (float)param->m_fogColor[0] / 255.0f;
            self->m_fogBlock.m_base.m_color[1] = (float)param->m_fogColor[1] / 255.0f;
            self->m_fogBlock.m_base.m_color[2] = (float)param->m_fogColor[2] / 255.0f;
            self->m_fogBlock.m_base.m_color[3] = 0.0f;
            self->m_fogBlock.m_base.m_near = (float)param->m_fogNear;
            self->m_fogBlock.m_base.m_min = (float)param->m_fogMin / 100.0f;
            self->m_fogBlock.m_base.m_far = (float)param->m_fogFar;
            self->m_fogBlock.m_base.m_max = (float)param->m_fogMax / 100.0f;
            sceneFadeFog(self, &self->m_fogBlock.m_base, 0);
            self->m_fogOn = 1;
            if (pfh.getFileSize(i) > 0x20) {
                self->m_defaultSndId = param->m_defaultSndId;
                self->m_mirrorAxis = param->m_mirrorAxis;
                self->m_mirrorPos = param->m_mirrorPos;
            }
            self->m_shadowAlpha = (float)param->m_shadowAlpha / 100.0f;
            if (self->m_shadowAlpha == 0.0f) {
                self->m_shadowAlpha = 1.0f;
            } else if (self->m_shadowAlpha < 0.0f) {
                self->m_shadowAlpha = 0.0f;
            } else if (self->m_shadowAlpha > 1.0f) {
                self->m_shadowAlpha = 1.0f;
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
        self->m_tex_info.sendToDraw(theDraw);
    }
    if (theDraw) {
        sceneLoadTenkyu(self, no, &pack, theDraw);
    }

    i = pack.getIndex("sector.sec");
    if (i >= 0 && pack.getFileSize(i) > 0) {
        i = sctMapSetData(&self->m_sctMap, (SctMapHeader *)pack.getFileTop(i), theCopy != 0);
#line 651
        ASSERT(i != 0);
    }
    float center[4];
    float radius;
    float *r = &radius;
    map->m_model2.copyClipSphere(center, r);
    mimuPrintVec(center);
    map->m_data = theCopy ? p : 0;
    if (map->m_lights) {
        self->loadLights(map->m_lights);
    }
    self->makeAmbientSet();
    sceneResetForMap(self);
    // FILLER, ours, not the game's: it has no effect. The order of the last
    // i3rRootGetClipSphere call's arguments shows that the original used &radius
    // again after it, in something that left no code; this stands in for that
    // unknown statement so that the bytes match (accepted by the project's
    // owner, 2026-12-24). Replace it if the real one is ever found.
    *r = radius;
    return no;
}

extern "C" int sceneLoadMapByNo(MagScene *self, I3dDraw *theDraw, int theNo)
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
    req.m_buf = (void *)((ADDRESS_INT)buf / 64 * 64 + 0x40);
    req.m_size = SIZE_HEADER;
    reader.beginRead(&req, 0);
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
    void *p = g_bedMemory.alloc(bytes, ASSERT_FILE, __LINE__, 0, 1);
    ASSERT_S(p != __null, D_002EDEA8);
    ASSERT_S((((int)p) % 64) == 0, D_002EDEB8);
    int ofs = pfh1.getFileOffset(theNo);
    req.m_buf = p;
    req.m_offset = ofs;
    req.m_size = bytes;
    req.m_closeOnEnd = 1;
    req.m_seekMode = 0;
    reader.beginRead(&req, 0);
    return self->addMap(theDraw, theNo, (int)p, 0);
}

extern "C" int sceneLoadMapByName(MagScene *self, I3dDraw *theDraw, const char *theName)
{
#line 763
    ASSERT_S(theName, D_002EDED0);
    void *p = self->m_map_loader.loadMapUnit(theName);
#line 768
    ASSERT_S(p, D_002EDD80);
    int no = self->addMap(theDraw, 9999, (int)p, 0);
    self->m_map[no].m_data = p;
    return no;
}


extern "C" void sceneRemoveMap(MagScene *self, int theNo)
{
    if (self->m_map[theNo].m_id >= 0) {
        sceGsSyncPath(0, 0);
        self->m_map[theNo].m_model0.vfunc06(0);
        self->m_map[theNo].m_model1.vfunc06(0);
        self->m_map[theNo].m_model2.vfunc06(0);
        self->m_map[theNo].m_pathBuf = 0;
        self->m_map[theNo].m_path_num = 0;
        self->m_map[theNo].m_path = 0;
        self->m_map[theNo].m_lights = 0;
        if (self->m_map[theNo].m_data) {
            g_bedMemory.free(self->m_map[theNo].m_data);
            self->m_map[theNo].m_data = 0;
        }
        self->m_map[theNo].m_id = -1;
        self->removeTenkyu(theNo);
        release__6SctMap(&self->m_sctMap);
    }
}


extern "C" void sceneRemoveAllMaps(MagScene *self)
{
    for (int i = 0; i < 4; i++) {
        sceneRemoveMap(self, i);
    }
}


extern "C" int sceneFindFreeActor(MagScene *self)
{
    int i;
    for (i = 0; i < 128 && actorAlive(&self->m_actor[i]); i++) {
    }
    return i < 128 ? i : -1;
}


extern "C" int sceneFindActorByID(MagScene *self, int theID)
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


extern "C" int sceneFindActorByName(MagScene *self, const char *theName)
{
    if (!theName) {
#line 891
        ASSERT_S(theName, D_002EDED0);
    } else {
        for (int i = 0; i < 128; i++) {
            if (actorAlive(&self->m_actor[i]) && self->m_actor[i].isModelName(theName)) {
                return i;
            }
        }
    }
    return -1;
}


extern "C" int charaIDGetNo(MagScene *self, int theID)
{
    return theID % 1024 & 0x3FF;
}


extern "C" int charaIDGetCategory(MagScene *self, int theID)
{
    return theID / 1024;
}


INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDEA8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDEB8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDED0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDED8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDF08);

extern "C" int sceneCopyActor(MagScene *self, int theActorNo)
{
    if (!(theActorNo >= 0 && theActorNo < 128)) {
#line 965
        ASSERT(theActorNo >= 0 && theActorNo < 128);
        return -300;
    }
    int no = sceneFindFreeActor(self);
    if (no < 0) {
        return -100;
    }
    DogActor *actor = &self->m_actor[no];
    actor->reset();
    self->m_actorFlags[no] = 0;
    self->m_actor_snd[no] = 0;
    return actor->vfunc21(&self->m_actor[theActorNo]) ? -200 : no;
}


int MagScene::addCharaByName(I3dDraw *theDraw, int theCharaName, int theB, const char *thePack)
{
#line 993
    ASSERT(theCharaName);
    int no = sceneFindActorByName(this, (const char *)theCharaName);
    if (no >= 0) {
        return sceneCopyActor(this, no);
    }
    MagCharaLoader *loader = &m_chara_loader;
    no = loader->m_list.findName((const char *)theCharaName);
#line 1019
    ASSERT_S(no >= 0, D_002EDF50);
    void *p = loader->loadCharaPack(no);
#line 1021
    ASSERT_S(p, D_002EDD80);
    return sceneBindActor(this, theDraw, loader->getIDByIndex(no), p, 0);
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDF50);

extern "C" int sceneBindActor(MagScene *self, I3dDraw *theDraw, int theID, void *thePtr, int theA)
{
    int no = sceneFindFreeActor(self);
    if (no < 0) {
        return -1;
    }
    DogActor *actor = &self->m_actor[no];
    actor->reset();
    self->m_actorFlags[no] = 0;
    self->m_actor_snd[no] = 0;
    if (theID >= 0) {
        int src = sceneFindActorByID(self, theID);
        if (src >= 0) {
            if (actor->vfunc21(&self->m_actor[src]) != 0) {
                return -2;
            }
            if (theA == 0 && thePtr != 0) {
                g_bedMemory.free(thePtr);
            }
            return no;
        }
    }
    int mode = theA ? 2 : 1;
#line 1222
    ASSERT(thePtr);
    BedPfh pfh(thePtr);
    if (actor->initPackage(&pfh, &self->m_tex_info, mode, self->m_sepiaOn) != 0) {
        return -4;
    }
    self->m_actorFlags[no] = 0;
    self->m_actor_snd[no] = 0;
    actor->m_id = theID;
    actor->setInterpolation(5);
    DogSubMode *sm = actor->getSubMode();
    sm->m_mode = 0;
    sm->m_step = -1;
    if (theDraw) {
        self->m_tex_info.sendToDraw(theDraw);
    }
    return no;
}

int MagScene::addCharaByID(I3dDraw *theDraw, int theID, const char *thePack)
{
    if (theID < 0) {
#line 1281
        ASSERT_S(theID >= 0, D_002EDF08);
        return -999;
    }
    int no = sceneFindActorByID(this, theID);
    if (no >= 0) {
        return sceneCopyActor(this, no);
    }
    MagCharaLoader *loader = &m_chara_loader;
    no = loader->getIndexByID(theID);
#line 1302
    ASSERT_S(no >= 0, D_002EDF50);
    void *p = loader->loadCharaPack(no);
#line 1304
    ASSERT_S(p, D_002EDD80);
    return sceneBindActor(this, theDraw, theID, p, 0);
}


extern "C" void sceneRemoveActor(MagScene *self, int theN)
{
    sceGsSyncPath(0, 0);
#line 1383
    ASSERT(theN >= 0 && theN < 128);;
    self->m_actor[theN].release((int)&self->m_tex_info);
    self->m_actorFlags[theN] = 0;
    self->m_actor_snd[theN] = 0;
    if (theN == self->m_pc_actor_no) {
        self->setPcActor(-1, 0);
    }
}


extern "C" int loadPcMotion__8MagSceneiii(MagScene *self, int theActor, int theLevel, int theIndex)
{
    return self->m_actor[theActor].loadMotionPack("data/ch/pc/pc/MOTIONPK.RPK", theIndex, theLevel);
}


extern "C" int loadActorMotion__8MagSceneiii(MagScene *self, int theA, int theB, int theC)
{
    if (!theC) {
        return -1;
    }
    if (fileGetSize((const char *)theC) <= 0) {
        return -2;
    }
    char buf[0x800 + 0x40];
    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_name = (const char *)theC;
    req.m_buf = (void *)((ADDRESS_INT)buf / 64 * 64 + 0x40);
    req.m_size = 0x800;
    req.m_unk08 = 1;
    reader.beginRead(&req, 0);
    BedPfh pfh(req.m_buf);
    int bytes = (pfhGetSize(&pfh) + 0x7FF) / 0x800 * 0x800;
#line 1484
    void *p = g_bedMemory.alloc(bytes, ASSERT_FILE, __LINE__, 0, 1);
    ASSERT_S(p != __null, D_002EDEA8);
    ASSERT_S((((int)p) % 64) == 0, D_002EDEB8);
    req.m_buf = p;
    req.m_size = bytes;
    req.m_closeOnEnd = 1;
    req.m_offset = 0;
    req.m_seekMode = 0;
    reader.beginRead(&req, 0);
    pfh.setTop(p);
    return self->m_actor[theA].attachMotionPack(&pfh, theB);
}

extern const char D_002EDC70[];
extern const char D_002EDCB0[];
extern "C" int sceneLoadTexFromPack(MagScene *self, const char *thePack, const char *theTexName)
{
    char tmp[0x840];
    memset(tmp, 0, sizeof(tmp));
    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_name = thePack;
    req.m_buf = (void *)((ADDRESS_INT)tmp / 0x40 * 0x40 + 0x40);
    req.m_size = 0x800;
    reader.beginRead(&req, 0);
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
    void *p = g_bedMemory.alloc(size, 1);
#line 1563
    ASSERT_S(p != __null, D_002EDEA8);
    int ofs = pfh_head.getFileOffset(n);
    req.m_size = size;
    req.m_buf = p;
    req.m_offset = ofs;
    req.m_seekMode = 0;
    reader.beginRead(&req, 0);
    int ret = self->m_tex_info.loadTM2(theTexName, p, 1, -1);
    g_bedMemory.free(p);
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscene2", D_002EDFA0);
