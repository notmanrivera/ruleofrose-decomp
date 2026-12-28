#include "include_asm.h"
#include "mag/magscene.h"
#include "unk/EffMan.h"
#include "unk/EffFire1.h"
#include "unk/EffBreath2Prim.h"
#include "unk/EffLight2.h"
#include "unk/EffWater1.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "utl/filereader.h"
extern BedMemory g_bedMemory;
#include "mw/i3dbuild.h"
#include "dog/doglightpool.h"
#include "dog/dogcamera.h"

struct EffNameTable {
    const char *names[54];
};
extern "C" const EffNameTable s_effResPrefixTable;



struct EffLoadInfo {
    EffManEntry *entry;                 // +0x00
    int arg1;                           // +0x04
    char name[0x20];                    // +0x08
    void *arg3;                         // +0x28
    int pad_2C;                         // +0x2C
};

extern "C" void *memmove(void *, const void *, unsigned int);
extern "C" int memcmp(const void *, const void *, unsigned int);

inline void *operator new(unsigned int, void *p) { return p; }   // as mag/magloader.cpp

extern "C" void effInitRandom();   // unk/Eff0.cpp
extern "C" void effClearRenderNodes();
extern "C" int effManAdd(EffMan *, Eff0 *);
extern "C" int effManFindFree(EffMan *);
extern "C" int effManSort(EffMan *);
extern "C" int effManPackSortList(EffMan *);
extern "C" void effManSortInsert(EffMan *, int);
extern "C" void effManMoveToDying(EffMan *, int);
extern "C" void effMakeResName(int, char *, const char *);
extern "C" void effManReadHeader(EffMan *);
extern "C" int effManLoadRes(EffMan *, int, const char *, void *);
extern "C" int effManReadRes(EffMan *, EffLoadInfo *);


extern int g_effDrawCtx;


extern "C" void func_00176A34(void) {
}

EffMan::EffMan()
{
    m_scene = 0;
    m_nextIdx = 0;
    m_activeCount = 0;
    memset(m_ptrs, 0, 0x440);
    memset(m_sortList, 0, 0x440);
    m_effBinBuf = 0;
    memset(m_entries, 0, 0x600);
}


EffMan::~EffMan()
{
    effManTerm(this);
}

extern "C" int effManInit(EffMan *self, I3dDraw *theDraw, MagScene *theScene)
{
    self->m_scene = theScene;
    self->m_nextIdx = 0;
    self->m_activeCount = 0;
    memset(self->m_ptrs, 0, 0x440);
    for (int i = 0; i < 0x110; i++) {
        self->m_sortList[i] = i;
    }
    self->m_fogSlot = -1;
    self->m_footSlot = -1;
    self->m_queueCount = 0;
    g_effScene = (MagScene *)self->m_scene;
    g_effDrawCtx = (int)theDraw;
    effInitRandom();
    effManReadHeader(self);
    effManLoadRes(self, 1, 0, (void *)1);
    effManLoadRes(self, 2, 0, (void *)1);
    effManLoadRes(self, 3, 0, (void *)1);
    effManLoadRes(self, 4, 0, (void *)1);
    effManLoadRes(self, 0x32, 0, (void *)1);
    effManLoadRes(self, 0x1F, 0, (void *)1);
    effManLoadRes(self, 0x26, 0, (void *)1);
    effManLoadRes(self, 0x27, 0, (void *)1);
    effManLoadRes(self, 0x1A, 0, (void *)1);
    return 1;
}

extern "C" void effManTerm(EffMan *self)
{
    void *buf;

    effManRemoveAll(self);
    effManFreeAllRes(self, 1);
    buf = self->m_effBinBuf;
    if (buf != 0) {
        g_bedMemory.free(buf);
        self->m_effBinBuf = 0;
    }
    self->m_req.m_buf = 0;
    self->m_req.m_closeOnEnd = 1;
    self->m_reader.beginRead(&self->m_req, 0);
    self->m_scene = 0;
    g_effScene = 0;
}



