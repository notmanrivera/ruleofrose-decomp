#include "include_asm.h"
#include "sdk/vu0copy.h"
#include "unk/EventTestTask.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "sdk/ctype.h"
#include "bed/bedmemory.h"
#include "dog/dogactor.h"
#include "game/gamman.h"
#include "game/gamflags.h"
#include "game/gamtrg.h"
#include "unk/WrdSrv.h"
#define MAGLIFE_EXTERNAL_RTTI
#include "mag/magsystem.h"

extern "C" float func_0026CAD0(float x);
extern int D_002DB2A0;
extern int D_002DB2A4;
extern int D_002DB2A8;
extern int D_002DB2AC;
extern int D_002DB2B0;
extern const unsigned char D_00301AF8[];
extern unsigned char D_007B4E08[];
extern unsigned char D_007B4E28[];
extern char D_007B4E48[];
extern EventEntry64 D_007B4EC8[0x28];
extern int D_007B5968[0x28];
extern int D_007B5A08[0x28];
extern int D_007A3208;
extern BedMemory D_006E9800;
extern MagScene D_006FBD80;
extern DogActor D_006FE6A0[];
extern int D_002DB2B8;
extern "C" void func_00131618(MagScene *arg0, float fparg0);
extern "C" void func_00216AD0(EventTestTask *self);
extern "C" void func_00217260(EventTestTask *self);
extern "C" int func_00279C98(char *, const char *, ...);
extern "C" int func_001C6C28(GamMan *);
extern "C" int func_00144388();
static inline unsigned int padRepeatU(const BedPad *p) { return p->m_repeat; }

extern "C" void __13EventTestTask(EventTestTask *self)
{
    int i;

    self->m_vtable = &_vt$13EventTestTask;
    D_002DB2A4 = 0;
    D_007B4E08[0] = D_00301AF8[0];
    D_007B4E28[0] = D_00301AF8[0];
    for (i = 0; i < 0x28; i++) {
        D_007B4EC8[i].unk00[0] = D_00301AF8[0];
        D_007B5968[i] = 0;
    }
    self->m_unk28 = 0;
    self->m_unk24 = 0;
    self->m_unk20 = 0;
    self->m_unk1C = 0;
    self->m_unk04 = 0;
    self->m_unk08 = 0;
    self->m_unk0C = 0;
    self->m_unk10 = 0;
    self->m_unk14 = 0;
    self->m_unk18 = 0;
}

EventTestTask::~EventTestTask()
{
    m_vtable = &_vt$13EventTestTask;
}

void EventTestTask::init()
{
}

int EventTestTask::exec(int, int, void *)
{
    EventTestTask *self = this;
    MagSystem *sys = &D_006E9840;
    MagSystemPad *pad1 = &sys->m_pad_ref[1];
    MagSystemPad *pad0 = &sys->m_pad_ref[0];

    if ((pad1->m_pad->m_press >> BEDPAD_BIT_UP) & 1) {
        self->m_unk1C++;
    } else {
        self->m_unk1C = 0;
    }
    if ((pad1->m_pad->m_press >> BEDPAD_BIT_DOWN) & 1) {
        self->m_unk20++;
    } else {
        self->m_unk20 = 0;
    }
    if ((pad1->m_pad->m_press >> BEDPAD_BIT_LEFT) & 1) {
        self->m_unk24++;
    } else {
        self->m_unk24 = 0;
    }
    if ((pad1->m_pad->m_press >> BEDPAD_BIT_RIGHT) & 1) {
        self->m_unk28++;
    } else {
        self->m_unk28 = 0;
    }
    self->m_unk04++;
    if ((padRepeatU(pad0->m_pad) >> BEDPAD_BIT_R3) & 1) {
        D_002DB2A4 = (D_002DB2A4 + 1) % 3;
    }
    if (padRepeatU(pad1->m_pad) & 1) {
        if (D_002DB2A4 == 3) {
            D_002DB2A4 = 0;
        } else {
            D_002DB2A4 = 3;
        }
    }
    if (D_002DB2B8 != 0) {
        MagSystem *sys2 = &D_006E9840;
        MagScene *scene = &sys2->m_scene;
        sys2->func_001188A8(0, 0, 2, 0.99f, 0.99f, 0.99f, 1.0f);
        scene->m_unk2AA84 = 0;
        func_00131618(scene, 10000.0f);
    }
    func_00216AD0(self);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301B00);

