// game/gamsnd.h: sound routing and the game's task queue.
// GamSndMan, SND_PARAM, TskTest, TskLogger and CmnITask are symbol names.
// Other names are ours; member offsets follow the constructors and callers.
#ifndef GAME_GAMSND_H
#define GAME_GAMSND_H
#include "ror.h"
#ifdef TARGET_PS2
#pragma interface
#endif
#include "game/gamlist.h"
#include "task/cmnitask.h"
#include "utl/filereader.h"
#include "unk/Eff0.h"

struct ALIGNED(8) SND_PARAM {
    char name[0x1C];
    int id;                            // +0x1C
    unsigned short m_bank, m_prog, m_tone, m_vol; // +0x20..+0x27; m_vol: volume (default 0x80)
    unsigned short m_pan;              // +0x28: pan, 0..0x100 (default 0x80)
    unsigned short m_nearDist, m_farDist, m_nearVol, m_farVol;
    unsigned short m_unk32, m_unk34, m_isAmbient;
};
// File buffers have word alignment. Whole-table assignment emits the game's
// runtime eight-byte alignment check; individual SND_PARAM copies are aligned.
struct GamSndSETable { SND_PARAM m_entries[0x400]; } __attribute__((packed, aligned(4)));
struct GamSndStreamTable { SND_PARAM m_entries[0x384]; } __attribute__((packed, aligned(4)));
struct ALIGNED(8) GamSndMessage {
    union { int m_id; unsigned int m_u00; float m_f00; };
    int m_volL;
    union { int m_volR; float m_f08; };
    int m_hnd;
    int m_reverb, m_frames;
    float m_pitch;
    int m_name, m_startL, m_startR, m_fadeMode, m_streamType;
    int m_slotId, m_unk34, m_unk38, m_unk3C;
};
struct GamSndChannel {
    unsigned int flags;                 // +0x00
    int m_left, m_right;               // +0x04, +0x08: volume left/right
    unsigned int m_seId;               // +0x0C: SE id
    int m_unk10;                       // +0x10
    int m_strId;                       // +0x14: stream id (s%06d.str)
    int m_hnd;                         // +0x18: voice handle
    int m_unk1C, m_unk20, m_unk24;     // +0x1C
#ifdef TARGET_PS2
    GamSndChannel() { m_strId = -1; m_hnd = -1; }
#else
    // The original leaves the rest as the stack had it, and gamSndClearChannels copies
    // that over every channel when a room is left: its next sound then faded from
    // whatever volume was there. On the PS2 that was out of range, so 0.
    GamSndChannel()
        : flags(0), m_left(0), m_right(0), m_seId(0), m_unk10(0), m_strId(-1), m_hnd(-1), m_unk1C(0), m_unk20(0), m_unk24(0)
    {
    }
#endif
    bool isFree() const { return (flags & 1) == 0; }
};
struct GamSndChannels {
    GamSndChannel *m_begin, *m_end;      // +0x00
    int m_max;                         // +0x08
    unsigned char m_unk0C[0x34];
    GamSndChannel m_buf[0x30];          // +0x40
    void clear(GamSndChannel *theBuf)
    {
        GamSndChannel *end = m_end;
        GamSndChannel *p = m_begin;
        while (p != end) {
            p->~GamSndChannel();
            p++;
        }
        m_begin = theBuf;
        m_max = 0x30;
        m_end = theBuf;
    }
};
struct ALIGNED(16) GamSnd3D {
    TskVec4 m_relativePosition;
    EffVec3 position;                // +0x10
    int m_unk1C;
    unsigned int id;                    // +0x20
    int handle;                        // +0x24
    unsigned int flags;                 // +0x28
    int zero;                          // +0x2C
    int scene;                         // +0x30
    SND_PARAM *data;                    // +0x34
    float distance;                    // +0x38
    int a, b;                          // +0x3C, +0x40
    unsigned char m_unk44[0x0C];
};
struct GamSndBgm {
    int m_bgmSeId, m_bgmSeLeft, m_bgmSeRight, m_bgmStrId, m_bgmStrLeft;
    int m_bgmStrRight, m_placedStrId, m_placedStrLeft, m_placedStrRight;
};
struct GamSndStream { int m_seId, m_left, m_right; };
struct GamSndAmbient { int m_seId, m_left, m_right, m_unk0C; };
struct GamSndMan {
    int m_mode;                        // +0x0000
    GamPool<GamSnd3D, 32> m_queue;      // +0x0040
    GamSndChannels m_channels;          // +0x0D40
    char m_unk1500[0x40];
    SND_PARAM *m_seTable;           // +0x1540
    SND_PARAM *m_streamTable;   // +0x1544
    int m_unk1548, m_unk154C;
    SND_PARAM m_default;                // +0x1550
    int m_masterLeft, m_masterRight, m_seLeft, m_seRight, m_adpcmLeft, m_adpcmRight; // +0x1588..+0x159C: master, SE and ADPCM volume L/R
    GamSndBgm m_bgmSlots[5];            // +0x15A0
    GamSndStream m_stream[3];           // +0x1654
    int m_unk1678, m_unk167C;
    int m_unk1680, m_currentBgm;       // +0x1680, +0x1684
    GamSndAmbient m_ambient[8];        // +0x1688
    int m_ambientNum, m_mstFade;       // +0x1708 ambient count, +0x170C master volume fade task
    int m_seFadeTask, m_altSeFadeTask, m_adpcmFadeTask; // +0x1710 SE and +0x1718 ADPCM volume fade tasks
    int m_reverbType, m_reverbLeft, m_reverbRight; // +0x171C reverb type, +0x1720/+0x1724 reverb depth L/R
    int m_bankIds[65];                  // +0x1728
    char m_filename[0x40];              // +0x182C
    float m_placedVolScale;
    unsigned int m_stateFlg;
    void *m_vtable;                     // +0x1874 (original virtual base layout)
} ALIGNED(64);

