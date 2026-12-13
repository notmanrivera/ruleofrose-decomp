#include "ror.h"
#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magscene.h"
#include "unk/0020ED9C.h"
extern const unsigned short D_002EA340[][4];
extern const int D_002EA378[][2];
extern "C" int func_00163BE4(void *theEmy);
struct EmyDistEntry {
    const char *m_name;
    int m_id;
    float m_range[8];
};
struct EmyDistTable {
    EmyDistEntry m_entries[10];
};
extern const EmyDistTable D_002EA450;
extern "C" int func_0011C520(MagLifePC *self);
extern "C" void func_001C870C(GamMan *theGamMan, int theA);
extern "C" void func_00176CC8(void *theObj, void *theParam);
struct EffKind27Param { int m_kind; int m_unk04; int m_unk08; int m_unk0C; float m_pos[3]; float m_rot[3]; int m_num; int m_pad[21]; };
extern "C" int func_001FB5D4(int theA, int theB);
extern "C" void func_001FAC60(int theKind, int theOwner, int theB, DogVector *thePos, int theC, int theD, int theE);
extern ACHRstat *D_007A3350;
extern const char D_002EA208[];
extern "C" void func_001DC48C(void *theObj, int theId, int theA, int *theOut);
// The object at +0x22220 of the game manager. Through a pointer, as an inline
// method of GamMan would reach it: the game adds the offset at run time,
// where `D_007812C0.m_unq` folds into the symbol's address.
static inline void *gamSub22220() { GamMan *g = &D_007812C0; return g->m_unq; }
extern "C" int func_0011CAF8(MagLifePC *self, int theA);
extern char D_007B2140;
extern unsigned short D_007A34CC;
extern short D_007A32CC;
extern "C" void func_001CB4F0(GamMan *, int, int *);
extern "C" void func_001CB460(GamMan *, int, int *);
extern "C" void func_001C89E4(GamMan *);
extern "C" int func_001C8CA4(GamMan *, int, int);
extern "C" int func_001C898C(GamMan *);
extern "C" void func_001C899C(GamMan *);
extern "C" int func_001C8604(GamMan *, int);
extern "C" void func_001639B4(void *);
extern "C" void func_0016373C(void *);
extern "C" int func_001D56F4(GamMan *, u_long128 *, int *);

extern "C" int func_0011C464(MagLifePC *self)
{
    int v = 0;
    func_001CB460(&D_007812C0, 0x1B, &v);
    return v;
}

extern "C" void func_0011C494(MagLifePC *self, int theValue)
{
    int v = theValue;
    func_001CB4F0(&D_007812C0, 0x1B, &v);
}


extern "C" int func_0011C4C0(MagLifePC *self)
{
    int v = 0;
    func_001CB460(&D_007812C0, 0x1C, &v);
    return v;
}


extern "C" int func_0011C4F0(MagLifePC *self)
{
    int v = 0;
    func_001CB460(&D_007812C0, 0, &v);
    return v;
}


extern "C" int func_0011C520(MagLifePC *self)
{
    return D_007A34CC;
}


extern "C" void func_001DA228(ACHRstat *theObj, int theKind, int *theOut);
extern "C" void func_001D890C(ACHRstat *theObj, void *thePos);
static inline GamList<ACHRstat *> *achrList(GamMan *g = &D_007812C0)
{
    return g->getAchrListPtr();
}

