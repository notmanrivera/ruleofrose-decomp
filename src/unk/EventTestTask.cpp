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
extern int g_eventTestPageMode;
extern int g_dbgTestModeBits;
extern int D_002DB2AC;
extern int g_dbgBannerTimer;
extern const unsigned char s_dbgEmptyByte[];
extern unsigned char D_007B4E08[];
extern unsigned char D_007B4E28[];
extern char D_007B4E48[];
extern EventEntry64 g_dbgEventEntries[0x28];
extern int g_dbgEntryTimers[0x28];
extern int g_dbgEntryAlpha[0x28];
extern int D_007A3208;
extern BedMemory g_bedMemory;
extern MagScene D_006FBD80;
extern DogActor D_006FE6A0[];
extern int g_dbgFullBrightOn;
extern "C" void sceneSetFarClip(MagScene *scene, float fparg0);
extern "C" void dbgStep(EventTestTask *self);
extern "C" void dbgMenu(EventTestTask *self);
extern "C" int gamGetMapNo(GamMan *);
extern "C" int bwnIsAuto();
static inline unsigned int padRepeatU(const BedPad *pad) { return pad->m_repeat; }

extern "C" void __13EventTestTask(EventTestTask *self)
{
    int i;

    self->m_vtable = &_vt$13EventTestTask;
    g_eventTestPageMode = 0;
    D_007B4E08[0] = s_dbgEmptyByte[0];
    D_007B4E28[0] = s_dbgEmptyByte[0];
    for (i = 0; i < 0x28; i++) {
        g_dbgEventEntries[i].unk00[0] = s_dbgEmptyByte[0];
        g_dbgEntryTimers[i] = 0;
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
    MagSystem *sys = &g_magSystem;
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
        g_eventTestPageMode = (g_eventTestPageMode + 1) % 3;
    }
    if (padRepeatU(pad1->m_pad) & 1) {
        if (g_eventTestPageMode == 3) {
            g_eventTestPageMode = 0;
        } else {
            g_eventTestPageMode = 3;
        }
    }
    if (g_dbgFullBrightOn != 0) {
        MagSystem *sys2 = &g_magSystem;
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
static inline void gamGetPcPos(GamMan *gamMan, float *out) { vu0CopyVector(out, gamMan->m_pcPos); }
static inline void gamGetPcRot(GamMan *gamMan, float *out) { vu0CopyVector(out, gamMan->m_pcRot); }

static inline DogEntityEx *scGetSoundTransform(MagScene *scene)
{
    return &scene->m_camera;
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
        if (g_dbgEntryTimers[i] != 0) {
            g_dbgEntryTimers[i]--;
        }
    }
    if (g_dbgBannerTimer != 0) {
        g_dbgBannerTimer++;
        if (g_dbgBannerTimer < 10) {
            float ang = ((float)g_dbgBannerTimer / 10.0f) * 3.1415926f * 0.5f;
            if (ang < -3.14159265358979323846) {
                ang += 6.28318530717958647692;
            }
            if (ang > 3.14159265358979323846) {
                ang -= 6.28318530717958647692;
            }
            sinf(ang);
        } else if (g_dbgBannerTimer >= 120) {
            if (g_dbgBannerTimer >= 200) {
                g_dbgBannerTimer = 0;
            }
        }
    }

    int step = D_002DB2A0 >> 2;
    D_002DB2A0 -= step;
    for (int i = 0; i < 0x28; i++) {
        if (g_dbgEntryTimers[i] != 0) {
            g_dbgEntryAlpha[i] -= step;
            if ((g_eventTestPageMode >= 2) ? (g_dbgEntryAlpha[i] < 0x51) : (g_dbgEntryAlpha[i] < 0x1F)) {
                g_dbgEntryTimers[i] = 0;
            }
        }
    }

    if (g_eventTestPageMode == 3) {
        dbgMenu(self);
        return;
    }

    if (g_eventTestPageMode == 0) {
        g_dbgTestModeBits = 0x40000000;
    }

    if (g_eventTestPageMode >= 2) {
        if (!g_gamMan.chkSysFlg(0x80000000)) {
            {
                char vcountBuf[0x80];
                unsigned int vcount = g_gamMan.getVCount() % 10000U;
                sprintf(vcountBuf, "%04d", vcount);
                if ((int)vcount % 30 < 15) {
                    dbgStub((int)vcount % 30);
                } else {
                    dbgStub(30 - ((int)vcount % 30));
                }
            }
            {
                float pcPos[4] __attribute__((aligned(16)));
                float pcRot[4] __attribute__((aligned(16)));
                gamGetPcPos(&g_gamMan, pcPos);
                gamGetPcRot(&g_gamMan, pcRot);
                sprintf(buf, "%6.1f %6.1f %6.1f (%6.1f)",
                    (double)pcPos[0], (double)pcPos[1], (double)pcPos[2],
                    (double)(pcRot[1] * 180.0f) / 3.14159265358979323846);

                if (g_gamMan.getDogChrNo() >= 0) {
                    DogActor *dog = &D_006FE6A0[g_gamMan.getDogChrNo()];
                    float dogPos[4] __attribute__((aligned(16)));
                    float dogRot[4] __attribute__((aligned(16)));
                    copyEntityPos(dogPos, dog);
                    copyEntityRot(dogRot, dog);
                    sprintf(buf, "%6.1f %6.1f %6.1f (%6.1f)",
                        (double)dogPos[0], (double)dogPos[1], (double)dogPos[2],
                        (double)(dogRot[1] * 180.0f) / 3.14159265358979323846);
                }

                int area = gamGetMapNo(&g_gamMan);
                if (wrdGetRoom(&g_wrdSrv, area) != 0) {
                    wrdRoomToWorld(&g_wrdSrv, pcPos, area, pcPos);
                    sprintf(buf, "%7.1f %7.1f %7.1f",
                        (double)pcPos[0], (double)pcPos[1], (double)pcPos[2]);
                } else {
                    sprintf(buf, "(%d IS INVALID AREA)", area);
                }
            }
            {
                BedMemoryInfo memInfo;
                MagSystemInfo sysInfo;
                g_bedMemory.getInfo(&memInfo, 0);
                if (memInfo.m_maxFree < g_dbgTestModeBits) {
                    g_dbgTestModeBits = memInfo.m_maxFree;
                }
                sprintf(buf, "%8d", memInfo.m_maxFree);
                sprintf(buf, "%8d", memInfo.m_totalFree);
                sprintf(buf, "%8d", g_dbgTestModeBits);
                sysInfo = g_magSystem.m_info;
                sprintf(buf, "%.2f%%",
                    (double)(((float)(sysInfo.m_packet_size - sysInfo.m_packet_used) / 1761280.0f) * 100.0f));
            }
            sprintf(buf, "World %d", g_gamMan.getChapter());
            {
                int map = gamGetPlaceNo(&g_gamMan);
                sprintf(buf, "(%s)",
                    map == 0 ? "MAP_AIRPLANE" :
                    map == 1 ? "MAP_ORPH" :
                    map == 1 ? "MAP_GREG" : "-1");
            }
            bwnIsAuto();
            {
                unsigned short maxVal;
                unsigned short curVal;
                gamGetPcStat(&g_gamMan, 0x1B, &curVal);
                gamGetPcStat(&g_gamMan, 0x1C, &maxVal);
                sprintf(buf, "%d", curVal);
                gamGetDogStat(&g_gamMan, 0x1B, &curVal);
                gamGetDogStat(&g_gamMan, 0x1C, &maxVal);
                sprintf(buf, "%d", curVal);
            }
            {
                float camRot[4] __attribute__((aligned(16)));
                DogEntityEx *cam = scGetSoundTransform(&D_006FBD80);
                copyEntityRot(camRot, cam);
                float camYaw = camRot[1];
                sinf(camYaw);
                cosf(camYaw);
            }
        }
    }

    if (g_eventTestPageMode > 0) {
        bool stopped = D_007A3208 < 0;
        if (!stopped) {
            sprintf(buf, "%5d", g_gamSysWork->m_storyStep);
            sprintf(buf, "%s", D_007B4E48);
            for (int i = 0; i < 0x28; i++) {
                if (g_dbgEntryTimers[i] != 0) { float fadeScale = g_dbgEntryTimers[i]; fadeScale /= 30.0f; if (fadeScale > 1.0f) fadeScale = 1.0f; dbgStub((int)(fadeScale * 128.0f)); }
            }
        }
    }
}

extern void *nagaLoadFile(const char *theName);
extern "C" void sceneRequestMenu(MagScene *, int, int);
extern "C" int gamApplySetting(GamMan *, unsigned int, int);
extern "C" void gamRequestJump(GamMan *, int, int, int, int, int);
extern "C" void gamTakeItem(GamMan *, unsigned short, int);
extern "C" void dbgDrawCursor(EventTestTask *self, int cursorY);
extern "C" void func_00217CAC(EventTestTask *self, int scrollTop, int pageSize, int totalCount);
extern "C" int dbgMoveCursor(EventTestTask *self, int itemCount, int pageSize);
extern int D_007A3210;
extern int g_dbgSepiaOff;
extern int s_dbgJumpChapters[];
extern int D_006FE038;
// The release build keeps the debug text but not the drawing of it.
static inline void dbgPrint(const char *) {}

static inline bool chkBit(const unsigned int *words, unsigned int bitIdx) { return (words[bitIdx >> 5] & (1 << (bitIdx & 31))) != 0; }
static inline void setBit(unsigned int *words, unsigned int bitIdx) { words[bitIdx >> 5] |= 1 << (bitIdx & 31); }
static inline void clrBit(unsigned int *words, unsigned int bitIdx) { words[bitIdx >> 5] &= ~(1 << (bitIdx & 31)); }
static inline void flipBit(unsigned int *words, unsigned int bitIdx)
{
    if (chkBit(words, bitIdx)) clrBit(words, bitIdx);
    else setBit(words, bitIdx);
}
static inline void setPcPosAMJ(GamMan *gamMan, const float *pos) { vu0CopyVector(gamMan->m_pcPosAMJ, pos); }
extern "C" void dbgMenu(EventTestTask *self)
{
    MagSystem *sys = &g_magSystem;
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
                MagSystem *sys2 = &g_magSystem;
                sceneRequestMenu(&sys2->m_scene, 0x10003, 0);
                g_eventTestPageMode = 0;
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
            flipBit(g_magGameBits->m_words, self->m_entries[self->m_cursor].m_id);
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
            g_gamSysWork->m_storyStep = self->m_entries[self->m_cursor].m_id;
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
        int pcFlg = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->checkFlg(0x400) : 0;
        int dogFlg = gamCheckObjFlag(&g_gamMan, g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0, 0x400);
        int *settingPtr;
        gamQuery(&g_gamMan, 0x15, &settingPtr);
        dbgMoveCursor(self, 5, 0x11);
        dbgDrawCursor(self, 0x3C);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            switch (self->m_cursor) {
            case 0:
                if (pcFlg != 0) {
                    if (g_gamMan.getPCPtr() != 0) {
                        g_gamMan.getPCPtr()->unsetFlg(0x400);
                    }
                } else {
                    if (g_gamMan.getPCPtr() != 0) {
                        g_gamMan.getPCPtr()->setFlg(0x400);
                    }
                }
                break;
            case 1:
                if (dogFlg != 0) {
                    gamClearObjFlag(&g_gamMan, g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0, 0x400);
                } else {
                    gamSetObjFlag(&g_gamMan, g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0, 0x400);
                }
                break;
            case 2:
                g_dbgSepiaOff = 1 - g_dbgSepiaOff;
                D_006FE038 = (g_dbgSepiaOff == 0);
                break;
            case 3:
                g_dbgFullBrightOn = 1 - g_dbgFullBrightOn;
                break;
            case 4:
                if (settingPtr[1] != 0) {
                    gamApplySetting(&g_gamMan, 7, 0);
                } else {
                    gamApplySetting(&g_gamMan, 7, 1);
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
            gamRequestJump(&g_gamMan, 1, -1, -1, s_dbgJumpChapters[self->m_cursor], (int)0xCCCCCCCC);
            g_eventTestPageMode = 0;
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
            gamHasItem(&g_gamMan, (unsigned short)self->m_entries[i + self->m_scrollTop].m_id, 0);
            sprintf(buf, "%05d", self->m_entries[i + self->m_scrollTop].m_id);
        }
        dbgDrawCursor(self, 0x3C);
        func_00217CAC(self, self->m_scrollTop, 0x11, self->m_binHdr->m_count);
        if ((padRepeatU(pad1) >> BEDPAD_BIT_CROSS) & 1) {
            unsigned short itemId = (unsigned short)self->m_entries[self->m_cursor].m_id;
            if (gamHasItem(&g_gamMan, itemId, 0) == 0) {
                gamAddItem(&g_gamMan, itemId, 0);
            } else {
                gamTakeItem(&g_gamMan, itemId, 0);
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
            gamControlOff(&g_gamMan, 0x20);
            setPcPosAMJ(&g_gamMan, pos);
            gamRequestJump(&g_gamMan, 2, self->m_entries[self->m_cursor].m_id, 0, -1, (int)0xCCCCCCCD);
            g_eventTestPageMode = 0;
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

extern "C" void dbgDrawCursor(EventTestTask *self, int cursorY)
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

extern "C" void func_00217CAC(EventTestTask *self, int scrollTop, int pageSize, int totalCount) {
}

extern "C" int dbgIsUp(EventTestTask *self)
{
    MagSystem *sys = &g_magSystem;
    BedPad *pad = &sys->m_pad[1];
    int pressed = 0;
    unsigned int trigBits;

    if ((self->m_upHoldFrames >= 9) || (trigBits = pad->m_trigger, (trigBits >> BEDPAD_BIT_UP) & 1)) {
        pressed = 1;
    }
    return pressed;
}

extern "C" int dbgIsDown(EventTestTask *self)
{
    MagSystem *sys = &g_magSystem;
    BedPad *pad = &sys->m_pad[1];
    int pressed = 0;
    unsigned int trigBits;

    if ((self->m_downHoldFrames >= 9) || (trigBits = pad->m_trigger, (trigBits >> BEDPAD_BIT_DOWN) & 1)) {
        pressed = 1;
    }
    return pressed;
}

extern "C" int dbgIsLeft(EventTestTask *self)
{
    MagSystem *sys = &g_magSystem;
    BedPad *pad = &sys->m_pad[1];
    int pressed = 0;
    unsigned int trigBits;

    if ((self->m_leftHoldFrames >= 9) || (trigBits = pad->m_trigger, (trigBits >> BEDPAD_BIT_LEFT) & 1)) {
        pressed = 1;
    }
    return pressed;
}

extern "C" int dbgIsRight(EventTestTask *self)
{
    MagSystem *sys = &g_magSystem;
    BedPad *pad = &sys->m_pad[1];
    int pressed = 0;
    unsigned int trigBits;

    if ((self->m_rightHoldFrames >= 9) || (trigBits = pad->m_trigger, (trigBits >> BEDPAD_BIT_RIGHT) & 1)) {
        pressed = 1;
    }
    return pressed;
}

extern "C" int dbgMoveCursor(EventTestTask *self, int itemCount, int pageSize)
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
    if (pageSize != 0) {
        if (dbgIsLeft(self) != 0) {
            self->m_cursor -= pageSize;
            self->m_scrollTop -= pageSize;
        }
        if (dbgIsRight(self) != 0) {
            self->m_cursor += pageSize;
            self->m_scrollTop += pageSize;
        }
    }

    int cursorPos = self->m_cursor;
    int clamped;
    if (cursorPos >= 0) {
        int maxVal = itemCount - 1;
        clamped = cursorPos;
        if (maxVal < clamped) {
            clamped = maxVal;
        }
    } else {
        clamped = 0;
    }
    self->m_cursor = clamped;

    if (pageSize < itemCount) {
        int scrollPos = self->m_scrollTop;
        if (scrollPos >= 0) {
            int limit = itemCount - pageSize;
            top = scrollPos;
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
    } else if (top + pageSize < cur + 1) {
        self->m_scrollTop = cur - pageSize + 1;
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

extern "C" char *strToUpper(char *str)
{
    char stack[256];
    char *src = str;
    char *dst = stack;
    int curChar;

    if (*src != 0) {
        do {
            curChar = (unsigned char)*src++;
            if ((unsigned int)(curChar - 'a') < 26U) {
                *dst = curChar - 0x20;
            } else {
                *dst = curChar;
            }
            dst++;
        } while (*src != 0);
    }
    *dst = 0;
    strncpy(str, stack, 0x100);
    return str;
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

extern "C" void memCopyBytes(int dst, int src, int len)
{
    int remBytes;
    int dstAddr;
    int srcAddr;
    unsigned char byteRead;

    dstAddr = dst;
    srcAddr = src;
    remBytes = len;
    if (remBytes > 0) {
        do {
            byteRead = (*(unsigned char *)(srcAddr));
            srcAddr += 1;
            remBytes -= 1;
            (*(unsigned char *)(dstAddr)) = byteRead;
            dstAddr += 1;
        } while (remBytes != 0);
    }
}


float fmodf_(float fparg0, float fparg1)
{
    return fparg0 - fparg1 * (float)(int)(fparg0 / fparg1);
}

float fmodPi(float angle)
{
    return fmodf_(angle, 3.14159265f);
}

void dbgPrintf(const char *fmt, ...)
{
    PS2_ONLY(__builtin_next_arg(fmt));
}

extern "C" void func_002184B8(void) {
}
