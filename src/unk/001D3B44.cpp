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

    unsigned int cbFile = self->m_callBackEhon[0];
    unsigned int cbEntry = self->m_callBackEhon[1];
    if (cbFile != 0 && cbEntry != 0 && varWork(g_scrMan)->m_ehonItem == varWork(g_scrMan)->m_ehonPage &&
        !self->chkSysFlg(0x8000)) {
        scrStartSingle(&g_scrMan, cbFile, cbEntry, 0, 0x40);
        gamControlOn(&g_gamMan, 0x8000);
    } else {
        cbFile = self->m_callBackMenu[0];
        cbEntry = self->m_callBackMenu[1];
        if (cbFile != 0 && cbEntry != 0 && !self->chkSysFlg(0x8000)) {
            scrStartSingle(&g_scrMan, cbFile, cbEntry, 0, 0x40);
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

extern "C" void gamResumeAfterMenu(GamMan *self, int playKept)
{
    if (playKept != 0) {
        gamSndPlayKept((GamSndMan *)self->m_snd, 0, 0, 1);
    }
    if (g_gamMan.chkSysFlg2(0x100000)) {
        g_scrMan.m_flags &= ~1;
        Tbl2_4370 tbl = s_resumeTaskTypes;
        taskPauseTypes(&g_gamTaskMan, &tbl.a, 0);
        g_gamMan.unsetSysFlg2(0x100000);
    }
    if (self->m_sysFlg2 & 0x40000000) {
        self->m_pcActor->m_motion_now.setMainSpeed(self->m_pcMotionSpeed);
        DogActor *actor = D_006FBD80.getActor(self->m_dogChrNo);
        if (actor != 0) {
            actor->m_motion_now.setMainSpeed(self->m_dogMotionSpeed);
        }
        self->m_sysFlg2 &= ~0x40000000;
    }
}

extern "C" int gamHasEhonCallback(GamMan *self)
{
    int cbFile = self->m_callBackEhon[0];
    int cbEntry = self->m_callBackEhon[1];
    int hasCallback = 0;

    if ((cbFile != 0) && (cbEntry != 0) && (g_gamSysWork->m_ehonItem == g_gamSysWork->m_ehonPage)) {
        int mask = self->m_sysFlg & 0x8000;
        hasCallback = (mask == 0);
    }
    return hasCallback;
}

extern "C" void gamAfterEvent(GamMan *self)
{
    unsigned int cbFile = self->m_callBackSeqEvt[0];
    unsigned int cbEntry = self->m_callBackSeqEvt[1];
    unsigned int flagBit;

    register int evtKind PS2_REG("$3") = ((GamSysWork *)g_scrMan.m_varBufA)->m_evtKind;
    if (evtKind == 0x13) {
        unsigned int oid = ((GamSysWork *)g_scrMan.m_varBufA)->m_evtOid;
        ObjStat *obj = gamGetVFchr(self, oid);
        if (obj != 0) {
            fchrGetValue(obj, 0x40, &flagBit);
#ifdef AVOID_UB
            // Some items have -1, no flag: the original then writes the word
            // before the flags, through the PS2's uncached view of the RAM.
            if (flagBit == (unsigned int)-1) {
                flagBit = 0;
            }
#endif
            if (flagBit != 0) {
                ((unsigned int *)g_scrMan.m_varBufB)[flagBit >> 5] |= 1u << (flagBit & 0x1F);
            }
        }
        if (self->m_pcChrNo != -1) {
            char *sys = (char *)&g_magSystem;
            self->m_pcLastMot = sceneGetMotionNo((MagScene *)(sys + (int)offsetof(MagSystem, m_scene)), self->m_pcChrNo);
        }
        gamRemoveForGood(self, oid);
        self->m_sysFlg2 |= 0x100;
    }

    int prio = g_gamTaskMan.m_base.m_stepCount + 1;
    TskFrameFunc *task = (TskFrameFunc *)::operator new(sizeof(TskFrameFunc));
    frameFuncCtor(task, 0x11, 0, 0);
    taskAdd(&g_gamTaskMan, 1, prio, 1, 0, task, 0, 0, 1);

    if (cbFile != 0 && cbEntry != 0 && (self->m_sysFlg & 0x8000) == 0) {
        scrStartSingle(&g_scrMan, cbFile, cbEntry, 0, 0x40);
        gamControlOn(&g_gamMan, 0x8000);
    }
}

extern "C" void gamSortCorners(GamMan *self, Vec2_4730 *corners)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (corners[j].x < corners[i].x && corners[j].y < corners[i].y) {
                Vec2_4730 swapPt = corners[j];
                corners[j] = corners[i];
                corners[i] = swapPt;
            }
        }
    }
    Vec2_4730 swapPt = corners[3];
    corners[3] = corners[2];
    corners[2] = swapPt;
}