// NON_MATCHING: tail
// Effects whose constructor only sets the vtable.
extern void *_vt$13EffBloodStay1[];
extern void *_vt$13EffBloodStay2[];
extern void *_vt$13EffBloodStay3[];
extern void *_vt$17EffBloodStay3Prim[];
extern void *_vt$10EffBreath1[];
extern void *_vt$15EffBreath1Space[];
extern void *_vt$10EffBreath2[];
extern void *_vt$14EffBreath2Prim[];
extern void *_vt$16EffBreath2Ground[];
extern void *_vt$14EffCameraAnim1[];
extern void *_vt$9EffCloud1[];
extern void *_vt$8EffDust2[];
extern void *_vt$12EffDust2Prim[];
extern void *_vt$8EffFire1[];
extern void *_vt$10EffFire1Ex[];
extern void *_vt$8EffFire2[];
extern void *_vt$7EffFog1[];
extern void *_vt$7EffFog2[];
extern void *_vt$11EffFog2Prim[];
extern void *_vt$7EffFog3[];
extern void *_vt$11EffFog3Dark[];
extern void *_vt$13EffFog3WeakUp[];
extern void *_vt$8EffFoot1[];
extern void *_vt$12EffFoot1Prim[];
extern void *_vt$8EffFoot2[];
extern void *_vt$12EffFoot2Prim[];
extern void *_vt$9EffLight1[];
extern void *_vt$9EffLight2[];
extern void *_vt$15EffMuzzleFlash1[];
extern void *_vt$9EffSteam1[];
extern void *_vt$13EffSteam1Prim[];
extern void *_vt$9EffSteam2[];
extern void *_vt$13EffSteam2Prim[];
extern void *_vt$12EffFindItem1[];
extern "C" void *__14EffBloodSpray2(EffBloodSpray2 *);
extern "C" void __10EffReload1(EffReload1 *);
extern "C" void __9EffWater3(EffWater3 *);
extern "C" void __9EffLight3(EffLight3 *);

// new for those: their constructors were inline.
#define NEW_EFF(type, vtbl)      \
    {                            \
        type *obj = new type();  \
        __4Eff0(obj);            \
        obj->m_vtbl = vtbl;      \
        eff = obj;               \
    }

