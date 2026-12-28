#include "include_asm.h"
#include "sdk/string.h"
#include "sndman.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"

int sndConvertId(int);
void utlStrJoin(char *, int, const char *, const char *);
struct TskSnd;

extern "C" {
int atoi(const char *);
void assertFailed(const char *, int, const char *);
void rxSndSetMasterVolume(int, int);
void rxSndSeStop(int, int);
void rxSndProc(void);
void rxSysTerm(void);
int rxFileGetSize(const char *);
int rxFileOpenStr(const char *, void *, int, int);
int rxFileClose(int);
int rxFilePauseStr(int, int);
int rxFileGetStrLeft(int);
int rxFileGetStrBufferSize(int);
int rxFileGetStrPtrOffset(int);
void *rxFileGetStrPtr(int);
int func_00243DA8(int, void *, int, int);
void func_00244028(int, int);
int rxSndAdpcmOpen(int, int, int, int, int, int);
int rxSndAdpcmClose(int);
void rxSndAdpcmSetVolume(int, int, int);
void rxSndAdpcmSetPitch(int, float);
void rxSndAdpcmSetReverb(int, int);
void rxSndAdpcmPause(int, int);
void rxSndAdpcmWriteTerm(int);
int func_0023E158(int);
int func_0023E240(int);
void func_0023EB10(int, void *, int, int);
void func_00237D80(void);
void func_00237DB0(void);

int sndOpenBank(SndMan *, int, void *, int);
int sndOpenBankSync(SndMan *, int);
int gamSndIsReady(GamSndMan *, int);
void tskSndCtor(TskSnd *, unsigned int, GamSndMessage *);

void sndUpdateMasterFade(SndMan *);
void sndClearSlot(SndMan *, SndSlot *);
void sndClearSlots(SndMan *);
void sndStepSlots(SndMan *);
void sndFreeNo(SndMan *, int);
void sndInitStreamSlot(SndMan *, SndSlot *);
void sndFreeSlot(SndMan *, SndSlot *);
void sndFreeStreamSlot(SndMan *, SndSlot *);
int sndStepStream(SndMan *, SndSlot *);
}

// The two stream buffers, 0x40000 bytes each once aligned to 64.
static unsigned char s_streamBuf[2][0x40400];
extern GamTaskMan g_gamTaskMan;

static inline GamSndMan *getSnd(GamMan *g) { return (GamSndMan *)g->m_snd; }

extern "C" void sndCtor(SndMan *arg0)
{
    arg0->m_started = 0;
    arg0->m_slotBits[0] = 0;
    arg0->m_slotBits[1] = 0;
    arg0->m_masterLeft = 0x80;
    arg0->m_masterRight = 0x80;
    sndClearSlots(arg0);
    for (int i = 0; i < 0x41; i++) {
        arg0->m_vabHandles[i] = -1;
        arg0->m_bankBufs[i] = 0;
    }
}

