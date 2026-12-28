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

static inline GamSndMan *getSnd(GamMan *gam) { return (GamSndMan *)gam->m_snd; }

extern "C" void sndCtor(SndMan *self)
{
    self->m_started = 0;
    self->m_slotBits[0] = 0;
    self->m_slotBits[1] = 0;
    self->m_masterLeft = 0x80;
    self->m_masterRight = 0x80;
    sndClearSlots(self);
    for (int i = 0; i < 0x41; i++) {
        self->m_vabHandles[i] = -1;
        self->m_bankBufs[i] = 0;
    }
}

extern "C" void sndDtor(SndMan *self, int flags)
{
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void sndInit(SndMan *self)
{
    self->m_started = 1;
    self->m_fadeState = 0;
    func_00237D80();
}

extern "C" void sndTerm(SndMan *self)
{
    if (self->m_started == 1) {
        func_00237DB0();
        rxSysTerm();
        for (int i = 0; i < 0x41; i++) {
            self->m_vabHandles[i] = -1;
            self->m_bankBufs[i] = 0;
        }
        sndClearSlots(self);
    }
}

extern "C" void sndStep(SndMan *self)
{
    if (self->m_started == 1) {
        sndStepSlots(self);
        movieUpdate(&g_rxMpegPlayer);
        rxSndProc();
        func_00181494(&g_rxMpegPlayer);
        sndUpdateMasterFade(self);
    }
}

extern "C" void sndStartFadeIn(SndMan *self, int fadeLen)
{
    switch (self->m_fadeState) {
    case 0:
        self->m_fadeState = 2;
        self->m_fadeLen = fadeLen;
        self->m_fadeCount = 0;
        self->m_fadeVolLeft = 0;
        self->m_fadeVolRight = 0;
        break;
    case 1:
    case 2:
        if (self->m_fadeVolLeft > 0 && self->m_masterLeft > 0) {
            self->m_fadeCount = (int)((float)fadeLen / ((float)self->m_masterLeft / (float)self->m_fadeVolLeft));
        } else {
            self->m_fadeCount = 0;
        }
        self->m_fadeState = 2;
        self->m_fadeLen = fadeLen;
        break;
    }
}

extern "C" void sndStartFadeOut(SndMan *self, int fadeLen)
{
    switch (self->m_fadeState) {
    case 0:
        self->m_fadeLen = fadeLen;
        self->m_fadeCount = fadeLen;
        self->m_fadeState = 1;
        self->m_fadeVolLeft = self->m_masterLeft;
        self->m_fadeVolRight = self->m_masterRight;
        break;
    case 1:
    case 2:
        if (self->m_fadeVolLeft > 0 && self->m_masterLeft > 0) {
            self->m_fadeCount = (int)((float)fadeLen / ((float)self->m_masterLeft / (float)self->m_fadeVolLeft));
        } else {
            self->m_fadeCount = 0;
        }
        self->m_fadeState = 1;
        self->m_fadeLen = fadeLen;
        break;
    }
}

extern "C" void sndUpdateMasterFade(SndMan *self)
{
    switch (self->m_fadeState) {
    case 0:
        break;
    case 1: {
        int cnt = self->m_fadeCount;
        if (cnt > 0) {
            self->m_fadeCount = cnt - 1;
            self->m_fadeVolLeft = (int)(((float)self->m_masterLeft / (float)self->m_fadeLen) * (float)cnt);
            self->m_fadeVolRight = (int)(((float)self->m_masterRight / (float)self->m_fadeLen) * (float)cnt);
        } else {
            self->m_fadeVolLeft = 0;
            self->m_fadeVolRight = 0;
            self->m_fadeState = 0;
        }
        rxSndSetMasterVolume(self->m_fadeVolLeft, self->m_fadeVolRight);
        break;
    }
    case 2: {
        int cnt = self->m_fadeCount;
        int fadeLen = self->m_fadeLen;
        if (cnt < fadeLen) {
            float fadeLenF = (float)fadeLen;
            float cntF = (float)cnt;
            self->m_fadeCount = cnt + 1;
            self->m_fadeVolLeft = (int)(((float)self->m_masterLeft / fadeLenF) * cntF);
            self->m_fadeVolRight = (int)(((float)self->m_masterRight / fadeLenF) * cntF);
        } else {
            self->m_fadeVolLeft = self->m_masterLeft;
            self->m_fadeVolRight = self->m_masterRight;
            self->m_fadeState = 0;
        }
        rxSndSetMasterVolume(self->m_fadeVolLeft, self->m_fadeVolRight);
        break;
    }
    }
}

extern "C" void sndClearSlot(SndMan *self, SndSlot *slot)
{
    slot->m_kind = -1;
    slot->m_id = -1;
    slot->m_unk08 = -1;
    slot->m_loop = -1;
    slot->m_state = -1;
}

extern "C" void sndClearSlots(SndMan *self)
{
    SndSlot *slot = self->m_slots;
    int i;
    for (i = 0x2F; i >= 0; i--) {
        sndClearSlot(self, slot);
        slot++;
    }
}

extern "C" SndSlot *sndFindSlot(SndMan *self, int slotId)
{
    if (slotId < 0) {
        return 0;
    }
    if (slotId >= 0x30) {
        return 0;
    }
    for (int i = 0; i < 0x30; i++) {
        if (slotId == self->m_slots[i].m_id) {
            return &self->m_slots[i];
        }
    }
    return 0;
}

extern "C" void sndStopKinds(SndMan *self, int kindMask)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        SndSlot *slot = sndFindSlot(self, i);
        if (slot != 0) {
            switch (kindMask & slot->m_kind) {
            case 1:
                slot->m_state = 7;
                break;
            case 8: {
                int voiceHandle = slot->m_voiceHandle;
                slot->m_state = 7;
                if (voiceHandle >= 0) {
                    rxSndSeStop(voiceHandle, 1);
                }
                slot->m_voiceHandle = -1;
                sndFreeNo(self, slot->m_id);
                sndFreeSlot(self, slot);
                break;
            }
            }
        }
    }
}

