#include "include_asm.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "ror.h"
#include "mag/magsystem.h"
#include "unk/0020ED9C.h"
#include "game/gamsnd.h"
#include "unk/TskMsgMan.h"
#include "sdk/stddef.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "unk/001D3B44.h"
#include "unk/001D1BEC.h"
#include "mag/magscene.h"
extern "C" ObjStat *gamGetVFchr(GamMan *, unsigned int) ASM_NOTHROW;
extern "C" int sceneGetMotionNo(MagScene *, int) ASM_NOTHROW;
extern "C" void gamRemoveForGood(GamMan *, int) ASM_NOTHROW;
extern "C" void gamControlOn(GamMan *, int);
extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" void gamEndItemUse(GamMan *, int);
extern "C" void gamResumeAfterMenu(GamMan *, int);
extern "C" int gamLookUpItem(GamMan *, int, int, int);
extern "C" void scrStartSingle(ScrMan *, unsigned int, int, int, int);
extern "C" void frameFuncCtor(TskFrameFunc *, int, void *, int) ASM_NOTHROW;
struct GamSndMan;
struct GamTaskMan;
struct Tbl2_4370 {
    int a;
    int b;
};
struct BufC0_544C {
    char m_data[0xC0];
};
struct HitOut50A8 {
    unsigned char m_pad00[0x10];
    int m_hitOid;
    float m_penetration;
    int m_isSideHit;
    int m_unk1C;
};
extern const Tbl2_4370 s_resumeTaskTypes;
extern MagScene D_006FBD80;
extern GamTaskMan g_gamTaskMan;
extern "C" void gamSndPlayKept(GamSndMan *, int, int, int);
extern "C" void taskPauseTypes(GamTaskMan *, int *, int);
struct Vec2_4730 {
    float x;
    float y;
};
struct Obj2D7C {
    struct Node {
        Node *m_prev;
        Node *m_next;
        void *m_data;
    };
    class iterator {
    public:
        Node *m_node;
        iterator() : m_node(0) {}
        iterator(Node *theNode) : m_node(theNode) {}
        iterator(const iterator &theIt) : m_node(theIt.m_node) {}
        void *&operator*() const { return m_node->m_data; }
        iterator &operator++()
        {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator &theIt) const { return m_node != theIt.m_node; }
    };
    unsigned char pad[0x1DCD0];
    Node m_head;
    iterator begin() { return iterator(m_head.m_next); }
    iterator end() { return iterator(&m_head); }
};
struct Vec2A14 {
    float x;
    float y;
    float z;
};
struct Obj2D00 {
    struct Node {
        Node *m_prev;
        Node *m_next;
        void *m_data;
    };
    class iterator {
    public:
        Node *m_node;
        iterator() : m_node(0) {}
        iterator(Node *theNode) : m_node(theNode) {}
        iterator(const iterator &theIt) : m_node(theIt.m_node) {}
        void *&operator*() const { return m_node->m_data; }
        iterator &operator++()
        {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator &theIt) const { return m_node != theIt.m_node; }
    };
    unsigned char pad[0x1DCD0];
    Node m_head;
    iterator begin() { return iterator(m_head.m_next); }
    iterator end() { return iterator(&m_head); }
};
struct Obj2B10 {
    struct Node {
        Node *m_prev;
        Node *m_next;
        void *m_data;
    };
    class iterator {
    public:
        Node *m_node;
        iterator() : m_node(0) {}
        iterator(Node *theNode) : m_node(theNode) {}
        iterator(const iterator &theIt) : m_node(theIt.m_node) {}
        void *&operator*() const { return m_node->m_data; }
        iterator &operator++()
        {
            m_node = m_node->m_next;
            return *this;
        }
        bool operator!=(const iterator &theIt) const { return m_node != theIt.m_node; }
    };
    unsigned char pad[0x1DCD0];
    Node m_head;
    iterator begin() { return iterator(m_head.m_next); }
    iterator end() { return iterator(&m_head); }
};
extern "C" int gamGetValue(GamMan *, unsigned int, int, void *) ASM_NOTHROW;
extern "C" int gamSetValue(GamMan *, unsigned int, int, void *) ASM_NOTHROW;
// Translated mechanically from m2c drafts: only what matches byte for byte.
#include "game/gamflags.h"




