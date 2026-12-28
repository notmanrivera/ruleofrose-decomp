#include "include_asm.h"
#include "task/cmnitask.h"
#include "task/tsk_scene.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "mag/magsystem.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "task/naga_chunk.h"
#include "debug/motnamecnv.h"
#include "unk/0020ED9C.h"
#include "unk/EventTestTask.h"
#include "utl/filereader.h"
#include "dog/dogactor.h"
#include "mag/magscene.h"
#include "mag/magscene_actor.h"
#include "sdk/libvu0.h"
#include "unk/EffMan.h"

// ee-gcc 2.96 declares __builtin_new and __builtin_delete itself (they are
// operator new and delete). Redeclaring them extern "C" leaves its garbage
// collector a dangling pointer: it segfaulted on this file whenever a
// collection fell at the wrong moment, which any declaration added to a
// header it includes could cause. Only the PC compilers need them declared.
#ifndef TARGET_PS2
extern "C" void *__builtin_new(size_t);
extern "C" void __builtin_delete(void *);
#endif
extern "C" float sceneGetMotionSpeed(MagScene *, int);
#include "game/gamflags.h"
extern BedMemory D_006E9800;
extern const char D_002FE858[];
extern "C" int snprintf(char *, size_t, const char *, ...);
extern "C" int func_001BE768(const char *);
#include "mag/magscenefocus.h"
#include "vtable.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern MagScene D_006FBD80;
void printFreeMem();                    // unk/TskCamera.cpp
extern "C" void sceneRemoveActor(MagScene *, int);
static inline MagScene *getMagScene(MagSystem *s) { return &s->m_scene; }
static inline void *getEffMan(MagScene *s) { return s->m_eff_man; }
extern "C" void func_001F764C(ScenePlaySingle *, int, ScenePlayCmd *);
static inline ScenePlaySingle *make_single(int arg1, ScenePlayCmd *arg2)
{
    ScenePlaySingle *p = (ScenePlaySingle *)__builtin_new(0xC0);
    func_001F764C(p, arg1, arg2);
    return p;
}
extern "C" int sceneSingleRunCmd(ScenePlaySingle *, int);
static inline GamSndMan *getSnd(GamMan *g) { return (GamSndMan *)g->m_snd; }
extern void *_vt$9ScenePlay[];
// Not sdk/stdio.h: with it ee-gcc 2.96 segfaulted compiling ~PLScenePlay
// (2026-12-07; it still did with any one of its declarations removed). The
// cause was the extern "C" redeclarations of __builtin_new/__builtin_delete,
// now PC-only (below the includes).
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strncpy(char *, const char *, size_t);
#ifdef TARGET_PC
extern int _vt$15ScenePlaySingle;
#endif
extern "C" char _vt$11PLScenePlay[];
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int sceneSingleStep(ScenePlaySingle *self);
extern "C" void sceneSingleMoveByMotion(ScenePlaySingle *self);

extern "C" void func_001F7570(VoiceManager *self, int id, int vol, int pan, int theTimer)
{
    self->m_timer = theTimer;
    self->m_actorId = 0;
    self->m_id = id;
    int left = (pan >= 0) ? ((0x3F - pan) * vol) / 64 : vol;
    int right = (pan > 0) ? vol : ((pan + 0x3F) * vol) / 64;
    func_001E5428(getSnd(&D_007812C0), id, left, right, 0, 1, 0, 1.0f);
}


extern "C" void voiceManagerTick(VoiceManager *arg0)
{
    int temp_v0;
    int temp_v1;

    temp_v0 = arg0->m_timer;
    temp_v1 = temp_v0 - 1;
    if (temp_v0 != 0) {
        arg0->m_timer = temp_v1;
        if (temp_v1 == 0) {
            func_001F7644(arg0);
        }
    }
}


extern "C" void func_001F7644(VoiceManager *self) {
}

extern "C" void func_001F764C(ScenePlaySingle *self, int arg1, ScenePlayCmd *arg2)
{
    SET_VTABLE(self, 0x9C, &_vt$15ScenePlaySingle);
    self->m_unk04 = 1;
    self->m_unk00 = arg2;
    self->m_unk08 = arg1;
    self->m_unk0C = -1;
    self->m_unk10 = 0;
    self->m_oid = -1;
}

