#include "ror.h"
#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magscene.h"
#include "unk/0020ED9C.h"
#include "game/gamflags.h"
#include "sdk/stddef.h"
#include "unk/EffMan.h"
#include "emy/emy.h"
#include "utl/utlgame.h"
#include "unk/001D1BEC.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern const unsigned short s_weaponHitSeRows[][4];
extern const int s_weaponHitGroups[][2];
#include "unk/TskEnemyMove.h"
struct EmyDistEntry {
    const char *m_name;
    int m_id;
    float m_range[8];
};
struct EmyDistTable {
    EmyDistEntry m_entries[10];
};
extern const EmyDistTable s_pcAttackHeightEmyDists;
extern "C" int pcGetWeaponUid(MagLifePC *self);
extern "C" int gamReload(GamMan *theGamMan, int theA);
struct EffKind27Param { int m_kind; int m_unk04; int m_delay; int m_parent; float m_pos[3]; float m_rot[3]; int m_num; int m_pad[21]; };
extern "C" int damageCalcByPlayer(int theA, int theB);
extern const char D_002EA208[];
// The object at +0x22220 of the game manager. Through a pointer, as an inline
// method of GamMan would reach it: the game adds the offset at run time,
// where `g_gamMan.m_unq` folds into the symbol's address.
static inline void *gamSub22220() { GamMan *g = &g_gamMan; return g->m_unq; }
extern "C" int pcGetAttackType(MagLifePC *self, int theA);
extern int D_007A34CC;
extern int D_007A32CC;
extern "C" int gamGetBullets(GamMan *);
extern "C" void gamUseBullet(GamMan *);
extern "C" int gamFindPcHit(GamMan *, const u_long128 *, GamStatOut *);   // game/gamstat.h

extern "C" int pcGetHp(MagLifePC *self)
{
    int v = 0;
    gamGetPcStat(&g_gamMan, 0x1B, &v);
    return v;
}

extern "C" void pcSetHp(MagLifePC *self, int theValue)
{
    int v = theValue;
    gamSetPcStat(&g_gamMan, 0x1B, &v);
}


extern "C" int pcGetMaxHp(MagLifePC *self)
{
    int v = 0;
    gamGetPcStat(&g_gamMan, 0x1C, &v);
    return v;
}


extern "C" int pcGetSecta(MagLifePC *self)
{
    int v = 0;
    gamGetPcStat(&g_gamMan, 0, &v);
    return v;
}


extern "C" int pcGetWeaponUid(MagLifePC *self)
{
    return *(unsigned short *)&D_007A34CC;
}


static inline GamList<ACHRstat *> *achrList(GamMan *g = &g_gamMan)
{
    return g->getAchrListPtr();
}

extern "C" int pcListCharsInSecta(MagLifePC *self, char *thePos, int theMax)
{
    int count = 0;
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    GamList<ACHRstat *> *list = achrList();
    int secta = pcGetSecta(self);
    last = list->end();
    it = list->begin();
    for (; it != last; it.m_node = it.m_node->m_next) {
        ACHRstat *obj = *it;
        if (obj->m_flg & 0x10000) {
            continue;
        }
        int obj_secta;
        achrGetValue(obj, 0, &obj_secta);
        if (secta == obj_secta) {
            objGetPos(*it, (float *)(thePos + count * 0x10));
            count++;
            if (count >= theMax) {
                break;
            }
        }
    }
    return count;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA208);

void vecTurnY(float *theVec, float theAngle);