static inline GamSysWork *varWork(ScrMan &theScr)
{
    return reinterpret_cast<GamSysWork *>(theScr.m_varBufA);
}

static inline ScrVarBufB *varFlags(ScrMan &theScr)
{
    return reinterpret_cast<ScrVarBufB *>(theScr.m_varBufB);
}

// Uses the item the script put in m_useItemUid when the request in m_menuEvt is 3.
extern "C" void gamAfterMenu(GamMan *self)
{
    unsigned short uid = varWork(g_scrMan)->m_useItemUid;
    int noFlag = !varFlags(g_scrMan)->chkFlag(0x3A);

    switch (varWork(g_scrMan)->m_menuEvt) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (self->m_itemMenuReq != -1) {
            break;
        }
        self->m_sysFlg |= 0x2000;
        if (!varFlags(g_scrMan)->chkFlag(0x3D)) {
            self->setSysFlg2(0x80000);
        }
        switch (uid) {
        case 0xAD0:
        case 0xAD1:
        case 0xAD2:
            if ((gamGetPlaceNo(self) == 0 && uid == 0xAD0) || (gamGetPlaceNo(self) == 1 && uid == 0xAD2) ||
                (gamGetPlaceNo(self) == 2 && uid == 0xAD1)) {
                if (gamCanOpenMap(self)) {
                    g_gamMan.m_sysFlg |= 0x400;
                    sceneRequestMenu(g_magSystem.getScene(), 0x10001, 0);
                    gamEndItemUse(self, 0);
                    unsigned int flg = self->m_sysFlg2;
                    self->m_itemMenuReq = 1;
                    self->m_sysFlg2 = flg & ~0x80000;
                    return;
                }
            } else {
                self->setSysFlg2(0x40000);
            }
            break;
        case 0xA17:
        case 0xA18:
        case 0xA19:
        case 0xA1B:
        case 0xA1C:
        case 0xA1D:
        case 0xA1E:
        case 0xA1F:
        case 0xA20:
        case 0xA21:
        case 0xAB6:
        case 0xACC:
        case 0xACD:
        case 0xACE:
            if (!varFlags(g_scrMan)->chkFlag(0x3D)) {
                g_gamMan.m_sysFlg |= 0x400;
                int msg = gamLookUpItem(self, 2, uid, 0);
                sceneRequestMenu(g_magSystem.getScene(), msg, 0);
                gamEndItemUse(self, 0);
                unsigned int flg = self->m_sysFlg2;
                self->m_itemMenuReq = 2;
                self->m_sysFlg2 = flg & ~0x80000;
                return;
            }
            break;
        default: {
            GamDynPool<ACHRstat *> chrs(0x10);
            GamDynPool<ACHRstat *>::iterator chr;
            GamDynPool<ACHRstat *>::iterator chrEnd;
            GamDynPool<ObjStat *> objs(0x20);
            GamDynPool<ObjStat *>::iterator obj;
            GamDynPool<ObjStat *>::iterator objEnd;
            gamListAchrNear(self, reinterpret_cast<GamVec3 *>(self->m_pcPos), &chrs, -1, 0, 0, 150.0f);
            chr = chrs.begin();
            chrEnd = chrs.end();
            while (chr != chrEnd) {
                ++chr;
            }
            gamListFchrNear(self, reinterpret_cast<GamVec3 *>(self->m_pcPos), &objs, -1, 0, 0, 150.0f);
            obj = objs.begin();
            objEnd = objs.end();
            while (obj != objEnd) {
                ++obj;
            }
            break;
        }
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }

    unsigned int b = self->m_callBackEhon[0];
    unsigned int a = self->m_callBackEhon[1];
    if (b != 0 && a != 0 && varWork(g_scrMan)->m_ehonItem == varWork(g_scrMan)->m_ehonPage &&
        !self->chkSysFlg(0x8000)) {
        scrStartSingle(&g_scrMan, b, a, 0, 0x40);
        gamControlOn(&g_gamMan, 0x8000);
    } else {
        b = self->m_callBackMenu[0];
        a = self->m_callBackMenu[1];
        if (b != 0 && a != 0 && !self->chkSysFlg(0x8000)) {
            scrStartSingle(&g_scrMan, b, a, 0, 0x40);
            gamControlOn(&g_gamMan, 0x8000);
        }
    }

    self->m_sysFlg |= 2;
    if (varWork(g_scrMan)->m_evtKind == 0x13) {
        self->setSysFlg2(0x80);
        varWork(g_scrMan)->m_evtKind = -1;
    }
    varFlags(g_scrMan)->clrFlag(0x3C);
    varFlags(g_scrMan)->clrFlag(0x3D);

    int prio = g_gamTaskMan.m_base.m_stepCount + 1;
    TskFrameFunc *task = static_cast<TskFrameFunc *>(::operator new(sizeof(TskFrameFunc)));
    frameFuncCtor(task, 9, 0, 0);
    taskAdd(&g_gamTaskMan, 1, prio, 1, 0, task, 0, 0, 1);
    gamResumeAfterMenu(self, noFlag && !self->chkSysFlg2(0x80000));
    if (self->m_sysFlg & 4) {
        gamControlOn(self, 0x100);
    }
    self->m_itemMenuReq = -1;
}

