#include "ror.h"
#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "game/gamflags.h"
#include "game/gamsnd.h"
#include "game/gamscriptblock.h"
#include "game/gamdoor.h"
#include "spr/sprtexture.h"
#include "unk/Eff0.h"
#include "unk/TskMsgMan.h"
#include "unk/0020ED9C.h"
#include "mag/magscene_actor.h"
#include "dog/dogcamera.h"
#include "dog/dogactor.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "utl/filereader.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "sdk/stddef.h"
#include "sdk/stdio.h"
#include "mag/magsystem.h"
struct SndMan;
class EmyManager;
extern "C" void func_00135B78(MagScene *);
extern "C" void func_001E1FA4(GamSndMan *);
extern "C" void func_001DDC80(GamTrgMan *);
extern "C" void func_001DDAA8(GamTrgMan *);
extern "C" void func_001CF6BC(GamMan *, int, int *);
extern "C" void func_001C6A40(GamMan *, unsigned int flags);
extern "C" void func_001C65E8(GamMan *, int) ASM_NOTHROW;
extern "C" int func_001C58B8(GamMan *, int);
extern "C" void func_001CD404(GamMan *);
extern "C" void func_001CBB80(GamMan *, int);
extern "C" void func_001C4FA4(GamMan *);
extern "C" int func_001CBAFC(GamMan *, int);
extern "C" void func_001CB24C(GamMan *, int);
extern "C" int func_001CB384(GamMan *, int);
extern "C" void func_001D8A8C(ObjStat *, float *);
extern "C" void func_001DB898(ObjStat *, float *);
extern "C" void func_001D95C4(ObjStat *, int);
extern "C" int func_0018741C(MsgWin *);
extern "C" int func_00187464(MsgWin *);
extern "C" int func_001874AC(MsgWin *);
extern "C" int func_001875C0(MsgWin *, int);
extern "C" void sceVu0AddVector(float *, float *, const float *);
extern "C" int func_001D9F84(ACHRstat *);
extern "C" int func_001DA05C(ACHRstat *);
extern "C" void func_001D8FEC(ObjStat *, int);
struct GamSysWork4440 {
    int m_unk00[0x144 / 4];
    int m_unk144;
    int m_unk148;
};
extern "C" void func_001C541C(GamMan *, int);
extern "C" int func_001D9830(ObjStat *, const ObjStatSave *);
extern "C" int func_001C9920(GamMan *, int, int, void *, void *);
extern "C" int func_001C9C1C(GamMan *, unsigned int, int);
extern "C" void setPlayer__9MagSystemii(void *, int, int);
extern "C" int func_001D544C(GamMan *, unsigned int, void *, int);
extern "C" void func_001C6A04(GamMan *);
extern "C" void func_001C687C(GamMan *, unsigned int);
extern "C" int func_00144334(int);
extern "C" int func_0011825C__9MagSystemii(void *, int, int);
extern "C" void func_0014457C(int);
extern "C" int func_00135E20(void *, const float *, const float *);
extern "C" int func_001D932C(void *, int, void *);
extern "C" void func_001D5BC8(GamMan *, int, unsigned int);
extern "C" void func_00218470(const char *, ...);
extern "C" void func_001CA38C(GamMan *, unsigned short, char *, int);
extern BedMemory D_006E9800;
extern const char D_002FB3C8[];
extern const char D_002FB418[];
extern const char D_002FB438[];
extern "C" void func_001E4458(GamSndMan *, char *, void *, int);
void heapFree(void *);
extern "C" void func_001C8598(GamMan *, unsigned short, int);
extern "C" void func_001CB4F0(GamMan *, int, void *);
extern "C" void func_001C845C(GamMan *);
extern "C" unsigned int func_001F6578(unsigned short, float *, float *);
extern "C" int func_001CBE38(int, unsigned int);
extern "C" int func_001C8508(GamMan *, unsigned short);
extern "C" void func_001C772C(GamMan *, unsigned short, int);
struct GamColliQuad {
    float m_pt[4][2];
    float m_y;
    float m_h;
};
extern "C" void func_001C3D38(GamMan *);
extern "C" void func_001E15D0(void *, void *);
extern "C" void func_001D0EFC(GamMan *, ACHRstat *, int, float);
extern "C" float func_001D4A3C(GamMan *, unsigned int, int);
inline void *operator new(unsigned int, void *p) throw() { return p; }
extern "C" void func_001DB520(void *, int, void *);
extern "C" int func_001D83D0(GamMan *, int, int, int);
extern "C" void func_001DCD38(void *, int, int);
extern "C" int func_001C8C50(GamMan *);
extern "C" int func_001C7E40(GamMan *, int, int);
extern "C" void func_0020EFAC(void *, int, void *);
extern "C" void func_001DBCF0(void *, void *);
extern "C" ObjStat *func_001D2C0C(GamMan *, int);
extern "C" void func_001DB774(ObjStat *, float *);
extern "C" int func_001D9044(int, int, int);
extern "C" int loadModel__9MagSystemii(void *, int, int);
extern "C" int func_0010A834__8DogActor(void *);
extern "C" void func_001F5E48(int, int, int, int, float, float);
extern "C" void func_001CAA14(GamMan *, unsigned short, unsigned int, int);
struct GamList_C387C {
    struct Node { Node *m_prev; Node *m_next; ObjStat *m_data; };
    struct Chain {
        Node m_head; int m_num;
        void splice(Chain &theOther) {
            if (theOther.m_num != 0) {
                m_head.m_prev->m_next = theOther.m_head.m_next;
                Node *last = m_head.m_prev;
                last->m_next->m_prev = last;
                Node *tail = theOther.m_head.m_prev;
                m_head.m_prev = tail;
                tail->m_next = &m_head;
                m_num += theOther.m_num;
                theOther.m_num = 0;
                theOther.m_head.m_prev = &theOther.m_head;
                theOther.m_head.m_next = &theOther.m_head;
            }
        }
    };
    Chain m_free; Chain m_used; int m_max;
    int size() const { return m_used.m_num; }
    void clear() { m_free.splice(m_used); } };
struct ActorStub_CA72C {
    char pad00[0x60];
    float m_x;
    float m_y;
    float m_z;
    float m_w;
    char pad70[0x20];
    int m_unk90;
    char pad94[0x4D0 - 0x94]; };
struct SceneStub_CA72C {
    char pad00[0x2920];
    ActorStub_CA72C m_actor[128];
    void setScale(int theNo, float x)
    {
        ActorStub_CA72C *p = &m_actor[theNo];
        p->m_z = p->m_y = p->m_x = x;
        p->m_unk90 = 1;
    } };
extern "C" int func_00138BC4__8MagSceneP7I3dDrawiiPCc(void *, void *, const char *, int, const char *);
extern "C" void func_001D1D5C(GamMan *, unsigned int, int, const void *);
extern "C" void func_0020F0C8(ScrMan *, int);
extern "C" void func_0020F1FC(void *);
extern "C" void func_001DD7BC(void *, int);
extern "C" void func_001DDDBC(void *, int);
extern "C" void func_001CBD0C(GamMan *, int);
extern "C" void func_001CD7C8(GamMan *);
struct Tbl4_C58C0 {
    int a, b, c, d; };
extern const Tbl4_C58C0 D_002FB920;
extern int D_007B45C0;
extern "C" int func_001CBDB8(int, int);
extern "C" void func_001DA130(ACHRstat *, int, int);
extern "C" void func_001E747C(void *, void *, int);
extern "C" void func_001E7414(void *, int, int);
extern "C" void func_0013166C(void *, int, int);
class EntityStub_C5A5C {
public:
    char pad00[0x94];
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void setHide(bool theHide); };
class ActorStub_C5A5C : public EntityStub_C5A5C {
public:
    char pad98[0x4D0 - 0x98]; };
struct SceneStub_C5A5C {
    char pad00[0x2920];
    ActorStub_C5A5C m_actor[128];
    void setActorHide(int theNo, bool theHide) { m_actor[theNo].setHide(theHide); } };
extern "C" void func_001DA228(ACHRstat *, int, void *);
static inline int &flg3F4_C5A5C(ACHRstat *p) { return p->m_unk3EC[2]; }
static inline bool chk3F4_C5A5C(ACHRstat *p, unsigned int f) { return (flg3F4_C5A5C(p) & f) != 0; }
extern char D_002FBB78[];
extern char D_002FBB88[];
extern char D_002FBB98[];
extern "C" int func_0022B3D8(void *, const char *);
extern "C" int scePrintf(const char *, ...);
extern "C" void attachActor__9MagSystemiii(void *, int, int, int);
struct ModelStub_D1A5C {
    char pad00[0x11C];
    void *m_i3r_root;
    char pad120[0x4D0 - 0x120];
    int getNodeIndexByName(const char *p)
    {
        if (!m_i3r_root) ror_assert((const char *)D_002FBB78, 0x131, (const char *)D_002FBB88);
        if (!p) ror_assert((const char *)D_002FBB78, 0x131, (const char *)D_002FBB98);
        return func_0022B3D8(m_i3r_root, p);
    } };
struct SceneStub_C7A4C {
    char pad00[0x2920];
    ModelStub_D1A5C m_actor[128];
};
extern "C" void func_001F688C();
extern "C" void func_001D8F04(void *, float *);
extern "C" void func_001E100C(void *, float *);
extern "C" void func_001DEE78(void *, float *, float *);
static inline GamItem *itemAt_8AE8(GamItem *base, int off)
{
    return (GamItem *)((char *)base + off);
}
extern "C" void func_001C5BF4(GamMan *, int) throw();
extern "C" void func_001C7210(GamMan *, unsigned int, unsigned short, int);
struct MapModelHide {
    int hide;
    char pad[0x520 - 4];
};
extern MapModelHide D_00725410[];
struct ActorStub_CA8E8 {
    char pad00[0x60];
    float m_x;
    float m_y;
    float m_z;
    float m_w;
    char pad70[0x20];
    int m_unk90;
    char pad94[0x4D0 - 0x94];
};
struct SceneStub_CA8E8 {
    char pad00[0x2920];
    ActorStub_CA8E8 m_actor[128];
};
struct SystemStub_CA8E8 {
    char pad00[0x12540];
    SceneStub_CA8E8 m_scene;
    void setScale(int theNo, float x, float y, float z)
    {
        ActorStub_CA8E8 *p = &m_scene.m_actor[theNo];
        p->m_z = p->m_y = p->m_x = x;
        p->m_unk90 = 1;
    }
};
extern "C" void func_001D1C80(GamMan *, unsigned int, int, void *);
extern "C" void func_001D88FC(ObjStat *);
extern "C" void func_001E7544(void *, int);
extern "C" int func_001C574C() throw();
extern "C" int func_001C58C0(GamMan *, int);
extern "C" void func_001D3B44(GamMan *);
extern "C" void func_00191E04(void *, int, int);
extern "C" int func_00191E58(S2dMes *, int, int);
extern "C" void func_00191C00(void *, int, int, int, int);
extern "C" void func_001CF95C(GamMan *);
extern "C" void func_001CDBF0(GamMan *);
extern "C" void func_001C143C(GamMan *);
extern "C" void func_001DD414(GamTrgMan *);
extern "C" void func_001E0F1C(GamSndMan *);
extern "C" void func_001CF518(GamMan *, int);
extern "C" void func_001E77B4(void *, int);
struct GamList16 {
    struct Node {
        Node *m_prev;
        Node *m_next;
        int m_data[4];
    };
    struct Chain {
        Node m_head;
        int m_num;
        void splice(Chain &theOther)
        {
            if (theOther.m_num != 0) {
                m_head.m_prev->m_next = theOther.m_head.m_next;
                Node *last = m_head.m_prev;
                last->m_next->m_prev = last;
                Node *tail = theOther.m_head.m_prev;
                m_head.m_prev = tail;
                tail->m_next = &m_head;
                m_num += theOther.m_num;
                theOther.m_num = 0;
                theOther.m_head.m_prev = &theOther.m_head;
                theOther.m_head.m_next = &theOther.m_head;
            }
        }
    };
    Chain m_free;
    Chain m_used;
    int m_max;
    int size() const { return m_used.m_num; }
    void clear() { m_free.splice(m_used); }
};
extern "C" void func_001F184C(TskFrameFunc *, int, void *, int);
extern "C" void func_001D5DA0(GamMan *, int);
extern "C" void func_001D3588(GamMan *);
extern "C" void func_0017756C(void *, int);
extern "C" ObjStat *func_001D2BA8(GamMan *, unsigned int);
struct Item1A6C0 {
    int unk0;
    int unk4;
    unsigned short unk8;
    unsigned short unkA;
    int unkC;
    Item1A6C0(void *sub, unsigned short id);
};
extern "C" void func_001C7A4C(GamMan *, unsigned short);
extern "C" void func_001C9784(GamMan *, unsigned short);
extern "C" int func_001DBFA0(void *, unsigned short);
inline Item1A6C0::Item1A6C0(void *sub, unsigned short id)
{
    unk0 = func_001DBFA0(sub, id);
    unk8 = id;
}
extern "C" int func_00191D20(S2dMes *, int, int);
extern "C" void func_00191DC8(void *, int, int);
extern "C" void func_00191ED0(void *, int);
extern "C" int func_00191F98(S2dMes *, int);
extern "C" int func_001C8A28(void *, int, int);
extern "C" int func_001BFFCC(int, int);
extern "C" int func_001C020C(int, int);
extern "C" int func_001C0254(int, int);
extern "C" int func_001BE084(int);
extern "C" void func_001BDC54(int);
extern "C" void func_0018BC18(char *, int);
extern "C" void func_00183B24(char *, int);
extern "C" void func_0017762C(void *);
extern "C" int func_00143D7C(char *, char *, int);
extern "C" int func_001C6FE0(GamMan *, int, int, int);
extern "C" void func_001CC250(GamMan *, int, int, int, int, int);
extern "C" int func_001CFBE4(int, unsigned int, int);
extern "C" int func_0017EA44(void *, int);
extern "C" int func_001DB8E8(char *, int, int);
extern "C" void func_001CF7D0(GamMan *, const GamMsgRect *);
extern "C" void func_001CF854(GamMan *, int, int, int);
extern int D_00298EE0;
extern char D_006E9640[];   // a text buffer: sprintf writes it
struct Entry1F84 {
    int data[12];
};
struct DstEntry1F84 {
    Entry1F84 entry;
    int pad[8];
};
extern "C" int func_001D2AAC(int, unsigned int);
extern "C" int func_001D2ADC(int, unsigned int);
extern "C" int func_001D2B10(int, unsigned int);
extern "C" int func_001D046C(int, unsigned int);
extern "C" int func_001E0D70(void *, unsigned int);
extern "C" void func_001E7910(void *, const void *, int);
extern "C" void func_001D9F10(ACHRstat *, int);
extern "C" void func_001634D4(EmyManager *, int);
extern "C" int func_001C7494(GamMan *);
extern "C" void func_00118880__9MagSystemii(void *, int, int, int *);
extern "C" void func_0013D52C(void *, float);
extern "C" void func_00162B68(void *, int, int, int, int, int, const float *, float);
extern "C" unsigned int func_00162C2C(void *, unsigned short, unsigned short, ACHRstat *, unsigned int, int, const float *, unsigned int, int);
extern "C" int func_001C8604(GamMan *, int *);
extern "C" int func_001D89C4(int, int);
extern "C" int func_001DB7CC(int, int);
extern "C" int func_001D84B0(GamMan *);
extern "C" int func_001D84A8(GamMan *);
extern "C" void func_001331F4(void *, int, int, int, int, int, float);
extern "C" void GamSndMan__vfunc_01(void *, int);
extern "C" void func_001DD3EC(void *, int);
extern "C" float func_0010A650__8DogActor(void *);
extern "C" void func_001E4540(GamSndMan *, char *, int);
extern "C" void *bsearch(const void *, const void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern "C" int func_001C0534(int, unsigned int);
extern "C" int func_001BFFAC(unsigned short *, unsigned short *);
extern "C" ObjStat *func_001D2D00(GamMan *, unsigned int);
extern "C" void func_001CCC30(GamMan *, int);
extern "C" int func_001C0148(int, int);
extern "C" int func_001C0298(int, int);
extern "C" int func_001C02B8(int, int);

struct PcEffParam {
    int m_kind;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    EffVec4A8 m_pos;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
extern "C" int func_00176CC8(void *, void *);
extern "C" void func_001CBA0C(GamMan *, void *, int);
extern "C" void func_001348B0(void *, int);
extern "C" void func_00135594(void *, int);
extern int D_002B8C90;
extern "C" ACHRstat *func_001D2B8C(GamMan *, unsigned int);
extern "C" void func_00191D74(void *, int, int);
extern "C" int func_0013F444(void *, int);
extern "C" int func_001DC48C(void *, int, int, int *);
extern "C" int func_001DD00C(void *, int, int);
extern int D_002B8870;
extern "C" void func_00191BA8(char *, int, int, int);
extern "C" void func_00191C64(char *, int, int, int);
extern "C" void setActorLight__9MagSystemii(void *, int, int);
extern "C" void ror_assert(const char *, int, const char *);
struct MapModel {
    int val;
    char pad[0x520 - 4];
};
extern MapModel D_007257B8[];
extern "C" void func_001CB01C(GamMan *, int);
extern "C" void func_001CDF5C(GamMan *, int, int);
extern "C" void func_0018BD94(char *);
extern DogActor D_006FE6A0[128];
extern "C" void func_00144500(int);
extern char D_006FBD80[];
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern "C" void FlushCache(int);
extern "C" int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern "C" int sceGsExecLoadImage(void *, void *);
extern "C" int sceGsSyncPath(int, unsigned short);
// ee-gcc 2.96 ICEs on a plain prototype of __builtin_new in this file, so the
// allocator entry point keeps its asm alias.
extern "C" int func_001D8DC4(int);
extern "C" void func_001D8EA8(ObjStat *);
extern "C" int func_001D9F40(int);
extern "C" int func_001C94D8(GamMan *, unsigned short, int);
extern "C" void func_001CB970(void *, void *, int, float *);
extern "C" int func_001F4A24(int, int, int, int, int, int, int);
extern "C" int func_001D05F4(int, unsigned int, int);
extern "C" float func_00217F10(float, float);
extern const char D_002FB330[];
extern const char D_002FB350[];
extern int D_002B89E0;
extern int D_006FE04C;
extern int D_00727BD0;
extern "C" void func_00163AB8(EmyManager *, int *, int *);
extern "C" void func_0017F5E8(SndMan *, int);
extern "C" int func_00180B30(SndMan *, int);
extern "C" void func_001C0D70(GamMan *);
extern "C" void func_001C2848(GamMan *, int, int);
extern "C" int func_001C96C8(GamMan *, unsigned int);
extern "C" void func_001CB8E4(int, int, int, int);
extern "C" unsigned short func_001CBEDC(GamMan *, unsigned int);
extern "C" void func_001CED18(GamMan *);
extern "C" void func_001DA740(ACHRstat *, int, void *);
extern int D_002B8A10;
extern int D_002B8BF0;
extern int D_002B8F50;
extern GamTaskMan D_007A3D80;
extern EmyManager D_007B2140;
extern SndMan D_007B2580;
// Translated mechanically from m2c drafts: only what matches byte for byte.

static inline void *gamSub22220() {
    int offset = offsetof(GamMan, m_unq);
    int address = reinterpret_cast<int>(&D_007812C0) + offset;
    return reinterpret_cast<GamUnqMan *>(address);
}

extern "C" int func_001BE414(int);

extern "C" void func_001C0D44(GamMan *self)
{
    func_001C4FA4(self);
    func_001C0D70(self);
}

extern "C" void func_001C0D70(GamMan *self)
{
    self->m_sysFlg2 = 0x8000;
    self->m_vcount = 0;
    self->m_sysFlg = 0;
    self->m_pcCostume2 = self->m_pcCostume = self->m_murderChrNo = self->m_dogChrNo = self->m_pcChrNo = -1;
    self->m_unk21FE0 = 0;
    self->m_pcLastMot = -1;
    self->m_pcEquipItemChrID = -1;
    self->m_pc = 0;
    self->m_dog = 0;

    typedef GamPool<GamStatElem, 0x100> StatPool;
    StatPool *stats = new StatPool;
    stats->init();
    self->m_unk2246C = stats;
    stats->clearUsed();

    BedMemory *memory = &D_006E9800;
    const char *file = D_002FB3C8;
    DOOR_OBJ_HEAD *door = static_cast<DOOR_OBJ_HEAD *>(memory->alloc(0x5020, file, 0x156, 0, 1));
    self->m_doorObjHead = door;
    self->m_doorObj = reinterpret_cast<DOOR_OBJ *>(door + 1);
    self->m_unk18BC0 = static_cast<GamElem18BC0 *>(memory->alloc(0x600, file, 0x159, 0, 1));
    self->m_unk18BC4 = static_cast<GamPair *>(memory->alloc(0xC00, file, 0x15B, 0, 1));
    self->m_unk1F240 = static_cast<int *>(memory->alloc(0x5A4, file, 0x15E, 0, 1));
    self->m_evtPack = reinterpret_cast<int>(memory->alloc(0xA0000, file, 0x15F, 0, 1));
    self->m_unk1A680 = reinterpret_cast<int>(memory->alloc(0x4000, file, 0x161, 0, 1));
    self->m_unk1F248 = static_cast<FCHRstat *>(memory->alloc(0x42000, file, 0x162, 0, 1));
    memset(self->m_unk1F240, 0, 0x5A4);

    register int eight PS2_REG("$16") = 8;
    register int one PS2_REG("$17") = 1;
    register int four PS2_REG("$19") = 4;
    register int five PS2_REG("$20") = 5;
    register int minusOne PS2_REG("$18") = -1;
    self->m_unk21F8C = 0;
    self->m_unk21F90 = one;
    self->m_unk21F94 = one;
    self->m_unk21F98 = four;
    self->m_unk21F9C = five;
    self->m_unk21FA4 = eight;
    self->m_unk21FA8 = eight;
    self->m_unk22214 = minusOne;
    self->m_unk22218 = 0x80;

    func_001C9C1C(self, 0, 5);
    func_001C9C1C(self, 1, self->m_unk21F98);
    func_001C9C1C(self, 2, self->m_unk21FA8);
    func_001C9C1C(self, 3, self->m_unk21FA4);
    func_001C9C1C(self, 6, self->m_unk21F8C);
    func_001DD414(reinterpret_cast<GamTrgMan *>(self->m_trg));
    func_001E0F1C(self->getGamSnd());

    self->m_unk22A84 = minusOne;
    memset(self->m_unk222E4, 0, sizeof(self->m_unk222E4));
    self->m_emyParam = 0;
    DOOR_OBJ_HEAD *doorHead = self->m_doorObjHead;
    int three = 3;
    int seven = 7;
    int two = 2;
    int nine = 9;
    int eleven = 0xB;
    int first = 0x7F;
    int second = 0x6F;
    int third = 0x27F;
    int fourth = 0x2FF;
    int invalidOffset = -0x33333334;
    self->m_unk225F4[5] = eight;
    self->m_unk225F4[6] = four;
    self->m_unk225F4[7] = five;
    self->m_unk225F4[8] = seven;
    self->m_unk225F4[9] = two;
    self->m_unk225F4[10] = nine;
    self->m_unk225F4[11] = eleven;
    self->m_unk225F4[13] = one;
    self->m_unk225F4[4] = three;
    self->m_unk225F4[14] = three;
    self->m_unk225F4[15] = three;
    self->m_unk225F4[16] = three;
    self->m_unk225F4[17] = three;
    self->m_unk225F4[18] = three;
    self->m_unk225F4[19] = three;
    self->m_unk225F4[20] = three;
    self->m_unk225F4[21] = three;
    self->m_unk225F4[22] = three;
    self->m_unk225F4[23] = three;
    self->m_unk225F4[24] = three;
    self->m_unk225F4[25] = three;
    self->m_unk225F4[0] = first;
    self->m_unk225F4[1] = second;
    self->m_unk225F4[2] = third;
    self->m_unk225F4[3] = fourth;
    self->m_unk225F4[12] = 0;
    doorHead->m_unk08 = 0;
    self->m_unk1A684 = invalidOffset;
    func_001C143C(self);
}

extern "C" void func_001C1378(GamMan *arg0)
{
    struct { char pad0[16]; } stack;
    int temp_a0;
    int temp_v0;

    temp_v0 = (int)arg0->m_pc;
    if (temp_v0 != 0) {
        func_001DA228(reinterpret_cast<ACHRstat *>(temp_v0), 0x1C, &stack);
        func_001DA740(arg0->m_pc, 0x1B, &stack);
    }
    temp_a0 = (int)arg0->m_dog;
    if (temp_a0 != 0) {
        func_001DA228(reinterpret_cast<ACHRstat *>(temp_a0), 0x1C, &stack);
        func_001DA740(arg0->m_dog, 0x1B, &stack);
    }
    func_001D84B0(arg0);
    arg0->m_unk21FF0 = 0;
    arg0->m_unk22004 = 0;
    arg0->m_unk22008 = 0;
    (*(int *)&arg0->m_vcount) = 0;
}

// NON_MATCHING: 346/353 differ, 5 relocs differ (size 0x584, game 0x588), 65 edits
#ifdef NON_MATCHING
extern "C" void func_001C143C(GamMan *self)
{
    register int noTask PS2_REG("$2") = -1;
    register unsigned short emptyItem PS2_REG("$5") = 0xA00;
    register int margin PS2_REG("$6") = 10;
    register int extent PS2_REG("$7") = 0x100;
    register int inuMode PS2_REG("$3") = 2;
    register int fullWidth PS2_REG("$4") = 0xFFFF;

    self->m_findTargetItem = emptyItem;
    self->m_itemUseTaskID = noTask;
    self->m_inuMode = inuMode;
    self->m_unk22280.m_y = margin;
    self->m_unk22280.m_w = fullWidth;
    self->m_unk22280.m_unk10 = extent;
    self->m_pcEquipItemOID = 0;
    self->m_pcEquipItem = 0xA00;
    self->m_unk1D200 = 0;
    self->m_inuTask = noTask;
    self->m_sysMsgHND = noTask;
    self->m_msgTaskID = noTask;
    self->m_selectTaskID = noTask;
    self->m_unk222A8 = noTask;
    self->m_seqEvtTaskID = noTask;
    self->m_movieTaskID = noTask;
    self->m_bgLoadTaskID = noTask;
    self->m_camTaskID = noTask;
    self->m_unk21F74 = noTask;
    self->m_callBackMenu[0] = 0;
    self->m_callBackMenu[1] = 0;
    self->m_callBackEhon[0] = 0;
    self->m_callBackEhon[1] = 0;
    self->m_callBackSeqEvt[0] = 0;
    self->m_callBackSeqEvt[1] = 0;
    self->m_jumpAreaAct[0] = 0;
    self->m_jumpAreaAct[1] = 0;
    self->m_unk22280.m_x = 10;
    self->m_unk22280.m_h = 0x100;
    self->m_unk22280.m_unk18 = 0;
    self->m_unk22280.m_unk14 = 0;

    register int remaining PS2_REG("$8") = 3;
    for (int i = 0; remaining >= 0; ++i, --remaining) {
        self->m_unk22470[i].m_unk00 = -1;
    }
    for (register int i PS2_REG("$8") = 0; i < 3; ++i) {
        self->m_unk22540[i].m_val = -1.0f;
    }

    self->m_unk22530 = 0;
    self->m_cameraTarget = 0;
    self->m_unk1D240.clearUsed();
    self->m_unk1F880.clearUsed();
    self->m_unk202C0.clearUsed();
    self->m_unk20B00.clearUsed();

    func_001E6570(self->getGamSnd(), 0);
    register float distance0 PS2_REG("$f2") = 35.0f;
    register float distance1 PS2_REG("$f1") = 40.0f;
    register float distance2 PS2_REG("$f0") = 55.0f;
    register int *params PS2_REG("$4") = self->m_unk1F24C;
    self->m_unk21FBC[0] = distance0;
    self->m_unk21FBC[1] = distance1;
    self->m_unk21FBC[2] = distance2;
    self->m_unk2236C[0][0] = 0;
    self->m_unk2236C[1][0] = 0;
    self->m_unk2236C[2][0] = 0;
    self->m_unk2236C[3][0] = 0;
    self->m_msgMode = 0;
    self->m_unk21FF0 = 0;
    self->m_unk22004 = 0;
    self->m_unk22008 = 0;
    self->m_unk21F54 = 0;
    self->m_unk1F244 = 0;
    memset(params, 0, 0x180);

    self->m_unk225E4 = 0;
    self->m_unk225E8 = 0;
    self->m_unk225F0 = 0;
    func_001D3588(self);
    func_001C845C(self);
    self->m_itemStock.clearUsed();
    self->m_unk22AB0 = 0;
    func_001D84A8(self);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C143C);
#endif

extern "C" void func_001C19C4(GamMan *arg0, int *arg1)
{
    int *var_a2;
    register int *temp_t0 PS2_REG("$8");
    register int temp_a3 PS2_REG("$7");
    register int var_a5 PS2_REG("$9");
    register int var_v1 PS2_REG("$3");

    var_a2 = arg1 + 8;
    temp_a3 = *var_a2;
    temp_t0 = var_a2;
    arg0->m_unk22200 = temp_t0;
    var_a2 = arg1 + 9;
    *temp_t0 = 0;
    var_a5 = 0;
    while (*var_a2 != 0) {
        *var_a2 -= temp_a3;
        var_a2++;
        var_a5++;
    }
    if ((int)var_a2 & 0xF) {
        var_a2 = (int *)((int)var_a2 / 0x10 * 0x10 + 0x10);
    }
    temp_a3 = (int)var_a2;
    var_a2 = temp_t0;
    if (var_a5 > 0) {
        var_v1 = var_a5;
        do {
            var_v1--;
            *var_a2 = temp_a3 + *var_a2 + 0x10;
            var_a2++;
        } while (var_v1 != 0);
    }
    arg0->m_unk22204 = (int *)temp_a3;
}

extern "C" int func_001C1A6C(GamMan *self, int theIdx)
{
    int *p = self->m_unk22200;

    return p[theIdx];
}

extern "C" void func_001C1A88(GamMan *) {
}

extern "C" void func_001C1A90(int arg0, int arg1)
{
    struct { char pad0[96]; } stack;
    memset((void *)arg1, 0, 0x100000);
    sceGsSetDefLoadImage((void *)&stack, 0, 8, 0, 0, -4, 0x200, 0xE4);
    FlushCache(0);
    sceGsExecLoadImage((void *)&stack, (void *)arg1);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage((void *)&stack, 0, 8, 0, 0, 0xDC, 0x200, 0xE4);
    FlushCache(0);
    sceGsExecLoadImage((void *)&stack, (void *)arg1);
    sceGsSyncPath(0, 0);
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB3C0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB3C8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB3D8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB3E8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB3F0);

extern "C" void func_001E6734(GamSndMan *, int, int, int, int, int);
extern "C" char *func_0020E40C(char *, int, int);
struct GamTrgUnqHeader;
extern "C" void func_001DBEF8(GamUnqMan *, GamTrgUnqHeader *);
extern "C" void func_001E4790(GamSndMan *, int, const GamSndSETable *);
extern "C" void func_001E484C(GamSndMan *, int, const GamSndStreamTable *);
extern "C" void func_0020EEA8(ScrMan *, void *);
extern "C" void func_001F8FB8();
extern void *heapRealloc(void *, int);
extern const char D_002FB3D8[];
extern const char D_002FB3E8[];
extern const char D_002FB3F0[];

static inline void *getGlobalPackFile(const BedPfh &pack, int index)
{
    if (!pack.m_top) {
        ror_assert(D_002FB3D8, 0x55, D_002FB3E8);
    }
    if (index >= pack.m_top->m_num_file) {
        ror_assert(D_002FB3D8, 0x56, D_002FB3F0);
    }
    return reinterpret_cast<char *>(pack.m_top) + pack.m_file_offset[index];
}

extern "C" void func_001C1B48(GamMan *self)
{
    GamSndMan *sound = self->getGamSnd();
    func_001E6734(sound, 0x11, 0, 0, 0, -1);

    {
        FileReader reader;
        self->m_curStat = 0;
        void *buffer = D_006E9800.alloc(0x101480, D_002FB3C8, 0x346, 0, 1);
        FileReadReq request;
        char path[0x40];
        const char *name = func_0020E40C(path, sizeof(path), 1);
        register int readFlag PS2_REG("$7") = 1;
        int readSize = 0x101440;
        request.m_name = name;
        request.m_size = readSize;
        request.m_buf = buffer;
        request.m_unk08 = readFlag;
        request.m_unk20 = readFlag;
        request.m_unk14 = 0;
        request.m_offset = 0;
        reader.func_001BE524(&request, 0);

        BedPfh pack(request.m_buf);
        BedPfh *view = &pack;
        register char *top PS2_REG("$18") = reinterpret_cast<char *>(view->m_top);
        if (!top) {
            ror_assert(D_002FB3D8, 0x48, D_002FB3E8);
        }
        register BedPfhHeader *header PS2_REG("$3") = view->m_top;
        register int packSize PS2_REG("$2") = header->m_size;
        register char *end PS2_REG("$17") = top + packSize;
        if (!header) {
            ror_assert(D_002FB3D8, 0x47, D_002FB3E8);
        }
        heapRealloc(top, end - top);

        func_001DBEF8(reinterpret_cast<GamUnqMan *>(self->m_unq),
                      reinterpret_cast<GamTrgUnqHeader *>(getGlobalPackFile(*view, 0)));
        void *initialBank = getGlobalPackFile(*view, 1);
        register unsigned int soundOffset PS2_REG("$17") = offsetof(GamMan, m_snd);
        func_001E4458(sound, const_cast<char *>("0000.se"), initialBank, 0);

        void *bank = getGlobalPackFile(*view, 2);
        register GamSndMan *bankSound PS2_REG("$4") = sound;
        func_001E4458(bankSound, const_cast<char *>(D_002FB418), bank, 0);

        const GamSndSETable *effects = reinterpret_cast<const GamSndSETable *>(getGlobalPackFile(*view, 3));
        register GamSndMan *tableSound PS2_REG("$17");
        tableSound = reinterpret_cast<GamSndMan *>(reinterpret_cast<char *>(self) + soundOffset);
        func_001E4790(tableSound, 0, effects);

        void *script = getGlobalPackFile(*view, 4);
        func_0020EEA8(&D_007A4440, script);
        func_001E484C(tableSound, 0, reinterpret_cast<const GamSndStreamTable *>(getGlobalPackFile(*view, 5)));
        heapRealloc(top, 0x60000);
    }

    func_001F8FB8();
}

extern "C" void func_001C1F84(GamMan *, DOOR_OBJ_HEAD *dst_header, const DOOR_OBJ_HEAD *src_header, int count)
{
    *dst_header = *src_header;
    DstEntry1F84 *dst = (DstEntry1F84 *)(dst_header + 1);
    const Entry1F84 *src = (const Entry1F84 *)(src_header + 1);
    if (count > 0) {
        do {
            dst->entry = *src;
            dst++;
            src++;
        } while (--count != 0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB418);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB438);

// NON_MATCHING: 458/473 differ, 50 relocs differ (size 0x764, game 0x7FC), 241 edits
#ifdef NON_MATCHING
extern "C" int snprintf(char *, unsigned int, const char *, ...);
extern "C" int func_0017E5C0(WrdSrv *, int);
extern "C" int func_001D96EC(ObjStat *, ObjStatSave *);
extern "C" void func_0020EDA4(ScrMan *, ScrBlock18000 *);
extern "C" void func_001C46F4();
extern "C" void func_001C2F50(GamMan *, int);

extern "C" void func_001C204C(GamMan *self, int chapter)
{
    MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
    GamSndMan *sound = self->getGamSnd();
    system->func_00117EC0();
    func_001E46B8(sound, 0xC);
    func_001E46B8(sound, 0x1F);
    func_0017E5C0(reinterpret_cast<WrdSrv *>(&D_00298EE0), chapter);
    self->m_sysFlg2 |= 0x3800;
    sound->m_mode = 1;
    if (self->m_chapter == 6 && (D_007B2060->m_words[0] & 0x8000)) {
        self->m_sysFlg2 |= 0x20000000;
    }

    ScrVarBufB *flags = reinterpret_cast<ScrVarBufB *>(D_007A4440.m_varBufB);
    if (flags->m_words[2] & 0x8000) {
        if (self->m_pcChrNo != -1 && self->m_pc) {
            func_001D96EC(self->m_pc, reinterpret_cast<ObjStatSave *>(self->m_unk220A0));
            func_001CCC30(self, self->m_unk21FCC);
            self->m_pcChrNo = -1;
            self->m_pcLastMot = -1;
        }
        if (self->m_dogChrNo != -1 && self->m_dog) {
            func_001D96EC(self->m_dog, reinterpret_cast<ObjStatSave *>(self->m_unk22150));
            func_001CCC30(self, self->m_unk21FD0);
            self->m_dogChrNo = -1;
        }
    }
    flags->m_words[1] &= ~0x100U;

    {
        FileReader reader;
        self->m_chapter = chapter;
        self->m_curStat = 1;
        char path[0x40];
        snprintf(path, sizeof(path), "data/SEQ/W%03d/W000.WRD", chapter);
        char headerStorage[0x1840];
        void *headerBuffer = reinterpret_cast<void *>((reinterpret_cast<unsigned int>(headerStorage) + 0x40) & ~0x3FU);
        {
            FileReadReq request;
            request.m_buf = headerBuffer;
            request.m_size = 0x1800;
            request.m_unk20 = 1;
            request.m_name = path;
            request.m_unk08 = 1;
            request.m_unk14 = 0;
            request.m_offset = 0;
            reader.func_001BE524(&request, 0);
        }

        BedPfh header(headerBuffer);
        if (header.getFileOffset(0) > 0x1800) {
            ror_assert(D_002FB3C8, 0x489, "pfh1.getFileOffset(0) <= (2048) * 3");
        }
        int readSize = ((header.getSize() + 0x7FF) / 0x800) * 0x800;
        void *buffer = D_006E9800.alloc(readSize, D_002FB3C8, 0x48E, 0, 1);
        func_001C46F4();
        {
            FileReadReq request;
            request.m_size = readSize;
            request.m_name = path;
            request.m_unk08 = 1;
            request.m_unk14 = 0;
            request.m_offset = 0;
            request.m_buf = buffer;
            request.m_unk20 = 1;
            reader.func_001BE524(&request, 0);
        }

        BedPfh pack(buffer);
        func_0020EDA4(&D_007A4440, static_cast<ScrBlock18000 *>(pack.getFileTop(0)));
        const DOOR_OBJ_HEAD *doors = static_cast<const DOOR_OBJ_HEAD *>(pack.getFileTop(1));
        int count = doors->m_unk08;
        if (doors->m_unk1C == 1) {
            *self->m_doorObjHead = *doors;
            memcpy(self->m_doorObj, doors + 1, count * sizeof(DOOR_OBJ));
        } else {
            func_001C1F84(self, self->m_doorObjHead, doors, count);
        }

        int jumpsSize = header.getFileOffset(3) - pack.getFileOffset(2);
        memcpy(reinterpret_cast<void *>(self->m_unk1A680), pack.getFileTop(2), jumpsSize);
        int eventSize = header.getFileOffset(5) - pack.getFileOffset(4);
        memcpy(reinterpret_cast<void *>(self->m_evtPack), pack.getFileTop(4), eventSize);
        heapRealloc(pack.m_top, pack.getSize());
        heapFree(buffer);
        self->m_chapter = chapter;
    }

    func_001C2F50(self, self->m_chapter);
    float position[4];
    float rotation[4];
    memset(position, 0, sizeof(position));
    position[1] = 1000.0f;
    memset(rotation, 0, sizeof(rotation));
    rotation[0] = -1.5707963f;
    func_001C7210(self, 1, 0, 0);
    DogCamera *camera = reinterpret_cast<MagScene *>(D_006FBD80)->getCamera();
    camera->m_unk40.m_x = position[0];
    camera->m_unk40.m_y = position[1];
    camera->m_unk40.m_z = position[2];
    camera->m_unk50.m_x = rotation[0];
    camera->m_unk50.m_y = rotation[1];
    camera->m_unk50.m_z = rotation[2];
    camera->m_unk90 = 1;
    camera->normalizeRot();
    camera->m_unk90 = 1;
    func_001D1410(self, self->m_pc ? self->m_pc->getOID() : 0, 1);
    func_001D1410(self, self->m_dog ? self->m_dog->getOID() : 0, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C204C);
#endif

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB540);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB558);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB560);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB578);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB580);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB598);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB5A0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB5B8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB5C0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB5D8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB5E0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB5F8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB600);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB618);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB620);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB638);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB640);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB658);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB660);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB678);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB680);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB698);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB6A0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB6B8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB6C0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB6D8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB6E0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB6F8);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB700);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB718);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB720);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB738);