template <class T> class GamPoolList {
public:
    struct Node {
        Node *m_prev;
        Node *m_next;
        T m_data;
    };

    class iterator {
    public:
        Node *m_node;

        iterator() : m_node(0) {}
        iterator(Node *theNode) : m_node(theNode) {}
        iterator(const iterator &theIt) : m_node(theIt.m_node) {}
        T &operator*() const { return m_node->m_data; }
        iterator operator++(int)
        {
            iterator tmp = *this;
            m_node = m_node->m_next;
            return tmp;
        }
        bool operator!=(const iterator &theIt) const { return m_node != theIt.m_node; }
    };

    struct SubList {
        Node m_head;
        int m_count;

        SubList()
        {
            m_count = 0;
            m_head.m_prev = &m_head;
            m_head.m_next = &m_head;
        }
        void clear()
        {
            m_count = 0;
            m_head.m_prev = &m_head;
            m_head.m_next = &m_head;
        }
        iterator begin() { return iterator(m_head.m_next); }
        iterator end() { return iterator(&m_head); }
    };

    SubList m_free;
    SubList m_used;
    int m_max;
    int m_pad[7];
    Node *m_pool;
    int m_pad2[15];

    GamPoolList(int theMax) : m_max(0)
    {
        Node *pool = new Node[theMax];
        m_max = theMax;
        m_pool = pool;
        GamPoolList *self = this;
        for (int i = 0; i < self->m_max; i++) {
            pool[i].m_prev = &pool[i - 1];
            pool[i].m_next = &pool[i + 1];
        }
        self->m_used.clear();
        self->m_free.m_head.m_next = pool;
        self->m_free.m_count = self->m_max;
        pool[0].m_prev = &self->m_free.m_head;
        Node *last = &self->m_free.m_head.m_next[self->m_free.m_count - 1];
        self->m_free.m_head.m_prev = last;
        last->m_next = &self->m_free.m_head;
    }

    ~GamPoolList()
    {
        delete[] m_pool;
    }

    iterator begin() { return m_used.begin(); }
    iterator end() { return m_used.end(); }
};

static inline void addVec(DogVector *a, DogVector *b)
{
    a->m_x += b->m_x;
    a->m_w = 1.0f;
    a->m_y += b->m_y;
    a->m_z += b->m_z;
}

extern "C" int pcListItemsAhead(MagLifePC *self, MagPCItemData *theData, int theMax, float theRange)
{
    if (!(theRange >= 5.0f)) ror_assert(D_002EA208, 0xCC, "theRange >= 5.0f");
    if (!theData) ror_assert(D_002EA208, 0xCD, "theData");
    if (!(theMax >= 10)) ror_assert(D_002EA208, 0xCE, "theMax >= 10");

    GamPoolList<ObjStat *> list(0x20);
    int count = 0;

    DogActor *actor = self->m_actor;
    DogVector pos = actor->m_pos;
    float rot = actor->getCurRotY();
    DogVector ofs(0.0f, 0.0f, theRange - 5.0f, 1.0f);
    DogVector *op = &ofs;
    vecTurnY(&op->m_x, rot);
    addVec(&pos, op);

#ifdef ROR_ENHANCE
    theRange += g_enhance.touch;
#endif
    gamListFchrNear(&g_gamMan, (GamVec3 *)&pos, (GamList<ObjStat *> *)&list, 5, 0x100000, 0x04008001, theRange);

    GamPoolList<ObjStat *>::iterator last = list.end();
    GamPoolList<ObjStat *>::iterator it = list.begin();
    for (; it != last; it++) {
        fchrGetPos(*it, &theData[count].m_pos.m_x);
        float dy = theData[count].m_pos.m_y - pos.m_y;
        if (dy < -200.0f || dy > 30.0f) {
            continue;
        }
        ObjStat *&obj = *it;
        unsigned short uid = obj->getUID();
        if (uid == 0xFFFF) {
            continue;
        }
        theData[count].m_unk14[0] = uid;
        theData[count].m_obj_id = obj->getOID();
        theData[count].m_chr_id = obj->getChrID();
        count++;
        if (count >= theMax) {
            break;
        }
    }
#ifdef ROR_ENHANCE
    // with more in reach, the nearest comes first
    for (int i = 1; g_enhance.touch != 0.0f && i < count; i++) {
        const float dx0 = theData[0].m_pos.m_x - pos.m_x, dz0 = theData[0].m_pos.m_z - pos.m_z;
        const float dx = theData[i].m_pos.m_x - pos.m_x, dz = theData[i].m_pos.m_z - pos.m_z;
        if (dx * dx + dz * dz < dx0 * dx0 + dz0 * dz0) {
            const MagPCItemData first = theData[0];
            theData[0] = theData[i];
            theData[i] = first;
        }
    }
#endif
    return count;
}