extern "C" void gamResumeAfterMenu(GamMan *arg0, int arg1)
{
    if (arg1 != 0) {
        gamSndPlayKept((GamSndMan *)arg0->m_snd, 0, 0, 1);
    }
    if (g_gamMan.chkSysFlg2(0x100000)) {
        g_scrMan.m_flags &= ~1;
        Tbl2_4370 tbl = s_resumeTaskTypes;
        taskPauseTypes(&g_gamTaskMan, &tbl.a, 0);
        g_gamMan.unsetSysFlg2(0x100000);
    }
    if (arg0->m_sysFlg2 & 0x40000000) {
        arg0->m_pcActor->m_motion_now.setMainSpeed(arg0->m_pcMotionSpeed);
        DogActor *actor = D_006FBD80.getActor(arg0->m_dogChrNo);
        if (actor != 0) {
            actor->m_motion_now.setMainSpeed(arg0->m_dogMotionSpeed);
        }
        arg0->m_sysFlg2 &= ~0x40000000;
    }
}

extern "C" int gamHasEhonCallback(GamMan *arg0)
{
    int a = arg0->m_callBackEhon[0];
    int b = arg0->m_callBackEhon[1];
    int var_a1 = 0;

    if ((a != 0) && (b != 0) && (g_gamSysWork->m_ehonItem == g_gamSysWork->m_ehonPage)) {
        int mask = arg0->m_sysFlg & 0x8000;
        var_a1 = (mask == 0);
    }
    return var_a1;
}