// Starts the effect theArg describes; returns its slot, or -1.
extern "C" int effSpawn(EffMan *self, Eff0Arg *theArg)
{
    Eff0 *eff = 0;
    switch (theArg->m_kind) {
    case 1:
        eff = new EffBloodSpray1;
        break;
    case 2:
        {
            EffBloodSpray2 *obj = new EffBloodSpray2;
            __14EffBloodSpray2(obj);
            eff = obj;
        }
        break;
    case 3:
        NEW_EFF(EffBloodStay1, _vt$13EffBloodStay1)
        break;
    case 4:
        NEW_EFF(EffBloodStay2, _vt$13EffBloodStay2)
        break;
    case 5:
        NEW_EFF(EffBloodStay3, _vt$13EffBloodStay3)
        break;
    case 6:
        NEW_EFF(EffBloodStay3Prim, _vt$17EffBloodStay3Prim)
        break;
    case 8:
        NEW_EFF(EffBreath1, _vt$10EffBreath1)
        break;
    case 9:
        NEW_EFF(EffBreath1Space, _vt$15EffBreath1Space)
        break;
    case 10:
        NEW_EFF(EffBreath2, _vt$10EffBreath2)
        break;
    case 11:
        NEW_EFF(EffBreath2Prim, _vt$14EffBreath2Prim)
        break;
    case 12:
        NEW_EFF(EffBreath2Ground, _vt$16EffBreath2Ground)
        break;
    case 13:
        NEW_EFF(EffCameraAnim1, _vt$14EffCameraAnim1)
        break;
    case 17:
        NEW_EFF(EffCloud1, _vt$9EffCloud1)
        break;
    case 18:
        NEW_EFF(EffDust2, _vt$8EffDust2)
        break;
    case 19:
        NEW_EFF(EffDust2Prim, _vt$12EffDust2Prim)
        break;
    case 20:
        NEW_EFF(EffFire1, _vt$8EffFire1)
        break;
    case 21:
        NEW_EFF(EffFire1Ex, _vt$10EffFire1Ex)
        break;
    case 22:
        NEW_EFF(EffFire2, _vt$8EffFire2)
        break;
    case 23:
        NEW_EFF(EffFog1, _vt$7EffFog1)
        break;
    case 24:
        NEW_EFF(EffFog2, _vt$7EffFog2)
        break;
    case 25:
        NEW_EFF(EffFog2Prim, _vt$11EffFog2Prim)
        break;
    case 26:
        if (self->m_fogSlot != -1) {
            return self->m_fogSlot;
        }
        NEW_EFF(EffFog3, _vt$7EffFog3)
        break;
    case 27:
        NEW_EFF(EffFog3Dark, _vt$11EffFog3Dark)
        break;
    case 28:
        NEW_EFF(EffFog3WeakUp, _vt$13EffFog3WeakUp)
        break;
    case 29:
        NEW_EFF(EffFoot1, _vt$8EffFoot1)
        break;
    case 30:
        NEW_EFF(EffFoot1Prim, _vt$12EffFoot1Prim)
        break;
    case 31:
        if (self->m_footSlot != -1) {
            return self->m_footSlot;
        }
        NEW_EFF(EffFoot2, _vt$8EffFoot2)
        break;
    case 32:
        NEW_EFF(EffFoot2Prim, _vt$12EffFoot2Prim)
        break;
    case 38:
        NEW_EFF(EffMuzzleFlash1, _vt$15EffMuzzleFlash1)
        break;
    case 39:
        {
            EffReload1 *obj = new EffReload1;
            __10EffReload1(obj);
            eff = obj;
        }
        break;
    case 33:
        NEW_EFF(EffLight1, _vt$9EffLight1)
        break;
    case 34:
        NEW_EFF(EffLight2, _vt$9EffLight2)
        break;
    case 35:
        {
            EffLight3 *obj = new EffLight3;
            __9EffLight3(obj);
            eff = obj;
        }
        break;
    case 43:
        NEW_EFF(EffSteam2, _vt$9EffSteam2)
        break;
    case 44:
        NEW_EFF(EffSteam2Prim, _vt$13EffSteam2Prim)
        break;
    case 41:
    case 45:
        NEW_EFF(EffSteam1, _vt$9EffSteam1)
        break;
    case 42:
    case 46:
        NEW_EFF(EffSteam1Prim, _vt$13EffSteam1Prim)
        break;
    case 47:
        eff = new EffWater1;
        break;
    case 49:
        {
            EffWater3 *obj = new EffWater3;
            __9EffWater3(obj);
            eff = obj;
        }
        break;
    case 50:
        NEW_EFF(EffFindItem1, _vt$12EffFindItem1)
        break;
    case 51:
        eff = new EffGeneric1;
        break;
    case 52:
        eff = new EffBg1;
        break;
    }
    int idx;
    switch (theArg->m_kind) {
    case 0x33:
        idx = effManLoadRes(self, 0x33, ((EffGeneric1Arg *)theArg)->m_name, 0);
        break;
    case 0x34:
        idx = effManLoadRes(self, 0x34, ((EffGeneric1Arg *)theArg)->m_name, 0);
        break;
    default:
        idx = effManLoadRes(self, theArg->m_kind, 0, 0);
    }
    theArg->m_parent = idx != -1 ? &self->m_entries[idx] : 0;
    if (!((Eff0VCall *)eff)->init(theArg)) {
        if (eff != 0) {
            ((Eff0VCall *)eff)->destroy(3);
        }
    } else {
        idx = effManAdd(self, eff);
        if (idx == -1 && eff != 0) {
            ((Eff0VCall *)eff)->destroy(3);
        }
    }
    unsigned int flags = eff->m_flags;
    if ((flags >> 4) & 1) {
        self->pushQueue(idx);
    }
    switch (theArg->m_kind) {
    case 0x1A:
        self->m_fogSlot = idx;
        break;
    case 0x1F:
        self->m_footSlot = idx;
        break;
    }
    return idx;
}

extern "C" int effManAdd(EffMan *self, Eff0 *arg1)
{
    int idx = effManFindFree(self);
    if (idx == -1) {
        idx = self->popQueue();
        if (idx == -1) {
            return -1;
        }
        effManMoveToDying(self, idx);
    }
    self->m_ptrs[idx] = arg1;
    self->m_activeCount++;
    return idx;
}

extern "C" void effManRemove(EffMan *self, int arg1)
{
    if (self->m_ptrs[arg1] != 0) {
        if (arg1 == self->m_fogSlot) {
            self->m_fogSlot = -1;
        } else if (arg1 == self->m_footSlot) {
            self->m_footSlot = -1;
        }
        unsigned int flags = self->m_ptrs[arg1]->m_flags;
        if ((flags >> 4) & 1) {
            self->removeQueue(arg1);
        }
        if (self->m_ptrs[arg1] != 0) {
            ((Eff0VCall *)self->m_ptrs[arg1])->destroy(3);
        }
        self->m_ptrs[arg1] = 0;
        self->m_activeCount--;
    }
}