extern "C" void dtor_15ScenePlaySingle(ScenePlaySingle *arg0, int arg1)
{
    SET_VTABLE(arg0, 0x9C, &_vt$15ScenePlaySingle);
    if (arg1 & 1) {
        return __builtin_delete(arg0);
    }
}

extern "C" int func_001F76B0(ScenePlaySingle *self)
{
    sceneSingleStep(self);
    sceneSingleMoveByMotion(self);
    return 0;
}


extern "C" int sceneSingleStep(ScenePlaySingle *self)
{
    if (self->m_unk04 == 0) {
        return 0;
    }
    self->m_unk0C++;
    ScenePlayCmd *cmd = &self->m_unk00[self->m_unk10];
    if (cmd->m_unk04 == 0) {
        return 0;
    }
    int next;
    do {
        next = 0;
        ScenePlayCmd *cur = &self->m_unk00[self->m_unk10];
        if (self->m_unk0C >= cur->m_unk00) {
            next = sceneSingleRunCmd(self, 0);
        }
    } while (next != 0);
    return self->m_unk04 != 0;
}

struct ScenePos {
    float x, y, z, w;
} __attribute__((aligned(16)));

extern "C" int sceneSingleRunCmd(ScenePlaySingle *self, int theSkip)
{
    ScenePlayCmd *cmd = &self->m_unk00[self->m_unk10];
    DogActor *actor = D_006FBD80.getActor(self->m_unk08);
    switch (cmd->m_unk04) {
    case 2:
        actor->setInterpolation(cmd->m_interp);
        actor->changeMotion(cmd->m_motNo, 1, 0.016666694f, -1, -1);
        actor->m_motion_now.setMainSpeed(cmd->m_speed / 60.0f);
        break;
    case 1: {
        ScenePos pos = { cmd->m_pos[0], cmd->m_pos[1], cmd->m_pos[2], 0.0f };
        D_006FBD80.getActor(self->m_unk08)->setPos(&pos.x);
        float rotY = cmd->m_rotY;
        int no = self->m_unk08;
        angleNormalize(rotY);
        DogActor *p = D_006FBD80.getActor(no);
        float rot[4];
        float *r = rot;
        r[0] = p->m_rot.m_x;
        r[2] = p->m_rot.m_z;
        r[1] = rotY;
        D_006E9840.setActorRot(no, r);
        p->setBaseRotY(rotY);
        break;
    }
    case 3:
        if (theSkip == 0) {
            const char *name = cmd->m_name;
            if (cmd->m_noPos != 0 || cmd->m_vol == 0) {
                int id = func_001E4D04(getSnd(&D_007812C0), name);
                func_001F6F4C(&self->m_unk18->m_seManager, id, self->m_unk08, cmd->m_timer);
            } else {
                int id = func_001E4D04(getSnd(&D_007812C0), name);
                func_001F70C8(&self->m_unk18->m_seManager, id, cmd->m_vol, cmd->m_pan, cmd->m_timer);
            }
        }
        break;
    case 4:
        if (theSkip == 0) {
            const char *name = cmd->m_name;
            if (cmd->m_noPos != 0 || cmd->m_vol == 0) {
                int id = func_001E4AB8(getSnd(&D_007812C0), name);
                func_001F7444(&self->m_unk18->m_voiceManager, id, self->m_unk08, 0);
            } else {
                int id = func_001E4AB8(getSnd(&D_007812C0), name);
                func_001F7570(&self->m_unk18->m_voiceManager, id, cmd->m_vol, cmd->m_pan, 0);
            }
        }
        break;
    case 6: {
        MagScene *scene = D_006E9840.getScene();
        int state = getFadeState(scene);
        if (state != 3 && state != 5) {
            requestFadeIn(scene, cmd->m_arg[0], 7, 0);
        }
        break;
    }
    case 7: {
        MagScene *scene = D_006E9840.getScene();
        int state = getFadeState(scene);
        if (state != 4 && state != 6) {
            requestFadeOut(scene, cmd->m_arg[0], 7, 0);
        }
        break;
    }
    case 8:
        if (self->m_oid != -1) {
            func_001C687C(&D_007812C0, self->m_oid);
        }
        setMagSceneActorHide(D_006FBD80, self->m_unk08, false);
        break;
    case 9:
        if (self->m_oid != -1 && ((self->m_oid >> 23) & 0x1F) == 0) {
            func_001C6A04(&D_007812C0);
        }
        setMagSceneActorHide(D_006FBD80, self->m_unk08, true);
        break;
    case 5:
        if (theSkip == 0) {
            func_001F6DFC(&self->m_unk18->m_displayMessage, cmd->m_arg[0], cmd->m_arg[1]);
        }
        break;
    }
    if (cmd[1].m_unk04 == 0) {
        self->m_unk04 = 0;
        return 0;
    }
    self->m_unk10++;
    return 1;
}