extern "C" void sndStepSlots(SndMan *self)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        SndSlot *slot = sndFindSlot(self, i);
        if (slot != 0) {
            switch (slot->m_kind) {
            case 2:
                break;
            case 4:
                break;
            case 1:
                if (sndStepStream(self, slot) < 0) {
                    sndFreeNo(self, slot->m_id);
                    sndFreeStreamSlot(self, slot);
                }
                break;
            case 8:
                if (sndSeStep(self, slot) < 0) {
                    sndFreeNo(self, slot->m_id);
                    sndFreeSlot(self, slot);
                }
                break;
            }
        }
    }
}

extern "C" int sndOpenBankOf(SndMan *self, int seId, int asyncFlag)
{
    SND_PARAM *sndParam;
    if (gamSndFindSe(getSnd(&g_gamMan), seId, &sndParam, 1) == 0) {
        return -1;
    }
    return sndOpenBank(self, sndParam->m_bank, sndParam, asyncFlag);
}

extern "C" int sndGetBankStateOf(SndMan *self, int seId)
{
    SND_PARAM *sndParam;
    if (gamSndFindSe(getSnd(&g_gamMan), seId, &sndParam, 1) == 0) {
        return -1;
    }
    return sndOpenBankSync(self, sndParam->m_bank);
}

extern "C" void sndOpenBankNamed(SndMan *self, unsigned char *vabBuf, int asyncFlag)
{
    char buf[3];

    buf[0] = vabBuf[3];
    buf[1] = vabBuf[4];
    buf[2] = 0;
    int bankNo = atoi(buf);
    self->m_openBank = bankNo;
    sndOpenBank(self, bankNo, vabBuf, asyncFlag);
}

extern "C" int sndGetLastBankState(SndMan *self)
{
    return sndOpenBankSync(self, self->m_openBank);
}

extern "C" int sndPlaySe(SndMan *self, int seId)
{
    SND_PARAM *sndParam;
    int convertedId = sndConvertId(seId);
    GamSndMan *snd = getSnd(&g_gamMan);
    if (gamSndIsReady(snd, convertedId) == 0) {
        return -1;
    }
    gamSndFindSe(snd, convertedId, &sndParam, 1);
    if (gamSndFindSe(snd, convertedId, &sndParam, 1) == 0) {
        return -1;
    }
    return sndSePlay(self, sndParam->m_bank, sndParam->m_prog, sndParam->m_tone);
}