extern "C" void pcHitObject(MagLifePC *self, int theA, int theB, int theC)
{
    int type = 7;
    DogVector pos;
    DogActor *actor = self->m_actor;
    pos.m_x = actor->m_pos.m_x;
    pos.m_y = actor->m_pos.m_y;
    pos.m_z = actor->m_pos.m_z;
    if (theC == 0) {
        int weapon = pcGetWeaponUid(self);
        if (weapon < 0 || weapon == 0xA00) {
            theB = 0;
        }
        type = pcGetAttackType(self, weapon);
    }
    int b = damageCalcByPlayer(theA, type);
    damageHit(0xB, D_007A3350 ? D_007A3350->m_oid : 0, b, &pos, type, theA, theB);
}

extern "C" void pcKickObject(MagLifePC *self, int theA)
{
    DogVector pos;
    DogActor *actor = self->m_actor;
    pos.m_x = actor->m_pos.m_x;
    pos.m_y = actor->m_pos.m_y;
    pos.m_z = actor->m_pos.m_z;
    int b = damageCalcByPlayer(theA, 2);
    damageHit(0xB, D_007A3350 ? D_007A3350->m_oid : 0, b, &pos, 2, theA, 0);
}

extern "C" int pcGetAttackType(MagLifePC *self, int theId)
{
    if (theId <= 0) {
        return 2;
    }
    int attack_type = 0;
    unqGetValue((GamUnqMan *)(gamSub22220()), theId & 0xFFFF, 0x27, &attack_type);
    if (!(attack_type >= 0 && attack_type < 0x10000)) ror_assert(D_002EA208, 0x14E, "attack_type >= 0 && attack_type < 0x10000");
    return attack_type;
}