extern "C" void gamAfterEvent(GamMan *arg0)
{
    unsigned int a = arg0->m_callBackSeqEvt[0];
    unsigned int b = arg0->m_callBackSeqEvt[1];
    unsigned int tmp;

    register int st PS2_REG("$3") = ((GamSysWork *)g_scrMan.m_varBufA)->m_evtKind;
    if (st == 0x13) {
        unsigned int oid = ((GamSysWork *)g_scrMan.m_varBufA)->m_evtOid;
        ObjStat *obj = gamGetVFchr(arg0, oid);
        if (obj != 0) {
            fchrGetValue(obj, 0x40, &tmp);
#ifdef AVOID_UB
            // Some items have -1, no flag: the original then writes the word
            // before the flags, through the PS2's uncached view of the RAM.
            if (tmp == (unsigned int)-1) {
                tmp = 0;
            }
#endif
            if (tmp != 0) {
                ((unsigned int *)g_scrMan.m_varBufB)[tmp >> 5] |= 1u << (tmp & 0x1F);
            }
        }
        if (arg0->m_pcChrNo != -1) {
            char *sys = (char *)&g_magSystem;
            arg0->m_pcLastMot = sceneGetMotionNo((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), arg0->m_pcChrNo);
        }
        gamRemoveForGood(arg0, oid);
        arg0->m_sysFlg2 |= 0x100;
    }

    int prio = g_gamTaskMan.m_base.m_stepCount + 1;
    TskFrameFunc *task = (TskFrameFunc *)::operator new(sizeof(TskFrameFunc));
    frameFuncCtor(task, 0x11, 0, 0);
    taskAdd(&g_gamTaskMan, 1, prio, 1, 0, task, 0, 0, 1);

    if (a != 0 && b != 0 && (arg0->m_sysFlg & 0x8000) == 0) {
        scrStartSingle(&g_scrMan, a, b, 0, 0x40);
        gamControlOn(&g_gamMan, 0x8000);
    }
}

extern "C" void gamSortCorners(GamMan *arg0, Vec2_4730 *arg1)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (arg1[j].x < arg1[i].x && arg1[j].y < arg1[i].y) {
                Vec2_4730 tmp = arg1[j];
                arg1[j] = arg1[i];
                arg1[i] = tmp;
            }
        }
    }
    Vec2_4730 tmp = arg1[3];
    arg1[3] = arg1[2];
    arg1[2] = tmp;
}

extern "C" int gamSetPos(GamMan *, unsigned int, float *) ASM_NOTHROW;
extern "C" void gamFitCorners(GamMan *arg0, unsigned int arg1)
{
    float pos[4];
    Vec2_4730 pts[4];
    struct {
        int f0;
        int f4;
        int f8;
        int fC;
        float f10;
        char pad[0x1C];
    } stack;
    float minX;
    float minY;
    float maxX;
    float maxY;
    float dx;
    float dy;
    float size;
    int i;

    gamGetPos(arg0, arg1, pos);
    minY = 10000.0f;
    gamGetValue(arg0, arg1, 0x1003, pts);
    maxY = -10000.0f;
    gamSortCorners(arg0, pts);
    minX = 10000.0f;
    gamSetValue(arg0, arg1, 0x1003, pts);
    maxX = -10000.0f;
    pos[0] = (pts[0].x + pts[1].x + pts[2].x + pts[3].x) * 0.25f;
    pos[2] = (pts[0].y + pts[1].y + pts[2].y + pts[3].y) * 0.25f;
    gamSetPos(arg0, arg1, pos);
    i = 0;
    do {
        if (pts[i].x < minX) {
            minX = pts[i].x;
        }
        if (pts[i].y < minY) {
            minY = pts[i].y;
        }
        if (maxX < pts[i].x) {
            maxX = pts[i].x;
        }
        if (maxY < pts[i].y) {
            maxY = pts[i].y;
        }
    } while (++i < 4);
    dx = maxX - minX;
    dy = maxY - minY;
    size = (dy < dx) ? dx : dy;
    gamGetValue(&g_gamMan, arg1, 0x18, &stack);
    stack.f4 = 4;
    stack.f10 = size;
    gamSetValue(&g_gamMan, arg1, 0x18, &stack);
}

extern "C" void gamSetRadius(GamMan *arg0, int arg1, float fparg0)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fC;
        float f10;
        char pad[0x1C];
    } stack;
    gamGetValue(&g_gamMan, arg1, 0x18, &stack);
    stack.f4 = 4;
    stack.f10 = fparg0;
    gamSetValue(&g_gamMan, arg1, 0x18, &stack);
}