extern "C" int sndFindFreeNo(SndMan *self, int allocKind)
{
    int i;

    switch (allocKind) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (((self->m_slotBits[0] >> i) & 1) == 0) {
                return i;
            }
        }
        return -1;
    case 1:
        for (i = 2; i < 0x20; i++) {
            if (((self->m_slotBits[0] >> i) & 1) == 0) {
                return i;
            }
        }
    default:
        for (i = 0; i < 0x10; i++) {
            if (((self->m_slotBits[1] >> i) & 1) == 0) {
                return i + 0x20;
            }
        }
        return -1;
    }
}

extern "C" int sndCheckFreeNo(SndMan *self, int allocKind, int slotId)
{
    switch (allocKind) {
    case 0:
        return ((((self->m_slotBits[0] >> slotId) & 1) == 0) ? slotId : -1);
    case 1:
        return -1;
    default:
        return -1;
    }
}

extern "C" void sndUseNo(SndMan *self, int slotId)
{
    int low = 1 << slotId;
    int high = 1 << (slotId - 0x20);
    if (slotId < 0x20) {
        self->m_slotBits[0] |= low;
    } else {
        self->m_slotBits[1] |= high;
    }
}

extern "C" void sndFreeNo(SndMan *self, int slotId)
{
    int high = 1 << (slotId - 0x20);
    bool isLow = slotId < 0x20;
    do {
    } while (0);
    int low = 1 << slotId;
    if (isLow) {
        self->m_slotBits[0] &= ~low;
    } else {
        self->m_slotBits[1] &= ~high;
    }
}

extern "C" void sndInitStreamSlot(SndMan *self, SndSlot *slot)
{
    slot->m_kind = 1;
    slot->m_loop = 0;
    slot->m_state = 5;
    slot->m_voiceHandle = -1;
    slot->m_adpcm.m_fileHandle = -1;
    slot->m_adpcm.m_unk1C = -1;
    slot->m_adpcm.m_bytesRead = 0;
    slot->m_adpcm.m_adpcmHandle = -1;
    slot->m_adpcm.m_stereoMode = 1;
    slot->m_adpcm.m_leftVolume = 0x80;
    slot->m_adpcm.m_rightVolume = 0x80;
    slot->m_adpcm.m_reverb = 0;
    slot->m_adpcm.m_fileSize = 0;
    slot->m_adpcm.m_pitch = 1.0f;
    slot->m_adpcm.m_buf = 0;
    slot->m_adpcm.m_name[0] = 0;
}

extern "C" SndSlot *sndFindEmptySlot(SndMan *self)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        if (self->m_slots[i].m_id == -1) {
            return &self->m_slots[i];
        }
    }
    return 0;
}

extern "C" void sndFreeSlot(SndMan *self, SndSlot *slot)
{
    if (slot != 0) {
        sndClearSlot(self, slot);
    }
}

extern "C" SndSlot *sndTakeStreamSlot(SndMan *self, int slotId)
{
    SndSlot *slot = sndFindEmptySlot(self);
    if (slot != 0) {
        sndInitStreamSlot(self, slot);
        if (slotId == 0) {
            slot->m_adpcm.m_buf = (void *)(((unsigned int)s_streamBuf[0] + 0x3F) & ~0x3FU);
        } else {
            slot->m_adpcm.m_buf = (void *)(((unsigned int)s_streamBuf[1] + 0x3F) & ~0x3FU);
        }
        if (slot->m_adpcm.m_buf == 0) {
            sndFreeSlot(self, slot);
            return 0;
        }
        memset(slot->m_adpcm.m_buf, 0, 0x40000);
        return slot;
    }
    return slot;
}

extern "C" void sndFreeStreamSlot(SndMan *self, SndSlot *slot)
{
    sndFreeSlot(self, slot);
}

extern "C" int sndCountStreams(SndMan *self)
{
    int count = 0;
    for (int i = 0; i < 0x30; i++) {
        if ((self->m_slotBits[i >> 5] >> (i & 0x1F)) & 1) {
            SndSlot *slot = sndFindSlot(self, i);
            if (slot != 0 && slot->m_kind == 1) {
                count++;
            }
        }
    }
    return count;
}

extern "C" int sndOpenStream(SndMan *self, const char *fileName)
{
    return sndOpenStreamIn(self, fileName, 1, -1, 0);
}