extern "C" void sndDtor(SndMan *arg0, int arg1)
{
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void sndInit(SndMan *arg0)
{
    arg0->m_started = 1;
    arg0->m_fadeState = 0;
    func_00237D80();
}

extern "C" void sndTerm(SndMan *arg0)
{
    if (arg0->m_started == 1) {
        func_00237DB0();
        rxSysTerm();
        for (int i = 0; i < 0x41; i++) {
            arg0->m_vabHandles[i] = -1;
            arg0->m_bankBufs[i] = 0;
        }
        sndClearSlots(arg0);
    }
}

extern "C" void sndStep(SndMan *arg0)
{
    if (arg0->m_started == 1) {
        sndStepSlots(arg0);
        movieUpdate(&g_rxMpegPlayer);
        rxSndProc();
        func_00181494(&g_rxMpegPlayer);
        sndUpdateMasterFade(arg0);
    }
}

extern "C" void sndStartFadeIn(SndMan *arg0, int arg1)
{
    switch (arg0->m_fadeState) {
    case 0:
        arg0->m_fadeState = 2;
        arg0->m_fadeLen = arg1;
        arg0->m_fadeCount = 0;
        arg0->m_fadeVolLeft = 0;
        arg0->m_fadeVolRight = 0;
        break;
    case 1:
    case 2:
        if (arg0->m_fadeVolLeft > 0 && arg0->m_masterLeft > 0) {
            arg0->m_fadeCount = (int)((float)arg1 / ((float)arg0->m_masterLeft / (float)arg0->m_fadeVolLeft));
        } else {
            arg0->m_fadeCount = 0;
        }
        arg0->m_fadeState = 2;
        arg0->m_fadeLen = arg1;
        break;
    }
}

extern "C" void sndStartFadeOut(SndMan *arg0, int arg1)
{
    switch (arg0->m_fadeState) {
    case 0:
        arg0->m_fadeLen = arg1;
        arg0->m_fadeCount = arg1;
        arg0->m_fadeState = 1;
        arg0->m_fadeVolLeft = arg0->m_masterLeft;
        arg0->m_fadeVolRight = arg0->m_masterRight;
        break;
    case 1:
    case 2:
        if (arg0->m_fadeVolLeft > 0 && arg0->m_masterLeft > 0) {
            arg0->m_fadeCount = (int)((float)arg1 / ((float)arg0->m_masterLeft / (float)arg0->m_fadeVolLeft));
        } else {
            arg0->m_fadeCount = 0;
        }
        arg0->m_fadeState = 1;
        arg0->m_fadeLen = arg1;
        break;
    }
}

extern "C" void sndUpdateMasterFade(SndMan *arg0)
{
    switch (arg0->m_fadeState) {
    case 0:
        break;
    case 1: {
        int t = arg0->m_fadeCount;
        if (t > 0) {
            arg0->m_fadeCount = t - 1;
            arg0->m_fadeVolLeft = (int)(((float)arg0->m_masterLeft / (float)arg0->m_fadeLen) * (float)t);
            arg0->m_fadeVolRight = (int)(((float)arg0->m_masterRight / (float)arg0->m_fadeLen) * (float)t);
        } else {
            arg0->m_fadeVolLeft = 0;
            arg0->m_fadeVolRight = 0;
            arg0->m_fadeState = 0;
        }
        rxSndSetMasterVolume(arg0->m_fadeVolLeft, arg0->m_fadeVolRight);
        break;
    }
    case 2: {
        int t = arg0->m_fadeCount;
        int n = arg0->m_fadeLen;
        if (t < n) {
            float fn = (float)n;
            float ft = (float)t;
            arg0->m_fadeCount = t + 1;
            arg0->m_fadeVolLeft = (int)(((float)arg0->m_masterLeft / fn) * ft);
            arg0->m_fadeVolRight = (int)(((float)arg0->m_masterRight / fn) * ft);
        } else {
            arg0->m_fadeVolLeft = arg0->m_masterLeft;
            arg0->m_fadeVolRight = arg0->m_masterRight;
            arg0->m_fadeState = 0;
        }
        rxSndSetMasterVolume(arg0->m_fadeVolLeft, arg0->m_fadeVolRight);
        break;
    }
    }
}

extern "C" void sndClearSlot(SndMan *arg0, SndSlot *arg1)
{
    arg1->m_kind = -1;
    arg1->m_id = -1;
    arg1->m_unk08 = -1;
    arg1->m_loop = -1;
    arg1->m_state = -1;
}

extern "C" void sndClearSlots(SndMan *arg0)
{
    SndSlot *p = arg0->m_slots;
    int i;
    for (i = 0x2F; i >= 0; i--) {
        sndClearSlot(arg0, p);
        p++;
    }
}

extern "C" SndSlot *sndFindSlot(SndMan *arg0, int arg1)
{
    if (arg1 < 0) {
        return 0;
    }
    if (arg1 >= 0x30) {
        return 0;
    }
    for (int i = 0; i < 0x30; i++) {
        if (arg1 == arg0->m_slots[i].m_id) {
            return &arg0->m_slots[i];
        }
    }
    return 0;
}

extern "C" void sndStopKinds(SndMan *arg0, int arg1)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        SndSlot *p = sndFindSlot(arg0, i);
        if (p != 0) {
            switch (arg1 & p->m_kind) {
            case 1:
                p->m_state = 7;
                break;
            case 8: {
                int v = p->m_voiceHandle;
                p->m_state = 7;
                if (v >= 0) {
                    rxSndSeStop(v, 1);
                }
                p->m_voiceHandle = -1;
                sndFreeNo(arg0, p->m_id);
                sndFreeSlot(arg0, p);
                break;
            }
            }
        }
    }
}