#ifdef NON_MATCHING
static inline void gamGetPcPos(GamMan *gm, float (&out)[4])
{
    register const u_long128 *src PS2_REG("$2") = (const u_long128 *)gm->m_pcPos;
    register u_long128 copy PS2_REG("$6") = *src;
    *(u_long128 *)out = copy;
}

static inline void gamGetPcRot(GamMan *gm, float (&out)[4])
{
    register const u_long128 *src PS2_REG("$2") = (const u_long128 *)gm->m_pcRot;
    register u_long128 copy PS2_REG("$6") = *src;
    *(u_long128 *)out = copy;
}

static inline DogEntityEx *scGetSoundTransform(MagScene *sc)
{
    return &sc->m_camera;
}

static inline void copyEntityPos(float *out, const DogEntity *ent)
{
    out[0] = ent->m_pos.m_x;
    out[1] = ent->m_pos.m_y;
    out[2] = ent->m_pos.m_z;
}

static inline void copyEntityRot(float *out, const DogEntity *ent)
{
    out[0] = ent->m_rot.m_x;
    out[1] = ent->m_rot.m_y;
    out[2] = ent->m_rot.m_z;
}

static inline void dbgStub(int) {}

extern "C" void func_00216AD0(EventTestTask *self)
{
    char buf[0x40];

    if (D_002DB2AC >= 0x41) {
        D_002DB2AC--;
    }
    for (int i = 0; i < 0x28; i++) {
        if (D_007B5968[i] != 0) {
            D_007B5968[i]--;
        }
    }
    if (D_002DB2B0 != 0) {
        D_002DB2B0++;
        if (D_002DB2B0 < 10) {
            float ang = ((float)D_002DB2B0 / 10.0f) * 3.1415926f * 0.5f;
            if (ang < -3.14159265358979323846) {
                ang += 6.28318530717958647692;
            }
            if (ang > 3.14159265358979323846) {
                ang -= 6.28318530717958647692;
            }
            sinf(ang);
        } else if (D_002DB2B0 >= 120) {
            if (D_002DB2B0 >= 200) {
                D_002DB2B0 = 0;
            }
        }
    }

    int step = D_002DB2A0 >> 2;
    D_002DB2A0 -= step;
    for (int i = 0; i < 0x28; i++) {
        if (D_007B5968[i] != 0) {
            D_007B5A08[i] -= step;
            if ((D_002DB2A4 >= 2) ? (D_007B5A08[i] < 0x51) : (D_007B5A08[i] < 0x1F)) {
                D_007B5968[i] = 0;
            }
        }
    }

    if (D_002DB2A4 == 3) {
        func_00217260(self);
        return;
    }

    if (D_002DB2A4 == 0) {
        D_002DB2A8 = 0x40000000;
    }

    if (D_002DB2A4 >= 2) {
        if (!D_007812C0.chkSysFlg(0x80000000)) {
            {
                char tmp[0x80];
                unsigned int vc = D_007812C0.getVCount() % 10000U;
                func_00279C98(tmp, "%04d", vc);
                if ((int)vc % 30 < 15) {
                    dbgStub((int)vc % 30);
                } else {
                    dbgStub(30 - ((int)vc % 30));
                }
            }
            {
                float pcPos[4] __attribute__((aligned(16)));
                float pcRot[4] __attribute__((aligned(16)));
                gamGetPcPos(&D_007812C0, pcPos);
                gamGetPcRot(&D_007812C0, pcRot);
                func_00279C98(buf, "%6.1f %6.1f %6.1f (%6.1f)",
                    (double)pcPos[0], (double)pcPos[1], (double)pcPos[2],
                    (double)(pcRot[1] * 180.0f) / 3.14159265358979323846);

                if (D_007812C0.getDogChrNo() >= 0) {
                    DogActor *dog = &D_006FE6A0[D_007812C0.getDogChrNo()];
                    float dogPos[4] __attribute__((aligned(16)));
                    float dogRot[4] __attribute__((aligned(16)));
                    copyEntityPos(dogPos, dog);
                    copyEntityRot(dogRot, dog);
                    func_00279C98(buf, "%6.1f %6.1f %6.1f (%6.1f)",
                        (double)dogPos[0], (double)dogPos[1], (double)dogPos[2],
                        (double)(dogRot[1] * 180.0f) / 3.14159265358979323846);
                }

                int area = func_001C6C28(&D_007812C0);
                if (func_0017EA44(&D_00298EE0, area) != 0) {
                    func_0017EB3C(&D_00298EE0, pcPos, area, pcPos);
                    func_00279C98(buf, "%7.1f %7.1f %7.1f",
                        (double)pcPos[0], (double)pcPos[1], (double)pcPos[2]);
                } else {
                    func_00279C98(buf, "(%d IS INVALID AREA)", area);
                }
            }
            {
                BedMemoryInfo memInfo;
                MagSystemInfo sysInfo;
                D_006E9800.getInfo(&memInfo, 0);
                if (memInfo.m_maxFree < D_002DB2A8) {
                    D_002DB2A8 = memInfo.m_maxFree;
                }
                func_00279C98(buf, "%8d", memInfo.m_maxFree);
                func_00279C98(buf, "%8d", memInfo.m_totalFree);
                func_00279C98(buf, "%8d", D_002DB2A8);
                sysInfo = D_006E9840.m_info;
                func_00279C98(buf, "%.2f%%",
                    (double)(((float)(sysInfo.m_packet_size - sysInfo.m_packet_used) / 1761280.0f) * 100.0f));
            }
            func_00279C98(buf, "World %d", D_007812C0.getChapter());
            {
                int map = func_001C6C38(&D_007812C0);
                func_00279C98(buf, "(%s)",
                    map == 0 ? "MAP_AIRPLANE" :
                    map == 1 ? "MAP_ORPH" :
                    map != 1 ? "-1" : "MAP_GREG");
            }
            func_00144388();
            {
                unsigned short maxVal;
                unsigned short curVal;
                func_001CB460(&D_007812C0, 0x1B, &curVal);
                func_001CB460(&D_007812C0, 0x1C, &maxVal);
                func_00279C98(buf, "%d", curVal);
                func_001CB490(&D_007812C0, 0x1B, &curVal);
                func_001CB490(&D_007812C0, 0x1C, &maxVal);
                func_00279C98(buf, "%d", curVal);
            }
            {
                float camRot[4] __attribute__((aligned(16)));
                DogEntityEx *cam = scGetSoundTransform(&D_006FBD80);
                copyEntityRot(camRot, cam);
                float ry = camRot[1];
                sinf(ry);
                cosf(ry);
            }
        }
    }

    if (D_002DB2A4 > 0) {
        if (D_007A3208 >= 0) {
            func_00279C98(buf, "%5d", D_007B205C->m_unk9C);
            func_00279C98(buf, "%s", D_007B4E48);
            for (int i = 0; i < 0x28; i++) {
                if (D_007B5968[i] != 0) {
                    int alpha = (D_007B5968[i] < 0x1E) ? (D_007B5968[i] * 4) : 0x80;
                    dbgStub(alpha);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EventTestTask", func_00216AD0);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301BF0);

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301BF8);

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301C00);

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301C08);

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301C10);

extern void *nagaLoadFile(const char *theName);
extern "C" void func_001357B0(MagScene *, int, int);
extern "C" int func_001C9C1C(GamMan *, unsigned int, int);
extern "C" void func_001CD044(GamMan *, int, int, int, int, int);
extern "C" void func_001C82F8(GamMan *, unsigned short, int);
extern "C" void func_00217BEC(EventTestTask *self, int arg1);
extern "C" void func_00217CAC(EventTestTask *self, int arg1, int arg2, int arg3);
extern "C" int func_00217DA4(EventTestTask *self, int arg1, int arg2);
extern int D_007A3210;
extern int D_002DB2B4;
extern int D_002DB2F8[];
extern int D_006FE038;
// The release build keeps the debug text but not the drawing of it.
static inline void dbgPrint(const char *) {}

static inline bool chkBit(const unsigned int *w, unsigned int n) { return (w[n >> 5] & (1 << (n & 31))) != 0; }
static inline void setBit(unsigned int *w, unsigned int n) { w[n >> 5] |= 1 << (n & 31); }
static inline void clrBit(unsigned int *w, unsigned int n) { w[n >> 5] &= ~(1 << (n & 31)); }
static inline void flipBit(unsigned int *w, unsigned int n)
{
    if (chkBit(w, n)) clrBit(w, n);
    else setBit(w, n);
}
static inline void setPcPosAMJ(GamMan *g, const float *pos) { vu0CopyVector(g->m_pcPosAMJ, pos); }
extern "C" void func_00217260(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *pad1 = &sys->m_pad[1];

    switch (self->m_unk10) {
    case 0:
        func_00217DA4(self, 8, 10);
        func_00217BEC(self, 0x50);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            char buf[0x40];
            switch (self->m_unk14) {
            case 0: {
                func_00279C98(buf, "data/seq/w%03d/DBGFLAG.BIN", D_007A3210);
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_unk08 = hdr;
                self->m_unk0C = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_unk14 = 0;
                    self->m_unk10 = 1;
                }
                break;
            }
            case 1: {
                func_00279C98(buf, "data/seq/w%03d/DBGSTEP.BIN", D_007A3210);
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_unk08 = hdr;
                self->m_unk0C = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_unk14 = 0;
                    self->m_unk10 = 2;
                }
                break;
            }
            case 2: {
                func_00279C98(buf, "data/seq/DBGITEM.BIN");
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_unk08 = hdr;
                self->m_unk0C = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_unk14 = 0;
                    self->m_unk10 = 5;
                }
                break;
            }
            case 3:
                self->m_unk14 = 0;
                self->m_unk10 = 6;
                break;
            case 4:
                self->m_unk14 = 0;
                self->m_unk10 = 4;
                break;
            case 5: {
                func_00279C98(buf, "data/seq/w%03d/DBGAREA.BIN", D_007A3210);
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_unk08 = hdr;
                self->m_unk0C = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_unk14 = 0;
                    self->m_unk10 = 3;
                }
                break;
            }
            case 6: {
                MagSystem *sys2 = &D_006E9840;
                func_001357B0(&sys2->m_scene, 0x10003, 0);
                D_002DB2A4 = 0;
                break;
            }
            case 7:
                self->m_unk10 = 7;
                break;
            }
        }
        break;
    case 1: {
        func_00217DA4(self, self->m_unk08->m_count, 0x11);
        for (int i = 0; (i + self->m_unk18) < self->m_unk08->m_count && i < 0x11; i++) {
            char buf[0x40];
            func_00279C98(buf, "%05d", self->m_unk0C[i + self->m_unk18].m_id);
        }
        func_00217BEC(self, 0x3C);
        func_00217CAC(self, self->m_unk18, 0x11, self->m_unk08->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            flipBit(D_007B2060->m_words, self->m_unk0C[self->m_unk14].m_id);
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk10 = 0;
            self->m_unk14 = 0;
            self->m_unk18 = 0;
            heapFree(self->m_unk08);
            self->m_unk08 = 0;
        }
        break;
    }
    case 2: {
        func_00217DA4(self, self->m_unk08->m_count, 0x11);
        for (int i = 0; (i + self->m_unk18) < self->m_unk08->m_count && i < 0x11; i++) {
            char buf[0x40];
            func_00279C98(buf, "%05d", self->m_unk0C[i + self->m_unk18].m_id);
        }
        func_00217BEC(self, 0x3C);
        func_00217CAC(self, self->m_unk18, 0x11, self->m_unk08->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            char buf[0x40];
            D_007B205C->m_unk9C = self->m_unk0C[self->m_unk14].m_id;
            func_00279C98(buf, "[Set Step] %s", self->m_unk0C[self->m_unk14].m_name);
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk10 = 0;
            self->m_unk14 = 1;
            self->m_unk18 = 0;
            heapFree(self->m_unk08);
            self->m_unk08 = 0;
        }
        break;
    }
    case 6: {
        int pcFlg = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->checkFlg(0x400) : 0;
        int dogFlg = func_001D1720(&D_007812C0, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0, 0x400);
        int *sp40;
        func_001C6CCC(&D_007812C0, 0x15, &sp40);
        func_00217DA4(self, 5, 0x11);
        func_00217BEC(self, 0x3C);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            switch (self->m_unk14) {
            case 0:
                if (pcFlg != 0) {
                    if (D_007812C0.getPCPtr() != 0) {
                        D_007812C0.getPCPtr()->unsetFlg(0x400);
                    }
                } else {
                    if (D_007812C0.getPCPtr() != 0) {
                        D_007812C0.getPCPtr()->setFlg(0x400);
                    }
                }
                break;
            case 1:
                if (dogFlg != 0) {
                    func_001D1410(&D_007812C0, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0, 0x400);
                } else {
                    func_001D10D0(&D_007812C0, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0, 0x400);
                }
                break;
            case 2:
                D_002DB2B4 = 1 - D_002DB2B4;
                D_006FE038 = (D_002DB2B4 == 0);
                break;
            case 3:
                D_002DB2B8 = 1 - D_002DB2B8;
                break;
            case 4:
                if (sp40[1] != 0) {
                    func_001C9C1C(&D_007812C0, 7, 0);
                } else {
                    func_001C9C1C(&D_007812C0, 7, 1);
                }
                break;
            }
        } else if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk10 = 0;
            self->m_unk14 = 3;
            self->m_unk18 = 0;
            self->m_unk08 = 0;
        }
        break;
    }
    case 4:
        func_00217DA4(self, 0xD, 0x11);
        dbgPrint("Title");
        dbgPrint("Chapter 1");
        dbgPrint("Chapter 2");
        dbgPrint("Chapter 3");
        dbgPrint("Chapter 4");
        dbgPrint("Chapter 5a");
        dbgPrint("Chapter 5b");
        dbgPrint("Chapter 6");
        dbgPrint("Chapter 7");
        dbgPrint("Chapter 8");
        dbgPrint("Chapter 10");
        dbgPrint("Chapter 11");
        dbgPrint("Chapter 12");
        func_00217BEC(self, 0x3C);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            func_001CD044(&D_007812C0, 1, -1, -1, D_002DB2F8[self->m_unk14], (int)0xCCCCCCCC);
            D_002DB2A4 = 0;
        } else if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk10 = 0;
            self->m_unk14 = 4;
            self->m_unk18 = 0;
            self->m_unk08 = 0;
        }
        break;
    case 5: {
        func_00217DA4(self, self->m_unk08->m_count, 0x11);
        for (int i = 0; (i + self->m_unk18) < self->m_unk08->m_count && i < 0x11; i++) {
            char buf[0x40];
            func_001C8A28(&D_007812C0, (unsigned short)self->m_unk0C[i + self->m_unk18].m_id, 0);
            func_00279C98(buf, "%05d", self->m_unk0C[i + self->m_unk18].m_id);
        }
        func_00217BEC(self, 0x3C);
        func_00217CAC(self, self->m_unk18, 0x11, self->m_unk08->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            unsigned short itemId = (unsigned short)self->m_unk0C[self->m_unk14].m_id;
            if (func_001C8A28(&D_007812C0, itemId, 0) == 0) {
                func_001C7E40(&D_007812C0, itemId, 0);
            } else {
                func_001C82F8(&D_007812C0, itemId, 0);
            }
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk10 = 0;
            self->m_unk14 = 2;
            self->m_unk18 = 0;
            heapFree(self->m_unk08);
            self->m_unk08 = 0;
        }
        break;
    }
    case 3: {
        func_00217DA4(self, self->m_unk08->m_count, 0x11);
        for (int i = 0; (i + self->m_unk18) < self->m_unk08->m_count && i < 0x11; i++) {
            char buf[0x40];
            func_00279C98(buf, "%05d", self->m_unk0C[i + self->m_unk18].m_id);
        }
        func_00217BEC(self, 0x3C);
        func_00217CAC(self, self->m_unk18, 0x11, self->m_unk08->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            float pos[4] __attribute__((aligned(16)));
            memset(pos, 0, sizeof(pos));
            func_001C6A40(&D_007812C0, 0x20);
            setPcPosAMJ(&D_007812C0, pos);
            func_001CD044(&D_007812C0, 2, self->m_unk0C[self->m_unk14].m_id, 0, -1, (int)0xCCCCCCCD);
            D_002DB2A4 = 0;
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk10 = 0;
            self->m_unk14 = 5;
            self->m_unk18 = 0;
            heapFree(self->m_unk08);
            self->m_unk08 = 0;
        }
        break;
    }
    case 7:
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            self->m_unk10 = 0;
        }
        break;
    }
}