INCLUDE_RODATA("asm/nonmatchings/unk/001D3B44", s_resumeTaskTypes);

extern "C" float gamGetRadius(GamMan *arg0, unsigned int arg1, int *arg2)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fC;
        float f10;
        char pad[0x1C];
    } stack;
    float ret = 0.0f;

    gamGetValue(arg0, arg1, 0x18, &stack);
    switch (stack.f4) {
    case 0:
        ret = 0.0f;
        break;
    case 1:
        ret = 17.0f;
        break;
    case 2:
        ret = 25.0f;
        break;
    case 3:
        ret = 45.0f;
        break;
    case 4:
        ret = stack.f10;
        break;
    default:
        return ret;
    }
    if (arg2 != 0) {
        *arg2 = stack.f0;
    }
    return ret;
}

extern "C" float gamGetRadius2(GamMan *arg0, unsigned int arg1, int *arg2)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fC;
        float f10;
        char pad[0x1C];
    } stack;
    float ret = 0.0f;

    gamGetValue(arg0, arg1, 0x1005, &stack);
    switch (stack.f4) {
    case 0:
        ret = 0.0f;
        break;
    case 1:
        ret = 17.0f;
        break;
    case 2:
        ret = 25.0f;
        break;
    case 3:
        ret = 45.0f;
        break;
    case 4:
        ret = stack.f10;
        break;
    default:
        return ret;
    }
    if (arg2 != 0) {
        *arg2 = stack.f0;
    }
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001D3B44", D_002FC178);

extern const char D_002FC178[];