// NON_MATCHING: 311/321 differ, 28 relocs differ (size 0x504, game 0x708), 379 edits
#ifdef NON_MATCHING
static inline void loadTransitionSoundBank(FileReader &reader, GamSndMan *sound, void *buffer,
                                      const char *path, const char *bank)
{
    FileReadReq request;
    request.m_name = path;
    request.m_unk08 = 1;
    request.m_offset = 0;
    request.m_unk14 = 0;
    request.m_buf = buffer;
    request.m_size = 0x80000;
    request.m_unk20 = 1;
    reader.func_001BE524(&request, 0);
    func_001E4458(sound, const_cast<char *>(bank), buffer, 0);
}

extern "C" void func_001C2848(GamMan *self, int chapter, int loadCommon)
{
    void *buffer = D_006E9800.alloc(0x101480, D_002FB3C8, 0x5E5, 0, 1);
    FileReader reader;
    GamSndMan *sound = self->getGamSnd();
    switch (chapter) {
    case 1:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3200.se", "3200.se");
        break;
    case 2:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3201.se", "3201.se");
        break;
    case 3:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3202.se", "3202.se");
        break;
    case 4:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3203.se", "3203.se");
        break;
    case 5:
    case 13:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3204.se", "3204.se");
        break;
    case 6:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3205.se", "3205.se");
        break;
    case 7:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3206.se", "3206.se");
        break;
    case 8:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3207.se", "3207.se");
        break;
    case 10:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3208.se", "3208.se");
        break;
    case 11:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3209.se", "3209.se");
        break;
    case 12:
        loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/3210.se", "3210.se");
        break;
    }
    if (loadCommon != 0) {
        switch (chapter) {
        case 1:
        case 7:
        case 13:
            loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/1102.se", "1102.se");
            break;
        case 5:
            loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/1101.se", "1101.se");
            break;
        case 6:
            loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/1103.se", "1103.se");
            break;
        case 2:
        case 3:
        case 4:
        case 10:
        case 11:
        case 12:
            loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/1100.se", "1100.se");
            break;
        case 8:
            loadTransitionSoundBank(reader, sound, buffer, "data/snd/xv/1104.se", "1104.se");
            break;
        }
    }
    heapFree(buffer);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C2848);
#endif

// NON_MATCHING: 117/124 differ, 13 relocs differ (size 0x1F0, game 0x92C), 570 edits
#ifdef NON_MATCHING
extern "C" void func_001C2F50(GamMan *self, int chapter)
{
    GamSndMan *sound = self->getGamSnd();
    void *buffer = D_006E9800.alloc(0x101480, D_002FB3C8, 0x62B, 0, 1);
    FileReader reader;
    func_001E6734(sound, 0x11, 0, 0, 0, -1);
    func_001E46B8(sound, 0xA);
    func_001E46B8(sound, 0xB);
    func_001E46B8(sound, 0x20);
    func_001E46B8(sound, 0x1F);
    func_001E46B8(sound, 0xC);

    struct SoundBank {
        const char *path;
        const char *name;
    };
    static const SoundBank common[] = {
        { "data/snd/xv/1000.se", "1000.se" },
        { "data/snd/xv/1001.se", "1001.se" },
        { "data/snd/xv/1002.se", "1002.se" },
        { "data/snd/xv/1100.se", "1100.se" },
        { "data/snd/xv/1101.se", "1101.se" },
        { "data/snd/xv/1102.se", "1102.se" },
        { "data/snd/xv/1103.se", "1103.se" },
        { "data/snd/xv/1104.se", "1104.se" }
    };
    static const SoundBank chapterBank[] = {
        { "data/snd/xv/3200.se", "3200.se" },
        { "data/snd/xv/3201.se", "3201.se" },
        { "data/snd/xv/3202.se", "3202.se" },
        { "data/snd/xv/3203.se", "3203.se" },
        { "data/snd/xv/3204.se", "3204.se" },
        { "data/snd/xv/3205.se", "3205.se" },
        { "data/snd/xv/3206.se", "3206.se" },
        { "data/snd/xv/3207.se", "3207.se" },
        { "data/snd/xv/3208.se", "3208.se" },
        { "data/snd/xv/3209.se", "3209.se" },
        { "data/snd/xv/3210.se", "3210.se" }
    };
    static const signed char indices[][3] = {
        { 1, 5, 0 }, { 0, 3, 1 }, { 0, 3, 2 }, { 0, 3, 3 },
        { 1, 4, 4 }, { 1, 6, 5 }, { 1, 5, 6 }, { 2, 7, 7 },
        { -1, -1, -1 }, { 0, 3, 8 }, { 0, 3, 9 }, { 0, 3, 10 }, { 1, 5, 4 }
    };
    if (chapter >= 1 && chapter <= 13 && indices[chapter - 1][0] >= 0) {
        const signed char *selected = indices[chapter - 1];
        const SoundBank *banks[] = { &common[selected[0]], &common[selected[1]], &chapterBank[selected[2]] };
        for (int i = 0; i < 3; ++i) {
            FileReadReq request;
            request.m_name = banks[i]->path;
            request.m_buf = buffer;
            request.m_size = 0x80000;
            request.m_offset = 0;
            request.m_unk14 = 0;
            request.m_unk08 = 1;
            request.m_unk20 = 1;
            reader.func_001BE524(&request, 0);
            func_001E4458(sound, const_cast<char *>(banks[i]->name), buffer, 0);
        }
    }
    heapFree(buffer);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C2F50);
#endif

extern "C" void func_001C387C(GamMan *self)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int area;
    int no;
    int model;
    float pos[4];

    if (self->m_avfchrList.size() != 0) {
        ((GamList_C387C *)&self->m_avfchrList)->clear();
    }

    it = self->m_vfchrList.begin();
    last = self->m_vfchrList.end();
    while (it != last) {
        int oid = (*it)->getOID();
        func_001DB31C(*it, 8, &area);
        if (area == self->m_unk21F7C) {
            func_001DB31C(*it, 0x1000, &model);
            func_001DB71C(*it, pos);
            if (model != 0xFFFF && model != 0) {
                func_001CAA14(self, model, oid, (int)pos);
                func_001DB31C(*it, 3, &no);
                if ((*it)->checkFlg(1) || (*it)->checkFlg(0x200000)) {
                    func_001D95C4((ObjStat *)(*it), 1);
                }
            }
        }
        ++it;
    }
}

// NON_MATCHING: 176/189 differ, 15 relocs differ (size 0x2F4, game 0x2F0), 50 edits
#ifdef NON_MATCHING
extern "C" void func_001C3A48(GamMan *arg0, void *arg1)
{
    int cnt = 0;
    func_001C387C(arg0);
    func_001C1A88(arg0);
    BedPfh pfh(arg1);
    pfh.getSize();
    int num = pfh.getNumFile();
    unsigned short *tbl = (unsigned short *)pfh.getFileTop(0);
    unsigned short idx = 0;
    while (tbl[idx] != 0xFFFF && cnt < num) {
        cnt++;
        idx++;
    }
    cnt = 1;
    pfh.getFileTop(cnt);
    cnt = (unsigned short)(num - idx - 6) + idx + 2;
    func_0020EFAC(&D_007A4440, 2, pfh.getFileTop(cnt));
    pfh.getFileTop(cnt + 1);
    func_001DBCF0(arg0->m_mapObj, pfh.getFileTop(cnt + 2));
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C3A48);
#endif

extern "C" void func_001CB520(GamMan *, float *);
extern "C" void func_001CB57C(GamMan *, float *);
extern "C" void func_001CFE78(GamMan *, unsigned int, float *);

// Map entry positions. An area of -1 ends the table.
struct GamMapEntryPoint {
    int m_area;
    int m_unk04[3];
    float m_position[3];
    float m_yaw;
};

extern "C" void func_001C3D38(GamMan *self)
{
    float position[4];
    float rotation[4];
    memset(position, 0, sizeof(position));
    register float *angles PS2_REG("$19") = rotation;
    memset(angles, 0, sizeof(rotation));

    register unsigned int flags PS2_REG("$2") = self->m_sysFlg2;
    register unsigned int keepFlags PS2_REG("$3") = 0x7FFFFFFFU;
    register int noPlacement PS2_REG("$4") = -0x33333334;
    int selection = self->m_unk1A684;
    self->m_sysFlg2 = flags & keepFlags;
    if (selection == noPlacement) {
        return;
    }
    self->m_sysFlg |= 0x4000;

    register float *placePosition PS2_REG("$5");
    register GamMan *placeSubject PS2_REG("$4");
    if (selection < 0 && selection != -0x33333335) {
        register const GamMapEntryPoint *entry PS2_REG("$6") =
            reinterpret_cast<const GamMapEntryPoint *>(self->m_unk1A680);
        if (entry->m_area == -1) {
            return;
        }
        int found = 0;
        register int count PS2_REG("$4") = 1;
        do {
            if (entry->m_area == self->m_unk21F7C) {
                ++found;
                if (-selection == found) {
                    placePosition = position;
                    placeSubject = self;
                    position[0] = entry->m_position[0];
                    position[1] = entry->m_position[1];
                    float z = entry->m_position[2];
                    rotation[0] = 0.0f;
                    position[2] = z;
                    float yaw = entry->m_yaw;
                    rotation[2] = 0.0f;
                    rotation[1] = yaw;
                    goto place_player;
                }
            }
            ++entry;
            if (entry->m_area == -1) {
                return;
            }
        } while (count++ < 0x200);
        return;
    } else if (self->m_unk1A684 == -0x33333335) {
        rotation[0] = 0.0f;
        rotation[1] = self->m_unk22060[3];
        rotation[2] = 0.0f;
        rotation[3] = 0.0f;
        func_001CB520(self, self->m_unk22060);
        func_001CB57C(self, angles);

        rotation[1] = self->m_unk22070[3];
        rotation[0] = 0.0f;
        rotation[2] = 0.0f;
        rotation[3] = 0.0f;
        func_001CFBE4((int)self, self->m_unk21FD0, (int)self->m_unk22070);
        func_001CFE78(self, self->m_unk21FD0, angles);
        goto placed;
    } else {
        register ObjStat *object PS2_REG("$16") = func_001D2C0C(self, selection);
        if (object == 0) {
            return;
        }
        func_001DB71C(object, position);
        const double pi = 3.1415926535897932384626433832795;
        const double fullTurn = 6.283185307179586476925286766559;
        register double lower PS2_REG("$20") = -pi;
        func_001DB774(object, angles);

        float yaw = rotation[1];
        if (yaw < lower) {
            yaw += fullTurn;
        }
        register double upper PS2_REG("$18") = pi;
        if (yaw > upper) {
            yaw -= fullTurn;
        }

        int doorAreas[2];
        float facing = yaw;
        func_001C9920(self, self->m_unk1A684, 0xC, doorAreas, 0);
        if (doorAreas[1] == self->m_unk21F7C) {
            float oppositeYaw = facing + upper;
            if (oppositeYaw < lower) {
                oppositeYaw += fullTurn;
            }
            if (oppositeYaw > upper) {
                oppositeYaw -= fullTurn;
            }
            facing = oppositeYaw;
        }

        rotation[1] = facing;
        register float distance PS2_REG("$f20") = 50.0f;
        position[0] += sinf(facing) * distance;
        float zOffset = cosf(rotation[1]) * distance;
        float z = position[2];
        placePosition = position;
        placeSubject = self;
        position[2] = z + zOffset;
    }

place_player:
    func_001CB520(placeSubject, placePosition);
    func_001CB57C(self, angles);
    func_001CD404(self);

placed:
    self->m_sysFlg |= 0x20;
}

extern "C" void func_001C4168(GamMan *arg0)
{
    if (arg0->chkSysFlg2(0x40)) {
        func_001C541C(arg0, arg0->m_inuMode);
        func_001D9830(arg0->m_pc, (const ObjStatSave *)arg0->m_unk220A0);
        if (arg0->m_dog != 0) {
            func_001D9830(arg0->m_dog, (const ObjStatSave *)arg0->m_unk22150);
        }
        GamElem18BC0 *p = arg0->m_unk18BC0;
        while (p->m_unk00 != 0) {
            unsigned int tmp = p->m_unk02;
            func_001C9920(arg0, p->m_unk00, 0x11, &tmp, 0);
            tmp = p->m_unk04;
            func_001C9920(arg0, p->m_unk00, 4, &tmp, 0);
            p++;
        }
        if (!arg0->chkSysFlg2(0x400)) {
            func_001C9C1C(arg0, 0, arg0->m_unk21F9C);
            func_001C9C1C(arg0, 1, arg0->m_unk21F98);
            func_001C9C1C(arg0, 2, arg0->m_unk21FA8);
            func_001C9C1C(arg0, 3, arg0->m_unk21FA4);
            func_001C9C1C(arg0, 6, arg0->m_unk21F8C);
            func_001C9C1C(arg0, 7, arg0->m_unk21F90);
            arg0->m_sysFlg2 &= ~0x400;
        }
        if (arg0->m_findTargetItem != 0xA00) {
            func_001C9784(arg0, arg0->m_findTargetItem);
        }
    }
    if (reinterpret_cast<unsigned int *>(D_007A4440.m_varBufB)[2] & 0x8000) {
        if (arg0->m_pc != 0) {
            func_001D9830(arg0->m_pc, (const ObjStatSave *)arg0->m_unk220A0);
            func_001D9830(arg0->m_dog, (const ObjStatSave *)arg0->m_unk22150);
            unsigned int *p = &reinterpret_cast<unsigned int *>(D_007A4440.m_varBufB)[2];
            *p &= ~0x8000;
        }
    }
    arg0->unsetSysFlg2(0x2000);
}