extern "C" void func_00217BEC(EventTestTask *self, int arg1)
{
    float angle = 0.25f * (float)self->m_unk04;

    if (angle < -3.14159265358979323846) {
        angle += 6.28318530717958647692;
    }
    if (angle > 3.14159265358979323846) {
        angle -= 6.28318530717958647692;
    }
    sinf(angle);
}

extern "C" void func_00217CAC(EventTestTask *self, int arg1, int arg2, int arg3) {
}

extern "C" int func_00217CB4(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_unk1C >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_UP) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int func_00217CF0(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_unk20 >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_DOWN) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int func_00217D2C(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_unk24 >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_LEFT) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int func_00217D68(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_unk28 >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_RIGHT) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int func_00217DA4(EventTestTask *self, int arg1, int arg2)
{
    int oldVal = self->m_unk14;
    int cur;
    int top;
    int changed;

    if (func_00217CB4(self) != 0) {
        self->m_unk14--;
    }
    if (func_00217CF0(self) != 0) {
        self->m_unk14++;
    }
    if (arg2 != 0) {
        if (func_00217D2C(self) != 0) {
            self->m_unk14 -= arg2;
            self->m_unk18 -= arg2;
        }
        if (func_00217D68(self) != 0) {
            self->m_unk14 += arg2;
            self->m_unk18 += arg2;
        }
    }

    int v = self->m_unk14;
    int clamped;
    if (v >= 0) {
        int maxVal = arg1 - 1;
        clamped = v;
        if (maxVal < clamped) {
            clamped = maxVal;
        }
    } else {
        clamped = 0;
    }
    self->m_unk14 = clamped;

    if (arg2 < arg1) {
        int val = self->m_unk18;
        if (val >= 0) {
            int limit = arg1 - arg2;
            top = val;
            if (limit < top) {
                top = limit;
            }
        } else {
            top = 0;
        }
    } else {
        top = 0;
    }

    cur = self->m_unk14;
    self->m_unk18 = top;
    changed = (oldVal != cur);
    if (cur < top) {
        self->m_unk18 = cur;
    } else if (top + arg2 < cur + 1) {
        self->m_unk18 = cur - arg2 + 1;
    }
    return changed;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301DE8);