struct GamTrgVec2;
extern "C" bool trgIsInPolygon(GamTrgMan *, const float *, const GamTrgVec2 *const *);
extern "C" int gamHitObject(GamMan *arg0, unsigned int arg1, HitOut50A8 *arg2)
{
    float box[4];
    float pos[4];
    // The query type shares its stack slot with the closing polygon vertex.
    union {
        Vec2_4730 *ptrs[6];
        struct {
            Vec2_4730 *corners[4];
            int type;
        } query;
    } work;
    register float rad PS2_REG("$f0");
    float r = gamGetRadius(arg0, arg1, &work.query.type);

    if (arg2 != 0) {
        memset(arg2, 0, sizeof(*arg2));
    }

    switch (work.query.type) {
    case 2:
        if (objGetNodePos(arg1, pos, D_002FC178) == 0) {
            if (gamGetPos(arg0, arg1, pos) == 0) {
                return 0;
            }
        }
        rad = r + arg0->m_statRadius;
        box[0] = pos[0] - rad;
        box[1] = pos[2] - rad;
        box[2] = pos[0] + rad;
        box[3] = pos[2] + rad;
        break;
    case 3:
        if (objGetNodePos(arg1, pos, D_002FC178) == 0) {
            if (gamGetPos(arg0, arg1, pos) == 0) {
                return 0;
            }
        } else {
            if (gamGetPos(arg0, arg1, pos) == 0) {
                return 0;
            }
        }
        rad = r * 3.0f + arg0->m_statRadius;
        box[0] = pos[0] - rad;
        box[1] = pos[2] - rad;
        box[2] = pos[0] + rad;
        box[3] = pos[2] + rad;
        break;
    default:
        if (gamGetPos(arg0, arg1, pos) == 0) {
            return 0;
        }
        rad = r + arg0->m_statRadius;
        box[0] = pos[0] - rad;
        box[1] = pos[2] - rad;
        box[2] = pos[0] + rad;
        box[3] = pos[2] + rad;
        break;
    }

    float dy = arg0->m_probePos[1] - pos[1];
    if (dy < 0.0f ? dy <= -150.0f : dy >= 150.0f) {
        return 0;
    }

    float minX = box[0];
    register float px PS2_REG("$f3") = arg0->m_probePos[0];
    if (!(minX <= px && px <= box[2])) return 0;
    float minZ = box[1];
    register float pz PS2_REG("$f2") = arg0->m_probePos[2];
    if (!(minZ <= pz)) return 0;
    if (!(pz <= box[3])) return 0;

    switch (work.query.type) {
    case 1: {
        Vec2_4730 pts[4];
        gamGetValue(arg0, arg1, 0x1003, pts);
        work.ptrs[1] = &pts[1];
        work.ptrs[2] = &pts[2];
        work.ptrs[3] = &pts[3];
        work.ptrs[0] = &pts[0];
        work.ptrs[4] = &pts[0];
        work.ptrs[5] = 0;
        if (!trgIsInPolygon(arg0->getTrgMan(), arg0->m_probePos, reinterpret_cast<const GamTrgVec2 *const *>(work.ptrs))) {
            goto fail;
        }
        if (arg2 != 0) {
            arg2->m_hitOid = arg1;
            arg2->m_penetration = 10.0f;
            arg2->m_isSideHit = 0;
        }
        return 1;
    }
    case 2: {
        register float x PS2_REG("$f0") = pos[0];
        register float z PS2_REG("$f1") = pos[2];
        px = x - px;
        register float dz PS2_REG("$f0") = z - pz;
        register float xx PS2_REG("$f1") = px * px;
        float zz = dz * dz;
        float d = sqrtf(xx + zz);
        if (d < r + arg0->m_statRadius) {
            if (arg2 != 0) {
                arg2->m_hitOid = arg1;
                arg2->m_penetration = r - d;
                arg2->m_isSideHit = 0;
            }
            return 1;
        }
        return 0;
    }
    case 3: {
        register float x PS2_REG("$f0") = pos[0];
        register float z PS2_REG("$f1") = pos[2];
        px = x - px;
        register float dz PS2_REG("$f0") = z - pz;
        register float xx PS2_REG("$f1") = px * px;
        float zz = dz * dz;
        float d = sqrtf(xx + zz);
        if (d < r + arg0->m_statRadius) {
            if (arg2 != 0) {
                arg2->m_hitOid = arg1;
                arg2->m_penetration = r - d;
                arg2->m_isSideHit = 0;
            }
            return 1;
        }
        if (objGetNodePos(arg1, pos, "Bip01 Neck") == 0) {
            return 0;
        }
        {
            register float pz2 PS2_REG("$f2") = pos[2];
            register float tx PS2_REG("$f1") = arg0->m_probePos[0];
            register float px2 PS2_REG("$f3") = pos[0];
            register float tz PS2_REG("$f0") = arg0->m_probePos[2];
            px2 = px2 - tx;
            float dz2 = pz2 - tz;
            register float dxSq PS2_REG("$f1") = px2 * px2;
            float d2 = sqrtf(dxSq + dz2 * dz2);
            if (d2 < r + arg0->m_statRadius) {
                if (arg2 != 0) {
                    arg2->m_hitOid = arg1;
                    arg2->m_penetration = r - d2;
                    arg2->m_isSideHit = 1;
                }
                return 1;
            }
        }
        return 0;
    }
    case 4: {
        register float x PS2_REG("$f0") = pos[0];
        register float z PS2_REG("$f1") = pos[2];
        px = x - px;
        register float dz PS2_REG("$f0") = z - pz;
        register float xx PS2_REG("$f1") = px * px;
        float zz = dz * dz;
        register float d PS2_REG("$f2") = sqrtf(xx + zz);
        if (r < d) {
            register float py PS2_REG("$f0") = pos[1];
            float d2 = d * d;
            register float centerY PS2_REG("$f1") = arg0->m_probePos[1];
            register float dy2 PS2_REG("$f3") = py - centerY;
            register float dySq PS2_REG("$f0") = dy2 * dy2;
            float d3 = sqrtf(d2 + dySq);
            if (d3 < r) {
                if (arg2 != 0) {
                    arg2->m_hitOid = arg1;
                    arg2->m_penetration = r - d3;
                    arg2->m_isSideHit = 0;
                }
                return 1;
            }
        }
        return 0;
    }
    case 5:
    case 6:
    default:
        goto fail;
    }
fail:
    return 0;
}