extern "C" void sceneSingleMoveByMotion(ScenePlaySingle *self)
{
    DogActor *actor = D_006FBD80.getActor(self->m_unk08);
    float turn = 0.0f;
    DogVector move;
    move.m_y = move.m_z = 0.0f;
    DogVector abs;
    float t = actor->getMotionFrame120();
    actor->getAuxMove(t, t + 2.0f * (sceneGetMotionSpeed(&D_006FBD80, self->m_unk08) * 60.0f), move, &turn, &abs);
    float ry = actor->m_base_rot.m_y;
    move.m_y = 0.0f;
    move.m_w = 1.0f;
    float rot = abs.m_y;
    sceVu0FMATRIX mat;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, ry);
    sceVu0ApplyMatrix(&move.m_x, mat, &move.m_x);
    actor->moveBy(move, rot, turn);
}

extern "C" void func_001F7D54(ScenePlay *self, int arg1)
{
    self->m_vtable = _vt$9ScenePlay;
    __14DisplayMessage(&self->m_displayMessage);
    __9SeManager(&self->m_seManager);
    __12VoiceManager(&self->m_voiceManager);
    self->init();
    self->m_unk3C = arg1;
    self->m_unk30 = 0;
    self->m_camera_eff_id = -1;
    self->m_imd_load_chr_num = 0;
    self->m_unk44 = 0;
    self->m_unk88 = 0;
}

ScenePlay::~ScenePlay()
{
    ScenePlay *self = this;
    self->m_vtable = _vt$9ScenePlay;
    self->term();
    dtor_12VoiceManager(&self->m_voiceManager, 2);
}

void ScenePlay::init()
{
}

void ScenePlay::term()
{
    ScenePlay *self = this;
    func_001F723C(&self->m_seManager);
    printFreeMem();
    for (int i = 0; i < self->m_imd_load_chr_num; i++) {
        sceneRemoveActor(getMagScene(&D_006E9840), self->m_imd_load_chr_id[i]);
    }
    self->m_imd_load_chr_num = 0;
    for (int i = 0; i < self->m_unk30; i++) {
        delete self->m_unk04[i];
    }
    self->m_unk30 = 0;
    if (self->m_camera_eff_id != -1) {
        func_0017756C((EffMan *)(getEffMan(&D_006FBD80)), self->m_camera_eff_id);
        self->m_camera_eff_id = -1;
    }
    func_001F6DFC(&self->m_displayMessage, -1, 0);
}

extern "C" void func_001F7F68(ScenePlay *self, int arg1, ScenePlayCmd *arg2, int arg3)
{
    self->m_unk04[self->m_unk30] = make_single(arg1, arg2);
    self->m_unk04[self->m_unk30]->m_unk18 = self;
    self->m_unk04[self->m_unk30]->m_oid = arg3;
    self->m_unk30++;
}

extern "C" void func_001F8028(ScenePlay *arg0, int arg1)
{
    arg0->m_unk38 = arg1;
    arg0->m_unk34 = arg1;
}