extern "C" void func_001C43F0(GamMan *arg0)
{
    if (arg0->m_pcEquipItem != 0xA00) {
        func_001C7A4C(arg0, arg0->m_pcEquipItem);
    }
    if (arg0->chkSysFlg2(0x40)) {
        arg0->unsetSysFlg2(0x40);
        arg0->m_unk1A684 = -0x33333335;
        int i = 0;
        func_001C3D38(arg0);
        func_001E15D0(arg0->m_snd, arg0->m_unk22A5C);
        func_001E1920(arg0->getGamSnd(), 1, 0, 0);
        GamPair *p = arg0->m_unk18BC4;
        unsigned int key = p->m_key;
        while (key != 0 && i < 0x180) {
            if (p->m_val & 4) {
                func_001D10D0((GamMan *)arg0, key, 4);
            } else {
                func_001D1410((GamMan *)arg0, key, 4);
            }
            if (p->m_val & 1) {
                func_001D10D0((GamMan *)arg0, key, 1);
            } else {
                func_001D1410((GamMan *)arg0, key, 1);
            }
            if (p->m_val & 0x40) {
                func_001D10D0((GamMan *)arg0, key, 0x40);
            } else {
                func_001D1410((GamMan *)arg0, key, 0x40);
            }
            if (p->m_val & 0x80) {
                func_001D10D0((GamMan *)arg0, key, 0x80);
            } else {
                func_001D1410((GamMan *)arg0, key, 0x80);
            }
            if (p->m_val & 0x10) {
                func_001D10D0((GamMan *)arg0, key, 0x10);
            } else {
                func_001D1410((GamMan *)arg0, key, 0x10);
            }
            p++;
            key = p->m_key;
            i++;
        }
    }
    arg0->unsetSysFlg2(0x1000);
    arg0->unsetSysFlg2(0x800);
}

extern "C" void func_001C4610(GamMan *arg0)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    GamList<ObjStat *> *list = arg0->getAVFchrListPtr();

    it = list->begin();
    last = list->end();

    while (it != last) {
        ObjStat *actor = *it;
        char *p = (char *)&D_006E9840;
        int off = 0x12540;
        int no = actor->getChrID();
        func_001331F4(p + off, no, 1, 0, 0, 0, 0.016666694f);
        ++it;
    }
}

extern "C" void func_001C46C8(GamMan *arg0)
{
    DogActor *actor = arg0->m_unk21FE0;
    if (actor != 0) {
        actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
    }
}

extern "C" void func_001C46F4(void) {
}