extern "C" int gamHitObjectSide(GamMan *arg0, unsigned int arg1, HitOut50A8 *arg2)
{
    float box[4];
    float otherBox[4];
    float pos[4];
    int type;
    register int s2 PS2_REG("$18") = 0;
    register float r PS2_REG("$f20") = gamGetRadius(arg0, arg1, &type);
    gamGetPos(arg0, arg1, pos);

    register float radius PS2_REG("$f10") = arg0->m_statRadius;
    register float otherRadius PS2_REG("$f11") = arg0->m_probeRadius;
    float x = pos[0];
    float z = pos[2];
    float cx = arg0->m_probePosAlt[0];
    {
        float r0 = r + arg0->m_statRadius;
        float r1 = r + arg0->m_probeRadius;
        box[0] = x - r0;
        box[1] = z - r0;
        box[2] = x + r0;
        box[3] = z + r0;
        otherBox[0] = x - r1;
        otherBox[1] = z - r1;
        otherBox[2] = x + r1;
        otherBox[3] = z + r1;
    }
    if (otherBox[0] <= cx && cx <= otherBox[2] &&
        otherBox[1] <= arg0->m_probePosAlt[2] && arg0->m_probePosAlt[2] <= otherBox[3]) {
        s2 = 1;
    }

    if (s2 == 0) {
        float minX = box[0];
        float px = arg0->m_probePos[0];
        if (!(minX <= px)) return 0;
        if (!(px <= box[2])) return 0;
        float minZ = box[1];
        float pz = arg0->m_probePos[2];
        if (!(minZ <= pz)) return 0;
        if (!(pz <= box[3])) return 0;
    }

    register float distance PS2_REG("$f0");
    switch (type) {
    case 1:
        if (arg2 == 0) {
            return 1;
        }
        arg2->m_hitOid = arg1;
        arg2->m_penetration = 0.0f;
        goto set18;
    case 2:
    case 3: {
        register float dx PS2_REG("$f4");
        register float dz PS2_REG("$f3");
        if (s2 != 0) {
            register float cz PS2_REG("$f0") = arg0->m_probePosAlt[2];
            dx = x - cx;
            r = r + otherRadius;
            dz = z - cz;
        } else {
            r = r + radius;
            register float px PS2_REG("$f0") = arg0->m_probePos[0];
            register float pz PS2_REG("$f1") = arg0->m_probePos[2];
            dx = x - px;
            dz = z - pz;
        }
        register float dzSq PS2_REG("$f0") = dz * dz;
        register float dxSq PS2_REG("$f1") = dx * dx;
        register float d23 PS2_REG("$f0") = sqrtf(dxSq + dzSq);
        if (d23 < r) {
            if (arg2 == 0) {
                return 1;
            }
            {
                register float pen PS2_REG("$f0") = r - d23;
                arg2->m_hitOid = arg1;
                arg2->m_penetration = pen;
            }
            goto set18;
        }
        goto fail;
    }
    case 4:
        if (s2 != 0) {
            register float px PS2_REG("$f0") = arg0->m_probePos[0];
            register float pz PS2_REG("$f1") = arg0->m_probePos[2];
            register float dx PS2_REG("$f4") = x - px;
            register float dz PS2_REG("$f3") = z - pz;
            register float dxSq PS2_REG("$f1") = dx * dx;
            register float dzSq PS2_REG("$f0") = dz * dz;
            register float d PS2_REG("$f0") = sqrtf(dxSq + dzSq);
            if (!(r < d)) {
                goto fail;
            }
            register float horizontalSq PS2_REG("$f2") = d * d;
            register float py PS2_REG("$f0") = pos[1];
            register float cy PS2_REG("$f1") = arg0->m_probePos[1];
            register float dy PS2_REG("$f4") = py - cy;
            register float dySq PS2_REG("$f0") = dy * dy;
            distance = sqrtf(horizontalSq + dySq);
        } else {
            register float cz PS2_REG("$f0") = arg0->m_probePosAlt[2];
            register float dx PS2_REG("$f4") = x - cx;
            register float dz PS2_REG("$f3") = z - cz;
            register float dxSq PS2_REG("$f1") = dx * dx;
            register float dzSq PS2_REG("$f0") = dz * dz;
            register float d PS2_REG("$f0") = sqrtf(dxSq + dzSq);
            if (!(r < d)) {
                goto fail;
            }
            register float horizontalSq PS2_REG("$f2") = d * d;
            register float py PS2_REG("$f0") = pos[1];
            register float cy PS2_REG("$f1") = arg0->m_probePosAlt[1];
            register float dy PS2_REG("$f4") = py - cy;
            register float dySq PS2_REG("$f0") = dy * dy;
            distance = sqrtf(horizontalSq + dySq);
        }
        break;
    case 5:
    case 6:
    default:
        goto fail;
    }

    if (distance < r) {
        if (arg2 == 0) {
            return 1;
        }
        {
            register float pen PS2_REG("$f0") = r - distance;
            arg2->m_hitOid = arg1;
            arg2->m_penetration = pen;
        }
set18:
        if (s2 != 0) {
            register int one PS2_REG("$2") = 1;
            arg2->m_isSideHit = one;
            return one;
        }
        arg2->m_isSideHit = 0;
        return 1;
    }
fail:
    return 0;
}