extern "C" void effManRemoveAll(EffMan *self)
{
    for (int i = 0; i < 0x110; i++) {
        if (self->m_ptrs[i] != 0) {
            ((Eff0VCall *)self->m_ptrs[i])->destroy(3);
            self->m_ptrs[i] = 0;
        }
    }
    self->m_activeCount = 0;
    self->m_fogSlot = -1;
    self->m_footSlot = -1;
    self->m_queueCount = 0;
    effManFreeAllRes(self, 0);
}

extern "C" int effManFindFree(EffMan *self)
{
    int idx = self->m_nextIdx;
    for (int i = 0; i < 0x100; i++) {
        if (self->m_ptrs[idx] == 0) {
            self->m_nextIdx = (idx + 1) % 0x100;
            return idx;
        }
        idx = (idx + 1) % 0x100;
    }
    return -1;
}

extern "C" void effManExec(EffMan *self)
{
    int i;
    Eff0 **p = &self->m_ptrs[0x100];
    for (i = 0x100; i < 0x110; i++, p++) {
        if (*p != 0) {
            if (((Eff0VCall *)*p)->exec() == 0) {
                if (self->m_ptrs[i] != 0) {
                    ((Eff0VCall *)self->m_ptrs[i])->destroy(3);
                }
                self->m_ptrs[i] = 0;
            }
        }
    }
    if (self->m_activeCount != 0) {
        p = self->m_ptrs;
        for (i = 0; i < 0x100; i++, p++) {
            if (*p != 0) {
                if (((Eff0VCall *)*p)->exec() == 0) {
                    effManRemove(self, i);
                }
            }
        }
    }
}

extern "C" void effManRender(EffMan *self, I3dDraw *arg1)
{
    EffRenderParam param;
    if (self->m_activeCount != 0) {
        int i;
        Eff0 **ptrs = self->m_ptrs;
        Eff0 **p = ptrs;
        param.m_mainStage = effManOpenStage(self, arg1, 850.0f);
        func_00223398(param.m_mainStage, func_0021B550(func_0021B550(func_00223378(param.m_mainStage), 8, 0), 0x47, 0x5000D));
        param.m_lightStage = effManOpenStage(self, arg1, 855.0f);
        func_00223398(param.m_lightStage, func_0021B550(func_0021B550(func_00223378(param.m_lightStage), 8, 0), 0x47, 0x3000D));
        for (i = 0; i < 0x110; i++, p++) {
            if (*p != 0) {
                ((Eff0VCall *)*p)->updateZDepth();
            }
        }
        int n = effManSort(self);
        effClearRenderNodes();
        for (i = 0; i < n; i++) {
            ((Eff0VCall *)self->m_ptrs[self->m_sortList[i]])->render(&param);
        }
    }
}

extern "C" int effManSort(EffMan *self)
{
    int n = effManPackSortList(self);
    Eff0 *prev = self->m_ptrs[self->m_sortList[0]];
    for (int i = 1; i < n; i++) {
        Eff0 *cur = self->m_ptrs[self->m_sortList[i]];
        if (prev->m_zDepth < cur->m_zDepth) {
            effManSortInsert(self, i);
            prev = self->m_ptrs[self->m_sortList[i]];
        } else {
            prev = cur;
        }
    }
    return n;
}

extern "C" int effManPackSortList(EffMan *self)
{
    int tmp[0x110];
    int i;
    for (i = 0; i < 0x110; i++) {
        if (self->m_ptrs[self->m_sortList[i]] == 0) {
            int j;
            for (j = i + 1; j < 0x110; j++) {
                if (self->m_ptrs[self->m_sortList[j]] != 0) {
                    break;
                }
            }
            if (j == 0x110) {
                break;
            }
            int count = j - i;
            if (count == 1) {
                tmp[0] = self->m_sortList[i];
                memmove(&self->m_sortList[i], &self->m_sortList[j], (0x110 - j) * 4);
                self->m_sortList[0x110 - 1] = tmp[0];
            } else {
                memcpy(tmp, &self->m_sortList[i], count * 4);
                memmove(&self->m_sortList[i], &self->m_sortList[j], (0x110 - j) * 4);
                memcpy(&self->m_sortList[0x110 - count], tmp, count * 4);
            }
        }
    }
    return i;
}