extern "C" void func_001C46FC(GamMan *arg0)
{
    if (func_0017EA44(&D_00298EE0, arg0->m_unk21F7C) != 0) {
        sprintf(D_006E9640, "%s #f060 \n", func_001DB8E8((char *)arg0->m_mapObj, 2, -1));
        GamMsgRect param;
        param.m_x = 0x30;
        param.m_y = 0xE0;
        param.m_w = 0xFFFF;
        param.m_h = 0x100;
        param.m_unk10 = 0x20;
        param.m_unk14 = 0;
        param.m_unk18 = 0;
        func_001CF7D0(arg0, &param);
        func_001CF854(arg0, (int)D_006E9640, 0, 0xB4);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C47C4);

extern "C" void func_001C4F30(void) {
}

extern "C" void func_001C4F38(GamMan *arg0, int arg1)
{
    reinterpret_cast<MagSystem *>(&D_006E9840)->func_00118ED8(arg0->m_pcChrNo, arg1, 1);
}

extern "C" void func_001C4F70(GamMan *arg0, int arg1)
{
    reinterpret_cast<MagSystem *>(&D_006E9840)->func_00118F30(arg0->m_pcChrNo, arg1);
}

extern "C" void func_001C4FA4(GamMan *self)
{
    func_001CED18(self);
}

// NON_MATCHING: 41/41 differ, 4 relocs differ (size 0xA4, game 0xD4), 43 edits
#ifdef NON_MATCHING
extern "C" void func_001C4FC0()
{
    GamList<FCHRstat *>::iterator it = D_007812C0.m_fchrList.begin();
    GamList<FCHRstat *>::iterator end = D_007812C0.m_fchrList.end();
    while (it != end) {
        FCHRstat *obj = *it;
        if (((obj->m_oid >> 23) & 0x1F) == 9) {
            int id;
            int areas[2];
            func_001DB31C(obj, 0x41, &id);
            func_001C9920(&D_007812C0, id, 12, areas, 0);
        }
        ++it;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C4FC0);
#endif

extern "C" void func_001C5094(int arg0, int arg1, int arg2, int arg3)
{
    unsigned int off = 0x42BB0;

    if (arg2 != 0) {
        char *p = D_006FBD80 + off;
        func_00191F98(reinterpret_cast<S2dMes *>(p), arg1);
        func_00191ED0(p, arg1);
        func_00191D20(reinterpret_cast<S2dMes *>(p), arg1, 1);
        func_00191D74(p, arg1, 1);
        func_00191DC8(p, arg1, (arg3 <= 0) ? 0 : (arg3 - 1));
        return;
    }

    char *p = D_006FBD80 + off;
    func_00191D20(reinterpret_cast<S2dMes *>(p), arg1, arg2);
    func_00191D74(p, arg1, 0);
}

extern "C" void func_001C5168(int unused, int arg1, int arg2, int arg3)
{
    unsigned int off = 0x42BB0;
    char *p = D_006FBD80 + off;
    func_00191BA8(p, arg1, 0, 0);
    func_00191C64(p, arg1, arg2 << 4, arg3 << 4);
}

extern "C" void func_001C51E0(int arg0, int arg1, int arg2)
{
    unsigned int off = 0x42BB0;
    char *p = D_006FBD80 + off;

    func_00191F98(reinterpret_cast<S2dMes *>(p), arg1);
    func_00191E04(p, arg1, arg2);
}

extern "C" void func_001C5240(GamMan *, int theFirst, int theSecond)
{
    MagScene *scene = reinterpret_cast<MagScene *>(D_006FBD80);
    func_00191E58(&scene->m_s2dMes, theFirst, theSecond);
}

extern "C" void func_001C526C(GamMan *arg0)
{
    func_001F688C();
    arg0->m_vcount++;
    arg0->m_sysFlg &= ~0x40001;
    if ((arg0->m_vcount % 25) == 0) {
        arg0->m_sysFlg |= 1;
    }
    if (!arg0->chkSysFlg2(0x8000000)) {
        if (arg0->m_pc != 0) {
            func_001D8F04(arg0->m_pc, arg0->m_pcPos);
            func_001D8964((ObjStat *)arg0->m_pc, (float *)arg0->m_pcRot);
        }
        if (arg0->m_dog != 0) {
            func_001D8F04(arg0->m_dog, arg0->m_dogPos);
        }
    }
    func_001E100C(arg0->m_snd, arg0->m_pcPos);
    if (arg0->chkSysFlg(2)) {
        func_001DEE78(arg0->m_trg, arg0->m_pcPos, arg0->m_pcRot);
    }
}

extern "C" void func_001C53D8(void) {
}

extern "C" void func_001C53E0(GamMan *arg0, int arg1)
{
    arg0->m_unk21FF0 = arg1;
    setPlayer__9MagSystemii(&D_006E9840, arg0->m_pcChrNo, arg1);
}

extern "C" void func_001C541C(GamMan *self, int mode)
{
    self->m_inuMode = mode;
    switch (mode) {
    case 1: {
        func_001C6A40(self, 0x200000);
        if (self->m_dog != 0) {
            func_001D95C4(self->m_dog, 0);
            self->m_dog->unsetFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$6") = &D_007A4440;
        register unsigned int wordOffset PS2_REG("$7") = sizeof(unsigned int);
        register unsigned int secondFlag PS2_REG("$7") = 4;
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= 2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= secondFlag;
        func_001C65E8(self, 0x100);
        func_00144334(1);
        return;
    }
    case 2: {
        func_001C65E8(self, 0x200000);
        func_001C6A40(self, 0x100);
        if (self->m_dog != 0) {
            func_001D95C4(self->m_dog, 1);
            self->m_dog->setFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$5") = &D_007A4440;
        register unsigned int wordOffset PS2_REG("$7") = sizeof(unsigned int);
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word &= ~2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word &= ~4;
        self->m_findTargetItem = 0xA00;
        func_00144334(0);
        return;
    }
    case 3: {
        func_001C6A40(self, 0x200000);
        func_001C6A40(self, 0x100);
        if (self->m_dog != 0) {
            func_001D95C4(self->m_dog, 1);
            self->m_dog->setFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$5") = &D_007A4440;
        register unsigned int wordOffset PS2_REG("$6") = sizeof(unsigned int);
        register unsigned int secondFlag PS2_REG("$6") = 4;
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= 2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= secondFlag;
        func_00144334(0);
        return;
    }
    case 4: {
        func_001C6A40(self, 0x200000);
        func_001C6A40(self, 0x100);
        if (self->m_dog != 0) {
            func_001D95C4(self->m_dog, 0);
            self->m_dog->unsetFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$5") = &D_007A4440;
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + mode);
        *word |= 2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + mode);
        *word |= mode;
        func_00144334(0);
        return;
    }
    default:
        return;
    }
}

// NON_MATCHING: 9/18 differ (size 0x48, game 0x54), 8 edits
#ifdef NON_MATCHING
extern "C" int func_00131550(MagScene *);
extern "C" int func_001C574C() throw()
{
    MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
    register int mode PS2_REG("$3") = func_00131550(&system->m_scene);
    register int stopped PS2_REG("$4") = 5;
    if (mode == 0 || mode == stopped) {
        return 0;
    }
    if (mode == 2) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C574C);
#endif

extern "C" void func_001C57A0(GamMan *arg0)
{
    if (arg0->chkSysFlg2(0xC)) {
        if (arg0->chkSysFlg2(4)) {
            func_001E7544((void *)&D_007A3D80, 1);
            func_001C58B8((GamMan *)arg0, 1);
            func_001C58C0(arg0, 1);
            func_00144334(0);
            arg0->m_sysFlg2 &= ~4;
        } else {
            if (func_001C574C() == 0 || arg0->chkSysFlg2(0x10)) {
                arg0->m_sysFlg2 &= ~0x10;
                func_001E7544((void *)&D_007A3D80, 0);
                func_001C58C0(arg0, 0);
                func_001C58B8((GamMan *)arg0, 0);
                func_001D3B44(arg0);
                arg0->m_sysFlg2 &= ~8;
            }
        }
    }
}

extern "C" int func_001C58B8(GamMan *, int)
{
    return 0;
}

extern "C" int func_001C58C0(GamMan *self, int arg1)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;

    if (self->chkSysFlg2(0x10000) ? (arg1 == 1) : (arg1 == 0)) {
        return 0;
    }

    it = self->m_achrList.begin();
    last = self->m_achrList.end();
    while (it != last) {
        if ((((unsigned int)(*it)->getOID() >> 23) & 0x1F) == 2) {
            func_001CBDB8((int)self, (*it)->getOID());
            func_001DA130(*it, arg1, 1);
        }
        ++it;
    }

    Tbl4_C58C0 tbl = D_002FB920;
    func_001E747C(&D_007A3D80, &tbl, arg1);
    func_001E7414(&D_007A3D80, D_007B45C0, arg1);
    if (arg1 == 1) {
        self->setSysFlg2(0x10000);
    } else {
        self->unsetSysFlg2(0x30000);
    }
    return 1;
}

extern "C" void func_001C5A5C(GamMan *self, int arg1)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    unsigned int sp20;

    it = self->m_achrList.begin();
    last = self->m_achrList.end();
    while (it != last) {
        if ((((unsigned int)(*it)->getOID() >> 23) & 0x1F) == 2) {
            int chrID = (*it)->getChrID();
            if (arg1 == 0) {
                if (chk3F4_C5A5C(*it, 1)) {
                    func_001DA228(*it, 0x67, &sp20);
                    if (sp20 != 0) {
                        func_001D1410((GamMan *)self, sp20, 1);
                    }
                    ((SceneStub_C5A5C *)D_006FBD80)->setActorHide(chrID, false);
                    flg3F4_C5A5C(*it) &= ~1;
                }
            } else {
                ((SceneStub_C5A5C *)D_006FBD80)->setActorHide(chrID, true);
                flg3F4_C5A5C(*it) |= 1;
            }
        }
        ++it;
    }
}

// NON_MATCHING: 18/69 differ, 2 relocs differ, 20 edits
#ifdef NON_MATCHING
extern "C" void func_001E17B4(GamSndMan *, int);
struct GamPausedTaskTypes {
    int m_types[2];
};
extern const GamPausedTaskTypes D_002FB930;

extern "C" void func_001C5BF4(GamMan *self, int mode) throw()
{
    func_001E17B4(self->getGamSnd(), 0);
    self->unsetSysFlg2(8);
    GamPausedTaskTypes types = D_002FB930;
    func_001E747C(&D_007A3D80, types.m_types, 1);
    self->setSysFlg2(0x100000);
    switch (mode) {
    case 1:
        D_007A4440.m_flags |= mode;
        break;
    case 2:
        D_007A4440.m_flags |= 1;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C5BF4);
#endif

extern "C" void func_001C5D08(GamMan *arg0, int arg1)
{
    if (arg1 != 0) {
        D_007B205C->m_unk54 = 0;
    }
    *(int *)(reinterpret_cast<char *>(D_007B205C) + 0xA0) = -1;
    func_001C6A40((GamMan *)&D_007812C0, 0x2000);
    D_007812C0.unsetSysFlg2(0x80);
    if ((arg0->chkSysFlg2(0x80000)) && (func_001E7D7C((GamTaskMan *)&D_007A3D80, arg0->m_itemUseTaskID) == 0)) {
        int temp_v0 = (int)__builtin_new(0x80);
        func_001F184C(reinterpret_cast<TskFrameFunc *>(temp_v0), 0x15, 0, 0);
        func_001E71FC((GamTaskMan *)&D_007A3D80, 1, -1, 1, 0, (CmnITask *)temp_v0, 0, (int *)&arg0->m_itemUseTaskID, 0x11);
    }
}

extern "C" void func_001C5E1C(GamMan *arg0, int arg1)
{
    arg0->setSysFlg2(4);
    func_001C6A40((GamMan *)arg0, 2);
    do {
        switch (arg1) {
        case -2:
        case -1:
        case 0:
        case 0x10005:
        case 0x10006:
        case 0x10007:
            break;
        case 0x10000:
        case 0x10002:
        case 0x10003:
        case 0x10004:
            func_001C5BF4(arg0, 1);
            break;
        case 0x10001:
            func_001C5BF4(arg0, 2);
            break;
        case 0x1000A:
            arg0->setSysFlg2(0x20);
            func_001C5BF4(arg0, 1);
            break;
        case 0x10008:
        case 0x10009:
        default:
            if (arg1 < 0x20000 || arg1 >= 0x400000) {
                func_001C5BF4(arg0, 1);
            }
            break;
        }
    } while (0);
}

extern "C" void func_001C5F70(GamMan *arg0, int)
{
    if ((int)arg0->m_sysFlg2 & 0x20) {
        unsigned int off = 0x42BB0;
        char *p = D_006FBD80 + off;
        func_00191D20(reinterpret_cast<S2dMes *>(p), 2, 0);
        func_00191D74(p, 2, 0);
    }
    (*(int *)&arg0->m_sysFlg2) |= 8;
}

// NON_MATCHING: 114/135 differ, 1 reloc differs (size 0x21C, game 0x220), 15 edits
#ifdef NON_MATCHING
#include "dog/dogcamera.h"
#include "dog/dogactor.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "utl/filereader.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "sdk/stddef.h"
extern "C" void func_00118960__9MagSystemPi(void *, int *);
extern "C" float func_0013D4D0(void *);
extern "C" void func_001C5FFC(GamMan *arg0)
{
    if (arg0->m_unk22530 >= 3) {
        return;
    }

    int sp[2];
    func_00118960__9MagSystemPi(&D_006E9840, sp);
    sp[0] &= 0xF;
    if ((unsigned int)sp[0] < 6U) {
        arg0->m_unk22470[arg0->m_unk22530].m_unk00 = sp[0];
        arg0->m_unk22470[arg0->m_unk22530].m_unk04 = sp[1];
        arg0->m_unk22470[arg0->m_unk22530].m_unk08 = arg0->m_unk21F78;
        if ((unsigned int)(sp[0] - 3) < 3U) {
            float *fov2 = &arg0->m_unk22470[arg0->m_unk22530].m_unk28;
            *fov2 = func_0013D4D0((char *)&D_006E9840 + 0x12540);
        }
        DogCamera *cam = (DogCamera *)((char *)&D_006E9840 + 0x3D0B0);
        float *pos = arg0->m_unk22470[arg0->m_unk22530].m_unk0C;
        pos[0] = cam->m_unk40.m_x;
        pos[1] = cam->m_unk40.m_y;
        pos[2] = cam->m_unk40.m_z;
        float *rot = arg0->m_unk22470[arg0->m_unk22530].m_unk18;
        rot[0] = cam->m_unk50.m_x;
        rot[1] = cam->m_unk50.m_y;
        rot[2] = cam->m_unk50.m_z;
        arg0->m_unk22470[arg0->m_unk22530].m_unk24 = cam->m_fov;
        arg0->m_unk22530++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C5FFC);
#endif

// NON_MATCHING: 142/146 differ, 9 relocs differ (size 0x248, game 0x254), 30 edits
#ifdef NON_MATCHING
extern "C" void func_001C621C(GamMan *arg0)
{
    if (arg0->m_unk22530 == 0) {
        return;
    }

    arg0->m_unk22530--;
    int kind = arg0->m_unk22470[arg0->m_unk22530].m_unk00;
    switch (kind) {
    case 0:
    case 1:
    case 2:
        func_00118880__9MagSystemii(&D_006E9840, kind, arg0->m_unk22470[arg0->m_unk22530].m_unk08, 0);
        break;
    case 3:
    case 4:
    case 5:
        {
            func_001C7494((GamMan *)&D_007812C0);
            int idx = arg0->m_unk22530;
            int sp[3];
            sp[1] = -1;
            sp[0] = -1;
            sp[2] = arg0->m_unk22470[idx].m_unk04;
            func_00118880__9MagSystemii(&D_006E9840, arg0->m_unk22470[idx].m_unk00, arg0->m_unk22470[idx].m_unk08, sp);
            func_0013D52C((char *)&D_006E9840 + 0x12540, arg0->m_unk22470[arg0->m_unk22530].m_unk28);
        }
        break;
    default:
        func_00118880__9MagSystemii(&D_006E9840, 1, 0, 0);
        break;
    }

    unsigned int off = 0x2AB70;
    DogCamera *cam = (DogCamera *)(D_006FBD80 + off);
    float *pos = arg0->m_unk22470[arg0->m_unk22530].m_unk0C;
    cam->m_unk40.m_x = pos[0];
    cam->m_unk40.m_y = pos[1];
    cam->m_unk40.m_z = pos[2];
    cam->m_unk90 = 1;

    float *rot = arg0->m_unk22470[arg0->m_unk22530].m_unk18;
    cam->m_unk50.m_x = rot[0];
    cam->m_unk50.m_y = rot[1];
    cam->m_unk50.m_z = rot[2];
    cam->normalizeRot();
    cam->m_unk90 = 1;
    cam->m_fov = arg0->m_unk22470[arg0->m_unk22530].m_unk24;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C621C);
#endif

extern "C" void func_001C6470(GamMan *arg0)
{
    register int i PS2_REG("$5") = 0;

    if (arg0->m_unk22540[0].m_val != -1.0f) {
        do {
            i++;
            if (i >= 3) {
                return;
            }
            register int v0 PS2_REG("$2") = i << 5;
            v0 += (int)arg0;
            if (reinterpret_cast<GamMan *>(v0)->m_unk22540[0].m_val == -1.0f) {
                break;
            }
        } while (1);
    }

    if (i < 3) {
        register char *dest PS2_REG("$3") = (char *)((i << 5) + (int)arg0);     // &arg0->m_unk22540[i]
        char *v0 = (char *)&D_006FBD80;
        unsigned int off = 0x2AAE0;
        v0 += off;
        unsigned int dest_off = 0x22540;
        dest += dest_off;
        *(GamElem22540 *)dest = *(GamElem22540 *)v0;
    }
}

extern "C" void func_001C651C(GamMan *arg0)
{
    register char *base PS2_REG("$18") = reinterpret_cast<char *>(arg0);
    register int i PS2_REG("$17") = 2;

    if (reinterpret_cast<GamMan *>(base)->m_unk22540[2].m_val == -1.0f) {
        do {
            i--;
            if (i < 0) {
                return;
            }
            if (reinterpret_cast<GamMan *>(base)->m_unk22540[i].m_val != -1.0f) {
                break;
            }
        } while (1);
    }

    if (i >= 0) {
        register unsigned int off PS2_REG("$16") = offsetof(GamMan, m_unk22540);
        char *p = (char *)&D_006E9840;
        char *target = base + i * (int)sizeof(GamElem22540);
        i = i * (int)sizeof(GamElem22540) + off;
        target += off;
        func_00143D7C(p + (int)offsetof(MagSystem, m_scene), target, 0);
        reinterpret_cast<GamElem22540 *>(base + i)->m_val = -1.0f;
    }
}

// NON_MATCHING: 85/164 differ, 9 relocs differ (size 0x290, game 0x294), 12 edits
#ifdef NON_MATCHING
extern "C" void func_001C65E8(GamMan *arg0, int arg1)
{
    if (arg1 & 0x100000) {
        func_001C5F70(arg0, 0);
    }
    if (arg1 & 0x100004) {
        func_001C58C0(arg0, 0);
        func_001C58B8((GamMan *)arg0, 0);
        arg0->m_sysFlg &= ~0x10000;
        arg0->m_sysFlg2 &= ~0x08000000;
        if (!arg0->chkSysFlg2(0x1000)) {
            arg0->unsetSysFlg2(0x800);
        }
        if (arg0->m_pc != 0) {
            setPlayer__9MagSystemii(&D_006E9840, arg0->m_pcChrNo, arg0->m_unk21FF0);
            func_001D9F10((ACHRstat *)arg0->m_pc, 1);
            if (!arg0->chkSysFlg2(0x1000)) {
                char sp[32];
                func_001D544C((GamMan *)arg0, arg0->m_unk21FCC, (void *)sp, 1);
            }
        }
        if (arg0->m_pcEquipItemChrID != -1) {
            (D_006FE6A0 + arg0->m_pcEquipItemChrID)->setHide(false);
        }
        func_001C6A04(arg0);
        func_001C687C(arg0, arg0->m_unk21FCC);
        func_001E1920(arg0->getGamSnd(), 0, 0, 1);
    }
    if (arg1 & 0x100104) {
        if (arg0->m_inuMode == 1 && !arg0->chkSysFlg2(0x2000)) {
            func_00144334(1);
            if (arg0->m_dog != 0 && arg0->m_dogChrNo != -1) {
                func_0011825C__9MagSystemii(&D_006E9840, arg0->m_dogChrNo, 0);
                func_001D9F10((ACHRstat *)arg0->m_dog, 1);
            }
        } else {
            arg1 &= ~0x100;
        }
    }
    if (arg1 & 0x80000) {
        func_0014457C(1);
    }
    arg0->m_sysFlg |= arg1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C65E8);
#endif

extern "C" void func_001C687C(GamMan *self, unsigned int theOID)
{
    if (func_001D046C((int)self, theOID) != 0 && ((theOID >> 28) & 3) == 1) {
        int attach = ((ObjStat *)func_001D2B8C(self, theOID))->get_attach_id();
        if (attach != -1) {
            ((SceneStub_C5A5C *)D_006FBD80)->setActorHide(func_001CBE38((int)self, attach), 0);
        }
        if (((theOID >> 23) & 0x1F) == 0) {
            if (self->m_unk22004 != 0 && func_001D046C((int)self, self->m_unk22004) != 0) {
                ((SceneStub_C5A5C *)D_006FBD80)->setActorHide(func_001CBE38((int)self, self->m_unk22004), 0);
            }
            if (self->m_unk22008 != 0 && func_001D046C((int)self, self->m_unk22008) != 0) {
                ((SceneStub_C5A5C *)D_006FBD80)->setActorHide(func_001CBE38((int)self, self->m_unk22008), 0);
            }
        }
    }
}

extern "C" void func_001C6A04(GamMan *arg0)
{
    func_00163AB8(&D_007B2140, &arg0->m_unk22004, &arg0->m_unk22008);
}

extern "C" void func_001C6A40(GamMan *self, unsigned int flags)
{
    if (flags & 0x100000) {
        func_001C5E1C(self, -1);
    }
    if (flags & 0x100004) {
        self->m_sysFlg |= 0x10000;
        self->m_sysFlg2 = (self->m_sysFlg2 | 0x800) & 0xFFF7FFFF;
        func_001C58C0(self, 1);
        func_001C58B8((GamMan *)self, 1);
        if (self->m_pc != 0) {
            func_001CB24C((GamMan *)self, -1);
        }
    }
    if (flags & 0x100104) {
        func_00144334(0);
        if (self->m_dog != 0) {
            if (func_0010A834__8DogActor((char *)&D_006FE6A0 + self->m_dogChrNo * 0x4D0) == 0) {
                func_001F5E48(self->m_unk21FD0, 1, -1, 0x100, 0.016666666f, 32769.0f);
            }
            func_001CB384((GamMan *)self, -1);
        }
    }
    if (flags & 0x80000) {
        func_0014457C(0);
    }
    if (flags & 0x200000) {
        ObjStat *dog = self->m_dog;
        if (dog != 0) {
            func_001D95C4((ObjStat *)dog, 0);
            self->m_dog->m_flg &= 0xEFFFFFFF;
        }
    }
    self->m_sysFlg &= ~flags;
}

extern "C" int func_001C6C28(GamMan *arg0)
{
    return arg0->m_unk21F7C;
}

// NON_MATCHING: 2/24 differ, 2 edits
#ifdef NON_MATCHING
extern "C" int func_001C6C38(GamMan *self)
{
    register int map PS2_REG("$5") = self->m_unk21F7C;
    register int missing PS2_REG("$2") = -1;
    if (map == missing) {
        return missing;
    }
    register unsigned int flags PS2_REG("$2") = self->m_sysFlg2;
    flags &= 0x2000;
    if (flags != 0) {
        goto unavailable;
    }
    {
        register GamTrgMapInfo *info PS2_REG("$3") =
            reinterpret_cast<GamTrgMapInfo *>(func_0017EA44(&D_00298EE0, map));
        if (info != 0) {
            return info->m_unk1C;
        }
    }
unavailable:
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C6C38);
#endif

extern "C" int func_001C6C98(GamMan *arg0)
{
    return arg0->m_playTime + ((unsigned int) (int)arg0->m_vcount / 1800U);
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB920);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB930);

extern "C" void func_001C6CCC(GamMan *arg0, int arg1, void *arg2)
{
    switch (arg1) {
    case 1:
        *(unsigned int *)arg2 = arg0->m_sysFlg;
        break;
    case 2:
        *(unsigned int *)arg2 = arg0->m_vcount;
        break;
    case 4:
        *(unsigned short *)arg2 = arg0->m_chapter;
        break;
    case 3:
        *(int *)arg2 = func_001C6C98(arg0);
        break;
    case 5:
        *(int *)arg2 = arg0->m_unk21F7C;
        break;
    case 6:
        *(int *)arg2 = arg0->m_unk21F80;
        break;
    case 7:
        *(int *)arg2 = arg0->m_unk21F68;
        break;
    case 8:
        *(int *)arg2 = arg0->m_cameraMode;
        break;
    case 9:
        *(int *)arg2 = arg0->m_pcChrNo;
        break;
    case 10:
        *(int *)arg2 = arg0->m_dogChrNo;
        break;
    case 11:
        *(int *)arg2 = arg0->m_murderChrNo;
        break;
    case 12:
        *(ACHRstat **)arg2 = arg0->m_pc;
        break;
    case 13:
        *(ACHRstat **)arg2 = arg0->m_dog;
        break;
    case 14:
        *(ACHRstat **)arg2 = arg0->m_murder;
        break;
    case 15:
        *(unsigned short *)arg2 = arg0->m_unk22218;
        break;
    case 16:
        *(int *)arg2 = arg0->m_unk21F9C;
        break;
    case 17:
        *(int *)arg2 = arg0->m_unk21F8C;
        break;
    case 18:
        *(int *)arg2 = arg0->m_unk21F90;
        break;
    case 19:
        *(int *)arg2 = arg0->m_unk21F94;
        break;
    case 20:
        *(int *)arg2 = arg0->m_unk21F98;
        break;
    case 21:
        *(int **)arg2 = &arg0->m_unk21F8C;
        break;
    case 22:
        *(float *)arg2 = arg0->m_unk21FBC[0];
        break;
    case 23:
        *(float *)arg2 = arg0->m_unk21FBC[1];
        break;
    case 25:
        *(int *)arg2 = arg0->m_findTargetItem;
        break;
    case 26:
        *(int *)arg2 = arg0->m_pcEquipItem;
        break;
    case 28:
        *(int *)arg2 = arg0->m_unk04;
        break;
    }
}

extern "C" void func_001C6F08(GamMan *arg0, int arg1, void *arg2)
{
    switch (arg1) {
    case 17:
        arg0->m_unk21F8C = *(int *)arg2;
        break;
    case 18:
        arg0->m_unk21F90 = *(int *)arg2;
        break;
    case 19:
        arg0->m_unk21F94 = *(int *)arg2;
        break;
    case 20:
        arg0->m_unk21F98 = *(int *)arg2;
        break;
    case 22:
        arg0->m_unk21FBC[0] = *(float *)arg2;
        break;
    case 23:
        arg0->m_unk21FBC[1] = *(float *)arg2;
        break;
    case 24:
        arg0->m_unk21FBC[2] = *(float *)arg2;
        break;
    case 27:
        arg0->m_unk21F54 = *(int *)arg2;
        break;
    case 28:
        arg0->m_unk04 = *(int *)arg2;
        break;
    }
}

extern "C" int func_001C6FE0(GamMan *arg0, int arg1, int arg2, int arg3)
{
    unsigned int ret = 0;
    int stat = (arg3 != -1) ? arg3 : arg0->getCurStat();
    if ((unsigned int)arg2 < 0x10U) {
        switch (arg2) {
        case 0:
        case 1:
        case 3:
            {
                unsigned int val = ((stat & 3) << 30) | ((arg0->m_unk21F7C & 0x7F) << 16);
                val |= ((arg2 & 0x1F) << 23);
                val |= 0x10000000;
                ret = val | arg0->m_unk225F4[1];
                while (func_001D046C((int)arg0, ret) != 0) {
                    ret--;
                }
                arg0->m_unk225F4[1] = (ret & 0x2FF) - 1;
            }
            break;
        case 2:
            {
                unsigned int val = ((stat & 3) << 30) | ((arg0->m_unk21F7C & 0x7F) << 16);
                val |= ((arg2 & 0x1F) << 23);
                val |= 0x10000000;
                ret = val | arg0->m_unk225F4[0];
                while (func_001D046C((int)arg0, ret) != 0) {
                    ret--;
                }
                arg0->m_unk225F4[0] = (ret & 0x2FF) - 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            {
                unsigned int hi = ((stat & 3) << 30) | ((arg0->m_unk21F7C & 0x7F) << 16);
                unsigned int lo = ((arg2 & 0x1F) << 23) | ((arg1 & 3) << 28);
                hi |= lo;
                ret = hi | arg0->m_unk225F4[2];
                while (func_001D046C((int)arg0, ret) != 0) {
                    ret--;
                }
                arg0->m_unk225F4[2] = (ret & 0x2FF) - 1;
            }
            break;
        case 13:
            {
                unsigned int val = ((stat & 3) << 30) | ((arg2 & 0x1F) << 23);
                val |= ((arg0->m_unk21F7C & 0x7F) << 16);
                ret = val | arg0->m_unk225F4[3];
                while (func_001E0D70(arg0->m_trg, ret) != 0) {
                    ret--;
                }
                arg0->m_unk225F4[3] = (ret & 0x2FF) - 1;
            }
            break;
        case 10:
        case 11:
        case 12:
        case 14:
        case 15:
            {
                int id = arg0->m_unk225F4[3];
                unsigned int val = ((stat & 3) << 30) | ((arg2 & 0x1F) << 23);
                arg0->m_unk225F4[3] = id - 1;
                val |= ((arg0->m_unk21F7C & 0x7F) << 16);
                ret = val | id;
            }
            break;
        }
    }
    return ret;
}

extern "C" void func_001C7210(GamMan *arg0, unsigned int arg1, unsigned short arg2, int arg3)
{
    switch (arg1) {
    case 0:
        break;
    case 1:
        func_00118880__9MagSystemii(&D_006E9840, 0, 0, 0);
        break;
    case 2:
        if (arg0->m_pcChrNo == -1) {
            func_00118880__9MagSystemii(&D_006E9840, 2, 0, 0);
        } else {
            func_00118880__9MagSystemii(&D_006E9840, 2, arg0->m_cameraTarget, 0);
        }
        arg0->m_unk21F74 = -1;
        arg0->m_sysFlg &= ~0x20000;
        break;
    case 3:
        func_00118880__9MagSystemii(&D_006E9840, 3, 0, 0);
        break;
    case 4:
        if (arg2 >= func_001C7494((GamMan *)&D_007812C0)) {
            return;
        }
        {
            int val = (arg0->m_unk1D300 << 8) | arg2;
            arg0->m_unk21F78 = val;
            int sp[3];
            sp[0] = -1;
            sp[1] = -1;
            sp[2] = arg0->m_cameraTarget;
            if (arg0->m_unk21F74 != val) {
                func_00118880__9MagSystemii(&D_006E9840, 4, val, sp);
                arg0->m_unk21F74 = arg0->m_unk21F78;
                arg0->m_sysFlg &= ~0x20000;
            } else {
                arg0->m_sysFlg |= 0x20000;
            }
        }
        break;
    case 5:
        if (arg2 >= func_001C7494((GamMan *)&D_007812C0)) {
            return;
        }
        {
            int val = (arg0->m_unk1D300 << 8) | arg2;
            arg0->m_unk21F78 = val;
            int sp[3];
            sp[2] = arg0->m_cameraTarget;
            sp[0] = -1;
            sp[1] = -1;
            func_00118880__9MagSystemii(&D_006E9840, 5, val, sp);
            arg0->m_unk21F74 = -1;
            arg0->m_sysFlg &= ~0x20000;
        }
        break;
    case 6:
        break;
    }
    arg0->m_cameraMode = arg1;
}

extern "C" int func_001C7494(GamMan *arg0)
{
    unsigned int no = arg0->m_unk1D300;
    if (no >= 4) {
        ror_assert((const char *)("mag/magscene.h"), 0x330, (const char *)("no >= 0 && no < MAX_MAP_MODEL"));
    }
    return D_007257B8[no].val;
}

extern "C" void func_001C7500(GamMan *arg0, int arg1)
{
    char *snd = (char *)&D_007B2580;
    func_0017F5E8((SndMan *)snd, 8);
    func_00180B30(reinterpret_cast<SndMan *>(snd), 0xB);
    func_00180B30(reinterpret_cast<SndMan *>(snd), 0x20);
    func_00180B30(reinterpret_cast<SndMan *>(snd), 0x40);

    char *base = (char *)&D_007812C0;
    int off = 0x18E00;
    func_001E4540(reinterpret_cast<GamSndMan *>(base + off), reinterpret_cast<char *>(arg1), 0);
    func_001C772C((GamMan *)base, 0xA00, 1);
    (*(int *)&arg0->m_sysFlg2) |= 0x1000000;
}

extern "C" void func_001C75BC(GamMan *arg0, int arg1)
{
    char *snd = (char *)&D_007B2580;
    func_0017F5E8((SndMan *)snd, 8);
    func_00180B30(reinterpret_cast<SndMan *>(snd), 0x20);
    func_00180B30(reinterpret_cast<SndMan *>(snd), 0x40);

    char *base = (char *)&D_007812C0;
    int off = 0x18E00;
    func_001E4540(reinterpret_cast<GamSndMan *>(base + off), reinterpret_cast<char *>(arg1), 0);
    func_001C772C((GamMan *)base, 0xA00, 1);
    (*(int *)&arg0->m_sysFlg2) |= 0x2000000;
}

extern "C" void func_001C766C(GamMan *arg0)
{
    func_0017F5E8((SndMan *)&D_007B2580, 8);
    func_00180B30(reinterpret_cast<SndMan *>(&D_007B2580), 0x1F);
    func_001C2848(arg0, arg0->m_chapter, 1);
}

extern "C" void func_001C76CC(GamMan *arg0)
{
    func_0017F5E8((SndMan *)&D_007B2580, 8);
    func_00180B30(reinterpret_cast<SndMan *>(&D_007B2580), 0xC);
    func_001C2848(arg0, arg0->m_chapter, 0);
}

extern "C" void func_001C772C(GamMan *self, unsigned short item, int useEquipped)
{
    static const char path6401[] = "data/snd/xv/6401.se";
    static const char bank6401[] = "6401.se";
    static const char path6402[] = "data/snd/xv/6402.se";
    static const char bank6402[] = "6402.se";
    static const char path6405[] = "data/snd/xv/6405.se";
    static const char bank6405[] = "6405.se";
    static const char path6406[] = "data/snd/xv/6406.se";
    static const char bank6406[] = "6406.se";
    static const char path6403[] = "data/snd/xv/6403.se";
    static const char bank6403[] = "6403.se";
    static const char path6404[] = "data/snd/xv/6404.se";
    static const char bank6404[] = "6404.se";
    static const char path6408[] = "data/snd/xv/6408.se";
    static const char bank6408[] = "6408.se";
    static const char path6407[] = "data/snd/xv/6407.se";
    static const char bank6407[] = "6407.se";

    int itemID = item;
    void *buffer = D_006E9800.alloc(0x18040, D_002FB3C8, 0x11DD, 0, 1);
    if (useEquipped != 0) {
        itemID = self->m_pcEquipItem;
    }

    const char *path;
    const char *bank;
    switch (itemID) {
    case 0xA36:
    case 0xA37:
    case 0xA40:
    case 0xA41:
    case 0xAFD:
    case 0xAFE:
    case 0xAFF:
    case 0xB00:
    case 0xB01:
        path = path6401;
        bank = bank6401;
        break;
    case 0xB33:
        path = path6401;
        bank = bank6401;
        break;
    case 0xA38:
        path = path6402;
        bank = bank6402;
        break;
    case 0xB35:
        path = path6402;
        bank = bank6402;
        break;
    case 0xA39:
    case 0xA44:
        path = path6405;
        bank = bank6405;
        break;
    case 0xB32:
        path = path6405;
        bank = bank6405;
        break;
    case 0xA3A:
        path = path6406;
        bank = bank6406;
        break;
    case 0xA3C:
        path = path6404;
        bank = bank6404;
        break;
    case 0xA3D:
    case 0xB25:
        path = path6408;
        bank = bank6408;
        break;
    case 0xB36:
        path = path6408;
        bank = bank6408;
        break;
    case 0xA3E:
    case 0xA43:
        path = path6407;
        bank = bank6407;
        break;
    case 0xA3B:
    case 0xB27:
    case 0xB31:
    case 0xB34:
        path = path6403;
        bank = bank6403;
        break;
    default:
        path = D_002FB438;
        bank = D_002FB418;
        break;
    }

    FileReader reader;
    FileReadReq req;
    int readFlag = 1;
    req.m_name = path;
    req.m_buf = buffer;
    req.m_size = 0x18000;
    req.m_unk08 = readFlag;
    req.m_unk20 = readFlag;
    req.m_unk14 = 0;
    req.m_offset = 0;
    reader.func_001BE524(&req, 0);
    func_001E4458(self->getGamSnd(), const_cast<char *>(bank), buffer, 0);
    heapFree(buffer);
}

// NON_MATCHING: 67/173 differ, 7 relocs differ (size 0x2B4, game 0x2B8), 19 edits
#ifdef NON_MATCHING
extern "C" void func_001C7A4C(GamMan *arg0, unsigned short arg1)
{
    if (arg1 == 0xA3E || arg1 == 0xA43) {
        func_001C8598(arg0, arg1, arg0->m_unk1D200);
    }
    if (arg0->m_pcEquipItem != arg1) {
        arg0->m_sysFlg2 |= 0x200000;
    }
    arg0->m_pcEquipItem = arg1;
    func_001CB4F0(arg0, 0x32, &arg1);
    float pos[4];
    memset((void *)pos, 0, sizeof(pos));
    register int neg1 PS2_REG("$17") = -1;
    if (arg0->m_pcEquipItemChrID != neg1) {
        func_001CCC30(arg0, arg0->m_pcEquipItemOID);
    }
    if (arg1 == 0xA00) {
        if (arg0->m_pcEquipItemOID != 0) {
            func_001CCC30(arg0, arg0->m_pcEquipItemOID);
            arg0->m_pcEquipItemOID = 0;
            arg0->m_pcEquipItemChrID = neg1;
        }
    } else {
        arg0->m_pcEquipItemOID = func_001F6578(arg1, pos, pos);
        arg0->m_pcEquipItemChrID = func_001CBE38((int)&D_007812C0, arg0->m_pcEquipItemOID);
        SceneStub_C7A4C *scene = (SceneStub_C7A4C *)D_006FBD80;
        int node = scene->m_actor[arg0->m_pcChrNo].getNodeIndexByName("p_hn_r");
        func_001331F4(D_006FBD80, arg0->m_pcEquipItemChrID, 2, 0, 0, 0, 0.016666694f);
        attachActor__9MagSystemiii(&D_006E9840, arg0->m_pcEquipItemChrID, arg0->m_pcChrNo, node);
        if (arg0->m_pcEquipItem == 0xA3E || arg0->m_pcEquipItem == 0xA43) {
            arg0->m_unk1D200 = func_001C8508(arg0, arg0->m_pcEquipItem);
        }
    }
    if (*(unsigned long long *)&arg0->m_sysFlg & (0x8001ULL << 38)) {
        func_001C772C((GamMan *)arg0, arg1, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C7A4C);
#endif

extern "C" void func_001C7D04(GamMan *arg0, int arg1)
{
    int found = 0;
    int i = 0;
    int *p = arg0->m_unk1F240;
    int *start = p;

    while (1) {
        int val = *p++;
        if (val != 0) {
            if (val == arg1) {
                found = 1;
            }
        }
        i++;
        if (i >= 0x169 || found != 0) {
            break;
        }
    }

    if (found == 0) {
        p = start;
        i = 0;
        if (*p != 0) {
            do {
                p++;
                i++;
                if (*p == 0) {
                    break;
                }
            } while (i < 0x169);
        }
        *p = arg1;
    }

    func_001CCC30(arg0, arg1);
}

extern "C" int func_001C7DA8(GamMan *self, int theValue)
{
    int *p = self->m_unk1F240;

    for (int i = 0; i < 0x169; i++) {
        if (*p == theValue) {
            return 1;
        }
        p++;
    }
    return 0;
}

extern "C" void func_001C7DEC(GamMan *arg0)
{
    int var_a0;
    int var_v1;

    var_v1 = (int)arg0->m_unk1F240;
    var_a0 = 0x168;
    do {
        if (((unsigned int) (*(unsigned int *)(var_v1)) >> 0x1E) != 0) {
            (*(unsigned int *)(var_v1)) = 0;
        }
        var_a0 -= 1;
        var_v1 += 4;
    } while (var_a0 >= 0);
}

extern "C" int func_001C7E28(int arg0, int arg1)
{
    return (int)&D_002B8F50 + ((arg1 & 0xFFFF) << 9);
}

INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C7E40);

// NON_MATCHING: 51/58 differ, 53 edits
#ifdef NON_MATCHING
extern "C" void func_001C812C(GamMan *self, int index, const GamItem *item)
{
    GamItem entry = *item;
    const GamUnq200 *record = reinterpret_cast<const GamUnq200 *>(entry.m_unq);
    if (record->m_flg & 0x20000) {
        GamItem *p = self->m_itemHave.m_begin;
        GamItem *end = self->m_itemHave.m_end;
        for (int i = 0; p != end; ++p, ++i) {
            if (p->m_uid == entry.m_uid) {
                p->m_num += entry.m_num;
                if (p->m_num >= 100) {
                    p->m_num = 99;
                }
                if (index == i) {
                    return;
                }
                entry.m_uid = 0xA00;
                break;
            }
        }
    }
    self->m_itemHave.m_begin[index] = entry;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C812C);
#endif

extern "C" void func_001C8214(GamMan *arg0, int arg1)
{
    // m_itemHave.m_begin[arg1], kept as a byte offset: indexing the GamItem
    // array reloads m_begin in another register order.
    char **vec = (char **)((char *)&arg0->m_itemHave.m_begin);
    int off = arg1 * 0x10;
    if (((Item1A6C0 *)(*vec + off))->unk8 == arg0->m_pcEquipItem) {
        func_001C7A4C(arg0, 0xA00);
    }
    if (((Item1A6C0 *)(*vec + off))->unk8 == arg0->m_findTargetItem) {
        func_001C9784(arg0, 0xA00);
    }
    Item1A6C0 tmp(gamSub22220(), 0xA00);
    *(Item1A6C0 *)(*vec + off) = tmp;
}

extern "C" void func_001C82F8(GamMan *self, unsigned short theUID, int theOne)
{
    if (theUID == self->getPcEquipItem()) {
        func_001C7A4C(self, 0xA00);
    }
    if (theUID == self->getFindTargetItem()) {
        func_001C9784(self, 0xA00);
    }
    for (int i = 0; i < 12; i++) {
        int off = i * 0x10;
        if (((GamItem *)((char *)self->getItemHavePtr()->m_begin + off))->m_uid == theUID) {
            if (func_001DD00C(self->m_unq, theUID, 0x20000) != 0) {
                if (((GamItem *)((char *)self->getItemHavePtr()->m_begin + off))->m_num >= 2) {
                    ((GamItem *)((char *)self->getItemHavePtr()->m_begin + off))->m_num--;
                    return;
                }
            }
            ((GamItem *)((char *)self->m_itemHave.m_begin + off))->m_uid = 0xA00;
            if (theOne != 0) {
                return;
            }
        }
    }
}

extern "C" void func_001C8414(int arg0, int arg1)
{
    int temp_s1;

    temp_s1 = arg1 & 0xFFFF;
    func_001C82F8((GamMan *)arg0, temp_s1, 0);
    func_001C94D8((GamMan *)arg0, temp_s1, 0);
}

// NON_MATCHING: 17/43 differ (size 0xAC, game 0xAC), 17 edits
#ifdef NON_MATCHING
extern "C" void func_001C845C(GamMan *arg0)
{
    GamItemHave *have = &arg0->m_itemHave;
    GamItem *end = have->m_end;
    GamItem *buf = have->m_buf;
    GamItem *p = have->m_begin;
    GamItem item;
    GamItem **out;
    int i;

    if (p != end) {
        p++;
        do {
            asm volatile("" ::: "memory");
        } while (++p != end);
    }
    have->m_max = 0xC;
    i = 0xB;
    have->m_end = buf;
    item.m_uid = 0xA00;
    have->m_begin = buf;
    out = &arg0->m_itemHave.m_end;
    do {
        GamItem *dst;
        i--;
        dst = *out;
        *dst = item;
        *out = dst + 1;
    } while (i >= 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C845C);
#endif

extern "C" int func_001C8508(GamMan *arg0, unsigned short arg1)
{
    int temp_v0;
    int var_a2;
    GamItem *temp_v1;

    var_a2 = 0;
loop_1:
    temp_v0 = var_a2 * sizeof(GamItem);
    var_a2 += 1;
    temp_v1 = (GamItem *)((char *)arg0->m_itemHave.m_begin + temp_v0);
    if (temp_v1->m_uid == (arg1 & 0xFFFF)) {
        return (int) temp_v1->m_num;
    }
    if (var_a2 >= 0xC) {
        return 0;
    }
    goto loop_1;
}

extern "C" int func_001C854C(GamMan *self)
{
    for (int i = 0; i < 0xC; i++) {
        register GamItem *base PS2_REG("$3") = self->m_itemHave.m_begin;
        register int stride PS2_REG("$4") = i * sizeof(GamItem);
        GamItem *item = reinterpret_cast<GamItem *>(reinterpret_cast<char *>(base) + stride);
        if (item->m_uid == self->m_pcEquipItem) {
            return i;
        }
    }
    return -1;
}

// NON_MATCHING: 18/25 differ (size 0x64, game 0x6C), 9 edits
#ifdef NON_MATCHING
extern "C" void func_001C8598(GamMan *self, unsigned short uid, int)
{
    self->m_unk1D204 = 0;
    int index = 0;
    do {
        register unsigned int address PS2_REG("$7") = offsetof(GamMan, m_itemHave);
        address += reinterpret_cast<unsigned int>(self);
        register int stride PS2_REG("$8") = index * sizeof(GamItem);
        register GamItem *first PS2_REG("$2") = reinterpret_cast<GamItemHave *>(address)->m_begin;
        ++index;
        register GamItem *item PS2_REG("$3") =
            reinterpret_cast<GamItem *>(reinterpret_cast<char *>(first) + stride);
        if (item->m_uid == uid) {
            self->m_unk1D204 = item;
            register GamItem *selected PS2_REG("$2") = item;
            self->m_unk1D200 = selected->m_num;
        }
    } while (index < 12);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C8598);
#endif

// NON_MATCHING: 53/53 differ (size 0xD4, game 0x108), 107 edits
#ifdef NON_MATCHING
extern "C" int func_001C8604(GamMan *self, int *count)
{
    int matches = 0;
    int minimum = 1000;
    int best = 0;
    unsigned short equipped = self->m_pcEquipItem;
    if (self->m_unk1D200 != 6 && (equipped == 0xA3E || equipped == 0xA43)) {
        bool secondKind = equipped != 0xA3E;
        for (int i = 0; i < 12; ++i) {
            GamItem &item = self->m_itemHave.m_begin[i];
            if ((!secondKind && item.m_uid == 0xA42) || (secondKind && item.m_uid == 0xA3F)) {
                int quantity = item.m_num;
                ++matches;
                if (quantity < minimum) {
                    minimum = quantity;
                    best = i;
                }
            }
        }
        if (matches != 0) {
            if (count != 0) {
                *count = matches;
            }
            return best + 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C8604);
#endif

// NON_MATCHING: 124/157 differ, 2 relocs differ (size 0x274, game 0x280), 35 edits
#ifdef NON_MATCHING
extern "C" int func_001C870C(GamMan *arg0, int arg1)
{
    int i = 0;
    int sp = 0;
    int idx = func_001C8604(arg0, &sp);

    if (idx == 0) {
        return 0;
    }

    int isPistol = (arg0->m_pcEquipItem != 0xA3E);
    if (arg1 != -1) {
        GamItemHave *have = arg0->getItemHavePtr();
        if (have->m_begin[arg1].m_uid != 0xA3F) {
            return 0;
        }
        int sum = arg0->m_unk1D200 + have->m_begin[arg1].m_num;
        if (sum >= 7) {
            int rem = sum - 6;
            arg0->m_unk1D200 = 6;
            have->m_begin[arg1].m_num = rem;
        } else {
            arg0->m_unk1D200 = sum;
            func_001C8214(arg0, arg1);
        }
    } else {
        GamItemHave *have = arg0->getItemHavePtr();
        int slot = idx - 1;
        int sum = arg0->m_unk1D200 + have->m_begin[slot].m_num;
        if (sum >= 7) {
            int rem = sum - 6;
            arg0->m_unk1D200 = 6;
            have->m_begin[slot].m_num = rem;
        } else {
            arg0->m_unk1D200 = sum;
            func_001C8214(arg0, slot);
            if (arg0->m_unk1D200 < 6) {
                do {
                    if ((!isPistol && arg0->m_itemHave.m_begin[i].m_uid == 0xA42) ||
                        (isPistol == 1 && arg0->m_itemHave.m_begin[i].m_uid == 0xA3F)) {
                        GamItemHave *have2 = arg0->getItemHavePtr();
                        int sum2 = arg0->m_unk1D200 + have2->m_begin[i].m_num;
                        if (sum2 >= 7) {
                            int rem2 = sum2 - 6;
                            arg0->m_unk1D200 = 6;
                            have2->m_begin[i].m_num = rem2;
                        } else {
                            arg0->m_unk1D200 = sum2;
                            func_001C8214(arg0, i);
                            break;
                        }
                    }
                    i++;
                } while (i < 0xC);
            }
        }
    }

    if (arg0->m_unk1D204 != 0) {
        arg0->m_unk1D204->m_num = arg0->m_unk1D200;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C870C);
#endif

extern "C" int func_001C898C(GamMan *arg0)
{
    return arg0->m_unk1D200;
}

extern "C" void func_001C899C(GamMan *arg0)
{
    int temp_v0;
    GamItem *temp_v1;

    temp_v0 = arg0->m_unk1D200;
    if (temp_v0 > 0) {
        temp_v1 = arg0->m_unk1D204;
        arg0->m_unk1D200 = (int) (temp_v0 - 1);
        if (temp_v1 != 0) {
            temp_v1->m_num = temp_v1->m_num - 1;
        }
    }
}

extern "C" int func_001C89E4(GamMan *arg0)
{
    int var_a2 = 0;
    int var_a1 = 0;

loop_1:
    GamItem *begin = arg0->m_itemHave.m_begin;
    int temp_v1 = var_a1 * sizeof(GamItem);
    var_a1 += 1;
    GamItem *item = (GamItem *)((char *)begin + temp_v1);
    unsigned short val = item->m_uid;
    int diff = val ^ 0xA00;
    if (diff != 0) {
        var_a2++;
    }
    if (var_a1 < 0xC) {
        goto loop_1;
    }
    return var_a2;
}

// NON_MATCHING: 33/42 differ (size 0xA8, game 0xC0), 27 edits
#ifdef NON_MATCHING
extern "C" int func_001C8A28(void *game, int uid, int includeStock)
{
    GamMan *self = static_cast<GamMan *>(game);
    unsigned short target = uid;
    for (int i = 0; i < 12; ++i) {
        if (self->m_itemHave.m_begin[i].m_uid == target) {
            return 1;
        }
    }
    if (includeStock != 0) {
        GamList<GamItemStock>::iterator it = self->m_itemStock.begin();
        GamList<GamItemStock>::iterator end = self->m_itemStock.end();
        while (it != end) {
            if ((*it).m_item.m_uid == target) {
                return 1;
            }
            ++it;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C8A28);
#endif

extern "C" int func_001C8AE8(GamMan *self, unsigned short theUID, int theStock)
{
    int count = 0;

    for (int i = 0; i < 12; i++) {
        if (itemAt_8AE8(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid == theUID) {
            if (func_001DD00C(self->m_unq, itemAt_8AE8(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid, 0x20000) != 0) {
                count += itemAt_8AE8(self->getItemHavePtr()->m_begin, i * 0x10)->m_num;
            } else {
                count++;
            }
        }
    }

    if (theStock != 0) {
        GamList<GamItemStock>::iterator it;
        GamList<GamItemStock>::iterator last;
        GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_item.m_uid == theUID) {
                if (func_001DD00C(self->m_unq, (*it).m_item.m_uid, 0x20000) != 0) {
                    count += (*it).m_item.m_num;
                } else {
                    count++;
                }
            }
            ++it;
        }
    }

    return count;
}

extern "C" int func_001C8C50(GamMan *self)
{
    register int slot PS2_REG("$5") = 0;
    register GamItem *items PS2_REG("$2") = self->m_itemHave.m_begin;
    if (items->m_uid != 0xA00) {
        do {
            if (++slot >= 12) {
                break;
            }
            register int stride PS2_REG("$6") = slot * sizeof(GamItem);
            items = self->m_itemHave.m_begin;
            GamItem *item = reinterpret_cast<GamItem *>(reinterpret_cast<char *>(items) + stride);
            if (item->m_uid == 0xA00) {
                break;
            }
        } while (true);
    }
    return slot < 12;
}

static inline GamItem *itemAt(GamItem *base, int off)
{
    return (GamItem *)((char *)base + off);
}

extern "C" int func_001C8CA4(GamMan *self, unsigned int theOID, unsigned short theUID)
{
    unsigned short sp0 = 0;

    if (theUID != 0) {
        sp0 = theUID;
    } else if (func_001D046C((int)self, theOID) != 0) {
        func_001D1C80(self, theOID, 2, &sp0);
    }

    int i;
    for (i = 0; i < 12; i++) {
        if (itemAt(self->m_itemHave.m_begin, i * 0x10)->m_uid == 0xA00) {
            break;
        }
        if (itemAt(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid == sp0 && itemAt(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid != 0) {
            if (func_001DD00C(self->m_unq, sp0, 0x20000) != 0) {
                if (itemAt(self->getItemHavePtr()->m_begin, i * 0x10)->m_num < 99) {
                    return 1;
                }
            }
        }
    }
    return i < 12;
}

// NON_MATCHING: 15/17 differ, 1 reloc differs (size 0x44, game 0x4C), 7 edits
#ifdef NON_MATCHING
extern "C" int func_001C8DC8(GamMan *self, unsigned int oid)
{
    unsigned int kind = (oid >> 23) & 0x1F;
    ObjStat *object = func_001D2BA8(self, oid);
    if (kind != 5) {
        return 0;
    }
    return (object->m_flg & 0x100000) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C8DC8);
#endif

extern "C" int func_001C8E14()
{
    return 0;
}

extern "C" void func_001C8E1C(int arg0, int arg1)
{
    func_001DCD38((void *)(arg0 + 0x22220), func_001CBEDC(reinterpret_cast<GamMan *>(arg0), arg1), 4);
    func_001D10D0((GamMan *)arg0, arg1, 2);
    func_001D1410((GamMan *)arg0, arg1, 1);
    if (func_001C96C8(reinterpret_cast<GamMan *>(arg0), arg1) != 0) {
        func_001CB8E4(arg0, arg1, 0x32, 0);
    }
}

extern "C" void func_001C8EAC(void) {
}

extern "C" void func_001C8EB4(char *arg0, int arg1, int arg2)
{
    int sp0;
    unsigned short temp_s3 = arg1 & 0xFFFF;
    func_001DC48C(arg0 + 0x22220, temp_s3, 0xF, &sp0);
    int temp_s2 = loadModel__9MagSystemii(&D_006E9840, (unsigned short)sp0, -1);
    int temp_v0 = func_001C6FE0((GamMan *)(arg0), 2, 5, -1);
    func_001CC250(&D_007812C0, temp_s2, temp_v0, temp_s3, 0, 0);
    func_001CFBE4((int)&D_007812C0, temp_v0, arg2);
}

// Puts theNum (or one) of an item in the stock: on its pile when its record
// allows piling, else as a new entry. 1 when the stock or the pile is full.
extern "C" int func_001C8F7C(GamMan *self, unsigned short theUID, int theNum)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamItemStock item;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if ((unsigned int)list->size() < 0x14E) {
        if (func_001DD00C(self->m_unq, theUID, 0x20000) != 0) {
            it = list->begin();
            last = list->end();
            while (it != last) {
                if ((*it).m_item.m_uid == theUID) {
                    if (theNum != 0) {
                        (*it).m_item.m_num += theNum;
                    } else {
                        (*it).m_item.m_num++;
                    }
                    if ((*it).m_item.m_num >= 100) {
                        (*it).m_item.m_num = 99;
                        return 1;
                    }
                    return 0;
                }
                ++it;
            }
        }
        if (theNum != 0) {
            item.m_item.m_num = theNum;
        } else {
            item.m_item.m_num = 1;
        }
        if (item.m_item.m_num >= 100) {
            item.m_item.m_num = 99;
        }
        item.m_item.m_uid = theUID;
        item.m_item.m_unq = func_001DBFA0(self->m_unq, theUID);
        item.m_item.m_oid = func_001C6FE0(self, 2, 5, -1);
        self->m_itemStock.push_back(item);
    } else {
        return 1;
    }
    return 0;
}

// Adds an item to the stock: on top of one with the same uid when the item's
// record allows piling (at most 99), else as a new entry. 1 when it is full.
extern "C" int func_001C9198(GamMan *self, GamItemStock theItem)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if ((unsigned int)list->size() < 0x14E) {
        const GamUnq200 *record = reinterpret_cast<const GamUnq200 *>(theItem.m_item.m_unq);
        if (record->m_flg & 0x20000) {
            it = list->begin();
            last = list->end();
            while (it != last) {
                if ((*it).m_item.m_uid == theItem.m_item.m_uid) {
                    (*it).m_item.m_num += theItem.m_item.m_num;
                    if ((*it).m_item.m_num >= 100) {
                        (*it).m_item.m_num = 99;
                    }
                    return 0;
                }
                ++it;
            }
        }
        if ((unsigned int)self->getItemStockPtr()->size() >= 0x14E) {
            return 0;
        }
        self->getItemStockPtr()->push_back(theItem);
    } else {
        return 1;
    }
    return 0;
}

// NON_MATCHING: 28/105 differ, 28 edits
#ifdef NON_MATCHING
// Removes the stock entry of an item by its object id. 1 when it was there.
extern "C" int func_001C9334(GamMan *self, int theOID)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if (list->size() != 0) {
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_item.m_oid == theOID) {
                if (self->m_itemStock.size() == 1) {
                    self->m_itemStock.clear();
                    return 1;
                }
                it = self->m_itemStock.erase(it);
                return 1;
            }
            ++it;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C9334);
#endif

// Takes an item out of the stock by uid: one unit of a pile when theOne is
// set and its record allows piling, else the whole entry (every entry with
// that uid when theOne is 0). 1 when an entry was removed.
extern "C" int func_001C94D8(GamMan *self, unsigned short theUID, int theOne)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if (list->size() != 0) {
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_item.m_uid == theUID) {
                if (func_001DD00C(self->m_unq, theUID, 0x20000) != 0 && theOne != 0) {
                    if ((*it).m_item.m_num >= 2) {
                        (*it).m_item.m_num--;
                        return 0;
                    }
                }
                it = self->m_itemStock.erase(it);
                if (theOne != 0 || self->m_itemStock.size() == 0) {
                    return 1;
                }
            } else {
                ++it;
            }
        }
    }
    return 0;
}

// NON_MATCHING: 35/42 differ (size 0xA8, game 0xBC), 32 edits
#ifdef NON_MATCHING
extern "C" int func_001C96C8(GamMan *self, unsigned int oid)
{
    register unsigned int kind PS2_REG("$16") = (oid >> 23) & 0x1F;
    if (kind - 4 < 2) {
        ObjStat *object = func_001D2BA8(self, oid);
        if (object->m_chrID != -1) {
            if (kind == 4) {
                if (object->m_flg & 1) {
                    goto checkFlags;
                }
                return 1;
            }
checkFlags:
            if (!(object->m_flg & 0x200000)) {
                if (!(object->m_flg & 1)) {
                    if (!(object->m_flg & 0x10)) {
                        if (object->m_flg & 8) {
                            if (object->m_flg & 2) {
                                return 1;
                            }
                        }
                        return 0;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C96C8);
#endif

extern "C" void func_001C9784(GamMan *self, unsigned short theA)
{
    self->m_findTargetItem = theA;
    if (theA == 0xA00) {
        return func_00144500(0);
    }
    func_00144500(theA);
}

extern "C" int func_001C97C8(GamMan *arg0)
{
    return ((*(long *)&arg0->m_sysFlg) & (((long) 0x800 << 0x20) | 4)) == 4;
}

extern "C" int func_001C97F0(GamMan *arg0)
{
    if ((func_001C8A28(arg0, 0xAD0, 1) && func_001C6C38(arg0) == 0) ||
        (func_001C8A28(arg0, 0xAD1, 1) && func_001C6C38(arg0) == 2) ||
        (func_001C8A28(arg0, 0xAD2, 1) && func_001C6C38(arg0) == 1)) {
        if ((*reinterpret_cast<unsigned long long *>(&arg0->m_sysFlg) & 0x80000000004ULL) == 4) {
            return 1;
        }
    }
    return 0;
}

extern "C" void func_001C98B8(void) {
}

extern "C" int func_001C98C0(GamMan *self, int area)
{
    register DOOR_OBJ_HEAD *header PS2_REG("$7") = self->m_doorObjHead;
    DOOR_OBJ *door = self->m_doorObj;
    int i = 0;
    if (header->m_unk08 != 0) {
        do {
            if (door->m_unk28 == area || door->m_unk2C == area) {
                return 1;
            }
            ++door;
        } while (++i < header->m_unk08);
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBB78);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBB88);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBB98);

// NON_MATCHING: 65/188 differ (size 0x2F0, game 0x2FC), 29 edits
#ifdef NON_MATCHING
struct DoorInfo16 {
    int m_oid;
    float m_rotY;
    float m_pos[3];
    int m_side;
    int m_flg;
    int m_unk1C;
};
extern "C" int func_001C9920(GamMan *arg0, int arg1, int arg2, void *arg3, void *arg4)
{
    int ret = -1;
    DOOR_OBJ *p = arg0->m_doorObj;
    if (arg1 == -1) {
        return 0;
    }
    for (int i = 0; i < arg0->m_doorObjHead->m_unk08; i++, p++) {
            if (p->m_unk00 == arg1) {
                switch (arg2) {
                case 0:
                    ret = 0;
                    p->m_unk04 |= *(int *)arg3;
                    break;
                case 17:
                    ret = 0;
                    p->m_unk04 = *(int *)arg3;
                    break;
                case 1:
                    ret = 0;
                    p->m_unk04 &= ~*(int *)arg3;
                    break;
                case 2:
                    ret = (p->m_unk04 & *(int *)arg3) != 0;
                    break;
                case 4:
                    ret = 0;
                    p->m_unk0C = *(int *)arg3;
                    break;
                case 5:
                    *(int *)arg3 = p->m_unk0C;
                    ret = 0;
                    break;
                case 6:
                    *(int *)arg3 = p->m_unk28;
                    ret = 0;
                    break;
                case 7:
                    *(int *)arg3 = p->m_unk2C;
                    ret = 0;
                    break;
                case 8:
                    *(DoorVec4 *)arg3 = p->m_unk10;
                    ret = 0;
                    break;
                case 9:
                    ret = 0;
                    p->m_unk08 = *(int *)arg3;
                    break;
                case 10:
                    *(int *)arg3 = p->m_unk08;
                    ret = 0;
                    break;
                case 11:
                    if (arg4 == 0) {
                        *(DoorVec4 *)arg3 = p->m_unk30[0];
                    } else {
                        *(DoorVec4 *)arg3 = p->m_unk30[1];
                    }
                    break;
                case 12:
                    ((int *)arg3)[0] = p->m_unk28;
                    ((int *)arg3)[1] = p->m_unk2C;
                    break;
                case 13:
                    *(float *)arg3 = p->m_unk20;
                    break;
                case 14:
                    *(DoorVec4 *)arg3 = p->m_unk10;
                    break;
                case 15:
                    *(int *)arg3 = p->m_unk08;
                    break;
                case 16: {
                    ObjStat *obj = func_001D2C0C(arg0, arg1);
                    if (obj == 0) {
                        break;
                    }
                    DoorInfo16 info;
                    float rot[4];
                    func_001DB774((ObjStat *)obj, (float *)rot);
                    int side = (p->m_unk28 != arg0->m_unk21F7C);
                    info.m_side = side;
                    int off = side * sizeof(DoorVec4) + offsetof(DOOR_OBJ, m_unk30);
                    info.m_rotY = rot[1];
                    info.m_oid = obj->m_oid;
                    float *v = (float *)((char *)p + off);
                    info.m_pos[0] = v[0];
                    info.m_pos[1] = v[1];
                    info.m_pos[2] = v[2];
                    info.m_flg = p->m_unk04 & 0xF8;
                    *(DoorInfo16 *)arg3 = info;
                    break;
                }
                case 3:
                case 18:
                case 19:
                    break;
                }
                return ret;
            }
        }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C9920);
#endif

// NON_MATCHING: 3/129 differ, 3 edits
#ifdef NON_MATCHING
extern int D_00780D04;
extern int D_006E9848;
extern "C" void rxSndSetOutputMode(int);
extern "C" void func_001D3A38(GamMan *, int);
static inline void setMasterVolume(int level, int bias) { D_00780D04 = level + bias; }
extern "C" int func_001C9C1C(GamMan *self, unsigned int mode, int value)
{
    int pair[2];
    register GamSndMan *sound PS2_REG("$3");
    register GamSndMan *receiver PS2_REG("$4");
    register int left PS2_REG("$2");
    register int right PS2_REG("$3");
    register int channel PS2_REG("$5");
    register int zero PS2_REG("$8");
    register int unused PS2_REG("$9");
    switch (mode) {
    case 0: {
        register int level PS2_REG("$4") = value < 0 ? 0 : value;
        level = level < 9 ? level : 8;
        setMasterVolume((int)((float)level * 0.125f * 192.0f), 32);
        break;
    }
    case 1: {
        register int upper PS2_REG("$4") = 8;
        value = value < 0 ? 0 : value;
        register int level PS2_REG("$2") = value;
        level = level < 9 ? level : upper;
        self->m_unk21FA0 = (int)((float)level * 0.125f * 192.0f + 32.0f);
        func_001D3A38(self, self->m_unk22218);
        break;
    }
    case 2:
        value = value < 0 ? 0 : value;
        sound = self->getGamSnd();
        receiver = sound;
        channel = 8;
        value = value < 9 ? value : channel;
        self->m_unk21FA8 = value;
        channel = 15;
        zero = 0;
        unused = -1;
        left = sound->m_unk1598;
        right = sound->m_unk159C;
        goto apply;
    case 3:
        value = value < 0 ? 0 : value;
        sound = self->getGamSnd();
        receiver = sound;
        channel = 8;
        value = value < 9 ? value : channel;
        self->m_unk21FA4 = value;
        channel = 14;
        zero = 0;
        unused = -1;
        left = sound->m_unk1590;
        right = sound->m_unk1594;
apply:
        {
            register int argLeft PS2_REG("$6") = left;
            do { pair[0] = left; } while (0);
            func_001E6734(receiver, channel, argLeft, pair[1] = right, zero, unused);
        }
        break;
    case 4:
        *(int *)value = self->m_unk21FA8;
        break;
    case 5:
        *(int *)value = self->m_unk21FA4;
        break;
    case 6:
        self->m_unk21F8C = value;
        rxSndSetOutputMode(value != 1);
        break;
    case 7:
        int enabled = value != 0;
        self->m_unk21F90 = enabled;
        D_006E9848 = enabled;
        break;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001C9C1C);
#endif

extern "C" void func_001C9E20(GamMan *self, int theStat)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &self->m_unk1D240;

    it = list->begin();
    last = list->end();
    while (it != last) {
        switch (theStat) {
        case 1:
            D_00725410[(*it).m_unk04[1]].hide = 0;
            break;
        case 3:
            if (((unsigned int)(*it).m_flg >> 30) == 2) {
                D_00725410[(*it).m_unk04[1]].hide = 1;
            } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                D_00725410[(*it).m_unk04[1]].hide = 0;
                self->m_unk1D300 = (*it).m_unk04[1];
            }
            break;
        case 2:
            if (((unsigned int)(*it).m_flg >> 30) == 2) {
                D_00725410[(*it).m_unk04[1]].hide = 0;
                self->m_unk1D300 = (*it).m_unk04[1];
            } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                D_00725410[(*it).m_unk04[1]].hide = 1;
            }
            break;
        }
        ++it;
    }
}

extern "C" void func_001C9F94(GamMan *self)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &self->m_unk1D240;

    it = list->begin();
    last = list->end();
    while (it != last) {
        if (self->m_curStat != 2) {
            if (self->m_curStat == 3) {
                if (((unsigned int)(*it).m_flg >> 30) == 2) {
                    D_00725410[(*it).m_unk04[1]].hide = 1;
                } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                    D_00725410[(*it).m_unk04[1]].hide = 0;
                    self->m_unk1D300 = (*it).m_unk04[1];
                }
            }
        } else {
            if (((unsigned int)(*it).m_flg >> 30) == 2) {
                D_00725410[(*it).m_unk04[1]].hide = 0;
                self->m_unk1D300 = (*it).m_unk04[1];
            } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                D_00725410[(*it).m_unk04[1]].hide = 1;
            }
        }
        ++it;
    }
}

extern "C" void func_001CA0CC(void) {
}

extern "C" void func_001CA0D4(void) {
}

// NON_MATCHING: 159/173 differ, 20 relocs differ (size 0x2B4, game 0x2B0), 26 edits
#ifdef NON_MATCHING
extern "C" void func_001CA0DC(GamMan *arg0, const char *arg1, int arg2, int arg3)
{
    GamElem1D240 elem;
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    func_00218470("loadMap name in. %d \n", arg2);

    GamList<GamElem1D240> *list = &arg0->m_unk1D240;
    it = list->begin();
    last = list->end();
    if (it != last) {
        do {
            if ((*it).m_unk04[0] == arg2) {
                func_001C9E20(arg0, arg3);
                return;
            }
            ++it;
        } while (it != last);
    }

    func_001CB01C(arg0, 2);

    char name[0x40];
    char work[0x1840];
    void *p;
    int idx;
    {
        FileReader reader;
        FileReadReq req;
        req.m_unk08 = 1;
        req.m_name = "data/bg/mapunit.bin";
        req.m_buf = (void *)(((int)work / 64 + 1) * 64);
        req.m_size = 0x1800;
        reader.func_001BE524(&req, 0);
        BedPfh pfh(req.m_buf);
        strncpy(name, arg1, 0x40);
        *strstr(name, ".") = 0;
        idx = pfh.getIndex(name);
        int size = pfh.getFileSize(idx);
        if (size <= 0) {
            return;
        }
        int bytes = (size + 2047) / 2048 * 2048;
        p = D_006E9800.alloc(bytes, D_002FB3C8, 0x19CB, 0, 0x102);
        req.m_offset = pfh.getFileOffset(idx);
        req.m_unk14 = 0;
        req.m_buf = p;
        req.m_size = bytes;
        req.m_unk20 = 1;
        reader.func_001BE524(&req, 0);
    }
    func_001CA38C(arg0, (unsigned short)idx, (char *)p, arg3);
    arg0->m_unk225E8 = (int)p;
    arg0->m_unk1D300 = elem.m_unk04[1];
    func_001C9E20(arg0, arg3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CA0DC);
#endif

// NON_MATCHING: 120/131 differ, 11 relocs differ, 97 edits
#ifdef NON_MATCHING
extern "C" int func_001189E4__9MagSystemiii(void *, int, void *, int);
extern "C" void func_001CA38C(GamMan *arg0, unsigned short arg1, char *arg2, int arg3)
{
    GamElem1D240 elem;
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    func_00218470("loadMapPack(%d,%x,%d) \n", arg1, arg2, arg3);

    GamList<GamElem1D240> *list = &arg0->m_unk1D240;
    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_unk04[0] == arg1) {
            func_001C9E20(arg0, arg3);
            func_00218470("loadMapPack no load exit. \n");
            return;
        }
        ++it;
    }

    if (arg2[0] != 'R' || arg2[1] != 'T' || arg2[2] != 'P' || arg2[3] != 'K') {
        scePrintf("map binary magic error.\n");
    }

    elem.m_unk04[0] = arg1;
    elem.m_unk04[1] = func_001189E4__9MagSystemiii(&D_006E9840, arg1, arg2, 0);
    func_001C4610(arg0);
    elem.m_flg = arg3 << 30;
    arg0->m_unk1D240.push_back(elem);
    arg0->m_unk1D300 = elem.m_unk04[1];
    func_001C9E20(arg0, arg3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CA38C);
#endif

extern "C" void func_001CA598(int unused, int arg1, unsigned int arg2)
{
    switch ((arg2 >> 23) & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
        setActorLight__9MagSystemii(&D_006E9840, arg1, 1);
        break;
    case 4:
    case 9:
        setActorLight__9MagSystemii(&D_006E9840, arg1, 0);
        break;
    default:
        break;
    }
}

extern "C" const char *func_001CA604(int arg0, int arg1)
{
    switch (arg1) {
    case 0:
        return "data/ch/action/ACTION.RPK";
    case 1:
        return "data/ch/target/TRG.RPK";
    case 2:
        return "data/ch/fix/FIX.RPK";
    case 3:
        return "data/ch/item/ITEM.RPK";
    case 4:
        return "data/ch/inst/INST.RPK";
    case 5:
        return "data/ch/enemy/ENEMY.RPK";
    case 6:
        return "data/ch/door/DOOR.RPK";
    case 10:
        return "data/ch/01/CHAP01.RPK";
    case 11:
        return "data/ch/02/CHAP02.RPK";
    case 12:
        return "data/ch/03/CHAP03.RPK";
    case 13:
        return "data/ch/04/CHAP04.RPK";
    case 14:
        return "data/ch/05/CHAP05.RPK";
    case 15:
        return "data/ch/06/CHAP06.RPK";
    case 16:
        return "data/ch/07/CHAP07.RPK";
    case 17:
        return "data/ch/08/CHAP08.RPK";
    case 18:
        return "data/ch/09/CHAP09.RPK";
    case 19:
        return "data/ch/10/CHAP10.RPK";
    case 20:
        return "data/ch/11/CHAP11.RPK";
    case 21:
        return "data/ch/12/CHAP12.RPK";
    case 8:
        return "data/ch/pc/PC.RPK";
    case 9:
        return "data/ch/bwn/BWN.RPK";
    default:
        return 0;
    }
}

extern "C" unsigned int func_001CA72C(GamMan *self, unsigned short arg1, const char *arg2, int unused, unsigned int arg4, unsigned short arg5, int arg6, int arg7)
{
    unsigned int oid = arg4;
    if (oid == 0) {
        unsigned int idx = arg1 >> 10;
        unsigned short type = idx;
        int kind;
        if (type != 0) {
            kind = (type >= 8U) ? 1 : 2;
        } else {
            kind = 1;
        }
        oid = func_001C6FE0(self, kind, self->m_unk225F4[4 + idx], -1);
    } else if (func_001D046C((int)self, oid) != 0) {
        return 0;
    }
    const char *pack = func_001CA604((int)self, arg1 >> 10);
    char *sys = (char *)&D_006E9840;
    SceneStub_CA72C *scene = (SceneStub_CA72C *)(sys + 0x12540);
    int no = func_00138BC4__8MagSceneP7I3dDrawiiPCc(scene, sys + 0x3A0, (const char *)arg2, -1, pack);
    func_001CA598((int)self, no, oid);
    func_001CC250(&D_007812C0, no, oid, arg5, arg6, arg7);
    unsigned int tmp = arg1;
    func_001D1D5C(self, oid, 0x1004, arg2);
    func_001D1D5C(self, oid, 0x1000, &tmp);
    if (strcmp((const char *)arg2, (const char *)("target")) == 0) {
        scene->setScale(no, 9.999999583953922e-08f);
    }
    return oid;
}

extern "C" int func_001CA8E8(int arg0, unsigned short arg1, unsigned int arg2, unsigned short arg3, int arg4, int arg5, int arg6)
{
    if (arg2 != 0 && func_001D046C(arg0, arg2) != 0) {
        return -1;
    }
    int temp_v0 = loadModel__9MagSystemii(&D_006E9840, arg1, -1);
    func_001CA598(arg0, temp_v0, arg2);
    if (arg6 != 0) {
        func_001CC250(&D_007812C0, temp_v0, arg2, arg3, arg4, arg5);
    }
    if (arg1 == 0x800) {
        ((SystemStub_CA8E8 *)&D_006E9840)->setScale(temp_v0, 9.999999583953922e-08f, 9.999999583953922e-08f, 9.999999583953922e-08f);
    }
    return temp_v0;
}

struct ActorStub_CAA14 { char pad00_caa14[0x60]; float x_caa14, y_caa14, z_caa14, w_caa14; char pad70_caa14[0x20]; int unk90_caa14; char pad94_caa14[0x4D0 - 0x94]; void setScale(float x, int changed) { z_caa14 = y_caa14 = x_caa14 = x; unk90_caa14 = changed; } };
struct SceneStub_CAA14 { char pad00_caa14[0x2920]; ActorStub_CAA14 m_actor[128]; };
extern "C" void func_001CAA14(GamMan *self, unsigned short arg1, unsigned int arg2, int arg3)
{
    int no;
    unsigned int tmp;
    char *sys = (char *)&D_006E9840;
    ObjStat *stat = func_001D2D00(self, arg2);
    SceneStub_CAA14 *scene = (SceneStub_CAA14 *)(sys + 0x12540);
    no = loadModel__9MagSystemii(sys, arg1, -1);
    func_001CA598((int)self, no, arg2);
    tmp = arg1;
    func_001DB520((void *)stat, 3, (void *)&no);
    func_001DB520((void *)stat, 0x1000, (void *)&tmp);
    func_001DB7CC((int)stat, arg3);
    func_001331F4(scene, no, 1, 0, 0, 0, 0.016666694f);
    if (func_001C96C8(self, arg2) != 0) {
        func_001CB8E4((int)self, arg2, 0x32, 0);
    }
    if (arg1 == 0x800) {
        register int changed PS2_REG("$3") = 0x4D0;
        register int offset PS2_REG("$4") = no * changed;
        ActorStub_CAA14 *actor = (ActorStub_CAA14 *)((char *)scene + offset + 0x2920);
        actor->z_caa14 = actor->y_caa14 = actor->x_caa14 = 9.999999583953922e-08f;
        changed = 1;
        actor->unk90_caa14 = changed;
    }
    self->m_avfchrList.push_back(stat);
}

extern "C" void func_001CABD4(GamMan *self, unsigned short arg1, void *arg2, unsigned int arg3, int arg4)
{
    int no;
    ObjStat *stat = func_001D2D00(self, arg3);
    const char *pack = func_001CA604((int)self, arg1 >> 10);
    char *sys = (char *)&D_006E9840;
    char *scene = sys + 0x12540;
    no = func_00138BC4__8MagSceneP7I3dDrawiiPCc(scene, sys + 0x3A0, (const char *)arg2, -1, pack);
    func_001CA598((int)self, no, arg3);
    unsigned int tmp = arg1;
    func_001DB520((void *)stat, 0x1000, (void *)&tmp);
    func_001DB520((void *)stat, 0x1004, (void *)arg2);
    func_001DB520((void *)stat, 3, (void *)&no);
    func_001DB7CC((int)stat, arg4);
    func_001331F4(scene, no, 1, 0, 0, 0, 0.016666694f);
    if (func_001C96C8(self, arg3) != 0) {
        func_001CB8E4((int)self, arg3, 0x32, 0);
    }
    self->m_avfchrList.push_back(stat);
}

extern "C" int func_001CAD88(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    struct { int sp0; unsigned int sp4; char pad8[8]; char sp10[16]; int sp20; char pad24[12]; char sp30[16]; } stack;
    int var_s3;
    int var_v0_2;
    register int var_v0 PS2_REG("$2");
    unsigned int temp_a0;
    unsigned int temp_s5;

    temp_s5 = arg1 & 0xFFFF;
    var_s3 = 0;
    stack.sp4 = temp_s5;
    var_v0 = func_001D046C(arg0, (unsigned int) arg3);
    if (var_v0 != 0) {
        if (arg4 != 0) {
            func_001D05F4(arg0, (unsigned int) arg3, (int)&stack.sp30);
        }
        temp_a0 = ((unsigned int) arg3 >> 0x1C) & 3;
        switch (temp_a0) {
        case 0:
            var_s3 = reinterpret_cast<int>(func_001D2D00(reinterpret_cast<GamMan *>(arg0), arg3));
            break;
        case 2:
            var_s3 = reinterpret_cast<int>(func_001D2BA8(reinterpret_cast<GamMan *>(arg0), (unsigned int)arg3));
            break;
        case 1:
            var_s3 = reinterpret_cast<int>(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), (unsigned int)arg3));
            break;
        default:
            break;
        }
        if (arg2 != 0) {
            func_001D9044(var_s3, 0x1004, (int)&stack.sp10);
            var_v0 = strcmp((const char *)arg2, (const char *)&stack.sp10);
            if (var_v0 != 0) {
                func_001D966C(var_s3);
                const char *pack = func_001CA604(arg0, temp_s5 >> 10);
                char *sys = (char *)&D_006E9840;
                char *scene = sys + 0x12540;
                stack.sp0 = func_00138BC4__8MagSceneP7I3dDrawiiPCc(scene, sys + 0x3A0, (const char *)arg2, -1, pack);
                func_001D932C((void *)var_s3, 0x1004, (void *)arg2);
                goto block_20;
            }
        } else {
            func_001D9044(var_s3, 0x1000, (int)&stack.sp20);
            var_v0 = 0;
            if (temp_s5 != ((int) (stack.sp20))) {
                func_001D966C(var_s3);
                stack.sp0 = loadModel__9MagSystemii(&D_006E9840, temp_s5, -1);
block_20:
                func_001CA598((int) arg0, stack.sp0, (unsigned int) arg3);
                func_001D932C((void *)var_s3, 3, (void *)&stack);
                func_001D932C((void *)var_s3, 0x1000, (void *)((int) (int)&stack.sp4));
                if (arg4 != 0) {
                    func_001CFBE4(arg0, (unsigned int) arg3, (int)&stack.sp30);
                }
                var_v0 = arg3;
            }
        }
    }
    return var_v0;
}

extern "C" int func_001CAF78(int arg0, unsigned short arg1, int arg2)
{
    int sp0 = arg1;
    int temp_s0 = reinterpret_cast<int>(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg2));
    func_001D966C(temp_s0);
    int sp4 = loadModel__9MagSystemii(&D_006E9840, arg1, -1);
    func_001CA598(arg0, sp4, arg2);
    func_001DA740(reinterpret_cast<ACHRstat *>(temp_s0), 3, &sp4);
    func_001DA740(reinterpret_cast<ACHRstat *>(temp_s0), 0x1000, &sp0);
    return sp4;
}

// NON_MATCHING: 10/105 differ, 10 edits
#ifdef NON_MATCHING
extern "C" void func_001386D4(MagScene *, int);
// dropMap: frees every loaded map pack, then the buffer they were kept in.
extern "C" void func_001CB01C(GamMan *self, int unused)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &self->m_unk1D240;
    int dropped = 0;

    it = list->begin();
    last = list->end();
    while (it != last) {
        MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
        func_001386D4(&system->m_scene, (*it).m_unk04[1]);
        it = self->m_unk1D240.erase(it);
        dropped = 1;
    }
    if (dropped) {
        func_00218470("dropMap : m_p_keep_buf %x \n", self->m_unk225E8);
        heapFree((void *)self->m_unk225E8);
        self->m_unk225E8 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CB01C);
#endif

extern "C" int func_001CB1C0(GamMan *arg0)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &arg0->m_unk1D240;
    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_flg & 1) {
            (*it).m_flg &= ~1;
        }
        ++it;
    }
    return 0;
}