extern "C" void func_001D5444(void) {
}

extern const GamCb225D0 g_gamStatDefaultCb;
// GamMan::getACHRstat through its mangled name: a nothrow declaration (as
// for an asm function) is what makes gamCheckHitAt below match.
extern "C" ObjStat *getACHRstat__6GamManUi(GamMan *, unsigned int) ASM_NOTHROW;
extern "C" int gamCheckSolids(GamMan *, void *, unsigned int, GamStatOut *, unsigned int);   // game/gamstat.h
extern "C" int taskIsAlive(GamTaskMan *, int);
extern "C" void avoidMoveCtor(void *, unsigned int, GamStatOut *, int, int, int, int);
extern "C" int gamCheckHitAt(GamMan *arg0, unsigned int arg1, GamStatOut *arg2, int arg3)
{
    ObjStat *obj = getACHRstat__6GamManUi(arg0, arg1);
    SctCell *secta = obj->m_secta;
    if (obj->m_flg & 0x80) {
        return 0;
    }

    float *pos = arg0->m_probePos;
    if (objGetNodePos(arg1, pos, D_002FC178) == 0) {
        objGetPos(obj, pos);
    }
    arg0->m_statRadius = gamGetRadius(arg0, arg1, 0);
    arg0->m_statCbRaw = g_gamStatDefaultCb;

    int ret = gamCheckSolids(arg0, secta, arg1, arg2, 0);
    if (ret != 0 && arg2 != 0) {
        unsigned int oid = arg2->m_oid;
        if (arg3 == 0) {
            if (((oid >> 23) & 0x1F) == 2) {
                ACHRstat *chr = (ACHRstat *)getACHRstat__6GamManUi(arg0, oid);
                arg2->m_oid = arg1;
                int *slot = &chr->m_avoidTaskID;
                if (taskIsAlive(&g_gamTaskMan, *slot) == 0) {
                    void *buf = (void *)new BufC0_544C;
                    avoidMoveCtor(buf, oid, arg2, 8, 0x1E, 0, 0);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)buf, 0, slot, 0x11);
                }
            }
        }
    }
    return ret;
}