extern "C" void func_001F8034(ScenePlay *self, const char *arg1)
{
    int stage = D_007B205C->m_unk7C;
    if (self->m_unk44 != 0) {
        heapFree(self->m_unk44);
        self->m_unk44 = 0;
    }
    if (arg1 != 0 && strlen(arg1) != 0) {
        FileReader reader;
        // "data/" copied as a word and a half: strcpy gives the block copy, which
        // keeps its four instructions together.
        struct Root {
            int m_word;
            unsigned short m_half;
        };
        const Root *root = (const Root *)"data/";
        int word = root->m_word;
        unsigned short half = root->m_half;
        ((Root *)self->m_unk48)->m_word = word;
        ((Root *)self->m_unk48)->m_half = half;
        char *path = self->m_unk48;
        snprintf(path, 0x40, "%sevt/%02d/camera/", path, stage);
        strcpy(path + strlen(path), arg1);
        self->m_unk44 = D_006E9800.alloc(0x20000, D_002FE858, 0x316, 0, 1);
        FileReadReq req;
        req.init();
        req.m_unk08 = 1;
        req.m_name = path;
        req.m_size = 0x20000;
        req.m_buf = self->m_unk44;
        req.m_unk14 = 0;
        req.m_offset = 0;
        req.m_unk20 = 1;
        reader.func_001BE524(&req, 0);
        SceneEffParam param;
        param.m_unk10 = self->m_unk44;
        param.m_kind = 0xD;
        param.m_unk08 = 0;
        self->m_camera_eff_id = func_00176CC8((EffMan *)(MagSystem::m_current_system->m_scene.m_eff_man), (Eff0Arg *)&param);
    }
}

INCLUDE_RODATA("asm/nonmatchings/task/tsk_scene", D_002FE858);

extern "C" void func_001F81A8(ScenePlay *self, const char *arg1)
{
    int stage = D_007B205C->m_unk7C;
    if (self->m_unk88 != 0) {
        heapFree(self->m_unk88);
        self->m_unk88 = 0;
    }
    if (arg1 != 0 && strlen(arg1) != 0) {
        char *path = self->m_unk8C;
        FileReader reader;
        snprintf(path, 0x40, "data/evt/%02d/focus/%s", stage, arg1);
        int size = func_001BE768(path);
        self->m_unk88 = D_006E9800.alloc(size, D_002FE858, 0x354, 0, 1);
        FileReadReq req;
        req.init();
        req.m_unk08 = 1;
        req.m_name = path;
        req.m_unk14 = 0;
        req.m_offset = 0;
        req.m_buf = self->m_unk88;
        req.m_size = size;
        req.m_unk20 = 1;
        reader.func_001BE524(&req, 0);
        sceneStartFocusScript(&MagSystem::m_current_system->m_scene, self->m_unk88, size);
    }
}

int ScenePlay::exec(int, int, void *)
{
#ifdef ROR_ENHANCE
    ror_scene_running();
#endif
    ScenePlay *self = this;
    for (int i = 0; i < self->m_unk30; i++) {
        func_001F76B0(self->m_unk04[i]);
    }
    if (--self->m_unk34 <= 0) {
        return 1;
    }
    displayMessageTick(&self->m_displayMessage);
    seManagerTick(&self->m_seManager);
    voiceManagerTick(&self->m_voiceManager);
    return 0;
}

extern "C" void func_001F836C(ScenePlay *self, const char *str)
{
    strncpy(self->m_unk110, str, 0x1F);
    self->m_unk110[0x1F] = '\0';
}

extern "C" char *func_001F839C(char *dst, const char *src)
{
    char buf[0x20];
    strcpy(buf, src);
    *strstr(buf, ".") = '\0';
    sprintf(dst, "%s/%s", buf, buf);
    return dst;
}

extern "C" void func_001C65E8(GamMan *, int);
extern "C" int func_001FCDD4(BgIter *);
extern "C" int func_001FCC20(BgIter *);
extern "C" char *func_001FCDA4(BgIter *);
static inline int getEvtPack(const GamMan *g) { return g->m_evtPack; }
static inline int *seqEvtTaskID(GamMan *g) { return &g->m_seqEvtTaskID; }