extern "C" int func_0011C52C(MagLifePC *self, char *thePos, int theMax)
{
    int count = 0;
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    GamList<ACHRstat *> *list = achrList();
    int secta = func_0011C4F0(self);
    last = list->end();
    it = list->begin();
    for (; it != last; it.m_node = it.m_node->m_next) {
        ACHRstat *obj = *it;
        if (obj->m_flg & 0x10000) {
            continue;
        }
        int obj_secta;
        func_001DA228(obj, 0, &obj_secta);
        if (secta == obj_secta) {
            func_001D890C(*it, thePos + count * 0x10);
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
extern "C" void func_001D35AC(GamMan *theGamMan, DogVector *thePos, void *theList, int theKind, int theMask1, int theMask2, float theRange);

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

extern "C" int func_0011C64C(MagLifePC *self, MagPCItemData *theData, int theMax, float theRange)
{
    if (!(theRange >= 5.0f)) ror_assert(D_002EA208, 0xCC, "theRange >= 5.0f");
    if (!theData) ror_assert(D_002EA208, 0xCD, "theData");
    if (!(theMax >= 10)) ror_assert(D_002EA208, 0xCE, "theMax >= 10");

    GamPoolList<ObjStat *> list(0x20);
    int count = 0;

    DogActor *actor = self->m_actor;
    DogVector pos = actor->m_unk40;
    float rot = actor->func_0010A650();
    DogVector ofs(0.0f, 0.0f, theRange - 5.0f, 1.0f);
    DogVector *op = &ofs;
    vecTurnY(&op->m_x, rot);
    addVec(&pos, op);

    func_001D35AC(&D_007812C0, &pos, &list, 5, 0x100000, 0x04008001, theRange);

    GamPoolList<ObjStat *>::iterator last = list.end();
    GamPoolList<ObjStat *>::iterator it = list.begin();
    for (; it != last; it++) {
        func_001DB71C(*it, &theData[count].m_unk00.m_x);
        float dy = theData[count].m_unk00.m_y - pos.m_y;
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
    return count;
}

extern "C" void func_0011C974(MagLifePC *self, int theA, int theB, int theC)
{
    int type = 7;
    DogVector pos;
    DogActor *actor = self->m_actor;
    pos.m_x = actor->m_unk40.m_x;
    pos.m_y = actor->m_unk40.m_y;
    pos.m_z = actor->m_unk40.m_z;
    if (theC == 0) {
        int weapon = func_0011C520(self);
        if (weapon < 0 || weapon == 0xA00) {
            theB = 0;
        }
        type = func_0011CAF8(self, weapon);
    }
    int b = func_001FB5D4(theA, type);
    func_001FAC60(0xB, D_007A3350 ? D_007A3350->m_oid : 0, b, &pos, type, theA, theB);
}

extern "C" void func_0011CA60(MagLifePC *self, int theA)
{
    DogVector pos;
    DogActor *actor = self->m_actor;
    pos.m_x = actor->m_unk40.m_x;
    pos.m_y = actor->m_unk40.m_y;
    pos.m_z = actor->m_unk40.m_z;
    int b = func_001FB5D4(theA, 2);
    func_001FAC60(0xB, D_007A3350 ? D_007A3350->m_oid : 0, b, &pos, 2, theA, 0);
}

extern "C" int func_0011CAF8(MagLifePC *self, int theId)
{
    if (theId <= 0) {
        return 2;
    }
    int attack_type = 0;
    func_001DC48C(gamSub22220(), theId & 0xFFFF, 0x27, &attack_type);
    if (!(attack_type >= 0 && attack_type < 0x10000)) ror_assert(D_002EA208, 0x14E, "attack_type >= 0 && attack_type < 0x10000");
    return attack_type;
}

extern "C" int func_0011CB70(MagLifePC *self, int theA)
{
    int no = self->m_unk1AC;
    if (no >= 0) {
        return no;
    }
    int r;
    switch (func_0011CAF8(self, theA)) {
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

extern "C" void func_0011CBD0()
{
    return func_001C89E4(&D_007812C0);
}


extern "C" int func_0011CBEC()
{
    return 1;
}


extern "C" int func_0011CBF4(MagLifePC *self, int theA)
{
    return func_001C8CA4(&D_007812C0, theA, 0);
}


extern "C" void func_001D1C80(GamMan *theGamMan, int theA, int theB, int *theOut);
extern "C" void func_001C7E40(GamMan *theGamMan, int theA, int theB);
extern "C" void func_001D4540(GamMan *theGamMan);
extern "C" void func_001CCC30(GamMan *theGamMan, int theA);
extern ScrMan D_007A4440;
// The pointer at +0xDC1C of the object at D_007A4440, reached the way an
// inline method would (see gamSub22220).
static inline int *sysWork() { ScrMan *p = &D_007A4440; return (int *)p->m_varBufA; }
static inline void setSysWork(int theIdx, int theVal) { sysWork()[theIdx] = theVal; }

extern "C" int func_0011CC14(MagLifePC *self, int theA)
{
    if (func_0011CBF4(self, theA) == 0) {
        return -1;
    }
    GamMan *g = &D_007812C0;
    int v = 0;
    func_001D1C80(g, theA, 2, &v);
    func_001C7E40(g, (unsigned short)v, 0);
    setSysWork(0xA0 / 4, 0x13);
    setSysWork(0xA4 / 4, v);
    setSysWork(0xA8 / 4, theA);
    func_001D4540(g);
    func_001CCC30(g, theA);
    return 0;
}

extern "C" int func_0011CCD4(MagLifePC *self, const u_long128 *thePos, int *theOut)
{
    int out[8];
    DogVector pos(*(const DogVector *)thePos);
    int r = func_001D56F4(&D_007812C0, (u_long128 *)&pos, out);
    if (theOut) {
        *theOut = out[4];
    }
    return r;
}


extern "C" void func_00102AB8(DogVector *theOut, int theA);
void vecNormalize(float *v);
float vecDot(float *a, float *b);
float vecLength(float *v);

extern "C" void func_0011CD20(MagLifePC *self, DogVector *theOut, DogVector *theIn, int theA)
{
    DogVector pos = self->m_actor->m_unk40;
    DogVector dir;
    DogVector *dp = &dir;
    func_00102AB8(dp, theA);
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

extern "C" int func_0011CE50(MagLifePC *self)
{
    return D_007A32CC;
}


INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA280);

extern "C" int func_001CBE38(GamMan *theGamMan, int theId);
extern "C" float func_001638FC(void *theEmy, int theId);
extern "C" float func_00163958(void *theEmy, int theId);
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
    return func_0022B3D8(self->m_i3r_root, p);
}

extern "C" float func_0011CE5C(MagLifePC *self, DogVector *theOut, int theId, int theFlag)
{
    int id = (short)func_001CBE38(&D_007812C0, theId);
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
        r = func_001638FC(&D_007B2140, theId);
    } else {
        r = func_00163958(&D_007B2140, theId);
    }
    return r;
}

extern "C" void func_0011D028()
{
    return func_001639B4(&D_007B2140);
}


extern "C" int func_0011D044()
{
    return func_001C8604(&D_007812C0, 0) != 0;
}


INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA298);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA2D0);

extern "C" void func_0011D06C(MagLifePC *self)
{
    func_001C870C(&D_007812C0, -1);
    if (self->m_unk118 > 0) {
        EffKind27Param param;
        param.m_kind = 0x27;
        param.m_unk04 = param.m_unk08 = 0;
        DogActor *actor = self->m_actor;
        param.m_pos[0] = actor->m_unk40.m_x;
        param.m_pos[1] = actor->m_unk40.m_y;
        param.m_pos[2] = actor->m_unk40.m_z;
        param.m_rot[0] = actor->m_unk50.m_x;
        param.m_rot[1] = actor->m_unk50.m_y;
        param.m_rot[2] = actor->m_unk50.m_z;
        param.m_num = self->m_unk118;
        func_00176CC8(self->m_scene->m_unk837E0, &param);
    }
    self->m_unk118 = 0;
    int id = func_0011CE50(self);
    if (id >= 0) {
        DogActor *actor = &self->m_scene->m_actor[id];
        actor->func_0010B1B0(actor->func_0010AA5C("reload"), 0, 0.016666694f, -1, -1);
    }
}

extern "C" int func_0011D15C(MagLifePC *self)
{
    return func_001C898C(&D_007812C0);
}


extern "C" void func_0011D178(MagLifePC *self)
{
    func_001C899C(&D_007812C0);
    self->m_unk118++;
}


extern "C" void func_0011D1B0()
{
    return func_0016373C(&D_007B2140);
}


extern "C" int func_0011D1CC(MagLifePC *self, int theHeight, int theCombo, int theHit)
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
        int weapon = func_0011C520(self);
        if (weapon == 0 || weapon == 0xA00) {
            return (theHeight == 2) ? 0x44 : 0x42;
        }
        if (weapon == 0xA3E || weapon == 0xA43) {
            return 0x83;
        }
        int i;
        for (i = 0; D_002EA378[i][0] >= 0; i++) {
            if (D_002EA378[i][0] == weapon) {
                break;
            }
        }
        int group = D_002EA378[i][1];
        if (group >= 0) {
            return D_002EA340[group][3];
        }
        return D_002EA340[0][3];
    } else {
        if (theHeight == 4) {
            return 0x1C;
        }
        int weapon = func_0011C520(self);
        if (weapon == 0 || weapon == 0xA00) {
            return (theHeight == 2) ? 0x43 : 0x41;
        }
        if (weapon == 0xA3E || weapon == 0xA43) {
            return (func_0011D15C(self) > 0) ? 0x7F : 0x80;
        }
        int i;
        for (i = 0; D_002EA378[i][0] >= 0; i++) {
            if (D_002EA378[i][0] == weapon) {
                break;
            }
        }
        int group = D_002EA378[i][1];
        if (group >= 0) {
            return D_002EA340[group][theCombo];
        }
        return D_002EA340[0][theCombo];
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA340);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA378);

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

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc2", D_002EA450);

extern "C" int func_0011D3D0(MagLifePC *self, int theId, float theDist)
{
    int kind = func_00163BE4(&D_007B2140);
    if (kind < 0) {
        return -1;
    }
    EmyDistTable table = D_002EA450;
    int idx;
    if (kind == 6) {
        idx = 8;
        int id = (short)func_001CBE38(&D_007812C0, theId);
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