extern "C" void func_001CB24C(GamMan *arg0, int arg1)
{
    int temp_v0_2;
    ACHRstat *pc;
    int temp_v0;

    if (arg1 == -1) {
        return setPlayer__9MagSystemii(&D_006E9840, arg1, 0);
    }
    arg0->m_unk21FCC = arg1;
    temp_v0 = reinterpret_cast<int>(func_001D2B8C(arg0, (unsigned int)arg1));
    arg0->m_pc = reinterpret_cast<ACHRstat *>(temp_v0);
    if (temp_v0 != 0) {
        func_001D9F10((ACHRstat *)temp_v0, 1);
        pc = arg0->m_pc;
        pc->m_flg |= 0x10000;
        temp_v0_2 = arg0->m_pc->m_chrID;
        arg0->m_pcChrNo = temp_v0_2;
        arg0->m_unk21FE0 = reinterpret_cast<DogActor *>((int)&D_006FE6A0 + temp_v0_2 * sizeof(DogActor));
        setPlayer__9MagSystemii(&D_006E9840, -1, 0);
        arg0->m_cameraTarget = arg0->m_pcChrNo;
        arg0->m_unk21F74 = -1;
        func_001C7210(arg0, (unsigned int)arg0->m_cameraMode, (unsigned char)arg0->m_unk21F78, 0);
    }
}