static inline int loadChara(MagSystem *theSys, const char *theName, int theSize, const char *thePack)
{
    return theSys->m_scene.addCharaByName(&theSys->m_draw, (int)theName, theSize, thePack);
}
// Characters 8 and up need a bigger motion buffer, one step per number.
static inline int extraMotion(int theKind) { return theKind < 8 ? 0 : theKind - 7; }


extern "C" int func_001F83F4(const char *theName, int *theOids, int theCamera)
{
    FileReader reader;
    char path[100];                 // unused, but in the frame
    ScrMan *scr = &D_007A4440;
    GamMan *gman = &D_007812C0;
    int frames = 0;
    int isNew = 0;
    func_001C65E8(gman, 0x10000);
    gman->unsetSysFlg2(0x80000000);
    scr->m_flags |= 0x400;
    int kinds[2] = { 5, -1 };
    func_001E7910(&D_007A3D80, kinds, 2);
    BedPfh pack;
    {
        char name[0x20];
        func_001F839C(name, theName);
        BedPfh evt((void *)getEvtPack(gman));
        pack.setTop(evt.getFileTop(evt.getIndex(name)));
    }
    void *top = pack.getFileTop(0);
    const char *scenePath = "data/evt/%02d/scene/"; // left over, like path: the loose files
    ScenePlay *play = (ScenePlay *)__builtin_new(0x580);
    func_001F7D54(play, 0);
    BgIter chunk;
    func_001FCA84(&chunk, top);
    if (func_001FCCF4(&chunk, "map")) {
        isNew = func_001FCDD4(&chunk) == 0xCCCC;
    }
    func_001FCBF8(&chunk);
    if (func_001FCCF4(&chunk, "CHARA")) {
        BgIter chara;
        func_001FCA84(&chara, func_001FCDB8(&chunk));
        while (func_001FCCF4(&chara, "THREAD")) {
            const char *name = 0;
            ScenePlayCmd *cmd = 0;
            int actor;
            BgIter data;
            func_001FCA84(&data, func_001FCDB8(&chara));
            if (func_001FCCF4(&data, "name")) {
                name = func_001FCDB8(&data);
            }
            if (*theOids == -1 || func_001D046C(&D_007812C0, *theOids) == 0) {
                char low[0x80];
                int size = 0;
                int stat = 0;
                int kind = motFunc0(motSetName(name));
                int extra = extraMotion(kind);
                if (extra > 0) {
                    size = extra * 0x400 + 0x2400;
                    stat = func_001C6FE0(&D_007812C0, 1, 3, -1);
                } else {
                    switch (kind) {
                    case 0:
                        stat = func_001C6FE0(&D_007812C0, 1, 0, -1);
                        size = 0x2000;
                        break;
                    case 1:
                        stat = func_001C6FE0(&D_007812C0, 1, 1, -1);
                        size = 0x2400;
                        break;
                    case 2:
                        stat = func_001C6FE0(&D_007812C0, 1, 3, -1);
                        break;
                    case 5:
                        stat = func_001C6FE0(&D_007812C0, 1, 2, -1);
                        size = 0x1400;
                        break;
                    case 3:
                        stat = func_001C6FE0(&D_007812C0, 2, 5, -1);
                        size = 0xC00;
                        break;
                    case 4:
                        stat = func_001C6FE0(&D_007812C0, 2, 4, -1);
                        size = 0x800;
                        break;
                    case 6:
                        stat = func_001C6FE0(&D_007812C0, 2, 9, -1);
                        size = 0x1800;
                        break;
                    }
                }
                strToLower(low, name);
                actor = loadChara(&D_006E9840, low, size, 0);
                func_001CA598(&D_007812C0, actor, stat);
                play->m_imd_load_chr_id[play->m_imd_load_chr_num++] = actor;
            } else {
                actor = func_001CBE38(&D_007812C0, *theOids);
            }
            setMagSceneActorHide(D_006FBD80, actor, false);
            func_001FCBF8(&data);
            if (func_001FCCF4(&data, "data")) {
                cmd = (ScenePlayCmd *)func_001FCDB8(&data);
                func_001F7F68(play, actor, cmd, *theOids);
            }
            func_001FCBF8(&data);
            if (func_001FCCF4(&data, "STR")) {
                BgIter str;
                MotKey keys[20];
                int n = 0;
                func_001FCA84(&str, func_001FCDB8(&data));
                while (func_001FCC20(&str) && n < 19) {
                    keys[n].m_id = (int)func_001FCDB8(&str);
                    keys[n].m_key = *(int *)func_001FCDA4(&str) & 0x7FFFFFFF;
                    n++;
                }
                keys[n].m_id = 0;
                keys[n].m_key = 0;
                strcmp("PC2", name);
                const char *pc = "PC";
                if (!isNew) {
                    motConvert(actor, (MotEntry *)cmd, keys);
                }
                func_001FCAAC(&str, 2);
            }
            func_001FCAAC(&data, 2);
            theOids++;
        }
        func_001FCAAC(&chara, 2);
    }
    func_001FCBF8(&chunk);
    if (func_001FCCF4(&chunk, "map")) {
        *(int *)func_001FCDB8(&chunk) = 0xCCCC;
    }
    func_001FCBF8(&chunk);
    if (func_001FCCF4(&chunk, "frame")) {
        func_001F8028(play, func_001FCDD4(&chunk));
        frames = func_001FCDD4(&chunk);
    }
    func_001FCBF8(&chunk);
    DisplayMessage *msg = &play->m_displayMessage;
    msg->reset();
    if (func_001FCCF4(&chunk, "MESSAGE")) {
        func_001F6D8C(msg, func_001FCDB8(&chunk));
    }
    const char *camFile = "cam_file";
    const char *focFile = "foc_file";
    if (theCamera) {
        SceneEffParam param;
        param.m_unk08 = 0;
        param.m_kind = 0xD;
        param.m_unk10 = pack.getFileTop(1);
        play->m_camera_eff_id = func_00176CC8((EffMan *)getEffMan(&D_006FBD80), (Eff0Arg *)&param);
        if (pack.getNumFile() >= 3) {
            void *focus = pack.getFileTop(2);
            int size = pack.getFileSize(2);
            sceneStartFocusScript(D_006E9840.getScene(), focus, size);
        }
    }
    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)play, 0, seqEvtTaskID(&D_007812C0), 0x11);
    func_001FCAAC(&chunk, 2);
    return frames;
}