extern "C" int gamSetPos(GamMan *, unsigned int, float *) ASM_NOTHROW;
extern "C" void gamFitCorners(GamMan *self, unsigned int oid)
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
    float spanX;
    float spanY;
    float size;
    int i;

    gamGetPos(self, oid, pos);
    minY = 10000.0f;
    gamGetValue(self, oid, 0x1003, pts);
    maxY = -10000.0f;
    gamSortCorners(self, pts);
    minX = 10000.0f;
    gamSetValue(self, oid, 0x1003, pts);
    maxX = -10000.0f;
    pos[0] = (pts[0].x + pts[1].x + pts[2].x + pts[3].x) * 0.25f;
    pos[2] = (pts[0].y + pts[1].y + pts[2].y + pts[3].y) * 0.25f;
    gamSetPos(self, oid, pos);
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
    spanX = maxX - minX;
    spanY = maxY - minY;
    size = (spanY < spanX) ? spanX : spanY;
    gamGetValue(&g_gamMan, oid, 0x18, &stack);
    stack.f4 = 4;
    stack.f10 = size;
    gamSetValue(&g_gamMan, oid, 0x18, &stack);
}

extern "C" void gamSetRadius(GamMan *self, int oid, float fparg0)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fC;
        float f10;
        char pad[0x1C];
    } stack;
    gamGetValue(&g_gamMan, oid, 0x18, &stack);
    stack.f4 = 4;
    stack.f10 = fparg0;
    gamSetValue(&g_gamMan, oid, 0x18, &stack);
}

INCLUDE_RODATA("asm/nonmatchings/unk/001D3B44", s_resumeTaskTypes);

extern "C" float gamGetRadius(GamMan *self, unsigned int oid, int *outType)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fC;
        float f10;
        char pad[0x1C];
    } stack;
    float radius = 0.0f;

    gamGetValue(self, oid, 0x18, &stack);
    switch (stack.f4) {
    case 0:
        radius = 0.0f;
        break;
    case 1:
        radius = 17.0f;
        break;
    case 2:
        radius = 25.0f;
        break;
    case 3:
        radius = 45.0f;
        break;
    case 4:
        radius = stack.f10;
        break;
    default:
        return radius;
    }
    if (outType != 0) {
        *outType = stack.f0;
    }
    return radius;
}

extern "C" float gamGetRadius2(GamMan *self, unsigned int oid, int *outType)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fC;
        float f10;
        char pad[0x1C];
    } stack;
    float radius = 0.0f;

    gamGetValue(self, oid, 0x1005, &stack);
    switch (stack.f4) {
    case 0:
        radius = 0.0f;
        break;
    case 1:
        radius = 17.0f;
        break;
    case 2:
        radius = 25.0f;
        break;
    case 3:
        radius = 45.0f;
        break;
    case 4:
        radius = stack.f10;
        break;
    default:
        return radius;
    }
    if (outType != 0) {
        *outType = stack.f0;
    }
    return radius;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001D3B44", D_002FC178);

extern const char D_002FC178[];