extern "C" int pcGetWeaponKind(MagLifePC *self, int theA)
{
    int no = self->m_forced_weapon;
    if (no >= 0) {
        return no;
    }
    int r;
    switch (pcGetAttackType(self, theA)) {
    case 5:
        r = 3;
        break;
    case 4:
        r = 2;
        break;
    case 6:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

extern "C" int pcCountItems()
{
    return gamCountItems(&g_gamMan);
}


extern "C" int func_0011CBEC()
{
    return 1;
}


extern "C" int pcCanTakeItem(MagLifePC *self, int theA)
{
    return gamCanTakeItem(&g_gamMan, theA, 0);
}


extern "C" void gamAfterEvent(GamMan *theGamMan);
// The pointer at +0xDC1C of the object at g_scrMan, reached the way an
// inline method would (see gamSub22220).
static inline GamSysWork *sysWork() { ScrMan *p = &g_scrMan; return (GamSysWork *)p->m_varBufA; }
static inline void setSysWork(int theVar, int theVal) { *(sysWork()->m_var + theVar) = theVal; }

extern "C" int pcTakeItem(MagLifePC *self, int theA)
{
    if (pcCanTakeItem(self, theA) == 0) {
        return -1;
    }
    GamMan *g = &g_gamMan;
    int v = 0;
    gamGetValue(g, theA, 2, &v);
    gamAddItem(g, (unsigned short)v, 0);
    setSysWork(offsetof(GamSysWork, m_evtKind) / sizeof(int), 0x13);
    setSysWork(offsetof(GamSysWork, m_evtArg) / sizeof(int), v);
    setSysWork(offsetof(GamSysWork, m_evtOid) / sizeof(int), theA);
    gamAfterEvent(g);
    gamRemoveObject(g, theA);
    return 0;
}

extern "C" int pcFindHitAt(MagLifePC *self, const u_long128 *thePos, int *theOut)
{
    GamStatOut out;
    DogVector pos(*(const DogVector *)thePos);
    int r = gamFindPcHit(&g_gamMan, (const u_long128 *)&pos, &out);
    if (theOut) {
        *theOut = out.m_oid;
    }
    return r;
}


void vecNormalize(float *v);
float vecDot(float *a, float *b);
float vecLength(float *v);

extern "C" void pcSlideAlongObject(MagLifePC *self, DogVector *theOut, DogVector *theIn, int theA)
{
    DogVector pos = self->m_actor->m_pos;
    DogVector dir;
    DogVector *dp = &dir;
    utlGetPos(dp, theA);
    dp->m_x -= pos.m_x;
    dp->m_y = 0.0f;
    dp->m_z -= pos.m_z;
    dp->m_w = 1.0f;
    vecNormalize(&dp->m_x);
    float d = vecDot(&dp->m_x, &theIn->m_x);
    dp->m_x *= d;
    dp->m_y *= d;
    dp->m_z *= d;
    dp->m_w = 1.0f;
    *theOut = *theIn;
    theOut->m_x -= dp->m_x;
    theOut->m_y -= dp->m_y;
    theOut->m_z -= dp->m_z;
    theOut->m_w = 1.0f;
    if (vecLength(&theOut->m_x) < 1.0f) {
        vecNormalize(&theOut->m_x);
    }
}

extern "C" int pcGetWeaponChrNo(MagLifePC *self)
{
    return *(short *)&D_007A32CC;
}


INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA280);

extern const char D_002EA280[];
extern const char D_002EA298[];
extern const char D_002EA2A8[];
extern const char D_002EA2B8[];
extern const char D_002EA2C0[];
extern const char D_002EA2D0[];

static inline int getNodeIndexByName_ce5c(DogActor *self, const char *p)
{
    if (!self->m_i3r_root) ror_assert(D_002EA298, 0x131, D_002EA2A8);
    if (!p) ror_assert(D_002EA298, 0x131, D_002EA2B8);
    return i3rRootGetNodeIndexByName(self->m_i3r_root, p);
}

extern "C" float pcGetTargetPos(MagLifePC *self, DogVector *theOut, int theId, int theFlag)
{
    int id = (short)gamGetChrID(&g_gamMan, theId);
    if (id < 0 || id >= 0x80) {
        return 0.0f;
    }
    if (!self->m_scene) ror_assert(D_002EA208, 0x23A, D_002EA280);
    DogActor *actor = &self->m_scene->m_actor[id];
    int n = getNodeIndexByName_ce5c(actor, "p_fuckme");
    if (n < 0) {
        n = getNodeIndexByName_ce5c(actor, D_002EA2C0);
        if (!(n >= 0)) ror_assert(D_002EA208, 0x24E, D_002EA2D0);
    }
    actor->vfunc18(*theOut, n);
    float r;
    if (theFlag) {
        r = emyManGetBodyRadius(&g_emyManager, theId);
    } else {
        r = emyManGetAimRadius(&g_emyManager, theId);
    }
    return r;
}

extern "C" float pcGetAimWeight(MagLifePC *self, int theId)
{
    return emyManGetAimWeight(&g_emyManager, theId);
}


extern "C" int pcHasBullets(MagLifePC *)
{
    return gamFindBullets(&g_gamMan, 0) != 0;
}


INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA298);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2D0);

extern "C" void pcStartReload(MagLifePC *self)
{
    gamReload(&g_gamMan, -1);
    if (self->m_shellNum > 0) {
        EffKind27Param param;
        param.m_kind = 0x27;
        param.m_unk04 = param.m_delay = 0;
        DogActor *actor = self->m_actor;
        param.m_pos[0] = actor->m_pos.m_x;
        param.m_pos[1] = actor->m_pos.m_y;
        param.m_pos[2] = actor->m_pos.m_z;
        param.m_rot[0] = actor->m_rot.m_x;
        param.m_rot[1] = actor->m_rot.m_y;
        param.m_rot[2] = actor->m_rot.m_z;
        param.m_num = self->m_shellNum;
        effSpawn((EffMan *)self->m_scene->m_eff_man, (Eff0Arg *)&param);
    }
    self->m_shellNum = 0;
    int id = pcGetWeaponChrNo(self);
    if (id >= 0) {
        DogActor *actor = &self->m_scene->m_actor[id];
        actor->changeMotion(actor->getMotionIDByName("reload"), 0, 0.016666694f, -1, -1);
    }
}

extern "C" int pcGetBullets(MagLifePC *self)
{
    return gamGetBullets(&g_gamMan);
}


extern "C" void pcUseBullet(MagLifePC *self)
{
    gamUseBullet(&g_gamMan);
    self->m_shellNum++;
}