extern "C" int sndOpenStreamKind(SndMan *self, const char *fileName, int streamType)
{
    return sndOpenStreamIn(self, fileName, streamType, -1, 0);
}

extern "C" int sndOpenStreamIn(SndMan *self, const char *fileName, int streamType, int reqSlotId, int fadeMode)
{
    GamSndMessage msg;
    int slotId = -1;
    int reuse = 0;
    SndSlot *slot;

    if (reqSlotId == -1) {
        slotId = sndFindFreeNo(self, 0);
        if (slotId < 0) {
            slotId = 1;
            reuse = 1;
        }
    } else {
        slotId = sndCheckFreeNo(self, 0, reqSlotId);
        if (slotId < 0) {
            slotId = reqSlotId;
            reuse = 1;
        }
    }

    if (reuse == 1) {
        slot = sndFindSlot(self, slotId);
        if (slot == 0) {
            return -1;
        }
        if (strcmp(slot->m_adpcm.m_name, fileName) == 0) {
            rxFileClose(slot->m_adpcm.m_fileHandle);
            rxSndAdpcmClose(slot->m_adpcm.m_adpcmHandle);
            slot->m_adpcm.m_adpcmHandle = -1;
            slot->m_adpcm.m_bytesRead = 0;
        } else if (slot->m_adpcm.m_adpcmHandle != -1) {
            sndStopStream(self, slotId);
            msg.m_name = (int)fileName;
            msg.m_streamType = streamType;
            msg.m_fadeMode = fadeMode;
            msg.m_hnd = slotId;
            msg.m_slotId = slotId;
            if (taskIsAlive(&g_gamTaskMan, self->m_streamTaskId) == 0) {
                TskSnd *task = (TskSnd *)operator new(0xC0);
                tskSndCtor(task, 7, &msg);
                taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, &self->m_streamTaskId, 0x11);
            }
            return slotId;
        }
    } else {
        slot = sndTakeStreamSlot(self, slotId);
        if (slot == 0) {
            return -1;
        }
    }

    if (streamType == 0) {
        slot->m_adpcm.m_stereoMode = 0;
    } else if (streamType == 1) {
        slot->m_adpcm.m_stereoMode = 2;
    }

    if (strlen(fileName) < 0x40) {
        strcpy(slot->m_adpcm.m_name, fileName);
    } else {
        slot->m_adpcm.m_name[0] = 0;
    }

    sndUseNo(self, slotId);
    slot->m_id = slotId;
    slot->m_state = 0;
    return slotId;
}