extern "C" void sndStepSlots(SndMan *arg0)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        SndSlot *p = sndFindSlot(arg0, i);
        if (p != 0) {
            switch (p->m_kind) {
            case 2:
                break;
            case 4:
                break;
            case 1:
                if (sndStepStream(arg0, p) < 0) {
                    sndFreeNo(arg0, p->m_id);
                    sndFreeStreamSlot(arg0, p);
                }
                break;
            case 8:
                if (sndSeStep(arg0, p) < 0) {
                    sndFreeNo(arg0, p->m_id);
                    sndFreeSlot(arg0, p);
                }
                break;
            }
        }
    }
}

extern "C" int sndOpenBankOf(SndMan *arg0, int arg1, int arg2)
{
    SND_PARAM *v;
    if (gamSndFindSe(getSnd(&g_gamMan), arg1, &v, 1) == 0) {
        return -1;
    }
    return sndOpenBank(arg0, v->m_bank, v, arg2);
}

extern "C" int sndGetBankStateOf(SndMan *arg0, int arg1)
{
    SND_PARAM *v;
    if (gamSndFindSe(getSnd(&g_gamMan), arg1, &v, 1) == 0) {
        return -1;
    }
    return sndOpenBankSync(arg0, v->m_bank);
}

extern "C" void sndOpenBankNamed(SndMan *arg0, unsigned char *arg1, int arg2)
{
    char buf[3];

    buf[0] = arg1[3];
    buf[1] = arg1[4];
    buf[2] = 0;
    int n = atoi(buf);
    arg0->m_openBank = n;
    sndOpenBank(arg0, n, arg1, arg2);
}

extern "C" int sndGetLastBankState(SndMan *arg0)
{
    return sndOpenBankSync(arg0, arg0->m_openBank);
}

extern "C" int sndPlaySe(SndMan *arg0, int arg1)
{
    SND_PARAM *p;
    int id = sndConvertId(arg1);
    GamSndMan *snd = getSnd(&g_gamMan);
    if (gamSndIsReady(snd, id) == 0) {
        return -1;
    }
    gamSndFindSe(snd, id, &p, 1);
    if (gamSndFindSe(snd, id, &p, 1) == 0) {
        return -1;
    }
    return sndSePlay(arg0, p->m_bank, p->m_prog, p->m_tone);
}

extern "C" int sndFindFreeNo(SndMan *arg0, int arg1)
{
    int i;

    switch (arg1) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (((arg0->m_slotBits[0] >> i) & 1) == 0) {
                return i;
            }
        }
        return -1;
    case 1:
        for (i = 2; i < 0x20; i++) {
            if (((arg0->m_slotBits[0] >> i) & 1) == 0) {
                return i;
            }
        }
    default:
        for (i = 0; i < 0x10; i++) {
            if (((arg0->m_slotBits[1] >> i) & 1) == 0) {
                return i + 0x20;
            }
        }
        return -1;
    }
}

extern "C" int sndCheckFreeNo(SndMan *arg0, int arg1, int arg2)
{
    switch (arg1) {
    case 0:
        return ((((arg0->m_slotBits[0] >> arg2) & 1) == 0) ? arg2 : -1);
    case 1:
        return -1;
    default:
        return -1;
    }
}

