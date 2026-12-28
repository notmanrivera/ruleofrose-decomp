#include "include_asm.h"
#include "sdk/vu0copy.h"
#include "unk/EventTestTask.h"
#include "sdk/math.h"
#include "sdk/stdio.h"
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

extern "C" float acosf(float x);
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
extern "C" void sceneSetFarClip(MagScene *arg0, float fparg0);
extern "C" void dbgStep(EventTestTask *self);
extern "C" void dbgMenu(EventTestTask *self);
extern "C" int gamGetMapNo(GamMan *);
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
    self->m_rightHoldFrames = 0;
    self->m_leftHoldFrames = 0;
    self->m_downHoldFrames = 0;
    self->m_upHoldFrames = 0;
    self->m_frameCount = 0;
    self->m_binHdr = 0;
    self->m_entries = 0;
    self->m_menuMode = 0;
    self->m_cursor = 0;
    self->m_scrollTop = 0;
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
        self->m_upHoldFrames++;
    } else {
        self->m_upHoldFrames = 0;
    }
    if ((pad1->m_pad->m_press >> BEDPAD_BIT_DOWN) & 1) {
        self->m_downHoldFrames++;
    } else {
        self->m_downHoldFrames = 0;
    }
    if ((pad1->m_pad->m_press >> BEDPAD_BIT_LEFT) & 1) {
        self->m_leftHoldFrames++;
    } else {
        self->m_leftHoldFrames = 0;
    }
    if ((pad1->m_pad->m_press >> BEDPAD_BIT_RIGHT) & 1) {
        self->m_rightHoldFrames++;
    } else {
        self->m_rightHoldFrames = 0;
    }
    self->m_frameCount++;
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
        sys2->setLightParam(0, 0, 2, 0.99f, 0.99f, 0.99f, 1.0f);
        scene->m_fogOn = 0;
        sceneSetFarClip(scene, 10000.0f);
    }
    dbgStep(self);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301B00);

// NON_MATCHING: 2 edits: the last branch takes its delay slot from the end of the
// function in the game (some more dead debug code near the last loop)
static inline void gamGetPcPos(GamMan *gm, float *out) { vu0CopyVector(out, gm->m_pcPos); }
static inline void gamGetPcRot(GamMan *gm, float *out) { vu0CopyVector(out, gm->m_pcRot); }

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