extern "C" int sndSetStream(SndMan *self, int slotId, int leftVol, int rightVol, float fparg0, int reverb)
{
    SndSlot *slot = sndFindSlot(self, slotId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 1) {
        return -1;
    }
    if (leftVol != -0x400) {
        slot->m_adpcm.m_leftVolume = leftVol;
    }
    if (rightVol != -0x400) {
        slot->m_adpcm.m_rightVolume = rightVol;
    }
    if (fparg0 != -1024.0f) {
        slot->m_adpcm.m_pitch = fparg0;
    }
    if (reverb != -0x400) {
        slot->m_adpcm.m_reverb = reverb;
    }
    int state = slot->m_state;
    if (state != 0) {
        if (state == 2) {
            slot->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSetStreamReverb(SndMan *self, int slotId, int reverb)
{
    SndSlot *slot = sndFindSlot(self, slotId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 1) {
        return -1;
    }
    if (reverb != -0x400) {
        slot->m_adpcm.m_reverb = reverb;
    }
    int state = slot->m_state;
    if (state != 0) {
        if (state == 2) {
            slot->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSetStreamLoop(SndMan *self, int slotId, int loopFlag)
{
    SndSlot *slot = sndFindSlot(self, slotId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 1) {
        return -1;
    }
    switch (loopFlag) {
    case 0:
        slot->m_loop = 0;
        break;
    case 1:
        slot->m_loop = 1;
        break;
    }
    return 0;
}

extern "C" int sndGetStreamState(SndMan *self, int slotId)
{
    SndSlot *slot = sndFindSlot(self, slotId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind == 1) {
        return slot->m_state;
    }
    return -1;
}

extern "C" int sndPauseStream(SndMan *self, int slotId)
{
    SndSlot *slot = sndFindSlot(self, slotId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 1) {
        return -1;
    }
    if (slot->m_state != 2) {
        return -1;
    }
    if (slot->m_adpcm.m_fileHandle >= 0) {
        slot->m_state = 4;
    } else {
        return -1;
    }
    return 0;
}

extern "C" int sndResumeStream(SndMan *self, int slotId)
{
    SndSlot *slot = sndFindSlot(self, slotId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 1) {
        return -1;
    }
    if (slot->m_state != 5) {
        return -1;
    }
    if (slot->m_adpcm.m_fileHandle >= 0) {
        slot->m_state = 6;
    } else {
        return -1;
    }
    return 0;
}

extern "C" int sndStopStream(SndMan *self, int slotId)
{
    SndSlot *slot = sndFindSlot(self, slotId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 1) {
        return -1;
    }
    if (slot->m_state != 2 && slot->m_state != 5) {
        return -1;
    }
    if (slot->m_adpcm.m_fileHandle >= 0) {
        slot->m_state = 7;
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
extern "C" int sndStepStream(SndMan *self, SndSlot *slot)
{
    char path[0x60];
    SndLoopParam loopParam;
    int stepStatus = 0;
    int i;

    if (slot->m_state < 2) {
        if (slot->m_state >= 0) {
            goto state_ok;
        }
    }
    if (slot->m_adpcm.m_adpcmHandle < 0) {
        return -1;
    }
state_ok:

    switch (slot->m_state) {
    case 1:
        slot->m_state = 0;
    case 0: {
        slot->m_adpcm.m_bytesRead = 0;
        utlStrJoin(path, 0x60, "data/snd/xws/", slot->m_adpcm.m_name);
        slot->m_adpcm.m_fileSize = rxFileGetSize(path);
        if (slot->m_adpcm.m_fileSize < 0) {
            return -1;
        }
        slot->m_adpcm.m_fileHandle = rxFileOpenStr(path, slot->m_adpcm.m_buf, 0x40000, 0x20000);
        if (slot->m_adpcm.m_fileHandle < 0) {
            return -1;
        }
        switch (slot->m_loop) {
        case 0:
            break;
        case 1:
            loopParam.size = slot->m_adpcm.m_fileSize;
            loopParam.loop = 1;
            loopParam.pad[0] = 0;
            loopParam.pad[1] = 0;
            loopParam.pad[2] = 0;
            loopParam.unk08 = 0;
            loopParam.unk0C = 0;
            loopParam.unk10 = 0;
            func_00243DA8(slot->m_adpcm.m_fileHandle, &loopParam, 1, 0);
            break;
        }
        rxFilePauseStr(slot->m_adpcm.m_fileHandle, 0);
        slot->m_adpcm.m_adpcmHandle = rxSndAdpcmOpen(slot->m_adpcm.m_stereoMode, 0xBB80, 0, 4, 0, 4);
        if (slot->m_adpcm.m_adpcmHandle < 0) {
            rxFileClose(slot->m_adpcm.m_fileHandle);
            return -1;
        }
        rxSndAdpcmSetVolume(slot->m_adpcm.m_adpcmHandle, slot->m_adpcm.m_leftVolume, slot->m_adpcm.m_rightVolume);
        rxSndAdpcmSetPitch(slot->m_adpcm.m_adpcmHandle, slot->m_adpcm.m_pitch);
        rxSndAdpcmSetReverb(slot->m_adpcm.m_adpcmHandle, slot->m_adpcm.m_reverb);
        slot->m_state = 2;
        break;
    }
    case 2:
        break;
    case 3:
        SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x547, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        slot->m_state = 2;
        rxSndAdpcmSetVolume(slot->m_adpcm.m_adpcmHandle, slot->m_adpcm.m_leftVolume, slot->m_adpcm.m_rightVolume);
        rxSndAdpcmSetPitch(slot->m_adpcm.m_adpcmHandle, slot->m_adpcm.m_pitch);
        rxSndAdpcmSetReverb(slot->m_adpcm.m_adpcmHandle, slot->m_adpcm.m_reverb);
        break;
    case 4:
        SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x54E, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        slot->m_state = 5;
        if (!(func_0023E158(slot->m_adpcm.m_adpcmHandle) & 8)) {
            rxSndAdpcmPause(slot->m_adpcm.m_adpcmHandle, 1);
        }
        break;
    case 5:
        break;
    case 6:
        SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x563, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        slot->m_state = 2;
        if (func_0023E158(slot->m_adpcm.m_adpcmHandle) & 8) {
            rxSndAdpcmPause(slot->m_adpcm.m_adpcmHandle, 0);
        }
        break;
    case 7:
        SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x56D, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        SND_ASSERT(0 <= slot->m_adpcm.m_fileHandle, 0x56E, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
        rxFileClose(slot->m_adpcm.m_fileHandle);
        rxSndAdpcmClose(slot->m_adpcm.m_adpcmHandle);
        slot->m_adpcm.m_adpcmHandle = -1;
        return -1;
    case 8:
    case 9:
        break;
    case 10:
        SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x57D, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        SND_ASSERT(0 <= slot->m_adpcm.m_fileHandle, 0x57E, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
        rxFileClose(slot->m_adpcm.m_fileHandle);
        rxSndAdpcmClose(slot->m_adpcm.m_adpcmHandle);
        slot->m_state = 1;
        return -1;
    }

    SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x588, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
    SND_ASSERT(0 <= slot->m_adpcm.m_fileHandle, 0x589, "(0<=strSndInfo->uniPtr.sndFStream.fd)");

    switch (slot->m_loop) {
    case 1:
        if (slot->m_state == 2) {
            if (func_0023E158(slot->m_adpcm.m_adpcmHandle) & 4) {
                return 0;
            }
            for (i = 0; i < 2; i++) {
                SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x5B8, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= slot->m_adpcm.m_fileHandle, 0x5B9, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                int left = rxFileGetStrLeft(slot->m_adpcm.m_fileHandle);
                left = SND_MAX(0, SND_MIN(left, rxFileGetStrBufferSize(slot->m_adpcm.m_fileHandle) - rxFileGetStrPtrOffset(slot->m_adpcm.m_fileHandle)));
                int size = left;
                size = SND_MAX(0, SND_MIN(size, func_0023E240(slot->m_adpcm.m_adpcmHandle)));
                if (size > 0) {
                    func_0023EB10(slot->m_adpcm.m_adpcmHandle, rxFileGetStrPtr(slot->m_adpcm.m_fileHandle), 0, size);
                    func_00244028(slot->m_adpcm.m_fileHandle, size);
                }
            }
        }
        break;
    case 0:
        if (slot->m_state == 2) {
            if (func_0023E158(slot->m_adpcm.m_adpcmHandle) & 4) {
                SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x5DD, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= slot->m_adpcm.m_fileHandle, 0x5DE, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                rxFileClose(slot->m_adpcm.m_fileHandle);
                rxSndAdpcmClose(slot->m_adpcm.m_adpcmHandle);
                slot->m_adpcm.m_adpcmHandle = -1;
                slot->m_adpcm.m_bytesRead = 0;
                switch (slot->m_loop) {
                case 0:
                    stepStatus = -1;
                    break;
                case 1:
                    slot->m_state = 1;
                    break;
                }
                return stepStatus;
            }
            for (i = 0; i < 2; i++) {
                SND_ASSERT(0 <= slot->m_adpcm.m_adpcmHandle, 0x5F9, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= slot->m_adpcm.m_fileHandle, 0x5FA, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                int left = rxFileGetStrLeft(slot->m_adpcm.m_fileHandle);
                left = SND_MAX(0, SND_MIN(left, rxFileGetStrBufferSize(slot->m_adpcm.m_fileHandle) - rxFileGetStrPtrOffset(slot->m_adpcm.m_fileHandle)));
                int size = left;
                size = SND_MAX(0, SND_MIN(size, func_0023E240(slot->m_adpcm.m_adpcmHandle)));
                if (size > 0) {
                    func_0023EB10(slot->m_adpcm.m_adpcmHandle, rxFileGetStrPtr(slot->m_adpcm.m_fileHandle), 0, size);
                    func_00244028(slot->m_adpcm.m_fileHandle, size);
                    slot->m_adpcm.m_bytesRead += size;
                    if (slot->m_adpcm.m_bytesRead >= slot->m_adpcm.m_fileSize) {
                        rxSndAdpcmWriteTerm(slot->m_adpcm.m_adpcmHandle);
                    }
                }
            }
        }
        break;
    }
    return 0;
}