extern "C" void sndUseNo(SndMan *arg0, int arg1)
{
    int low = 1 << arg1;
    int high = 1 << (arg1 - 0x20);
    if (arg1 < 0x20) {
        arg0->m_slotBits[0] |= low;
    } else {
        arg0->m_slotBits[1] |= high;
    }
}

extern "C" void sndFreeNo(SndMan *arg0, int arg1)
{
    int high = 1 << (arg1 - 0x20);
    bool isLow = arg1 < 0x20;
    do {
    } while (0);
    int low = 1 << arg1;
    if (isLow) {
        arg0->m_slotBits[0] &= ~low;
    } else {
        arg0->m_slotBits[1] &= ~high;
    }
}

extern "C" void sndInitStreamSlot(SndMan *arg0, SndSlot *arg1)
{
    arg1->m_kind = 1;
    arg1->m_loop = 0;
    arg1->m_state = 5;
    arg1->m_voiceHandle = -1;
    arg1->m_adpcm.m_fileHandle = -1;
    arg1->m_adpcm.m_unk1C = -1;
    arg1->m_adpcm.m_bytesRead = 0;
    arg1->m_adpcm.m_adpcmHandle = -1;
    arg1->m_adpcm.m_stereoMode = 1;
    arg1->m_adpcm.m_leftVolume = 0x80;
    arg1->m_adpcm.m_rightVolume = 0x80;
    arg1->m_adpcm.m_reverb = 0;
    arg1->m_adpcm.m_fileSize = 0;
    arg1->m_adpcm.m_pitch = 1.0f;
    arg1->m_adpcm.m_buf = 0;
    arg1->m_adpcm.m_name[0] = 0;
}

extern "C" SndSlot *sndFindEmptySlot(SndMan *arg0)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        if (arg0->m_slots[i].m_id == -1) {
            return &arg0->m_slots[i];
        }
    }
    return 0;
}

extern "C" void sndFreeSlot(SndMan *arg0, SndSlot *arg1)
{
    if (arg1 != 0) {
        sndClearSlot(arg0, arg1);
    }
}

extern "C" SndSlot *sndTakeStreamSlot(SndMan *arg0, int arg1)
{
    SndSlot *slot = sndFindEmptySlot(arg0);
    if (slot != 0) {
        sndInitStreamSlot(arg0, slot);
        if (arg1 == 0) {
            slot->m_adpcm.m_buf = (void *)(((unsigned int)s_streamBuf[0] + 0x3F) & ~0x3FU);
        } else {
            slot->m_adpcm.m_buf = (void *)(((unsigned int)s_streamBuf[1] + 0x3F) & ~0x3FU);
        }
        if (slot->m_adpcm.m_buf == 0) {
            sndFreeSlot(arg0, slot);
            return 0;
        }
        memset(slot->m_adpcm.m_buf, 0, 0x40000);
        return slot;
    }
    return slot;
}

extern "C" void sndFreeStreamSlot(SndMan *arg0, SndSlot *arg1)
{
    sndFreeSlot(arg0, arg1);
}

extern "C" int sndCountStreams(SndMan *arg0)
{
    int count = 0;
    for (int i = 0; i < 0x30; i++) {
        if ((arg0->m_slotBits[i >> 5] >> (i & 0x1F)) & 1) {
            SndSlot *p = sndFindSlot(arg0, i);
            if (p != 0 && p->m_kind == 1) {
                count++;
            }
        }
    }
    return count;
}

extern "C" int sndOpenStream(SndMan *arg0, const char *arg1)
{
    return sndOpenStreamIn(arg0, arg1, 1, -1, 0);
}

extern "C" int sndOpenStreamKind(SndMan *arg0, const char *arg1, int arg2)
{
    return sndOpenStreamIn(arg0, arg1, arg2, -1, 0);
}