extern "C" void effManSortInsert(EffMan *self, int arg1)
{
    int lo = 0;
    int hi = arg1 - 1;
    int idx;
    Eff0 *target = self->m_ptrs[self->m_sortList[arg1]];
    while (hi - lo > 0) {
        idx = lo + (hi - lo + 1) / 2;
        Eff0 *obj = self->m_ptrs[self->m_sortList[idx]];
        if (target->m_zDepth < obj->m_zDepth) {
            lo = idx + 1;
        } else if (obj->m_zDepth < target->m_zDepth) {
            hi = idx - 1;
        } else {
            break;
        }
    }
    if (target->m_zDepth < self->m_ptrs[self->m_sortList[lo]]->m_zDepth) {
        lo++;
    }
    idx = self->m_sortList[arg1];
    memmove(&self->m_sortList[lo + 1], &self->m_sortList[lo], (arg1 - lo) * 4);
    self->m_sortList[lo] = idx;
}

extern "C" I3dRenderStage *effManOpenStage(EffMan *self, I3dDraw *arg1, float theDepth)
{
    I3dRenderStage *temp_s2;
    MagScene *scene;

    temp_s2 = func_0021F7E0(arg1, theDepth);
    func_00223240(temp_s2, ((const DogLightPool *)((MagScene *)self->m_scene)->m_light_pool)->apply(arg1, 0, 1.0f, 0));
    scene = (MagScene *)self->m_scene;
    if (scene->m_fogOn != 0) {
        func_00223250(temp_s2, func_0021A158(arg1, &scene->m_fogBlock.m_cur));
    }
    int temp_a0 = (int)self->m_scene;
    int p = (int)&((MagScene *)temp_a0)->m_view;
    func_00223260(temp_s2, func_00226C58(arg1, (void *)p, ((MagScene *)temp_a0)->m_camera.getViewMatrix()));
    return temp_s2;
}

void EffMan::pushQueue(int theIdx)
{
    m_queue[m_queueCount++] = theIdx;
}

void EffMan::removeQueue(int theIdx)
{
    for (int i = 0; i < m_queueCount; i++) {
        if (m_queue[i] == theIdx) {
            memmove(&m_queue[i], &m_queue[i + 1], (m_queueCount - i - 1) * 4);
            m_queueCount--;
            return;
        }
    }
}

int EffMan::popQueue()
{
    if (m_queueCount == 0) {
        return -1;
    }
    int first = m_queue[0];
    memmove(&m_queue[0], &m_queue[1], (m_queueCount - 1) * 4);
    m_queueCount--;
    return first;
}

extern "C" void effManMoveToDying(EffMan *self, int arg1)
{
    for (int i = 0x100; i < 0x110; i++) {
        if (self->m_ptrs[i] == 0) {
            self->m_ptrs[i] = self->m_ptrs[arg1];
            self->m_ptrs[arg1] = 0;
            self->m_ptrs[i]->m_timer = 0;
            self->m_activeCount--;
            return;
        }
    }
}

extern "C" void effMakeResName(int arg0, char *arg1, const char *arg2)
{
    EffNameTable table = s_effResPrefixTable;
    const char *s = table.names[arg0];
    int len = strlen(s);
    memcpy(arg1, s, len);
    if (arg2 != 0) {
        int len2 = strlen(arg2);
        memcpy(arg1 + len, arg2, len2);
        len += len2;
    }
    arg1[len] = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2B90);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2B98);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2BA8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2BB8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2BC8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2BD8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2BE8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2BF8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C00);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C08);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C10);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C18);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C20);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C28);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C30);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C38);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C40);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C48);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C50);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C58);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C60);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C68);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C70);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C80);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C88);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C90);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2C98);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2CA0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2CA8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2CB0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2CC0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", D_002F2CC8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffMan", s_effResPrefixTable);

extern "C" void effManReadHeader(EffMan *self)
{
    self->m_effBinBuf = g_bedMemory.alloc(0x800, -1);
    self->m_req.init();
    self->m_req.m_name = "data/eff/eff.bin";
    self->m_req.m_size = 0x800;
    self->m_req.m_buf = self->m_effBinBuf;
    self->m_req.m_seekMode = 0;
    self->m_req.m_offset = 0;
    self->m_req.m_closeOnEnd = 0;
    self->m_reader.beginRead(&self->m_req, 0);
    self->m_req.m_buf = 0;
}