extern "C" void func_001F8CEC(const char *theName)
{
    FileReader reader;
    char path[100];                 // unused, but in the frame
    BedPfh pack;
    {
        char name[0x20];
        func_001F839C(name, theName);
        BedPfh evt((void *)getEvtPack(&D_007812C0));
        pack.setTop(evt.getFileTop(evt.getIndex(name)));
    }
    void *top = pack.getFileTop(0);
    ScenePlay *play = (ScenePlay *)__builtin_new(0x580);
    func_001F7D54(play, 0);
    NagaChunkFile chunk;
    func_001FCA84(&chunk, top);
    SceneEffParam param;
    param.m_kind = 0xD;
    param.m_unk08 = 0;
    param.m_unk10 = pack.getFileTop(1);
    play->m_camera_eff_id = func_00176CC8((EffMan *)getEffMan(&D_006FBD80), (Eff0Arg *)&param);
    func_001F836C(play, theName);
    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)play, 0, seqEvtTaskID(&D_007812C0), 0x11);
    func_001FCAAC(&chunk, 2);
}

extern "C" void __11PLScenePlay(ScenePlay *arg0)
{
    arg0->m_unk04[0] = 0;
    arg0->m_vtable = _vt$11PLScenePlay;
}

// PLScenePlay (_vt$11PLScenePlay): only what its constructor (__11PLScenePlay,
// above) and destructor touch.
struct PLScenePlay {
    void *m_vtable;     // +0x00
    int m_unk04;        // +0x04

    ~PLScenePlay();
};

PLScenePlay::~PLScenePlay()
{
    m_vtable = _vt$11PLScenePlay;
}

INCLUDE_RODATA("asm/nonmatchings/task/tsk_scene", D_002FE980);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_scene", D_002FE998);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_scene", D_002FE9A8);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_scene", D_002FE9B8);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_scene", D_002FE9D0);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_scene", D_002FE9E0);