extern "C" int sndOpenStreamIn(SndMan *arg0, const char *arg1, int arg2, int arg3, int arg4)
{
    GamSndMessage msg;
    int slotId = -1;
    int reuse = 0;
    SndSlot *slot;

    if (arg3 == -1) {
        slotId = sndFindFreeNo(arg0, 0);
        if (slotId < 0) {
            slotId = 1;
            reuse = 1;
        }
    } else {
        slotId = sndCheckFreeNo(arg0, 0, arg3);
        if (slotId < 0) {
            slotId = arg3;
            reuse = 1;
        }
    }

    if (reuse == 1) {
        slot = sndFindSlot(arg0, slotId);
        if (slot == 0) {
            return -1;
        }
        if (strcmp(slot->m_adpcm.m_name, arg1) == 0) {
            rxFileClose(slot->m_adpcm.m_fileHandle);
            rxSndAdpcmClose(slot->m_adpcm.m_adpcmHandle);
            slot->m_adpcm.m_adpcmHandle = -1;
            slot->m_adpcm.m_bytesRead = 0;
        } else if (slot->m_adpcm.m_adpcmHandle != -1) {
            sndStopStream(arg0, slotId);
            msg.m_name = (int)arg1;
            msg.m_streamType = arg2;
            msg.m_fadeMode = arg4;
            msg.m_hnd = slotId;
            msg.m_slotId = slotId;
            if (taskIsAlive(&g_gamTaskMan, arg0->m_streamTaskId) == 0) {
                TskSnd *task = (TskSnd *)operator new(0xC0);
                tskSndCtor(task, 7, &msg);
                taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, &arg0->m_streamTaskId, 0x11);
            }
            return slotId;
        }
    } else {
        slot = sndTakeStreamSlot(arg0, slotId);
        if (slot == 0) {
            return -1;
        }
    }

    if (arg2 == 0) {
        slot->m_adpcm.m_stereoMode = 0;
    } else if (arg2 == 1) {
        slot->m_adpcm.m_stereoMode = 2;
    }

    if (strlen(arg1) < 0x40) {
        strcpy(slot->m_adpcm.m_name, arg1);
    } else {
        slot->m_adpcm.m_name[0] = 0;
    }

    sndUseNo(arg0, slotId);
    slot->m_id = slotId;
    slot->m_state = 0;
    return slotId;
}

extern "C" int sndSetStream(SndMan *arg0, int arg1, int arg2, int arg3, float fparg0, int arg4)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 1) {
        return -1;
    }
    if (arg2 != -0x400) {
        p->m_adpcm.m_leftVolume = arg2;
    }
    if (arg3 != -0x400) {
        p->m_adpcm.m_rightVolume = arg3;
    }
    if (fparg0 != -1024.0f) {
        p->m_adpcm.m_pitch = fparg0;
    }
    if (arg4 != -0x400) {
        p->m_adpcm.m_reverb = arg4;
    }
    int v = p->m_state;
    if (v != 0) {
        if (v == 2) {
            p->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSetStreamReverb(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 1) {
        return -1;
    }
    if (arg2 != -0x400) {
        p->m_adpcm.m_reverb = arg2;
    }
    int state = p->m_state;
    if (state != 0) {
        if (state == 2) {
            p->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSetStreamLoop(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 1) {
        return -1;
    }
    switch (arg2) {
    case 0:
        p->m_loop = 0;
        break;
    case 1:
        p->m_loop = 1;
        break;
    }
    return 0;
}

extern "C" int sndGetStreamState(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind == 1) {
        return p->m_state;
    }
    return -1;
}

extern "C" int sndPauseStream(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 1) {
        return -1;
    }
    if (p->m_state != 2) {
        return -1;
    }
    if (p->m_adpcm.m_fileHandle >= 0) {
        p->m_state = 4;
    } else {
        return -1;
    }
    return 0;
}

extern "C" int sndResumeStream(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 1) {
        return -1;
    }
    if (p->m_state != 5) {
        return -1;
    }
    if (p->m_adpcm.m_fileHandle >= 0) {
        p->m_state = 6;
    } else {
        return -1;
    }
    return 0;
}