int EffMan::findEntryByName(int theUnused, const char *theName)
{
    EffManEntry *p = m_entries;
    for (int i = 0; i < 16; i++, p++) {
        if (p->m_active != 0 &&
            memcmp(p->m_name, theName, strlen(p->m_name)) == 0) {
            return i;
        }
    }
    return -1;
}

int EffMan::findFreeEntry()
{
    for (int i = 0; i < 16; i++) {
        if (m_entries[i].m_active == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" int effManLoadRes(EffMan *self, int arg1, const char *arg2, void *arg3)
{
    EffLoadInfo info;
    effMakeResName(arg1, info.name, arg2);
    if (info.name[0] == 0) {
        return -1;
    }
    int idx = self->findEntryByName(arg1, info.name);
    if (idx != -1) {
        return idx;
    }
    idx = self->findFreeEntry();
    info.arg1 = arg1;
    info.arg3 = arg3;
    info.entry = &self->m_entries[idx];
    if (effManReadRes(self, &info) == 0) {
        idx = -1;
    }
    return idx;
}

#include "bed/bedpfh.h"
#include "dog/dogtexinfo.h"
#include "mag/magscene.h"
#include "mw/i3d.h"
extern "C" int effManReadRes(EffMan *selfArg, EffLoadInfo *infoArg)
{
    register EffMan *self PS2_REG("$18") = selfArg;
    register EffLoadInfo *info PS2_REG("$19") = infoArg;
    int idx;
    int size;
    DogTexInfo *texInfo;
    register void **res PS2_REG("$18");
    int numFile;
    int i;

    info->entry->m_refCount = 0;
    info->entry->m_keepMask = info->arg3;
    info->entry->m_active = info->arg1;
    info->entry->m_nameBuf = *(EffManName *)info->name;

    BedPfh pfh;
    pfh.setTop(self->m_effBinBuf);
    idx = pfh.getIndex(info->name);
    size = pfh.getFileSize(idx);

    info->entry->m_buf = g_bedMemory.alloc(size, -1);
    self->m_req.m_seekMode = 0;
    register int *fileOffsets PS2_REG("$4") = pfh.m_file_offset;
    self->m_req.m_offset = fileOffsets ? fileOffsets[idx] : -1;
    self->m_req.m_size = size;
    self->m_req.m_buf = info->entry->m_buf;
    self->m_reader.beginRead(&self->m_req, 0);

    texInfo = &((MagScene *)self->m_scene)->m_tex_info;
    register EffManEntry *loadedEntry PS2_REG("$2") = info->entry;
    res = loadedEntry->m_res;
    pfh.setTop(loadedEntry->m_buf);
    numFile = pfh.getNumFile();
    i = 0;
    EffManEntry *entry = info->entry;
    entry->m_numTm2 = 0;
    entry->m_numI3m = 0;
    entry->m_numBin = 0;

    while (i < numFile) {
        void *file = pfh.getFileTop(i);
        if (memcmp(file, "I3D_BIN", 7) != 0) {
            break;
        }
        i++;
        func_0022B330((tag_I3rRoot_s *)file);
        *res++ = file;
        info->entry->m_numBin++;
    }

    while (i < numFile) {
        void *file = pfh.getFileTop(i);
        if (memcmp(file, "I3D_I3M", 7) != 0) {
            break;
        }
        i++;
        func_0022B518(file);
        *res++ = file;
        info->entry->m_numI3m++;
    }

    while (i < numFile) {
        if (memcmp(pfh.getFileTop(i), "TIM2", 4) != 0) {
            break;
        }
        const char *name = pfh.getName(i);
        void *file = pfh.getFileTop(i);
        i++;
        *res++ = (void *)texInfo->loadTM2(name, file, 0, -1);
        info->entry->m_numTm2++;
    }

    if (info->entry->m_numTm2 > 0) {
        texInfo->sendToDraw((void *)g_effDrawCtx);
    }

    for (i = 0; i < info->entry->m_numBin; i++) {
        func_0021A5B0((tag_I3rRoot_s *)info->entry->m_res[i], texInfo->m_tex_info, texInfo->m_num_tex);
    }

    return 1;
}