extern "C" void dbgStep(EventTestTask *self)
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
        dbgMenu(self);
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
                sprintf(tmp, "%04d", vc);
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
                sprintf(buf, "%6.1f %6.1f %6.1f (%6.1f)",
                    (double)pcPos[0], (double)pcPos[1], (double)pcPos[2],
                    (double)(pcRot[1] * 180.0f) / 3.14159265358979323846);

                if (D_007812C0.getDogChrNo() >= 0) {
                    DogActor *dog = &D_006FE6A0[D_007812C0.getDogChrNo()];
                    float dogPos[4] __attribute__((aligned(16)));
                    float dogRot[4] __attribute__((aligned(16)));
                    copyEntityPos(dogPos, dog);
                    copyEntityRot(dogRot, dog);
                    sprintf(buf, "%6.1f %6.1f %6.1f (%6.1f)",
                        (double)dogPos[0], (double)dogPos[1], (double)dogPos[2],
                        (double)(dogRot[1] * 180.0f) / 3.14159265358979323846);
                }

                int area = gamGetMapNo(&D_007812C0);
                if (wrdGetRoom(&D_00298EE0, area) != 0) {
                    wrdRoomToWorld(&D_00298EE0, pcPos, area, pcPos);
                    sprintf(buf, "%7.1f %7.1f %7.1f",
                        (double)pcPos[0], (double)pcPos[1], (double)pcPos[2]);
                } else {
                    sprintf(buf, "(%d IS INVALID AREA)", area);
                }
            }
            {
                BedMemoryInfo memInfo;
                MagSystemInfo sysInfo;
                D_006E9800.getInfo(&memInfo, 0);
                if (memInfo.m_maxFree < D_002DB2A8) {
                    D_002DB2A8 = memInfo.m_maxFree;
                }
                sprintf(buf, "%8d", memInfo.m_maxFree);
                sprintf(buf, "%8d", memInfo.m_totalFree);
                sprintf(buf, "%8d", D_002DB2A8);
                sysInfo = D_006E9840.m_info;
                sprintf(buf, "%.2f%%",
                    (double)(((float)(sysInfo.m_packet_size - sysInfo.m_packet_used) / 1761280.0f) * 100.0f));
            }
            sprintf(buf, "World %d", D_007812C0.getChapter());
            {
                int map = gamGetPlaceNo(&D_007812C0);
                sprintf(buf, "(%s)",
                    map == 0 ? "MAP_AIRPLANE" :
                    map == 1 ? "MAP_ORPH" :
                    map == 1 ? "MAP_GREG" : "-1");
            }
            func_00144388();
            {
                unsigned short maxVal;
                unsigned short curVal;
                gamGetPcStat(&D_007812C0, 0x1B, &curVal);
                gamGetPcStat(&D_007812C0, 0x1C, &maxVal);
                sprintf(buf, "%d", curVal);
                gamGetDogStat(&D_007812C0, 0x1B, &curVal);
                gamGetDogStat(&D_007812C0, 0x1C, &maxVal);
                sprintf(buf, "%d", curVal);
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
        bool stopped = D_007A3208 < 0;
        if (!stopped) {
            sprintf(buf, "%5d", D_007B205C->m_storyStep);
            sprintf(buf, "%s", D_007B4E48);
            for (int i = 0; i < 0x28; i++) {
                if (D_007B5968[i] != 0) { float a = D_007B5968[i]; a /= 30.0f; if (a > 1.0f) a = 1.0f; dbgStub((int)(a * 128.0f)); }
            }
        }
    }
}