extern "C" int sndStopStream(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 1) {
        return -1;
    }
    if (p->m_state != 2 && p->m_state != 5) {
        return -1;
    }
    if (p->m_adpcm.m_fileHandle >= 0) {
        p->m_state = 7;
    } else {
        return -1;
    }
    return 0;
}

// D_002F3148: the end of unk/WrdSrv's .rodata now (config/splits_manual.tsv)

#define SND_ASSERT(cond, line, expr) ((cond) ? (void)0 : assertFailed("snd/sndman.cpp", (line), (expr)))
#define SND_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SND_MAX(a, b) ((a) > (b) ? (a) : (b))
struct SndLoopParam {
    int size;
    char loop;
    char pad[3];
    int unk08;
    int unk0C;
    int unk10;
};
extern "C" int sndStepStream(SndMan *arg0, SndSlot *arg1)
{
    char path[0x60];
    SndLoopParam loopParam;
    int ret = 0;
    int i;

    if (arg1->m_state < 2) {
        if (arg1->m_state >= 0) {
            goto state_ok;
        }
    }
    if (arg1->m_adpcm.m_adpcmHandle < 0) {
        return -1;
    }
state_ok:

    switch (arg1->m_state) {
    case 1:
        arg1->m_state = 0;
    case 0: {
        arg1->m_adpcm.m_bytesRead = 0;
        utlStrJoin(path, 0x60, "data/snd/xws/", arg1->m_adpcm.m_name);
        arg1->m_adpcm.m_fileSize = rxFileGetSize(path);
        if (arg1->m_adpcm.m_fileSize < 0) {
            return -1;
        }
        arg1->m_adpcm.m_fileHandle = rxFileOpenStr(path, arg1->m_adpcm.m_buf, 0x40000, 0x20000);
        if (arg1->m_adpcm.m_fileHandle < 0) {
            return -1;
        }
        switch (arg1->m_loop) {
        case 0:
            break;
        case 1:
            loopParam.size = arg1->m_adpcm.m_fileSize;
            loopParam.loop = 1;
            loopParam.pad[0] = 0;
            loopParam.pad[1] = 0;
            loopParam.pad[2] = 0;
            loopParam.unk08 = 0;
            loopParam.unk0C = 0;
            loopParam.unk10 = 0;
            func_00243DA8(arg1->m_adpcm.m_fileHandle, &loopParam, 1, 0);
            break;
        }
        rxFilePauseStr(arg1->m_adpcm.m_fileHandle, 0);
        arg1->m_adpcm.m_adpcmHandle = rxSndAdpcmOpen(arg1->m_adpcm.m_stereoMode, 0xBB80, 0, 4, 0, 4);
        if (arg1->m_adpcm.m_adpcmHandle < 0) {
            rxFileClose(arg1->m_adpcm.m_fileHandle);
            return -1;
        }
        rxSndAdpcmSetVolume(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_leftVolume, arg1->m_adpcm.m_rightVolume);
        rxSndAdpcmSetPitch(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_pitch);
        rxSndAdpcmSetReverb(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_reverb);
        arg1->m_state = 2;
        break;
    }
    case 2:
        break;
    case 3:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x547, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        arg1->m_state = 2;
        rxSndAdpcmSetVolume(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_leftVolume, arg1->m_adpcm.m_rightVolume);
        rxSndAdpcmSetPitch(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_pitch);
        rxSndAdpcmSetReverb(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_reverb);
        break;
    case 4:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x54E, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        arg1->m_state = 5;
        if (!(func_0023E158(arg1->m_adpcm.m_adpcmHandle) & 8)) {
            rxSndAdpcmPause(arg1->m_adpcm.m_adpcmHandle, 1);
        }
        break;
    case 5:
        break;
    case 6:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x563, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        arg1->m_state = 2;
        if (func_0023E158(arg1->m_adpcm.m_adpcmHandle) & 8) {
            rxSndAdpcmPause(arg1->m_adpcm.m_adpcmHandle, 0);
        }
        break;
    case 7:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x56D, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x56E, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
        rxFileClose(arg1->m_adpcm.m_fileHandle);
        rxSndAdpcmClose(arg1->m_adpcm.m_adpcmHandle);
        arg1->m_adpcm.m_adpcmHandle = -1;
        return -1;
    case 8:
    case 9:
        break;
    case 10:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x57D, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x57E, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
        rxFileClose(arg1->m_adpcm.m_fileHandle);
        rxSndAdpcmClose(arg1->m_adpcm.m_adpcmHandle);
        arg1->m_state = 1;
        return -1;
    }

    SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x588, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
    SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x589, "(0<=strSndInfo->uniPtr.sndFStream.fd)");

    switch (arg1->m_loop) {
    case 1:
        if (arg1->m_state == 2) {
            if (func_0023E158(arg1->m_adpcm.m_adpcmHandle) & 4) {
                return 0;
            }
            for (i = 0; i < 2; i++) {
                SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x5B8, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x5B9, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                int left = rxFileGetStrLeft(arg1->m_adpcm.m_fileHandle);
                left = SND_MAX(0, SND_MIN(left, rxFileGetStrBufferSize(arg1->m_adpcm.m_fileHandle) - rxFileGetStrPtrOffset(arg1->m_adpcm.m_fileHandle)));
                int size = left;
                size = SND_MAX(0, SND_MIN(size, func_0023E240(arg1->m_adpcm.m_adpcmHandle)));
                if (size > 0) {
                    func_0023EB10(arg1->m_adpcm.m_adpcmHandle, rxFileGetStrPtr(arg1->m_adpcm.m_fileHandle), 0, size);
                    func_00244028(arg1->m_adpcm.m_fileHandle, size);
                }
            }
        }
        break;
    case 0:
        if (arg1->m_state == 2) {
            if (func_0023E158(arg1->m_adpcm.m_adpcmHandle) & 4) {
                SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x5DD, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x5DE, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                rxFileClose(arg1->m_adpcm.m_fileHandle);
                rxSndAdpcmClose(arg1->m_adpcm.m_adpcmHandle);
                arg1->m_adpcm.m_adpcmHandle = -1;
                arg1->m_adpcm.m_bytesRead = 0;
                switch (arg1->m_loop) {
                case 0:
                    ret = -1;
                    break;
                case 1:
                    arg1->m_state = 1;
                    break;
                }
                return ret;
            }
            for (i = 0; i < 2; i++) {
                SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x5F9, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x5FA, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                int left = rxFileGetStrLeft(arg1->m_adpcm.m_fileHandle);
                left = SND_MAX(0, SND_MIN(left, rxFileGetStrBufferSize(arg1->m_adpcm.m_fileHandle) - rxFileGetStrPtrOffset(arg1->m_adpcm.m_fileHandle)));
                int size = left;
                size = SND_MAX(0, SND_MIN(size, func_0023E240(arg1->m_adpcm.m_adpcmHandle)));
                if (size > 0) {
                    func_0023EB10(arg1->m_adpcm.m_adpcmHandle, rxFileGetStrPtr(arg1->m_adpcm.m_fileHandle), 0, size);
                    func_00244028(arg1->m_adpcm.m_fileHandle, size);
                    arg1->m_adpcm.m_bytesRead += size;
                    if (arg1->m_adpcm.m_bytesRead >= arg1->m_adpcm.m_fileSize) {
                        rxSndAdpcmWriteTerm(arg1->m_adpcm.m_adpcmHandle);
                    }
                }
            }
        }
        break;
    }
    return 0;
}