extern "C" int func_0011D1B0(MagLifePC *self, int theId)
{
    return func_0016373C(&g_emyManager, theId);
}


extern "C" int pcGetAttackSound(MagLifePC *self, int theHeight, int theCombo, int theHit)
{
    if (!(theHeight >= 0 && theHeight <= 4)) {
        ror_assert(D_002EA208, 0x2BA, "theHeight >= ATK_HEIGHT_NORMAL && theHeight <= ATK_HEIGHT_STOMP");
    }
    if (!(theCombo >= 0 && theCombo < 3)) {
        ror_assert(D_002EA208, 0x2BB, "theCombo >= 0 && theCombo < 3");
    }

    if (theHit) {
        if (theHeight == 4) {
            return 0x44;
        }
        int weapon = pcGetWeaponUid(self);
        if (weapon == 0 || weapon == 0xA00) {
            return (theHeight == 2) ? 0x44 : 0x42;
        }
        if (weapon == 0xA3E || weapon == 0xA43) {
            return 0x83;
        }
        int i;
        for (i = 0; s_weaponHitGroups[i][0] >= 0; i++) {
            if (s_weaponHitGroups[i][0] == weapon) {
                break;
            }
        }
        int group = s_weaponHitGroups[i][1];
        if (group >= 0) {
            return s_weaponHitSeRows[group][3];
        }
        return s_weaponHitSeRows[0][3];
    } else {
        if (theHeight == 4) {
            return 0x1C;
        }
        int weapon = pcGetWeaponUid(self);
        if (weapon == 0 || weapon == 0xA00) {
            return (theHeight == 2) ? 0x43 : 0x41;
        }
        if (weapon == 0xA3E || weapon == 0xA43) {
            return (pcGetBullets(self) > 0) ? 0x7F : 0x80;
        }
        int i;
        for (i = 0; s_weaponHitGroups[i][0] >= 0; i++) {
            if (s_weaponHitGroups[i][0] == weapon) {
                break;
            }
        }
        int group = s_weaponHitGroups[i][1];
        if (group >= 0) {
            return s_weaponHitSeRows[group][theCombo];
        }
        return s_weaponHitSeRows[0][theCombo];
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", s_weaponHitSeRows);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", s_weaponHitGroups);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA3F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA3F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA408);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA410);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA418);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA420);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA428);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA430);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA438);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA440);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", s_pcAttackHeightEmyDists);

extern "C" int pcPickAttackHeight(MagLifePC *self, int theId, float theDist)
{
    int kind = emyManGetKind(&g_emyManager, theId);
    if (kind < 0) {
        return -1;
    }
    EmyDistTable table = s_pcAttackHeightEmyDists;
    int idx;
    if (kind == 6) {
        idx = 8;
        int id = (short)gamGetChrID(&g_gamMan, theId);
        if (id >= 0) {
            if (!self->m_scene) ror_assert(D_002EA208, 0x3A9, D_002EA280);
            DogActor *actor = &self->m_scene->m_actor[id];
            int node = getNodeIndexByName_ce5c(actor, "Bip01 Neck");
            DogVector pos;
            actor->vfunc18(pos, node < 0 ? 0 : node);
            if (pos.m_y >= -140.0f) {
                idx = 9;
            }
        }
    } else {
        for (idx = 0; idx < 8; idx++) {
            if (table.m_entries[idx].m_id == kind) {
                break;
            }
        }
        if (idx >= 8) {
            idx = 0;
        }
    }
    int ret = -1;
    if (theDist < table.m_entries[idx].m_range[0] && theDist >= table.m_entries[idx].m_range[1]) {
        ret = 1;
    } else if (theDist < table.m_entries[idx].m_range[2] && theDist >= table.m_entries[idx].m_range[3]) {
        ret = 0;
    } else if (theDist < table.m_entries[idx].m_range[4] && theDist >= table.m_entries[idx].m_range[5]) {
        ret = 3;
    } else if (theDist < table.m_entries[idx].m_range[6] && theDist >= table.m_entries[idx].m_range[7]) {
        ret = 2;
    }
    return ret;
}