struct GamTrgVec2;
extern "C" bool trgIsInPolygon(GamTrgMan *, const float *, const GamTrgVec2 *const *);
extern "C" int gamHitObject(GamMan *self, unsigned int oid, HitOut50A8 *hitOut)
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
    float objRadius = gamGetRadius(self, oid, &work.query.type);

    if (hitOut != 0) {
        memset(hitOut, 0, sizeof(*hitOut));
    }

    switch (work.query.type) {
    case 2:
        if (objGetNodePos(oid, pos, D_002FC178) == 0) {
            if (gamGetPos(self, oid, pos) == 0) {
                return 0;
            }
        }
        rad = objRadius + self->m_statRadius;
        box[0] = pos[0] - rad;
        box[1] = pos[2] - rad;
        box[2] = pos[0] + rad;
        box[3] = pos[2] + rad;
        break;
    case 3:
        if (objGetNodePos(oid, pos, D_002FC178) == 0) {
            if (gamGetPos(self, oid, pos) == 0) {
                return 0;
            }
        } else {
            if (gamGetPos(self, oid, pos) == 0) {
                return 0;
            }
        }
        rad = objRadius * 3.0f + self->m_statRadius;
        box[0] = pos[0] - rad;
        box[1] = pos[2] - rad;
        box[2] = pos[0] + rad;
        box[3] = pos[2] + rad;
        break;
    default:
        if (gamGetPos(self, oid, pos) == 0) {
            return 0;
        }
        rad = objRadius + self->m_statRadius;
        box[0] = pos[0] - rad;
        box[1] = pos[2] - rad;
        box[2] = pos[0] + rad;
        box[3] = pos[2] + rad;
        break;
    }

    float probeDeltaY = self->m_probePos[1] - pos[1];
    if (probeDeltaY < 0.0f ? probeDeltaY <= -150.0f : probeDeltaY >= 150.0f) {
        return 0;
    }

    float minX = box[0];
    register float probeX PS2_REG("$f3") = self->m_probePos[0];
    if (!(minX <= probeX && probeX <= box[2])) return 0;
    float minZ = box[1];
    register float probeZ PS2_REG("$f2") = self->m_probePos[2];
    if (!(minZ <= probeZ)) return 0;
    if (!(probeZ <= box[3])) return 0;

    switch (work.query.type) {
    case 1: {
        Vec2_4730 pts[4];
        gamGetValue(self, oid, 0x1003, pts);
        work.ptrs[1] = &pts[1];
        work.ptrs[2] = &pts[2];
        work.ptrs[3] = &pts[3];
        work.ptrs[0] = &pts[0];
        work.ptrs[4] = &pts[0];
        work.ptrs[5] = 0;
        if (!trgIsInPolygon(self->getTrgMan(), self->m_probePos, reinterpret_cast<const GamTrgVec2 *const *>(work.ptrs))) {
            goto fail;
        }
        if (hitOut != 0) {
            hitOut->m_hitOid = oid;
            hitOut->m_penetration = 10.0f;
            hitOut->m_isSideHit = 0;
        }
        return 1;
    }
    case 2: {
        register float nodeX PS2_REG("$f0") = pos[0];
        register float nodeZ PS2_REG("$f1") = pos[2];
        probeX = nodeX - probeX;
        register float deltaZ PS2_REG("$f0") = nodeZ - probeZ;
        register float deltaXSq PS2_REG("$f1") = probeX * probeX;
        float deltaZSq = deltaZ * deltaZ;
        float dist2D = sqrtf(deltaXSq + deltaZSq);
        if (dist2D < objRadius + self->m_statRadius) {
            if (hitOut != 0) {
                hitOut->m_hitOid = oid;
                hitOut->m_penetration = objRadius - dist2D;
                hitOut->m_isSideHit = 0;
            }
            return 1;
        }
        return 0;
    }
    case 3: {
        register float nodeX PS2_REG("$f0") = pos[0];
        register float nodeZ PS2_REG("$f1") = pos[2];
        probeX = nodeX - probeX;
        register float deltaZ PS2_REG("$f0") = nodeZ - probeZ;
        register float deltaXSq PS2_REG("$f1") = probeX * probeX;
        float deltaZSq = deltaZ * deltaZ;
        float dist2D = sqrtf(deltaXSq + deltaZSq);
        if (dist2D < objRadius + self->m_statRadius) {
            if (hitOut != 0) {
                hitOut->m_hitOid = oid;
                hitOut->m_penetration = objRadius - dist2D;
                hitOut->m_isSideHit = 0;
            }
            return 1;
        }
        if (objGetNodePos(oid, pos, "Bip01 Neck") == 0) {
            return 0;
        }
        {
            register float neckZ PS2_REG("$f2") = pos[2];
            register float targetX PS2_REG("$f1") = self->m_probePos[0];
            register float neckX PS2_REG("$f3") = pos[0];
            register float targetZ PS2_REG("$f0") = self->m_probePos[2];
            neckX = neckX - targetX;
            float neckDz = neckZ - targetZ;
            register float dxSq PS2_REG("$f1") = neckX * neckX;
            float subDistSq = sqrtf(dxSq + neckDz * neckDz);
            if (subDistSq < objRadius + self->m_statRadius) {
                if (hitOut != 0) {
                    hitOut->m_hitOid = oid;
                    hitOut->m_penetration = objRadius - subDistSq;
                    hitOut->m_isSideHit = 1;
                }
                return 1;
            }
        }
        return 0;
    }
    case 4: {
        register float nodeX PS2_REG("$f0") = pos[0];
        register float nodeZ PS2_REG("$f1") = pos[2];
        probeX = nodeX - probeX;
        register float deltaZ PS2_REG("$f0") = nodeZ - probeZ;
        register float deltaXSq PS2_REG("$f1") = probeX * probeX;
        float deltaZSq = deltaZ * deltaZ;
        register float dist2D PS2_REG("$f2") = sqrtf(deltaXSq + deltaZSq);
        if (objRadius < dist2D) {
            register float nodeY PS2_REG("$f0") = pos[1];
            float subDistSq = dist2D * dist2D;
            register float centerY PS2_REG("$f1") = self->m_probePos[1];
            register float deltaY PS2_REG("$f3") = nodeY - centerY;
            register float dySq PS2_REG("$f0") = deltaY * deltaY;
            float dist3D = sqrtf(subDistSq + dySq);
            if (dist3D < objRadius) {
                if (hitOut != 0) {
                    hitOut->m_hitOid = oid;
                    hitOut->m_penetration = objRadius - dist3D;
                    hitOut->m_isSideHit = 0;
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

extern "C" int gamHitObjectSide(GamMan *self, unsigned int oid, HitOut50A8 *hitOut)
{
    float box[4];
    float otherBox[4];
    float pos[4];
    int type;
    register int useAltProbe PS2_REG("$18") = 0;
    register float objRadius PS2_REG("$f20") = gamGetRadius(self, oid, &type);
    gamGetPos(self, oid, pos);

    register float radius PS2_REG("$f10") = self->m_statRadius;
    register float otherRadius PS2_REG("$f11") = self->m_probeRadius;
    float objX = pos[0];
    float objZ = pos[2];
    float altProbeX = self->m_probePosAlt[0];
    {
        float mainBound = objRadius + self->m_statRadius;
        float altBound = objRadius + self->m_probeRadius;
        box[0] = objX - mainBound;
        box[1] = objZ - mainBound;
        box[2] = objX + mainBound;
        box[3] = objZ + mainBound;
        otherBox[0] = objX - altBound;
        otherBox[1] = objZ - altBound;
        otherBox[2] = objX + altBound;
        otherBox[3] = objZ + altBound;
    }
    if (otherBox[0] <= altProbeX && altProbeX <= otherBox[2] &&
        otherBox[1] <= self->m_probePosAlt[2] && self->m_probePosAlt[2] <= otherBox[3]) {
        useAltProbe = 1;
    }

    if (useAltProbe == 0) {
        float minX = box[0];
        float probeX = self->m_probePos[0];
        if (!(minX <= probeX)) return 0;
        if (!(probeX <= box[2])) return 0;
        float minZ = box[1];
        float probeZ = self->m_probePos[2];
        if (!(minZ <= probeZ)) return 0;
        if (!(probeZ <= box[3])) return 0;
    }

    register float distance PS2_REG("$f0");
    switch (type) {
    case 1:
        if (hitOut == 0) {
            return 1;
        }
        hitOut->m_hitOid = oid;
        hitOut->m_penetration = 0.0f;
        goto set18;
    case 2:
    case 3: {
        register float deltaX PS2_REG("$f4");
        register float deltaZ PS2_REG("$f3");
        if (useAltProbe != 0) {
            register float altProbeZ PS2_REG("$f0") = self->m_probePosAlt[2];
            deltaX = objX - altProbeX;
            objRadius = objRadius + otherRadius;
            deltaZ = objZ - altProbeZ;
        } else {
            objRadius = objRadius + radius;
            register float probeX PS2_REG("$f0") = self->m_probePos[0];
            register float probeZ PS2_REG("$f1") = self->m_probePos[2];
            deltaX = objX - probeX;
            deltaZ = objZ - probeZ;
        }
        register float dzSq PS2_REG("$f0") = deltaZ * deltaZ;
        register float dxSq PS2_REG("$f1") = deltaX * deltaX;
        register float dist2D PS2_REG("$f0") = sqrtf(dxSq + dzSq);
        if (dist2D < objRadius) {
            if (hitOut == 0) {
                return 1;
            }
            {
                register float pen PS2_REG("$f0") = objRadius - dist2D;
                hitOut->m_hitOid = oid;
                hitOut->m_penetration = pen;
            }
            goto set18;
        }
        goto fail;
    }
    case 4:
        if (useAltProbe != 0) {
            register float probeX PS2_REG("$f0") = self->m_probePos[0];
            register float probeZ PS2_REG("$f1") = self->m_probePos[2];
            register float deltaX PS2_REG("$f4") = objX - probeX;
            register float deltaZ PS2_REG("$f3") = objZ - probeZ;
            register float dxSq PS2_REG("$f1") = deltaX * deltaX;
            register float dzSq PS2_REG("$f0") = deltaZ * deltaZ;
            register float horizDist PS2_REG("$f0") = sqrtf(dxSq + dzSq);
            if (!(objRadius < horizDist)) {
                goto fail;
            }
            register float horizontalSq PS2_REG("$f2") = horizDist * horizDist;
            register float objY PS2_REG("$f0") = pos[1];
            register float probeY PS2_REG("$f1") = self->m_probePos[1];
            register float deltaY PS2_REG("$f4") = objY - probeY;
            register float dySq PS2_REG("$f0") = deltaY * deltaY;
            distance = sqrtf(horizontalSq + dySq);
        } else {
            register float altProbeZ PS2_REG("$f0") = self->m_probePosAlt[2];
            register float deltaX PS2_REG("$f4") = objX - altProbeX;
            register float deltaZ PS2_REG("$f3") = objZ - altProbeZ;
            register float dxSq PS2_REG("$f1") = deltaX * deltaX;
            register float dzSq PS2_REG("$f0") = deltaZ * deltaZ;
            register float horizDist PS2_REG("$f0") = sqrtf(dxSq + dzSq);
            if (!(objRadius < horizDist)) {
                goto fail;
            }
            register float horizontalSq PS2_REG("$f2") = horizDist * horizDist;
            register float objY PS2_REG("$f0") = pos[1];
            register float probeY PS2_REG("$f1") = self->m_probePosAlt[1];
            register float deltaY PS2_REG("$f4") = objY - probeY;
            register float dySq PS2_REG("$f0") = deltaY * deltaY;
            distance = sqrtf(horizontalSq + dySq);
        }
        break;
    case 5:
    case 6:
    default:
        goto fail;
    }

    if (distance < objRadius) {
        if (hitOut == 0) {
            return 1;
        }
        {
            register float pen PS2_REG("$f0") = objRadius - distance;
            hitOut->m_hitOid = oid;
            hitOut->m_penetration = pen;
        }
set18:
        if (useAltProbe != 0) {
            register int one PS2_REG("$2") = 1;
            hitOut->m_isSideHit = one;
            return one;
        }
        hitOut->m_isSideHit = 0;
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
extern "C" int gamCheckHitAt(GamMan *self, unsigned int targetOid, GamStatOut *statOut, int noAvoid)
{
    ObjStat *obj = getACHRstat__6GamManUi(self, targetOid);
    SctCell *secta = obj->m_secta;
    if (obj->m_flg & 0x80) {
        return 0;
    }

    float *pos = self->m_probePos;
    if (objGetNodePos(targetOid, pos, D_002FC178) == 0) {
        objGetPos(obj, pos);
    }
    self->m_statRadius = gamGetRadius(self, targetOid, 0);
    self->m_statCbRaw = g_gamStatDefaultCb;

    int hitFound = gamCheckSolids(self, secta, targetOid, statOut, 0);
    if (hitFound != 0 && statOut != 0) {
        unsigned int oid = statOut->m_oid;
        if (noAvoid == 0) {
            if (((oid >> 23) & 0x1F) == 2) {
                ACHRstat *chr = (ACHRstat *)getACHRstat__6GamManUi(self, oid);
                statOut->m_oid = targetOid;
                int *slot = &chr->m_avoidTaskID;
                if (taskIsAlive(&g_gamTaskMan, *slot) == 0) {
                    void *buf = (void *)new BufC0_544C;
                    avoidMoveCtor(buf, oid, statOut, 8, 0x1E, 0, 0);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)buf, 0, slot, 0x11);
                }
            }
        }
    }
    return hitFound;
}