extern void *nagaLoadFile(const char *theName);
extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" int gamApplySetting(GamMan *, unsigned int, int);
extern "C" void gamRequestJump(GamMan *, int, int, int, int, int);
extern "C" void gamTakeItem(GamMan *, unsigned short, int);
extern "C" void dbgDrawCursor(EventTestTask *self, int arg1);
extern "C" void func_00217CAC(EventTestTask *self, int arg1, int arg2, int arg3);
extern "C" int dbgMoveCursor(EventTestTask *self, int arg1, int arg2);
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
extern "C" void dbgMenu(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *pad1 = &sys->m_pad[1];

    switch (self->m_menuMode) {
    case 0:
        dbgMoveCursor(self, 8, 10);
        dbgDrawCursor(self, 0x50);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            char buf[0x40];
            switch (self->m_cursor) {
            case 0: {
                sprintf(buf, "data/seq/w%03d/DBGFLAG.BIN", D_007A3210);
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_binHdr = hdr;
                self->m_entries = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_cursor = 0;
                    self->m_menuMode = 1;
                }
                break;
            }
            case 1: {
                sprintf(buf, "data/seq/w%03d/DBGSTEP.BIN", D_007A3210);
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_binHdr = hdr;
                self->m_entries = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_cursor = 0;
                    self->m_menuMode = 2;
                }
                break;
            }
            case 2: {
                sprintf(buf, "data/seq/DBGITEM.BIN");
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_binHdr = hdr;
                self->m_entries = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_cursor = 0;
                    self->m_menuMode = 5;
                }
                break;
            }
            case 3:
                self->m_cursor = 0;
                self->m_menuMode = 6;
                break;
            case 4:
                self->m_cursor = 0;
                self->m_menuMode = 4;
                break;
            case 5: {
                sprintf(buf, "data/seq/w%03d/DBGAREA.BIN", D_007A3210);
                DbgBinHeader *hdr = (DbgBinHeader *)nagaLoadFile(buf);
                self->m_binHdr = hdr;
                self->m_entries = (DbgBinEntry *)(hdr + 1);
                if (hdr->m_count != 0) {
                    self->m_cursor = 0;
                    self->m_menuMode = 3;
                }
                break;
            }
            case 6: {
                MagSystem *sys2 = &D_006E9840;
                sceneRequestMenu(&sys2->m_scene, 0x10003, 0);
                D_002DB2A4 = 0;
                break;
            }
            case 7:
                self->m_menuMode = 7;
                break;
            }
        }
        break;
    case 1: {
        dbgMoveCursor(self, self->m_binHdr->m_count, 0x11);
        for (int i = 0; (i + self->m_scrollTop) < self->m_binHdr->m_count && i < 0x11; i++) {
            char buf[0x40];
            sprintf(buf, "%05d", self->m_entries[i + self->m_scrollTop].m_id);
        }
        dbgDrawCursor(self, 0x3C);
        func_00217CAC(self, self->m_scrollTop, 0x11, self->m_binHdr->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            flipBit(D_007B2060->m_words, self->m_entries[self->m_cursor].m_id);
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_menuMode = 0;
            self->m_cursor = 0;
            self->m_scrollTop = 0;
            heapFree(self->m_binHdr);
            self->m_binHdr = 0;
        }
        break;
    }
    case 2: {
        dbgMoveCursor(self, self->m_binHdr->m_count, 0x11);
        for (int i = 0; (i + self->m_scrollTop) < self->m_binHdr->m_count && i < 0x11; i++) {
            char buf[0x40];
            sprintf(buf, "%05d", self->m_entries[i + self->m_scrollTop].m_id);
        }
        dbgDrawCursor(self, 0x3C);
        func_00217CAC(self, self->m_scrollTop, 0x11, self->m_binHdr->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            char buf[0x40];
            D_007B205C->m_storyStep = self->m_entries[self->m_cursor].m_id;
            sprintf(buf, "[Set Step] %s", self->m_entries[self->m_cursor].m_name);
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_menuMode = 0;
            self->m_cursor = 1;
            self->m_scrollTop = 0;
            heapFree(self->m_binHdr);
            self->m_binHdr = 0;
        }
        break;
    }
    case 6: {
        int pcFlg = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->checkFlg(0x400) : 0;
        int dogFlg = gamCheckObjFlag(&D_007812C0, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0, 0x400);
        int *sp40;
        gamQuery(&D_007812C0, 0x15, &sp40);
        dbgMoveCursor(self, 5, 0x11);
        dbgDrawCursor(self, 0x3C);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            switch (self->m_cursor) {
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
                    gamClearObjFlag(&D_007812C0, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0, 0x400);
                } else {
                    gamSetObjFlag(&D_007812C0, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0, 0x400);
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
                    gamApplySetting(&D_007812C0, 7, 0);
                } else {
                    gamApplySetting(&D_007812C0, 7, 1);
                }
                break;
            }
        } else if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_menuMode = 0;
            self->m_cursor = 3;
            self->m_scrollTop = 0;
            self->m_binHdr = 0;
        }
        break;
    }
    case 4:
        dbgMoveCursor(self, 0xD, 0x11);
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
        dbgDrawCursor(self, 0x3C);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            gamRequestJump(&D_007812C0, 1, -1, -1, D_002DB2F8[self->m_cursor], (int)0xCCCCCCCC);
            D_002DB2A4 = 0;
        } else if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_menuMode = 0;
            self->m_cursor = 4;
            self->m_scrollTop = 0;
            self->m_binHdr = 0;
        }
        break;
    case 5: {
        dbgMoveCursor(self, self->m_binHdr->m_count, 0x11);
        for (int i = 0; (i + self->m_scrollTop) < self->m_binHdr->m_count && i < 0x11; i++) {
            char buf[0x40];
            gamHasItem(&D_007812C0, (unsigned short)self->m_entries[i + self->m_scrollTop].m_id, 0);
            sprintf(buf, "%05d", self->m_entries[i + self->m_scrollTop].m_id);
        }
        dbgDrawCursor(self, 0x3C);
        func_00217CAC(self, self->m_scrollTop, 0x11, self->m_binHdr->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            unsigned short itemId = (unsigned short)self->m_entries[self->m_cursor].m_id;
            if (gamHasItem(&D_007812C0, itemId, 0) == 0) {
                gamAddItem(&D_007812C0, itemId, 0);
            } else {
                gamTakeItem(&D_007812C0, itemId, 0);
            }
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_menuMode = 0;
            self->m_cursor = 2;
            self->m_scrollTop = 0;
            heapFree(self->m_binHdr);
            self->m_binHdr = 0;
        }
        break;
    }
    case 3: {
        dbgMoveCursor(self, self->m_binHdr->m_count, 0x11);
        for (int i = 0; (i + self->m_scrollTop) < self->m_binHdr->m_count && i < 0x11; i++) {
            char buf[0x40];
            sprintf(buf, "%05d", self->m_entries[i + self->m_scrollTop].m_id);
        }
        dbgDrawCursor(self, 0x3C);
        func_00217CAC(self, self->m_scrollTop, 0x11, self->m_binHdr->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            float pos[4] __attribute__((aligned(16)));
            memset(pos, 0, sizeof(pos));
            gamControlOff(&D_007812C0, 0x20);
            setPcPosAMJ(&D_007812C0, pos);
            gamRequestJump(&D_007812C0, 2, self->m_entries[self->m_cursor].m_id, 0, -1, (int)0xCCCCCCCD);
            D_002DB2A4 = 0;
        }
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_menuMode = 0;
            self->m_cursor = 5;
            self->m_scrollTop = 0;
            heapFree(self->m_binHdr);
            self->m_binHdr = 0;
        }
        break;
    }
    case 7:
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            self->m_menuMode = 0;
        }
        break;
    }
}