extern "C" float func_00217F10(float x, float y)
{
    float len = sqrtf(x * x + y * y);
    if (len == 0.0f) {
        return 0.0f;
    }

    float ang = func_0026CAD0(x / len);
    if (y < 0.0f) {
        ang = -ang;
    }
    if (ang < -3.14159265358979323846) {
        ang += 6.28318530717958647692;
    }
    if (ang > 3.14159265358979323846) {
        ang -= 6.28318530717958647692;
    }
    ang = -ang + 1.57079632679489661923;
    if (ang < -3.14159265358979323846) {
        ang += 6.28318530717958647692;
    }
    if (ang > 3.14159265358979323846) {
        ang -= 6.28318530717958647692;
    }
    return ang;
}

extern "C" float func_002180E4(float *outLen, float x, float y)
{
    float len = sqrtf(x * x + y * y);
    *outLen = len;
    if (len == 0.0f) {
        *outLen = 0.0f;
        return 0.0f;
    }

    float ang = func_0026CAD0(x / len);
    if (y < 0.0f) {
        ang = -ang;
    }
    if (ang < -3.14159265358979323846) {
        ang += 6.28318530717958647692;
    }
    if (ang > 3.14159265358979323846) {
        ang -= 6.28318530717958647692;
    }
    ang = -ang + 1.57079632679489661923;
    if (ang < -3.14159265358979323846) {
        ang += 6.28318530717958647692;
    }
    if (ang > 3.14159265358979323846) {
        ang -= 6.28318530717958647692;
    }
    return ang;
}