struct GamTaskNode {
    CmnITask *obj;
    GamTaskNode *next;
    int state, id;
    int *m_unk10;
    unsigned int flags;
    void *m_execParam;
    int m_unk1C, m_unk20, m_unk24, m_interval, m_endPrio, m_unk30;
    unsigned int prio;
    int m_unk38, m_unk3C;
};
struct GamTaskBase {
    void *m_running;
    int m_now, m_prev, m_total, m_unk10, m_stopTotal;
    int m_stepCount;
    int m_unk1C, m_elapsedMs, m_stepTime;
    int m_pausedTotal;
    unsigned char m_unk2C[0x18];
    GamTaskBase() asm("taskClockCtor");
    ~GamTaskBase() asm("taskClockDtor");
};
struct GamTaskMan {
    GamTaskNode *head0, *head4;
    int m_nextId;
    unsigned char m_unk0C[0x34];
    GamTaskBase m_base;                 // +0x40
    int arr[0x80];                      // +0x84
    int *end;                          // +0x284
    int m_history[0x100];               // +0x288
    void popReady(GamTaskNode **out)
    {
        GamTaskNode *p = head0;
        if (p != 0) {
            if ((unsigned int)m_base.m_stepCount >= p->prio) {
                head0 = p->next;
                p->next = 0;
                *out = p;
                return;
            }
        }
        *out = 0;
    }
    GamTaskMan() asm("taskManCtor");
    ~GamTaskMan() asm("taskManDtor");
};
struct GamSndPan { const TskVec4 *m_position; const TskVec4 *m_direction; float m_angle; const TskVec4 *m_source; };
class TskSnd;
class TskLogger : public CmnITask {
public:
    int m_unk04, m_unk08;
    TskLogger(int) asm("func_001E7ED8");
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term() {}
    virtual ~TskLogger();
};
class TskTest : public CmnITask {
public:
    virtual int get_task_type() { return 0; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term() {}
};

STATIC_ASSERT(sizeof(SND_PARAM) == 0x38, SND_PARAM_size);
STATIC_ASSERT(sizeof(GamSndSETable) == 0xE000, GamSndSETable_size);
STATIC_ASSERT(sizeof(GamSndStreamTable) == 0xC4E0, GamSndStreamTable_size);
STATIC_ASSERT(sizeof(GamSndChannel) == 0x28, GamSndChannel_size);
STATIC_ASSERT(sizeof(GamSndMessage) == 0x40, GamSndMessage_size);
STATIC_ASSERT(sizeof(GamSnd3D) == 0x50, GamSnd3D_size);
STATIC_ASSERT(sizeof(GamSndMan) == 0x1880, GamSndMan_size);
STATIC_ASSERT(sizeof(GamTaskNode) == 0x40, GamTaskNode_size);

extern "C" {
void gamSndResetVolumes(GamSndMan *);
void gamSndKeepPlaying(GamSndMan *, int);
void gamSndClear(GamSndMan *);
void gamSndPlayKept(GamSndMan *, int, int, int);
void gamSndUpdatePlaced(GamSndMan *, EffVec3 *);
void gamSndFadeOutPlaced(GamSndMan *);
int gamSndIsBankLoaded(GamSndMan *, unsigned int, int, unsigned int);
void gamSndReadBankName(GamSndMan *, char *, int *, int *);
void gamSndOpenBank(GamSndMan *, int, int, void *, int);
void gamSndCloseBank(GamSndMan *, int);
int gamSndFindSe(GamSndMan *, int, SND_PARAM **, int);
int gamSndGetSeIdRaw(GamSndMan *, const char *);
int gamSndSetStreamParam(GamSndMan *, int, SND_PARAM *);
int gamSndFindStream(GamSndMan *, int, SND_PARAM **);
int func_001E4CBC(GamSndMan *, int);
int gamSndGetStreamId(GamSndMan *, const char *);
int gamSndGetSeId(GamSndMan *, const char *);
int gamSndPlaySeAt(GamSndMan *, unsigned int, int, EffVec4 *, int);
int gamSndPlaySe(GamSndMan *, int, int, int, float, int, int, int);
int gamSndPlayStreamAt(GamSndMan *, int, int, EffVec4 *, int, int);
int gamSndPlayStream(GamSndMan *, int, int, int, int, int, int, float);
int gamSndStreamMessage(GamSndMan *, unsigned int, int, GamSndMessage *);
int gamSndIsStreamOn(GamSndMan *, int, int);
int gamSndSetStreamVolume(GamSndMan *, int, int, int, int);
int gamSndSeMessage(GamSndMan *, unsigned int, int, GamSndMessage *);
int gamSndIsSeOn(GamSndMan *, int, int);
int gamSndSetSeVolume(GamSndMan *, int, int, int, int);
int gamSndStopSe(GamSndMan *, unsigned int, int);
void gamSndClearChannels(GamSndMan *, int);
void gamSndCommand(GamSndMan *, int, int, int, int, int);
void gamSndCalcVolumes(int, void *, SND_PARAM *, int *, int *, float);
void gamSndRemoveStreamAt(GamSndMan *, int, int);
void gamSndRemoveSeAt(GamSndMan *, unsigned int, int);
void taskInsert(GamTaskMan *, GamTaskNode *);
int taskAdd(GamTaskMan *, int, int, int, int, CmnITask *, void *, int *, int);
void taskCallPause(GamTaskMan *, GamTaskNode *, int);
void taskForgetNode(GamTaskMan *, GamTaskNode *);
int taskKillNow(GamTaskMan *, int);
void taskKill(GamTaskMan *, int);
CmnITask *taskFind(GamTaskMan *, int);
void taskDelete(GamTaskMan *, GamTaskNode *);
void taskEnd(GamTaskMan *, GamTaskNode *);
int taskIsAlive(GamTaskMan *, int);
void taskForgetId(GamTaskMan *, int);
void taskNoteId(GamTaskMan *, int);
}

extern "C" void gamSndStep3D(GamSndMan *self, EffVec3 *thePos);

struct GamTrgElem;
extern "C" int trgListHas(GamList<GamTrgElem> *theList, int theIndex);

extern "C" void taskKillTypes(GamTaskMan *self, int *theTypes, int theCount);

#endif