extern "C" void dbgDrawCursor(EventTestTask *self, int arg1)
{
    float angle = 0.25f * (float)self->m_frameCount;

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

extern "C" int dbgIsUp(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_upHoldFrames >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_UP) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int dbgIsDown(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_downHoldFrames >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_DOWN) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int dbgIsLeft(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_leftHoldFrames >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_LEFT) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int dbgIsRight(EventTestTask *self)
{
    MagSystem *sys = &D_006E9840;
    BedPad *p = &sys->m_pad[1];
    int var_a0 = 0;
    unsigned int v;

    if ((self->m_rightHoldFrames >= 9) || (v = p->m_trigger, (v >> BEDPAD_BIT_RIGHT) & 1)) {
        var_a0 = 1;
    }
    return var_a0;
}

extern "C" int dbgMoveCursor(EventTestTask *self, int arg1, int arg2)
{
    int oldVal = self->m_cursor;
    int cur;
    int top;
    int changed;

    if (dbgIsUp(self) != 0) {
        self->m_cursor--;
    }
    if (dbgIsDown(self) != 0) {
        self->m_cursor++;
    }
    if (arg2 != 0) {
        if (dbgIsLeft(self) != 0) {
            self->m_cursor -= arg2;
            self->m_scrollTop -= arg2;
        }
        if (dbgIsRight(self) != 0) {
            self->m_cursor += arg2;
            self->m_scrollTop += arg2;
        }
    }

    int v = self->m_cursor;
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
    self->m_cursor = clamped;

    if (arg2 < arg1) {
        int val = self->m_scrollTop;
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

    cur = self->m_cursor;
    self->m_scrollTop = top;
    changed = (oldVal != cur);
    if (cur < top) {
        self->m_scrollTop = cur;
    } else if (top + arg2 < cur + 1) {
        self->m_scrollTop = cur - arg2 + 1;
    }
    return changed;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EventTestTask", D_00301DE8);

extern "C" float vecToYaw(float x, float y)
{
    float len = sqrtf(x * x + y * y);
    if (len == 0.0f) {
        return 0.0f;
    }

    float ang = acosf(x / len);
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

extern "C" float vecToYawLength(float *outLen, float x, float y)
{
    float len = sqrtf(x * x + y * y);
    *outLen = len;
    if (len == 0.0f) {
        *outLen = 0.0f;
        return 0.0f;
    }

    float ang = acosf(x / len);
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

extern "C" char *strToUpper(char *arg0)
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

extern "C" void strCopyMax(char *dst, const char *src, int maxLen)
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

extern "C" void memCopyBytes(int arg0, int arg1, int arg2)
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