extern "C" char *func_002182C4(char *arg0)
{
    char stack[256];
    char *src = arg0;
    char *dst = stack;
    int ch;

    if (*src != 0) {
        do {
            ch = (unsigned char)*src++;
            if ((unsigned int)(ch - 'a') < 26U) {
                *dst = ch - 0x20;
            } else {
                *dst = ch;
            }
            dst++;
        } while (*src != 0);
    }
    *dst = 0;
    strncpy(arg0, stack, 0x100);
    return arg0;
}

void strToLower(char *dst, const char *src)
{
    while (*src != '\0') {
        *dst = tolower(*src);
        src++;
        dst++;
    }
    *dst = '\0';
}

extern "C" void func_0021838C(char *dst, const char *src, int maxLen)
{
    int i = 0;

    while (*src != '\0' && i++ < maxLen) {
        *dst++ = *src++;
    }
    if (i++ < maxLen) {
        *dst++ = '\0';
    }
    if (i < maxLen) {
        *dst = '\0';
    }
}

extern "C" void func_002183F8(int arg0, int arg1, int arg2)
{
    int var_a2;
    int var_a0;
    int var_a1;
    unsigned char temp_v0;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a2 = arg2;
    if (var_a2 > 0) {
        do {
            temp_v0 = (*(unsigned char *)(var_a1));
            var_a1 += 1;
            var_a2 -= 1;
            (*(unsigned char *)(var_a0)) = temp_v0;
            var_a0 += 1;
        } while (var_a2 != 0);
    }
}


float fmodf_(float fparg0, float fparg1)
{
    return fparg0 - fparg1 * (float)(int)(fparg0 / fparg1);
}

float fmodPi(float f)
{
    return fmodf_(f, 3.14159265f);
}

void dbgPrintf(const char *arg0, ...)
{
    PS2_ONLY(__builtin_next_arg(arg0));
}

extern "C" void func_002184B8(void) {
}

// NON_MATCHING: 8/16 differ (size 0x40, game 0x3C), 8 edits
#ifdef NON_MATCHING
extern "C" void func_002184C0(unsigned char *dst, unsigned int idx, unsigned int val)
{
    register unsigned int v PS2_REG("$14") = val & 0xF;

    if ((idx & 1) == 0) {
        register unsigned char *p PS2_REG("$13") = dst + (idx >> 1);
        register unsigned int b PS2_REG("$15") = *p;
        b = (b & 0xF0) | v;
        *p = b;
    } else {
        register unsigned char *p PS2_REG("$13") = dst + (idx >> 1);
        register unsigned int s PS2_REG("$6") = v << 4;
        register unsigned int b PS2_REG("$15") = *p;
        b = (b & 0xF) | s;
        *p = b;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EventTestTask", func_002184C0);
#endif