extern "C" int func_001CB384(GamMan *arg0, int arg1)
{
    int temp_a1;
    int temp_v0;

    if (arg1 == -1) {
        return func_00144334(0);
    }
    arg0->m_unk21FD0 = arg1;
    temp_v0 = reinterpret_cast<int>(func_001D2B8C(arg0, (unsigned int) arg1));
    arg0->m_dog = reinterpret_cast<ACHRstat *>(temp_v0);
    if (temp_v0 != 0) {
        reinterpret_cast<ACHRstat *>(temp_v0)->m_flg |= 0x10000;
        temp_a1 = arg0->m_dog->m_chrID;
        arg0->m_dogChrNo = temp_a1;
        func_0011825C__9MagSystemii(&D_006E9840, temp_a1, 0);
    }
}

extern "C" void func_001CB424(GamMan *arg0, int arg1)
{
    arg0->m_unk21FD8 = arg1;
    arg0->m_murder = func_001D2B8C(arg0, arg1);
}

extern "C" void func_001CB460(GamMan *arg0, int kind, void *data)
{
    int temp_v0;

    temp_v0 = (int)arg0->m_pc;
    if (temp_v0 != 0) {
        func_001DA228(reinterpret_cast<ACHRstat *>(temp_v0), kind, data);
    }
}

extern "C" void func_001CB490(GamMan *arg0, int kind, void *data)
{
    int temp_v0;

    temp_v0 = (int)arg0->m_dog;
    if (temp_v0 != 0) {
        func_001DA228(reinterpret_cast<ACHRstat *>(temp_v0), kind, data);
    }
}

extern "C" void func_001CB4C0(GamMan *arg0, int kind, void *data)
{
    int temp_v0;

    temp_v0 = (int)arg0->m_murder;
    if (temp_v0 != 0) {
        func_001DA228(reinterpret_cast<ACHRstat *>(temp_v0), kind, data);
    }
}

extern "C" void func_001CB4F0(GamMan *arg0, int kind, void *data)
{
    int temp_v0;

    temp_v0 = (int)arg0->m_pc;
    if (temp_v0 != 0) {
        func_001DA740(reinterpret_cast<ACHRstat *>(temp_v0), kind, data);
    }
}

// NON_MATCHING: 4/23 differ, 2 edits
#ifdef NON_MATCHING
extern "C" void func_001CB520(GamMan *self, float *position)
{
    ACHRstat *actor = self->m_pc;
    if (actor != 0) {
        func_001D89C4(reinterpret_cast<int>(actor), reinterpret_cast<int>(position));
        register unsigned int address PS2_REG("$2") = offsetof(GamMan, m_pcPos);
        address += reinterpret_cast<unsigned int>(self);
        register u_long128 data PS2_REG("$6") = *reinterpret_cast<u_long128 *>(position);
        *reinterpret_cast<u_long128 *>(address) = data;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CB520);
#endif

// NON_MATCHING: 4/23 differ, 2 edits
#ifdef NON_MATCHING
extern "C" void func_001CB57C(GamMan *self, float *rotation)
{
    ACHRstat *actor = self->m_pc;
    if (actor != 0) {
        func_001D8A8C(actor, rotation);
        register unsigned int address PS2_REG("$2") = offsetof(GamMan, m_pcRot);
        address += reinterpret_cast<unsigned int>(self);
        register u_long128 data PS2_REG("$6") = *reinterpret_cast<u_long128 *>(rotation);
        *reinterpret_cast<u_long128 *>(address) = data;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CB57C);
#endif

extern "C" void func_001CB5D8(GamMan *arg0, int kind, void *data)
{
    int temp_v0;

    temp_v0 = (int)arg0->m_dog;
    if (temp_v0 != 0) {
        func_001DA740(reinterpret_cast<ACHRstat *>(temp_v0), kind, data);
    }
}

extern "C" void func_001CB608(GamMan *arg0, int kind, void *data)
{
    int temp_v0;

    temp_v0 = (int)arg0->m_murder;
    if (temp_v0 != 0) {
        func_001DA740(reinterpret_cast<ACHRstat *>(temp_v0), kind, data);
    }
}

extern "C" void func_001CB638(GamMan *arg0)
{
    func_001C6A40((GamMan *)arg0, 0x100000);
    func_001CF95C(arg0);
    func_001CB01C(arg0, 2);
    func_001CDBF0(arg0);
    func_001C143C(arg0);
    func_001CF518(arg0, 1);
    func_001CED18(arg0);
    func_001E77B4(&D_007A3D80, 0x13);
    func_001E77B4(&D_007A3D80, 0x14);
    func_001E77B4(&D_007A3D80, 5);
    GamList16 *list = (GamList16 *)arg0->m_unk2246C;
    if (list->size() != 0) {
        list->clear();
    }
    arg0->m_unk21FF0 = 0;
    arg0->m_inuMode = 2;
}

extern "C" void func_001CB74C(GamMan *self, int theKey, int theOn)
{
    GamPair pair;
    GamList<GamPair>::iterator it;
    GamList<GamPair>::iterator last;

    it = self->m_unk20B00.begin();
    last = self->m_unk20B00.end();
    if (theOn != 0) {
        while (it != last) {
            if ((*it).m_key == theKey) {
                return;
            }
            ++it;
        }
        pair.m_key = theKey;
        pair.m_val = -1;
        self->m_unk20B00.push_back(pair);
        if (theKey == (int)0x85FFFE01) {
            char *p = (char *)&D_006E9840;
            func_0013166C(p + 0x12540, 14, 0);
        }
    } else {
        while (it != last) {
            if ((*it).m_key == theKey) {
                func_001CBB80((GamMan *)self, theKey);
                if (theKey == (int)0x85FFFE01) {
                    char *p = (char *)&D_006E9840;
                    func_0013166C(p + 0x12540, 15, 0);
                }
                return;
            }
            ++it;
        }
    }
}

extern "C" void func_001CB8E4(int arg0, int arg1, int arg2, int arg3)
{
    struct { char pad0[16]; } stack;
    if (func_001CBAFC((GamMan *)arg0, (int) arg1) == -1) {
        func_001D05F4((int)&D_007812C0, (unsigned int) arg1, (int)&stack);
        if (arg2 == 0x32) {
            func_001CB970((void *)arg0, (void *)arg1, 0x32, (float *)&stack);
            return;
        }
        func_001CB970((void *)arg0, (void *)arg1, arg2, (float *)&stack);
    }
}

extern "C" void func_001CB970(void *arg0, void *arg1, int arg2, float *arg3)
{
    if (arg2 == 0x32) {
        EffVec4A8 pos;
        pos.x = arg3[0];
        pos.y = arg3[1];
        pos.z = arg3[2];
        pos.w = 50.0f;
        PcEffParam param;
        param.m_kind = arg2;
        param.m_pos = pos;
        param.m_unk08 = 0;
        unsigned int off = 0x837E0;
        char *p = D_006FBD80 + off;
        func_001CBA0C((GamMan *)(arg0), arg1, func_00176CC8(p, &param));
    }
}

// NON_MATCHING: 36/36 differ (size 0x90, game 0xF0), 43 edits
#ifdef NON_MATCHING
extern "C" void func_001CBA0C(GamMan *self, void *key, int value)
{
    GamPair pair;
    pair.m_key = reinterpret_cast<int>(key);
    pair.m_val = value;
    self->m_unk20B00.push_back(pair);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CBA0C);
#endif

extern "C" int func_001CBAFC(GamMan *arg0, int arg1)
{
    GamList<GamPair>::iterator it;
    GamList<GamPair>::iterator last;
    GamList<GamPair> *list = &arg0->m_unk20B00;
    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_key == arg1) {
            return (*it).m_val;
        }
        ++it;
    }
    return -1;
}

extern "C" void func_001CBB80(GamMan *self, int theKey)
{
    GamList<GamPair>::iterator it;
    GamList<GamPair>::iterator last;
    GamList<GamPair> *list = &self->m_unk20B00;

    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_key == theKey) {
            if ((*it).m_val != -1) {
                char *v0 = (char *)&D_006FBD80;
                unsigned int off = 0x837E0;
                v0 += off;
                func_0017756C(v0, (*it).m_val);
            }
            it = self->m_unk20B00.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" void func_001CBD0C(GamMan *arg0, int arg1)
{
    char *v0 = (char *)&D_006FBD80;
    unsigned int off = 0x837E0;
    v0 += off;
    func_0017762C(v0);

    typedef GamList<GamPair> List;
    List::Chain *used = &arg0->m_unk20B00.m_used;
    List::Chain *free = &arg0->m_unk20B00.m_free;
    List::Node *head1 = &used->m_head;
    List::Node *head2 = &free->m_head;

    // The free sentinel is the first member of the list.
    if (reinterpret_cast<List *>(head2)->m_used.m_num != 0 && used->m_num != 0) {
        head2->m_prev->m_next = head1->m_next;
        head2->m_prev->m_next->m_prev = head2->m_prev;
        head2->m_prev = head1->m_prev;
        head2->m_prev->m_next = head2;
        free->m_num += used->m_num;
        head1->m_next = head1;
        used->m_num = 0;
        asm("":::"memory");
        head1->m_prev = head1;
    }
}

extern "C" int func_001CBDB8(int theA, int theB)
{
    int r = func_001CBE38((int)&D_007812C0, theB);

    if (r == -1) {
        return 0;
    }
    return (int)&D_006FE6A0 + r * 0x4D0;
}

extern "C" void func_001CBDFC(GamMan *gamman, int slot, GamScriptBlock *block)
{
    int var_v1;

    var_v1 = block->m_unk00 * block->m_unk01;
    if (var_v1 & 0xF) {
        var_v1 = (var_v1 & 0xFFF0) + 0x10;
    }
    block->m_unk0C = reinterpret_cast<unsigned char *>(block) - var_v1;
    gamman->m_unk222E4[slot] = reinterpret_cast<int>(block);
}

extern "C" int func_001CBE38(int arg0, unsigned int arg1)
{
    void *var_v0;

    if (func_001D046C(arg0, arg1) != 0) {
        switch ((arg1 >> 28) & 3) {
        case 1:
            var_v0 = (void *)func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        case 2:
            var_v0 = (void *)func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        case 0:
            var_v0 = func_001D2D00(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        default:
            return -1;
        }
        if (var_v0 != 0) {
            return static_cast<ObjStat *>(var_v0)->m_chrID;
        }
    }
    return -1;
}

// NON_MATCHING: 2/28 differ, 2 edits
#ifdef NON_MATCHING
extern "C" unsigned short func_001CBEDC(GamMan *self, unsigned int oid)
{
    register ObjStat *object PS2_REG("$2");
    switch ((oid >> 28) & 3) {
    case 1:
        object = func_001D2B8C(self, oid);
        goto found;
    case 2:
        object = func_001D2BA8(self, oid);
        goto found;
    case 0:
        object = func_001D2D00(self, oid);
        goto found;
    default:
        return 0xFFFF;
    }

found:
    if (object == 0) {
        return 0xFFFF;
    }
    return object->m_uid;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CBEDC);
#endif

extern "C" int func_001CBF4C(int arg0, unsigned int arg1)
{
    int *sector;
    int temp_a2;
    int var_v1;
    int var_v0;

    temp_a2 = (arg1 >> 0x1C) & 3;
    switch (temp_a2) {
    case 1:
        var_v0 = reinterpret_cast<int>(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1));
        var_v1 = -1;
        break;
    case 2:
        var_v0 = reinterpret_cast<int>(func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1));
        var_v1 = -1;
        break;
    default:
        return -1;
    }
    sector = reinterpret_cast<ObjStat *>(var_v0)->m_secta;
    if (sector != 0) {
        var_v1 = *sector;
    }
    return var_v1;
}

extern "C" void *func_001CBFB0(GamMan *arg0, unsigned int arg1)
{
    int var_a2 = 0;
    int var_a4 = 0;
loop_1:
    unsigned int index = var_a2 * sizeof(arg0->m_unk1F24C[0]);
    var_a2 += 1;
    unsigned int entry = index + reinterpret_cast<unsigned int>(arg0);
    int *p = reinterpret_cast<int *>(entry + offsetof(GamMan, m_unk1F24C));
    if (*p == 0) {
        *p = arg1;
        return reinterpret_cast<char *>(arg0->m_unk1F248) + var_a4;
    }
    var_a4 += sizeof(FCHRstat);
    if (var_a2 < 0x180) {
        goto loop_1;
    }
    return 0;
}

extern "C" void func_001CC004(GamMan *self, int arg1)
{
    for (int i = 0; i < 0x180; i++) {
        if (self->m_unk1F24C[i] == arg1) {
            self->m_unk1F24C[i] = 0;
            return;
        }
    }
}

extern "C" void func_001CC044(GamMan *arg0, int arg1, unsigned int arg2, int arg3, unsigned short arg4, void *arg5)
{
    if (func_001D2B10((int)arg0, arg2) != 0) {
        return;
    }
    func_001D3588(arg0);
    ObjStat *obj = new (func_001CBFB0(arg0, arg2)) FCHRstat(0, arg2, arg1, arg4);
    if (arg5 != 0) {
        func_001DB7CC((int)obj, (int)arg5);
    }
    func_001DB520((void *)obj, 8, (void *)&arg3);
    func_001DB520((void *)obj, 0x43, (void *)arg5);
    obj->set_flg_v(1);
    arg0->m_vfchrList.push_back(obj);
    if (arg0->m_unk21F7C == arg3) {
        arg0->m_avfchrList.push_back(obj);
    }
}

extern "C" void func_001CC250(GamMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    ACHRstat *chr;
    FCHRstat *obj;
    int sp18;
    unsigned short uid = arg3 & 0xFFFF;
    if (arg1 == 0xFFFF) {
        arg1 = -1;
    }
    switch (((unsigned int)arg2 >> 28) & 3) {
    case 1:
        chr = new ACHRstat(0, arg2, arg1, uid);
        arg0->m_achrTbl[arg2 & 0x1FF] = chr;
        if (arg4 != 0) {
            func_001D89C4((int)chr, arg4);
        }
        arg0->m_achrList.push_back(chr);
        if ((((unsigned int)arg2 >> 23) & 0x1F) == 2) {
            func_001DC48C(arg0->m_unq, uid, 0x72, &sp18);
            func_00162C2C(&D_007B2140, (unsigned short)sp18, uid, chr, arg0->m_emyParam, arg0->m_unk222E4[arg5], (const float *)arg4, arg2, 0);
            if (arg4 != 0) {
                func_001CFBE4((int)arg0, arg2, arg4);
            }
        }
        break;
    case 2:
        func_001D3588(arg0);
        obj = new FCHRstat(0, arg2, arg1, uid);
        arg0->m_fchrTbl[arg2 & 0x1FF] = obj;
        if (arg4 != 0) {
            func_001DB7CC((int)obj, arg4);
        }
        arg0->m_fchrList.push_back(obj);
        break;
    }
}

extern "C" void func_001CC560(GamMan *arg0, unsigned short arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, float fparg0, int arg9, int arg10, const float *arg11, int arg12)
{
    unsigned short sp10 = arg1;
    ACHRstat *chr;
    int sp18;
    unsigned short uid = arg10 & 0xFFFF;

    func_001DC48C(arg0->m_unq, uid, 0x72, &sp18);
    func_00162B68(&D_007B2140, arg3, arg4, arg5, arg6, arg7, arg11, fparg0);
    if (arg6 > 0) {
        int i = arg6;
        do {
            func_001DC48C(gamSub22220(), uid, 0xF, (int *)&sp10);
            int chrID = func_001CA8E8((int)arg0, sp10, 0U, uid, (int)arg11, arg12, 0);
            chr = new ACHRstat(0, 0, chrID, uid);
            unsigned int oid = func_00162C2C(&D_007B2140, (unsigned short)sp18, uid, chr, arg0->m_emyParam, arg0->m_unk222E4[arg12], arg11, 0U, arg3);
            if (arg11 != 0) {
                func_001CFBE4((int)arg0, oid, (int)arg11);
            }
            arg0->m_achrList.push_back(chr);
            i--;
        } while (i != 0);
    }
}

// Deletes the FCHRstat with this object id, if there is one.
extern "C" void func_001CC7C8(GamMan *self, int theOID)
{
    GamList<FCHRstat *>::iterator it;
    GamList<FCHRstat *>::iterator last;
    GamList<FCHRstat *> *list = self->getFchrListPtr();

    it = list->begin();
    last = list->end();
    while (it != last) {
        FCHRstat *stat = *it;
        if (stat->getOID() == theOID) {
            self->delete_fchr_core(stat);
            delete *it;
            self->m_fchrList.erase(it);
            return;
        }
        ++it;
    }
}

// Removes the object with this id from the AVFchr and VFchr lists, freeing
// its model.
extern "C" void func_001CC970(GamMan *self, int theOID)
{
    if (self->m_vfchrList.size() != 0) {
        func_001D5DA0(self, theOID);

        GamList<ObjStat *>::iterator it;
        GamList<ObjStat *>::iterator last;
        GamList<ObjStat *> *list = self->getAVFchrListPtr();
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it)->getOID() == theOID) {
                it = self->m_avfchrList.erase(it);
            } else {
                ++it;
            }
        }

        list = self->getVFchrListPtr();
        it = list->begin();
        last = list->end();
        while (it != last) {
            ObjStat *obj = *it;
            if (obj->getOID() == theOID) {
                if (obj->getChrID() != -1) {
                    func_001D3588(self);
                    func_001D966C((int)*it);
                }
                func_001CC004(self, theOID);
                self->m_vfchrList.erase(it);
                return;
            }
            ++it;
        }
    }
}

extern "C" void func_00135F44(MagPrivateColli *, int);
extern "C" void func_001E2C40(GamSndMan *, int);
extern "C" void func_001E3698(GamSndMan *, int);

// NON_MATCHING: 208/265 differ, 20 relocs differ (size 0x424, game 0x414), 29 edits
#ifdef NON_MATCHING
extern "C" void func_001CCC30(GamMan *self, int theOID)
{
    register int oid PS2_REG("$19") = theOID;
    if (func_001D046C((int)self, theOID) == 0) {
        return;
    }

    tagColParam::Quad col;
    col.m_type = -1;
    func_001D1C80(self, oid, 0x18, &col);
    if (col.m_type == 5) {
        MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
        MagScene *scene = &system->m_scene;
        func_00135F44(scene->m_private_colli, col.m_edge[0]);
    } else if (col.m_type == 6) {
        MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
        MagScene *scene = &system->m_scene;
        MagPrivateColli *colli = scene->m_private_colli;
        func_00135F44(colli, col.m_edge[0]);
        func_00135F44(colli, col.m_edge[1]);
        func_00135F44(colli, col.m_edge[2]);
        func_00135F44(colli, col.m_edge[3]);
    }

    switch ((static_cast<unsigned int>(oid) >> 28) & 3) {
    case 1: {
        if (self->m_achrList.m_used.m_num == 0) {
            goto done;
        }
        if (func_001D2AAC((int)self, oid) == 0) {
            goto done;
        }
        ACHRstat *dog = self->m_dog;
        register int dogOid PS2_REG("$3") = 0;
        if (dog != 0) {
            dogOid = dog->getOID();
        }
        if (oid == dogOid) {
            goto done;
        }
        ACHRstat *pc = self->m_pc;
        register int pcOid PS2_REG("$3") = 0;
        if (pc != 0) {
            pcOid = pc->getOID();
        }
        if (oid == pcOid) {
            int none = -1;
            self->m_pc = 0;
            self->m_unk21FE0 = 0;
            self->m_pcChrNo = none;
            self->m_pcLastMot = none;
        }

        func_001D5DA0(self, oid);
        GamList<ACHRstat *>::iterator it;
        GamList<ACHRstat *>::iterator last;
        GamList<ACHRstat *> *list = self->getAchrListPtr();
        it = list->begin();
        last = list->end();
        while (it != last) {
            if (it.m_node->m_data->getOID() != oid) {
                ++it;
                continue;
            }
            ACHRstat *player = self->m_pc;
            register int playerOid PS2_REG("$3") = 0;
            if (player != 0) {
                playerOid = player->getOID();
            }
            if (oid == playerOid) {
                self->m_pc = 0;
            }
            func_001D9F10(*it, 1);
            register ACHRstat *chr PS2_REG("$19") = *it;
            unsigned int chrOid = chr->getOID();
            if (((chrOid >> 23) & 0x1F) == 2) {
                func_001634D4(&D_007B2140, chrOid);
            }
            func_001D966C((int)chr);
            self->m_achrTbl[chrOid & 0x1FF] = 0;
            delete *it;
            self->m_achrList.erase(it);
            return;
        }
        break;
    }
    case 0:
    case 2:
        if (self->m_fchrList.m_used.m_num != 0 && func_001D2ADC((int)self, oid) != 0) {
            func_001D3588(self);
            func_001D5DA0(self, oid);
            func_001CC7C8(self, oid);
        }
        func_001CC970(self, oid);
        break;
    default:
        break;
    }

    {
        GamSndMan *sound = reinterpret_cast<GamSndMan *>(self->m_snd);
        func_001E2C40(sound, oid);
        func_001E3698(sound, oid);
    }
done:
    return;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CCC30);
#endif

static inline int *sysWork_CD044() { return reinterpret_cast<int *>(D_007A4440.m_varBufA); }
extern "C" void func_001CD044(GamMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5) {
    arg0->m_unk1A684 = arg5;
    arg0->setSysFlg2(0x80000000);
    if (arg1 == 1) {
        if (arg4 != arg0->m_chapter) {
            *(int *)((char *)sysWork_CD044() + 0xBC) = arg4;
            *(int *)((char *)sysWork_CD044() + 0xC0) = arg0->m_chapter;
            arg0->m_unk2221C = 5;
            arg0->m_chapter = arg4;
            goto block_9;
        }
    } else {
        if (arg1 == arg0->m_curStat && arg1 == 2 && arg0->m_unk21F7C == arg2) {
            func_001C65E8(arg0, 0x100000);
        } else {
            arg0->m_unk2221C = 3;
        block_9:
            *(int *)arg0->m_pad21F44 = arg0->m_curStat;
            (*(int *)&arg0->m_sysFlg2) |= 2;
            arg0->m_unk21F84 = arg0->m_unk21F7C;
            arg0->m_unk21F88 = arg0->m_unk21F80;
            arg0->m_curStat = arg1;
            switch (arg1) {
            case 2:
                arg0->m_unk21F7C = arg2;
                break;
            case 3:
                arg0->m_unk21F80 = arg3;
                break;
            default:
                arg0->m_unk21F7C = -1;
                arg0->m_unk21F80 = -1;
                break;
            }
            func_001E7544((void *)&D_007A3D80, 1);
        }
    }
}

extern "C" void func_001CD224(int arg0)
{
    func_001CB01C((GamMan *)(arg0), 2);
    func_001CDF5C((GamMan *)(arg0), 2, 0);
}

extern "C" void func_001CD25C(GamMan *self)
{
    if (self->chkSysFlg(0x8000)) {
        return;
    }
    unsigned int flg = self->m_sysFlg2;
    if ((flg & 3) != 0) {
        if (flg & 2) {
            if (self->m_pc != 0) {
                func_001D9F10((ACHRstat *)self->m_pc, 1);
            }
            if (self->m_dog != 0) {
                func_001D9F10((ACHRstat *)self->m_dog, 1);
            }
            self->m_unk21F74 = -1;
            func_001C7210(self, 1, 0, 0);
            func_001C6A40((GamMan *)self, 0x100000);
            if (self->m_unk2221C != 3) {
                if (self->m_unk2221C == 5) {
                    func_001CDBF0(self);
                    func_001CB01C(self, 0);
                    func_0020F1FC(&D_007A4440);
                }
            } else {
                func_0020F0C8(&D_007A4440, 2);
                func_001DD7BC(self->m_trg, 2);
                func_001DDDBC(self->m_trg, 2);
                func_001CBD0C(self, 2);
            }
            func_001CD7C8(self);
            self->unsetSysFlg2(2);
        } else if (flg & 1) {
            if (func_001E7D7C((GamTaskMan *)&D_007A3D80, self->m_bgLoadTaskID) != 0) {
                self->unsetSysFlg2(1);
            }
        }
    }
}

// NON_MATCHING: 37/130 differ, 2 relocs differ, 27 edits
#ifdef NON_MATCHING
extern "C" void func_00144398(float *);
extern "C" void func_001443D8(float *);
struct VecCopy_CD404 {
    float v[4];
    void assign(const float *p) { v[0] = p[0]; v[1] = p[1]; v[2] = p[2]; v[3] = p[3]; }
};
extern "C" void func_001CD404(GamMan *self)
{
    float offset[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    VecCopy_CD404 vec __attribute__((aligned(16)));
    float *pcRot = self->m_pcRot;
    float *pcPos = self->m_pcPos;
    func_001D890C((ObjStat *)self->m_pc, pcPos);
    func_001D8964((ObjStat *)self->m_pc, (float *)pcRot);
    float *savedRot = rot;
    register u_long128 state PS2_REG("$6") = *(u_long128 *)pcRot;
    *(u_long128 *)savedRot = state;
    float *dogPos = self->m_dogPos;
    float distance = 35.0f;
    float angle = rot[1] - 1.5707963267948966;
    if (angle < -3.141592653589793) angle += 6.283185307179586;
    if (angle > 3.141592653589793) angle -= 6.283185307179586;
    offset[0] = sinf(angle) * distance;
    offset[2] = cosf(angle) * distance;
    offset[1] = 0.0f;
    offset[3] = 0.0f;
    sceVu0AddVector((float *)dogPos, (float *)pcPos, (const float *)offset);
    func_001D89C4((int)self->m_dog, (int)dogPos);
    func_001D8A8C((ObjStat *)self->m_dog, (float *)savedRot);
    vec.assign(dogPos);
    func_00144398(vec.v);
    vec.assign(savedRot);
    func_001443D8(vec.v);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CD404);
#endif

// NON_MATCHING: 105/109 differ, 11 relocs differ, 48 edits
#ifdef NON_MATCHING
extern "C" float func_001DB9C4(GamMapObj *);
extern "C" float func_001DBA00(GamMapObj *);
extern "C" void func_001CD60C(GamMan *self)
{
    if (self->chkSysFlg(0x20)) {
        self->m_sysFlg |= 0x4000;
        char *d = reinterpret_cast<char *>(D_007B205C);
        float vec0[4];
        vec0[0] = (float)*(int *)(d + 0x14);
        vec0[2] = (float)*(int *)(d + 0x1C);
        vec0[1] = 0.0f;
        vec0[3] = 0.0f;
        float vec1[4];
        int angTmp[2];
        angTmp[0] = *(int *)(d + 0x28);
        angTmp[1] = *(int *)(d + 0x24);
        float ang = *(float *)&angTmp[0];
        vec1[0] = sinf(ang) * 50.0f;
        vec1[1] = 0.0f;
        vec1[2] = cosf(ang) * 50.0f;
        vec1[3] = 0.0f;
        GamMapObj *map = static_cast<GamMapObj *>(self->getMapObjPtr());
        vec1[0] += func_001DB9C4(map) - vec0[0];
        vec1[2] += func_001DBA00(map) - vec0[2];
        float *pcPos = self->m_pcPos;
        *(u_long128 *)pcPos = *(u_long128 *)self->m_pcPosAMJ;
        sceVu0AddVector((float *)vec0, (float *)pcPos, (const float *)vec1);
        func_001D89C4((int)self->m_pc, (int)vec0);
        if (self->m_dog != 0) {
            func_001CD404((GamMan *)self);
        }
    }
    {
        GamMapObj *map = static_cast<GamMapObj *>(self->getMapObjPtr());
        sysWork_CD044()[5] = (int)func_001DB9C4(map);
        sysWork_CD044()[7] = (int)func_001DBA00(map);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CD60C);
#endif

extern "C" void func_001CD7C0(void) {
}

// NON_MATCHING: 22/99 differ, 1 reloc differs, 25 edits
#ifdef NON_MATCHING
static inline int *sysWork_CD7C8() { return reinterpret_cast<GamSysWork4440 *>(D_007A4440.m_varBufA)->m_unk00; }
extern "C" void func_001C47C4(GamMan *);
extern "C" void func_001CD60C(GamMan *);
extern "C" void func_001FBBD0();
extern "C" void func_001C204C(GamMan *, int);
extern "C" void func_001CD7C8(GamMan *self)
{
    if (self->m_curStat == 2) {
        func_001CD224((int)self);
        func_001C47C4(self);
        self->m_unk225E4 = 0;
        func_001CD60C(self);
        func_001FBBD0();
    } else if (self->m_curStat == 3) {
        func_001C4F30();
    } else if (self->m_curStat == 1) {
        self->m_sysFlg &= ~0x20;
        sysWork_CD7C8()[5] = 0;
        sysWork_CD7C8()[7] = 0;
        func_001C204C(self, self->m_chapter);
    }
    sysWork_CD7C8()[3] = self->m_unk21F84;
    sysWork_CD7C8()[4] = self->m_unk21F88;
    sysWork_CD7C8()[1] = self->m_unk21F7C;
    sysWork_CD7C8()[2] = (self->m_unk2221C != 2) ? self->m_unk21F80 : -1;
    func_001C65E8(self, 2);
    func_001E7544((void *)&D_007A3D80, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CD7C8);
#endif

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBF50);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBF58);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBF60);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBF68);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBF70);

extern "C" void func_001CD954(GamMan *arg0)
{
    arg0->m_sysFlg2 = (arg0->m_sysFlg2 & ~0x10000000) | 0x20000000;
    if ((unsigned int)(arg0->m_pcCostume - 0x2005) >= 5U) {
        arg0->m_pcCostume = 0x2000;
    }
    func_001CAF78((int)arg0, (unsigned short)arg0->m_pcCostume, 0x50000001);
    if ((unsigned int)(arg0->m_pcCostume2 - 0x2401) >= 4U) {
        arg0->m_pcCostume2 = 0x2400;
    }
    func_001CAF78((int)arg0, (unsigned short)arg0->m_pcCostume2, 0x50800002);
    func_001CB24C((GamMan *)arg0, 0x50000001);
    func_001CB384((GamMan *)arg0, 0x50800002);
    func_001D1410((GamMan *)arg0, 0x50000001U, 1);
    if (reinterpret_cast<int *>(D_007A4440.m_varBufB)[1] & 4) {
        func_001D1410((GamMan *)arg0, 0x50800002U, 1);
    } else {
        func_001D10D0((GamMan *)arg0, 0x50800002U, 1);
    }
    switch (arg0->m_chapter) {
    case 1:
        func_001C4F38(arg0, 4);
        break;
    case 2:
        func_001C4F38(arg0, 5);
        break;
    case 3:
        func_001C4F38(arg0, 6);
        break;
    case 4:
        func_001C4F38(arg0, 7);
        break;
    case 5:
        func_001C4F38(arg0, 8);
        break;
    case 6:
        func_001C4F38(arg0, 9);
        break;
    case 8:
        func_001C4F38(arg0, 10);
        break;
    case 10:
        func_001C4F38(arg0, 11);
        break;
    case 11:
        func_001C4F38(arg0, 12);
        break;
    case 12:
        func_001C4F38(arg0, 13);
        break;
    case 7:
        func_001C4F38(arg0, 6);
        break;
    default:
        break;
    }
    reinterpret_cast<GamSysWork4440 *>(D_007A4440.m_varBufA)->m_unk144 = arg0->m_pcCostume;
    register int c2 PS2_REG("$3") = arg0->m_pcCostume2;
    reinterpret_cast<GamSysWork4440 *>(D_007A4440.m_varBufA)->m_unk148 = c2;
}

// NON_MATCHING: 9/219 differ, 3 relocs differ, 13 edits
#ifdef NON_MATCHING
extern "C" void func_001CDBF0(GamMan *self)
{
    self->m_unk21F7C = -1;
    MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
    MagScene *scene = &system->m_scene;
    func_00135B78(scene);

    GamList<GamStatElem> *stats = self->m_unk2246C;
    if (stats->size() != 0) {
        stats->clear();
    }
    func_001C7210(&D_007812C0, 1, 0, 0);
    self->m_unk22530 = 0;
    reinterpret_cast<MagSystem *>(&D_006E9840)->func_0011948C();
    func_001CB24C(self, -1);
    func_001CB384(self, -1);

    DOOR_OBJ *door = self->m_doorObj;
    for (int i = 0; i < self->m_doorObjHead->m_unk08; ++i, ++door) {
        door->m_unk04 &= ~0x8000;
    }

    ScrVarBufB *vars = reinterpret_cast<ScrVarBufB *>(D_007A4440.m_varBufB);
    if (static_cast<int>(vars->m_words[7]) >= 0) {
        int noActor = -1;
        if ((vars->m_words[2] & 0x8000) == 0) {
            func_001C7A4C(self, 0xA00);
            self->m_findTargetItem = 0xA00;
        } else {
            self->m_pcEquipItemChrID = noActor;
        }
        func_001C7DEC(self);
        register ScrMan *script PS2_REG("$5") = &D_007A4440;
        register unsigned int byteOffset PS2_REG("$4") = 6 * sizeof(unsigned int);
        register unsigned int *flags PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        register unsigned int keepFirst PS2_REG("$6") = ~1U;
        register unsigned int keepSecond PS2_REG("$7") = ~2U;
        *flags &= keepFirst;
        register unsigned int keepThird PS2_REG("$8") = ~4U;
        flags = reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        *flags &= keepSecond;
        register unsigned int keepFourth PS2_REG("$9") = ~8U;
        flags = reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        *flags &= keepThird;
        flags = reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        *flags &= keepFourth;
    }

    int keepBuf = self->m_unk225E8;
    func_00218470("drop_stat() : m_p_keep_buf %x \n", keepBuf);
    SndMan *sound = &D_007B2580;
    int firstChannel = 1;
    GamTrgMan *triggers = reinterpret_cast<GamTrgMan *>(self->m_trg);
    int effectChannel = 8;
    func_0017F5E8(sound, firstChannel);
    func_0017F5E8(sound, effectChannel);
    func_001E1FA4(reinterpret_cast<GamSndMan *>(self->m_snd));

    self->m_callBackMenu[0] = 0;
    self->m_callBackMenu[1] = 0;
    self->m_callBackEhon[0] = 0;
    self->m_callBackEhon[1] = 0;
    self->m_callBackSeqEvt[0] = 0;
    self->m_callBackSeqEvt[1] = 0;
    int fade[7];
    fade[4] = 0;
    func_001CF95C(self);
    func_001CF6BC(self, 0, fade);
    func_001CBD0C(self, 0);
    func_0020F0C8(&D_007A4440, 1);
    func_001CED18(self);
    func_001DDC80(triggers);
    func_001DDAA8(triggers);

    register int first PS2_REG("$3") = 0x7F;
    register int second PS2_REG("$4") = 0x6F;
    register int third PS2_REG("$5") = 0x27F;
    register int fourth PS2_REG("$2") = 0x2FF;
    self->m_unk225F4[3] = fourth;
    self->m_unk225F4[1] = second;
    self->m_unk225F4[2] = third;
    self->m_unk225F4[0] = first;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CDBF0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CDF5C);

// Frees the model of every object of the VFchr list; with theKeep 0 the list
// is emptied too.
extern "C" void func_001CEA44(GamMan *self, int theKeep)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int area;
    GamList<ObjStat *> *list = self->getVFchrListPtr();

    it = list->begin();
    last = list->end();
    while (it != last) {
        int chr = (*it)->getChrID();
        int oid = (*it)->getOID();
        func_001DB31C(*it, 8, &area);
        if (chr != -1) {
            func_001D966C((int)*it);
        }
        if (theKeep == 0) {
            func_001CC004(self, oid);
            it = self->m_vfchrList.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" void func_001CEBF8(GamMan *self)
{
    GamList<ACHRstat *>::iterator it1;
    GamList<ACHRstat *>::iterator last1;
    GamList<FCHRstat *>::iterator it2;
    GamList<FCHRstat *>::iterator last2;

    it1 = self->m_achrList.begin();
    last1 = self->m_achrList.end();
    while (it1 != last1) {
        func_001D88FC(*it1);
        ++it1;
    }

    it2 = self->m_fchrList.begin();
    last2 = self->m_fchrList.end();
    while (it2 != last2) {
        func_001D88FC(*it2);
        ++it2;
    }
}

// NON_MATCHING: 126/370 differ, 5 relocs differ (size 0x5C8, game 0x5D0), 57 edits
#ifdef NON_MATCHING
extern "C" void func_001CED18(GamMan *self)
{
    GamList<ACHRstat *>::iterator actor;
    GamList<ACHRstat *>::iterator actorEnd;
    GamList<ObjStat *>::iterator object;
    GamList<ObjStat *>::iterator objectEnd;

    func_001D3588(self);
    actor = self->m_achrList.begin();
    actorEnd = self->m_achrList.end();
    while (actor != actorEnd) {
        register int oid PS2_REG("$21") = (*actor)->getOID();
        ACHRstat *player = self->m_pc;
        if (D_007B2060->m_words[2] & 0x8000) {
            int playerOid = 0;
            if (player) {
                playerOid = player->getOID();
            }
            if (oid == playerOid) {
                ++actor;
                continue;
            }
            ACHRstat *dog = self->m_dog;
            int dogOid = 0;
            if (dog) {
                dogOid = dog->getOID();
            }
            if (oid == dogOid) {
                ++actor;
                continue;
            }
        } else {
            int playerOid = 0;
            if (player) {
                playerOid = player->getOID();
            }
            if (oid == playerOid) {
                MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
                setPlayer__9MagSystemii(system, self->m_pcChrNo, self->m_unk21FF0);
                MagScene *scene = &system->m_scene;
                scene->getActor(self->m_pcChrNo)->func_00109B88(1);
                scene->getActor(self->m_pcChrNo)->func_00109B88(3);
                setPlayer__9MagSystemii(system, -1, 0);
                self->m_pc = 0;
                self->m_unk21FE0 = 0;
                self->m_pcChrNo = -1;
                self->m_pcLastMot = -1;
            }
            ACHRstat *dog = self->m_dog;
            int dogOid = 0;
            if (dog) {
                dogOid = dog->getOID();
            }
            if (oid == dogOid) {
                self->m_dog = 0;
                self->m_dogChrNo = -1;
            }
        }
        func_001D9F10(*actor, 1);
        ACHRstat *stat = *actor;
        unsigned int statOid = stat->getOID();
        if (((statOid >> 23) & 0x1F) == 2) {
            func_001634D4(&D_007B2140, statOid);
        }
        func_001D966C((int)stat);
        self->m_achrTbl[statOid & 0x1FF] = 0;
        delete *actor;
        actor = self->m_achrList.erase(actor);
    }

    typedef GamList<ObjStat *> ObjectList;
    object = reinterpret_cast<ObjectList &>(self->m_fchrList).begin();
    objectEnd = reinterpret_cast<ObjectList &>(self->m_fchrList).end();
    while (object != objectEnd) {
        self->delete_fchr_core(static_cast<FCHRstat *>(*object));
        delete *object;
        ObjectList::iterator pos = object;
        ObjectList::iterator next = pos;
        ++next;
        ObjectList &fixed = reinterpret_cast<ObjectList &>(self->m_fchrList);
        fixed.m_used.unlink(pos.m_node);
        fixed.m_free.push_back(pos.m_node);
        object = next;
    }

    object = self->m_avfchrList.begin();
    objectEnd = self->m_avfchrList.end();
    while (object != objectEnd) {
        func_001D966C((int)*object);
        ++object;
    }
    if (self->m_avfchrList.size() != 0) {
        self->m_avfchrList.clear();
    }
    if (static_cast<int>(D_007B2060->m_words[7]) >= 0) {
        return func_001CEA44(self, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CED18);
#endif

extern "C" void func_001CF2E8(GamMan *self)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    struct Tbl3 { int a, b, c; };
    extern const int D_002FBFD0[];
    Tbl3 tbl = *(const Tbl3 *)D_002FBFD0;

    func_001E7910(&D_007A3D80, &tbl, 2);

    it = self->m_achrList.begin();
    last = self->m_achrList.end();
    while (it != last) {
        int kind = ((unsigned int)(*it)->getOID() >> 23) & 0x1F;
        if (kind != 2) {
            ++it;
        } else {
            func_001D9F10((ACHRstat *)(*it), 1);
            ACHRstat *chr = *it;
            int oid = chr->getOID();
            if ((((unsigned int)oid >> 23) & 0x1F) == kind) {
                func_001634D4(&D_007B2140, oid);
            }
            func_001D966C((int)chr);
            self->m_achrTbl[oid & 0x1FF] = 0;
            delete *it;
            it = self->m_achrList.erase(it);
        }
    }
}

extern "C" void func_001CF518(GamMan *self, int arg1)
{
    GamList<ACHRstat *>::iterator it1;
    GamList<ACHRstat *>::iterator last1;
    GamList<ObjStat *>::iterator it2;
    GamList<ObjStat *>::iterator last2;

    func_001D3588(self);

    for (it1 = self->m_achrList.begin(), last1 = self->m_achrList.end(); it1 != last1; ++it1) {
        func_001D95C4((ObjStat *)(*it1), arg1);
    }

    for (it2 = ((GamList<ObjStat *> *)&self->m_fchrList)->begin(), last2 = ((GamList<ObjStat *> *)&self->m_fchrList)->end(); it2 != last2; ++it2) {
        func_001D95C4((ObjStat *)(*it2), arg1);
    }

    for (it2 = self->m_avfchrList.begin(), last2 = self->m_avfchrList.end(); it2 != last2; ++it2) {
        func_001D95C4((ObjStat *)(*it2), arg1);
    }
}


inline void S2dMes::setMessageSpriteDispOn_(int a, int b, bool c)
    {
        func_00191F98(this, a);
        func_00191ED0(this, a);
        func_00191D20(this, a, 1);
        func_00191D74(this, a, 1);
        if (c) {
            func_00191DC8(this, a, b);
        }
    }
inline void S2dMes::setMessageSpriteStdPoint(int a, int b, int c, int d)
    {
        func_00191C00(this, a, b, c, d);
    }
inline void S2dMes::setMessageSpriteOffPoint(int a, int b, int c)
    {
        func_00191C64((char *)this, a, b, c);
    }
inline void S2dMes::setMessageSpriteFadeIn_(int a, int b)
    {
        func_00191F98(this, a);
        func_00191E04(this, a, b);
    }
inline void S2dMes::setMessageSpriteFadeOut(int a, int b)
    {
        func_00191E58(this, a, b);
    }

static inline S2dMes *getS2dMes()
{
    unsigned int off = 0x42BB0;
    return (S2dMes *)(D_006FBD80 + off);
}

extern "C" void func_001CF6BC(GamMan *arg0, int arg1, int *arg2)
{
    if (arg1 != 0) {
        getS2dMes()->setMessageSpriteDispOn_(3, arg2[0], true);
        getS2dMes()->setMessageSpriteStdPoint(3, arg2[1] << 4, arg2[2] << 4, 0x80010);
        getS2dMes()->setMessageSpriteOffPoint(3, arg2[5] << 4, arg2[6] << 4);
        return getS2dMes()->setMessageSpriteFadeIn_(3, arg2[3]);
    } else {
        getS2dMes()->setMessageSpriteFadeOut(3, arg2[4]);
    }
}

extern "C" void func_001CF7D0(GamMan *arg0, const GamMsgRect *arg1)
{
    arg0->m_unk22280 = *arg1;
}

extern "C" void func_001CF854(GamMan *arg0, int arg1, int arg2, int arg3)
{
    int temp_v0;

    if (func_001E7D7C((GamTaskMan *)&D_007A3D80, arg0->m_msgTaskID) != 0) {
        func_001E7724((GamTaskMan *)&D_007A3D80, arg0->m_msgTaskID);
        arg0->m_msgTaskID = -1;
    }
    temp_v0 = (int)__builtin_new(0x9C0);
    func_001F4A24(temp_v0, arg1, arg2, (int)&arg0->m_unk22280, 1, arg0->m_msgMode, arg3);
    func_001E71FC((GamTaskMan *)&D_007A3D80, 1, -1, 1, 0, (CmnITask *)temp_v0, 0, (int *)&arg0->m_msgTaskID, 0x11);
}

extern "C" void func_001CF95C(GamMan *arg0)
{
    if (func_001E7D7C((GamTaskMan *)&D_007A3D80, arg0->m_msgTaskID) != 0) {
        func_001E7724((GamTaskMan *)&D_007A3D80, arg0->m_msgTaskID);
        arg0->m_msgTaskID = -1;
    }
    arg0->m_msgMode = 0;
}

extern "C" int func_001CF9D4(GamMan *self)
{
    register GamMan *self_reg PS2_REG("$16") = self;
    register int var_s1 PS2_REG("$17") = 0;
    int temp_v0;

    if (func_001E7D7C(&D_007A3D80, self_reg->m_msgTaskID) == 0) {
        temp_v0 = self_reg->m_sysMsgHND;
        if (temp_v0 != -1) {
            char *p = (char *)&D_006E9840;
            if (func_0013F444(p + 0x12540, temp_v0) != 0) {
                goto block_3;
            }
        }
    } else {
block_3:
        var_s1 = 1;
    }
    return var_s1;
}

extern "C" void func_001CFA5C(GamMan *self, int theA)
{
    MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
    self->m_sysMsgHND = system->m_scene.func_0013F280(theA, 0, 0);
}

extern "C" void func_001CFAA8(GamMan *arg0)
{
    int temp_v0 = arg0->m_sysMsgHND;
    if (temp_v0 != -1) {
        char *p = (char *)&D_006E9840;
        func_00135594(p + 0x12540, temp_v0);
        func_001348B0(p + 0x12540, arg0->m_sysMsgHND);
        arg0->m_sysMsgHND = -1;
    }
    arg0->m_msgMode = 0;
}

extern "C" void func_001CFB38(GamMan *arg0, int arg1)
{
    arg0->m_sysMsgHND = arg1;
}

extern "C" float func_001CFB48(int arg0, unsigned int arg1, unsigned int arg2)
{
    EffVec4A8 v1;
    EffVec4A8 v2;

    if (func_001D046C(arg0, arg1) == 0 || func_001D046C(arg0, arg2) == 0) {
        return 0.0f;
    }
    func_001D05F4(arg0, arg1, (int)&v1);
    func_001D05F4(arg0, arg2, (int)&v2);
    return func_00217F10(v2.x - v1.x, v2.z - v1.z);
}

extern "C" int func_001CFBE4(int arg0, unsigned int arg1, int arg2)
{
    if (func_001D046C(arg0, arg1) == 0) {
        return 0;
    }

    switch ((arg1 >> 28) & 3) {
    case 0:
        func_001DB7CC(reinterpret_cast<int>(func_001D2D00(reinterpret_cast<GamMan *>(arg0), arg1)), arg2);
        break;
    case 1:
        func_001D89C4(reinterpret_cast<int>(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1)), arg2);
        break;
    case 2:
        func_001DB7CC(reinterpret_cast<int>(func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1)), arg2);
        break;
    }

    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001CFCA8);

extern "C" void func_001CFDA4(int arg0, unsigned int arg1, int arg2)
{
    register unsigned int v0 PS2_REG("$2") = arg1 >> 28;
    register unsigned int a3 PS2_REG("$7") = v0 & 3;
    switch (a3) {
    case 1:
        func_001D8FEC((ObjStat *)(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1)), arg2);
        break;
    case 2:
        func_001D8FEC((ObjStat *)(func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1)), arg2);
        break;
    }
}

extern "C" int func_001CFE1C(int arg0, unsigned int arg1)
{
    int temp_a2;

    temp_a2 = (arg1 >> 0x1C) & 3;
    switch (temp_a2) {                              
    case 1:
        return func_001D8DC4(reinterpret_cast<int>(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1)));
    case 2:
        return func_001D8DC4(reinterpret_cast<int>(func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1)));
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBFD0);

extern "C" void func_001CFE78(GamMan *self, unsigned int oid, float *rotation)
{
    const double pi = 3.1415926535897932384626433832795;
    const double fullTurn = 6.283185307179586476925286766559;
    register double lowerX PS2_REG("$18") = -pi;
    if (rotation[0] < lowerX || rotation[0] > pi) {
        float x = rotation[0];
        if (x < lowerX) {
            x += fullTurn;
        }
        register double upper PS2_REG("$19") = pi;
        if (x > upper) {
            x -= fullTurn;
        }
        rotation[0] = x;
        if (x < lowerX || x > upper) {
            return;
        }
    }

    register double lowerY PS2_REG("$18") = -pi;
    if (rotation[1] < lowerY || rotation[1] > pi) {
        float y = rotation[1];
        if (y < lowerY) {
            y += fullTurn;
        }
        register double upper PS2_REG("$19") = pi;
        if (y > upper) {
            y -= fullTurn;
        }
        rotation[1] = y;
        if (y < lowerY || y > upper) {
            return;
        }
    }

    register double lowerZ PS2_REG("$18") = -pi;
    if (rotation[2] < lowerZ || rotation[2] > pi) {
        float z = rotation[2];
        if (z < lowerZ) {
            z += fullTurn;
        }
        register double upper PS2_REG("$19") = pi;
        if (z > upper) {
            z -= fullTurn;
        }
        rotation[2] = z;
        if (z < lowerZ || z > upper) {
            return;
        }
    }

    switch ((oid >> 28) & 3) {
    case 1:
        func_001D8A8C(reinterpret_cast<ObjStat *>(func_001D2B8C(self, oid)), rotation);
        break;
    case 0: {
        ObjStat *object = func_001D2D00(self, oid);
        if (object != 0) {
            func_001DB898(object, rotation);
        }
        break;
    }
    case 2: {
        ObjStat *object = reinterpret_cast<ObjStat *>(func_001D2BA8(self, oid));
        if (object != 0) {
            func_001DB898(object, rotation);
        }
        break;
    }
    }
}

extern "C" void func_001D024C(int self, unsigned int oid, float angle)
{
    float rotation[4];
    register double lower PS2_REG("$19") = (-3.1415926535897932384626433832795);
    if (angle < lower || angle > 3.1415926535897932384626433832795) {
        if (angle < lower) angle += 6.283185307179586476925286766559;
        register double upper PS2_REG("$20") = 3.1415926535897932384626433832795;
        if (angle > upper) angle -= 6.283185307179586476925286766559;
        if (angle < lower || angle > upper) return;
    }
    switch ((oid >> 28) & 3) {
    case 0: {
        void *object = func_001D2D00(reinterpret_cast<GamMan *>(self), oid);
        func_001DB774((ObjStat *)object, (float *)rotation);
        rotation[1] = angle;
        func_001DB898((ObjStat *)object, (float *)rotation);
        break;
    }
    case 1: {
        void *object = func_001D2B8C(reinterpret_cast<GamMan *>(self), oid);
        func_001D8964((ObjStat *)object, (float *)rotation);
        rotation[1] = angle;
        func_001D8A8C((ObjStat *)object, (float *)rotation);
        break;
    }
    case 2: {
        void *object = func_001D2BA8(reinterpret_cast<GamMan *>(self), oid);
        func_001DB774((ObjStat *)object, (float *)rotation);
        rotation[1] = angle;
        func_001DB898((ObjStat *)object, (float *)rotation);
        break;
    }
    default:
        break;
    }
}

extern "C" int func_001D044C(GamMan *arg0)
{
    return arg0->m_achrList.m_used.m_num;
}

extern "C" int func_001D045C(GamMan *arg0)
{
    return arg0->m_fchrList.m_used.m_num;
}

extern "C" int func_001D046C(int arg0, unsigned int arg1)
{
    switch ((arg1 >> 28) & 3) {
    case 0:
        return func_001D2B10(arg0, arg1);
    case 1:
        return func_001D2AAC(arg0, arg1);
    case 2:
        if (((arg1 >> 23) & 0x1F) == 5) {
            if (func_001D2B10(arg0, arg1) != 0) {
                return 1;
            }
            return func_001D2ADC(arg0, arg1) != 0;
        }
        return func_001D2ADC(arg0, arg1);
    default:
        return 0;
    }
}

extern "C" int func_001D0530(GamMan *arg0, int arg1)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamList<GamItemStock> *list = arg0->getItemStockPtr();
    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_item.m_oid == arg1) {
            return 1;
        }
        ++it;
    }

    GamItemHave *vec = arg0->getItemHavePtr();
    GamItem *start = vec->m_begin;
    GamItem *finish = vec->m_end;
    for (; start != finish; start++) {
        if (start->m_oid == arg1) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_001D05F4(int arg0, unsigned int arg1, int arg2)
{
    if (func_001D046C(arg0, arg1) == 0) {
        return 0;
    }

    switch ((arg1 >> 28) & 3) {
    case 0:
        func_001DB71C(func_001D2D00(reinterpret_cast<GamMan *>(arg0), arg1), (float *)arg2);
        break;
    case 1:
        func_001D890C((ObjStat *)func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1), (float *)arg2);
        break;
    case 2:
        func_001DB71C((ObjStat *)func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1), (float *)arg2);
        break;
    }

    return 1;
}

extern "C" int func_001D06B8(int arg0, unsigned int arg1, int arg2)
{
    int var_v0;
    int temp_v1;

    var_v0 = func_001D046C(arg0, arg1);
    temp_v1 = (arg1 >> 0x1C) & 3;
    if (var_v0 != 0) {
        switch (temp_v1) {                          
        case 1:
            func_001D8964((ObjStat *)(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1)), (float *)arg2);
block_6:
            var_v0 = (int) 1;
            
            return var_v0;
        case 2:
            func_001DB774((ObjStat *)(func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1)), (float *)arg2);
            goto block_6;
        default:
            return (int) 1;
        }
    } else {
        return var_v0;
    }
}

extern "C" int func_001D0758(int arg0, unsigned int arg1, float *arg2)
{
    void *actor = 0;
    if (func_001D046C(arg0, arg1) != 0) {
        switch ((arg1 >> 28) & 3) {
        case 1:
            actor = (void *)func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        case 2:
            actor = (void *)func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        }
        *arg2 = func_0010A650__8DogActor((void *)((char *)&D_006FE6A0 + static_cast<ObjStat *>(actor)->m_chrID * 0x4D0));
        return 1;
    }
    return 0;
}

extern "C" void func_001D080C(int arg0, unsigned int arg1, int arg2)
{
    void *actor = 0;
    int pos2 = arg2 + 0x10;

    if (func_001D046C(arg0, arg1) != 0) {
        switch ((arg1 >> 28) & 3) {
        case 1:
            actor = (void *)func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        case 2:
            actor = (void *)func_001D2BA8(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        }
        register void *a0 PS2_REG("$4");
        do { a0 = actor; } while (0);
        func_001D932C((void *)a0, 5, (void *)arg2);
        func_001D932C((void *)actor, 6, (void *)pos2);
        func_001D5BC8((GamMan *)arg0, 0, arg1);

        int stack[12];
        stack[0] = 5;
        stack[1] = 0;
        char *p = (char *)&D_006E9840;
        int off = 0x12540;
        stack[6] = func_00135E20((void *)(p + off), (const float *)arg2, (const float *)pos2);
        func_001D932C((void *)actor, 0x18, (void *)stack);
    }
}

// NON_MATCHING: 39/210 differ, 39 edits
#ifdef NON_MATCHING
extern "C" void func_001D091C(GamMan *self, unsigned int oid, float *box)
{
    ObjStat *object = 0;
    if (func_001D046C((int)self, oid) != 0) {
        switch ((oid >> 28) & 3) {
        case 1:
            object = (ObjStat *)func_001D2B8C(self, oid);
            break;
        case 2:
            object = (ObjStat *)func_001D2BA8(self, oid);
            break;
        }

        float p1[4];
        float p2[4];
        float corners[4][2];
        tagColParam::Quad col;
        MagSystem *system = reinterpret_cast<MagSystem *>(&D_006E9840);
        MagScene *scene = &system->m_scene;
        MagPrivateColli *colli = scene->m_private_colli;

        float boxHeight = box[4];
        float size = (box[3] - boxHeight) + box[5];
        col.m_top = box[1];
        col.m_bottom = -boxHeight;
        int count = 4;
        int type = 6;
        col.m_type = type;
        col.m_count = count;
        col.m_size = size / 3.0f;

        register float half PS2_REG("$f22") = 0.5f;
        register float margin PS2_REG("$f23") = 1.0f;
        register float widthX PS2_REG("$f20") = cosf(box[6]);
        register float halfWidth PS2_REG("$f21") = box[3];
        register float depthX PS2_REG("$f0") = sinf(box[6]);
        register float depthOppositeX PS2_REG("$f1") = box[5];
        halfWidth *= half;
        register float height PS2_REG("$f12") = box[4];
        depthOppositeX *= half;
        register float edgeBottom PS2_REG("$f8") = box[1];
        register float widthOppositeZ PS2_REG("$f5") = -depthX;
        register float centerX PS2_REG("$f9") = box[0];
        register float centerZ PS2_REG("$f10") = box[2];
        register float widthOppositeX PS2_REG("$f3") = -halfWidth;
        register float farX PS2_REG("$f2") = -depthOppositeX;
        register float lastZ PS2_REG("$f7") = widthX * depthOppositeX;
        register float widthZ PS2_REG("$f4") = depthX * halfWidth;
        widthOppositeX = widthX * widthOppositeX;
        register float nearZ PS2_REG("$f11") = widthX * farX;
        depthOppositeX = depthX * depthOppositeX;
        widthX *= halfWidth;
        depthX *= farX;
        widthOppositeZ *= halfWidth;

        register float nextZ PS2_REG("$f6") = widthOppositeZ + lastZ;
        widthOppositeZ += nearZ;
        farX = widthX + depthOppositeX;
        lastZ = widthZ + lastZ;
        widthX += depthX;
        widthZ += nearZ;
        depthOppositeX = widthOppositeX + depthOppositeX;
        widthOppositeX += depthX;
        p1[1] = edgeBottom;
        edgeBottom -= height;
        p2[2] = widthOppositeZ += centerZ;
        p1[2] = widthZ += centerZ;
        corners[2][0] = farX += centerX;
        p1[0] = widthOppositeX += centerX;
        corners[0][0] = widthOppositeX;
        corners[3][0] = depthOppositeX += centerX;
        corners[0][1] = widthZ;
        corners[1][1] = widthOppositeZ;
        corners[2][1] = nextZ += centerZ;
        p2[0] = widthX += centerX;
        corners[3][1] = lastZ += centerZ;
        p2[1] = edgeBottom -= margin;
        corners[1][0] = widthX;
        col.m_edge[0] = func_00135E20(colli, p1, p2);

        register float edgeY PS2_REG("$f5") = box[1];
        p1[0] = corners[1][0];
        p1[2] = corners[1][1];
        p2[0] = corners[2][0];
        p2[2] = corners[2][1];
        p1[1] = edgeY;
        p2[1] = (edgeY - box[4]) - margin;
        col.m_edge[1] = func_00135E20(colli, p1, p2);

        edgeY = box[1];
        p1[0] = corners[2][0];
        p1[2] = corners[2][1];
        p2[0] = corners[3][0];
        p2[2] = corners[3][1];
        p1[1] = edgeY;
        p2[1] = (edgeY - box[4]) - margin;
        col.m_edge[2] = func_00135E20(colli, p1, p2);

        edgeY = box[1];
        p1[0] = corners[3][0];
        p1[2] = corners[3][1];
        p2[0] = corners[0][0];
        p2[2] = corners[0][1];
        p2[1] = (edgeY - box[4]) - margin;
        p1[1] = edgeY;
        col.m_edge[3] = func_00135E20(colli, p1, p2);

        func_001D932C(object, 0x1003, corners);
        func_001D89C4((int)object, (int)box);
        func_001D932C(object, 0x18, &col);
        func_001D5BC8(self, 0, oid);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001D091C);
#endif

extern "C" void func_001D0C64(GamMan *arg0, unsigned int arg1, GamColliQuad *arg2)
{
    void *actor = 0;
    if (func_001D046C((int)arg0, arg1) != 0) {
        switch ((arg1 >> 28) & 3) {
        case 1:
            actor = (void *)func_001D2B8C(arg0, arg1);
            break;
        case 2:
            actor = (void *)func_001D2BA8(arg0, arg1);
            break;
        }
        float p1[4];
        float p2[4];
        float pts[4][2];
        struct {
            int m_type;
            int m_num;
            float m_unk08;
            float m_unk0C;
            float m_unk10;
            int m_pad14;
            int m_id[4];
        } col;

        char *p = (char *)&D_006E9840;
        int off = 0x12540;
        void *colli = p + off;

        register float x2 PS2_REG("$f10") = arg2->m_pt[2][0];
        register float z1 PS2_REG("$f3") = arg2->m_pt[1][1];
        register float z2 PS2_REG("$f8") = arg2->m_pt[2][1];
        register float three PS2_REG("$f6") = 3.0f;
        col.m_unk10 = ((z1 - x2) + z2) / three;
        col.m_type = 6;
        col.m_num = 4;
        col.m_unk08 = -arg2->m_h;
        col.m_unk0C = arg2->m_y;

        register float x0 PS2_REG("$f11") = arg2->m_pt[0][0];
        register float z0 PS2_REG("$f9") = arg2->m_pt[0][1];
        pts[0][0] = x0;
        pts[0][1] = z0;
        register float x1 PS2_REG("$f7") = arg2->m_pt[1][0];
        pts[1][0] = x1;
        pts[1][1] = z1;
        register float x3 PS2_REG("$f4") = arg2->m_pt[3][0];
        register float z3 PS2_REG("$f5") = arg2->m_pt[3][1];
        pts[2][0] = x3;
        pts[2][1] = z3;
        pts[3][0] = x2;
        pts[3][1] = z2;

        p1[0] = x0;
        p1[1] = arg2->m_y;
        p1[2] = z0;
        p2[0] = x1;
        p2[1] = arg2->m_y - arg2->m_h;
        p2[2] = z1;
        col.m_id[0] = func_00135E20((void *)colli, (const float *)p1, (const float *)p2);

        p1[0] = pts[1][0];
        p1[1] = arg2->m_y;
        p1[2] = pts[1][1];
        p2[0] = pts[2][0];
        p2[1] = arg2->m_y - arg2->m_h;
        p2[2] = pts[2][1];
        col.m_id[1] = func_00135E20((void *)colli, (const float *)p1, (const float *)p2);

        p1[0] = pts[2][0];
        p1[1] = arg2->m_y;
        p1[2] = pts[2][1];
        p2[0] = pts[3][0];
        p2[1] = arg2->m_y - arg2->m_h;
        p2[2] = pts[3][1];
        col.m_id[2] = func_00135E20((void *)colli, (const float *)p1, (const float *)p2);

        p1[0] = pts[3][0];
        p1[1] = arg2->m_y;
        p1[2] = pts[3][1];
        p2[0] = pts[0][0];
        p2[1] = arg2->m_y - arg2->m_h;
        p2[2] = pts[0][1];
        col.m_id[3] = func_00135E20((void *)colli, (const float *)p1, (const float *)p2);

        func_001D932C((void *)actor, 0x1003, (void *)pts);
        p1[0] = pts[0][0];
        p1[1] = arg2->m_y;
        p1[2] = pts[0][1];
        func_001D89C4((int)actor, (int)p1);
        func_001D932C((void *)actor, 0x18, (void *)&col);
        func_001D5BC8((GamMan *)arg0, 0, arg1);
    }
}

// NON_MATCHING: 96/116 differ, 9 relocs differ (size 0x1D0, game 0x1D4), 19 edits
#ifdef NON_MATCHING
struct ColTaskParam_D0EFC { int unk00; float unk04; int unk08[2]; tagColParam col; };
static inline void getColPrm_D0EFC(ObjStat *o, void *theOut) { *(tagColParam *)theOut = o->m_colPrm; }
extern "C" void func_001F47F0(TskSeqEvent *, int, int, const TskSeqEvent::Params *);
extern "C" void func_001D0EFC(GamMan *arg0, ACHRstat *arg1, int arg2, float fparg0) {
    char sp10[32];
    int *s2 = &arg1->m_unk3E4;
    func_001D544C(arg0, arg1->m_oid, (void *)sp10, 1);
    if (!arg1->checkFlg(0x08000000)) {
        tagColParam sp30;
        getColPrm_D0EFC(arg1, &sp30);
        int flag = 0;
        if (*(int *)&sp30 != 2 || func_001E7D7C((GamTaskMan *)&D_007A3D80, *s2) != 0) {
            flag = 1;
        }
        if (flag == 0) {
            ((int *)&sp30)[4] = 0;
            ((int *)&sp30)[1] = 4;
            arg1->m_colPrm = sp30;
            ColTaskParam_D0EFC sp60;
            sp60.unk00 = 0x3C;
            sp60.unk04 = fparg0;
            sp60.col = sp30;
            if (func_001E7D7C((GamTaskMan *)&D_007A3D80, *s2) != 0) {
                if (arg2 == 0) {
                    static_cast<TskSeqEvent *>(func_001E79C0(&D_007A3D80, *s2))->set_col_scale_dist(fparg0);
                }
            } else if (func_001E7D7C((GamTaskMan *)&D_007A3D80, *s2) == 0) {
                TskSeqEvent *obj = static_cast<TskSeqEvent *>(operator new(sizeof(TskSeqEvent)));
                func_001F47F0(obj, arg1->m_oid, 0, reinterpret_cast<const TskSeqEvent::Params *>(&sp60));
                func_001E71FC(&D_007A3D80, 1, -1, 1, 0, obj, 0, s2, 0x11);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001D0EFC);
#endif

extern "C" int func_001D10D0(GamMan *self, unsigned int oid, int flags)
{
    int found = func_001D046C((int)self, oid);
    if (found == 0) {
        return found;
    }

    switch ((oid >> 28) & 3) {
    case 1: {
        ACHRstat *actor = func_001D2B8C(self, oid);
        if (flags & 0x40) {
            actor->unsetFlg(0x10000080);
            func_001D8EA8(actor);
            func_001D5BC8(self, 0, oid);
            if (((oid >> 23) & 0x1F) == 2) {
                float height = func_001D4A3C(self, oid, 0);
                register GamMan *manager PS2_REG("$4") = self;
                register ACHRstat *target PS2_REG("$5") = actor;
                register float distance PS2_REG("$f12") = height;
                func_001D0EFC(manager, target, 1, distance);
            }
        }
        if (flags & 0x10000000) {
            func_001D5DA0(self, oid);
        }
        if (flags & 1) {
            if (oid == (unsigned int)self->m_unk21FCC) {
                int equipChrID = self->m_pcEquipItemChrID;
                if (equipChrID != -1) {
                    setMagSceneActorHide(*reinterpret_cast<MagScene *>(D_006FBD80), equipChrID, true);
                }
            }
            int attachID = actor->get_attach_id();
            if (attachID != -1 && func_001D046C((int)self, attachID) != 0) {
                setMagSceneActorHide(*reinterpret_cast<MagScene *>(D_006FBD80), func_001CBE38((int)self, attachID), true);
            }
            func_001D95C4(actor, 1);
            if (((oid >> 23) & 0x1F) == 2) {
                flg3F4_C5A5C(actor) &= ~1;
            }
        }
        if (flags & 0x10) {
            func_001CB8E4((int)self, oid, 0x32, 0);
        }
        actor->setFlg(flags);
        return 1;
    }
    case 0:
    case 2: {
        ObjStat *obj = func_001D2D00(self, oid);
        if (obj != 0) {
            obj->setFlg(flags);
            if (flags & 1) {
                func_001CBB80(self, oid);
                func_001D95C4(obj, 1);
            }
        }
        obj = func_001D2BA8(self, oid);
        if (obj != 0) {
            unsigned int objFlags = obj->getFlg() | flags;
            obj->updateFlg(objFlags);
            if (flags & 0x40) {
                obj->updateFlg(objFlags & ~0x10000080);
                func_001D8EA8(obj);
                func_001D5BC8(self, 0, oid);
                func_001D8EA8(obj);
            }
            if (flags & 0x10000000) {
                func_001D5DA0(self, oid);
            }
            if (flags & 1) {
                func_001CBB80(self, oid);
                func_001D95C4(obj, 1);
            }
            if ((flags & 0x10) && func_001C96C8(self, oid) != 0) {
                func_001CB8E4((int)self, oid, 0x32, 0);
            }
        }
        return 1;
    }
    default:
        return 0;
    }
}

// NON_MATCHING: 131/194 differ, 15 relocs differ (size 0x308, game 0x310), 21 edits
#ifdef NON_MATCHING
extern "C" int func_001D1410(GamMan *self, unsigned int oid, int flags)
{
    int found = func_001D046C((int)self, oid);
    if (found == 0) {
        return found;
    }

    switch ((oid >> 28) & 3) {
    case 1: {
        ACHRstat *actor = (ACHRstat *)func_001D2B8C(self, oid);
        if (flags & 0x40) {
            func_001D5DA0(self, oid);
            actor->setFlg(0x10000080);
            func_001E7724(&D_007A3D80, actor->m_unk3E8);
        }
        if (flags & 0x10000000) {
            func_001D8DC4((int)actor);
        }
        if (flags & 1) {
            func_001D95C4(actor, 0);
            if (oid == (unsigned int)self->m_unk21FCC) {
                register int equipChrID PS2_REG("$5") = self->m_pcEquipItemChrID;
                if (equipChrID != -1 && !self->chkSysFlg2(0x04000000)) {
                    register DogActor *equipped PS2_REG("$4") = &D_006FE6A0[equipChrID];
                    equipped->setHide(false);
                }
            }
            int attachID = actor->get_attach_id();
            if (attachID != -1 && func_001D046C((int)self, attachID) != 0) {
                int chrID = func_001CBE38((int)self, attachID);
                register DogActor *attached PS2_REG("$4") = &D_006FE6A0[chrID];
                attached->setHide(false);
            }
        }
        if (flags & 0x10) {
            func_001CBB80(self, oid);
        }
        actor->unsetFlg(flags);
        return 1;
    }
    case 0:
    case 2: {
        ObjStat *obj = func_001D2D00(self, oid);
        if (obj != 0) {
            obj->unsetFlg(flags);
        }
        obj = (ObjStat *)func_001D2BA8(self, oid);
        if (obj != 0) {
            obj->unsetFlg(flags);
            if (flags & 0x40) {
                func_001D8EA8(obj);
                obj->setFlg(0x10000080);
                func_001D5DA0(self, oid);
                func_001D5DA0(self, oid);
            }
            if (flags & 0x10000000) {
                func_001D8DC4((int)obj);
            }
            if (flags & 1) {
                unsigned int objFlags = obj->getFlg();
                if (!(objFlags & 0x200000)) {
                    func_001D95C4(obj, 0);
                    if (func_001C96C8(self, oid) != 0 && ((oid >> 23) & 0x1F) == 5) {
                        func_001CB8E4((int)self, oid, 0x32, 0);
                    }
                } else {
                    obj->updateFlg(objFlags | 1);
                }
            }
            if (flags & 0x10) {
                func_001CBB80(self, oid);
            }
        }
        return 1;
    }
    default:
        return 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/gamman", func_001D1410);
#endif

extern "C" int func_001D1720(GamMan *arg0, unsigned int arg1, int arg2)
{
    void *var_v0_2;

    if (func_001D046C((int)arg0, arg1) != 0) {
        switch ((arg1 >> 28) & 3) {
        case 0:
            var_v0_2 = func_001D2D00(reinterpret_cast<GamMan *>(arg0), arg1);
            break;
        case 1:
            var_v0_2 = (void *)func_001D2B8C(arg0, arg1);
            break;
        case 2:
            var_v0_2 = (void *)func_001D2BA8(arg0, arg1);
            break;
        default:
            return 0;
        }
        return (static_cast<ObjStat *>(var_v0_2)->m_flg & arg2) != 0;
    }
    return 0;
}

extern "C" int func_001D17C8(int arg0, unsigned int arg1, unsigned int arg2)
{
    switch ((arg1 >> 0x1C) & 3) {
    case 1:
        return (reinterpret_cast<ACHRstat *>(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1))->m_unk3EC[arg2 >> 24] & arg2 & 0xFFFFFF) != 0;
    case 2:
        return 0;
    default:
        return 0;
    }
}

extern "C" void func_001D1838(GamMan *self, unsigned int arg1, unsigned int arg2)
{
    register unsigned int v0 PS2_REG("$2") = arg1 >> 28;
    register unsigned int a3 PS2_REG("$7") = v0 & 3;
    switch (a3) {
    case 1: {
        register char *ret PS2_REG("$2") = (char *)func_001D2B8C(self, arg1);
        int mask = arg2 & 0x00FFFFFF;
        register int idx PS2_REG("$3") = (arg2 >> 24) << 2;
        idx += (int)ret;
        idx += 0x3EC;
        *(int *)idx |= mask;
        break;
    }
    case 2:
        *(int *)((char *)func_001D2BA8(self, arg1) + 0x120) |= arg2;
        break;
    default:
        break;
    }
}

extern "C" void func_001D18C4(GamMan *self, unsigned int arg1, unsigned int arg2)
{
    register unsigned int v0 PS2_REG("$2") = arg1 >> 28;
    register unsigned int a3 PS2_REG("$7") = v0 & 3;
    switch (a3) {
    case 1: {
        register char *ret PS2_REG("$2") = (char *)func_001D2B8C(self, arg1);
        int mask = arg2 & 0x00FFFFFF;
        register int idx PS2_REG("$3") = (arg2 >> 24) << 2;
        idx += (int)ret;
        idx += 0x3EC;
        *(int *)idx &= ~mask;
        break;
    }
    case 2:
        *(int *)((char *)func_001D2BA8(self, arg1) + 0x120) &= ~arg2;
        break;
    default:
        break;
    }
}

extern "C" int func_001D1958(int arg0, unsigned int arg1)
{
    int temp_a2;

    temp_a2 = (arg1 >> 0x1C) & 3;
    switch (temp_a2) {                              
    case 1:
        return func_001D9F40(reinterpret_cast<int>(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1)));
    case 2:
        return 0;
    default:
        return 0;
    }
}

extern "C" int func_001D19A8(int arg0, unsigned int arg1)
{
    int temp_a2;

    temp_a2 = (arg1 >> 0x1C) & 3;
    switch (temp_a2) {                              
    case 1:
        return func_001D9F84((ACHRstat *)(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1)));
    case 2:
        return 0;
    default:
        return 0;
    }
}

extern "C" int func_001D19F8(int arg0, unsigned int arg1)
{
    int temp_a2;

    temp_a2 = (arg1 >> 0x1C) & 3;
    switch (temp_a2) {                              
    case 1:
        return func_001DA05C((ACHRstat *)(func_001D2B8C(reinterpret_cast<GamMan *>(arg0), arg1)));
    case 2:
        return 0;
    default:
        return 0;
    }
}

extern "C" int func_001D1A48()
{
    return ~(*(int *)((int)&D_00727BD0)) != 0;
}



























extern "C" void func_001D1A5C(GamMan *self, unsigned int oid1, unsigned int oid2, const char *nodeName)
{
    if (func_001D046C((int)self, oid1) != 0 && func_001D046C((int)self, oid2) != 0) {
        int buf[4];
        memset((void *)buf, 0, 0x10);
        int chr1 = func_001CBE38((int)&D_007812C0, oid1);
        int chr2 = func_001CBE38((int)&D_007812C0, oid2);
        func_001CFBE4((int)self, oid1, (int)buf);
        int node = ((ModelStub_D1A5C *)D_006FE6A0)[chr2].getNodeIndexByName(nodeName);
        if (chr1 == -1 || chr2 == -1 || node == -1) {
            scePrintf("chr_id : %d , %d node %s invalid attach param. \n", chr1, chr2, nodeName);
        } else {
            attachActor__9MagSystemiii(&D_006E9840, chr1, chr2, node);
            if (((oid2 >> 28) & 3) == 1) {
                *(unsigned int *)((char *)func_001D2B8C(self, oid2) + 0x254) = oid1;
            }
        }
    }
}
