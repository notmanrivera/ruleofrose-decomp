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
void func_002155F4(const char *, int, const char *);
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

int func_001809D8(SndMan *, int, void *, int);
int func_00180A90(SndMan *, int);
int func_001E435C(GamSndMan *, int);
void func_001F8FC0(TskSnd *, unsigned int, GamSndMessage *);

void func_0017F3B8(SndMan *);
void func_0017F514(SndMan *, SndSlot *);
void func_0017F530(SndMan *);
void func_0017F6B8(SndMan *);
void func_0017FAC4(SndMan *, int);
void func_0017FB00(SndMan *, SndSlot *);
void func_0017FBA4(SndMan *, SndSlot *);
void func_0017FC74(SndMan *, SndSlot *);
int func_00180230(SndMan *, SndSlot *);
}

extern unsigned char D_006689BF;
extern unsigned char D_006A8DBF;
extern GamTaskMan D_007A3D80;

static inline GamSndMan *getSnd(GamMan *g) { return (GamSndMan *)g->m_snd; }

extern "C" void func_0017F0D0(SndMan *arg0)
{
    arg0->m_unk00 = 0;
    arg0->m_unk24[0] = 0;
    arg0->m_unk24[1] = 0;
    arg0->m_masterLeft = 0x80;
    arg0->m_masterRight = 0x80;
    func_0017F530(arg0);
    for (int i = 0; i < 0x41; i++) {
        arg0->m_vabHandles[i] = -1;
        arg0->m_unk130[i] = 0;
    }
}

extern "C" void func_0017F13C(SndMan *arg0, int arg1)
{
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void func_0017F164(SndMan *arg0)
{
    arg0->m_unk00 = 1;
    arg0->m_unk1AF8 = 0;
    func_00237D80();
}

extern "C" void func_0017F188(SndMan *arg0)
{
    if (arg0->m_unk00 == 1) {
        func_00237DB0();
        rxSysTerm();
        for (int i = 0; i < 0x41; i++) {
            arg0->m_vabHandles[i] = -1;
            arg0->m_unk130[i] = 0;
        }
        func_0017F530(arg0);
    }
}

extern "C" void func_0017F200(SndMan *arg0)
{
    if (arg0->m_unk00 == 1) {
        func_0017F6B8(arg0);
        func_0018120C(&D_007B40C0);
        rxSndProc();
        func_00181494(&D_007B40C0);
        func_0017F3B8(arg0);
    }
}

extern "C" void func_0017F264(SndMan *arg0, int arg1)
{
    switch (arg0->m_unk1AF8) {
    case 0:
        arg0->m_unk1AF8 = 2;
        arg0->m_unk1B00 = arg1;
        arg0->m_unk1AFC = 0;
        arg0->m_unk1B0C = 0;
        arg0->m_unk1B10 = 0;
        break;
    case 1:
    case 2:
        if (arg0->m_unk1B0C > 0 && arg0->m_masterLeft > 0) {
            arg0->m_unk1AFC = (int)((float)arg1 / ((float)arg0->m_masterLeft / (float)arg0->m_unk1B0C));
        } else {
            arg0->m_unk1AFC = 0;
        }
        arg0->m_unk1AF8 = 2;
        arg0->m_unk1B00 = arg1;
        break;
    }
}

extern "C" void func_0017F308(SndMan *arg0, int arg1)
{
    switch (arg0->m_unk1AF8) {
    case 0:
        arg0->m_unk1B00 = arg1;
        arg0->m_unk1AFC = arg1;
        arg0->m_unk1AF8 = 1;
        arg0->m_unk1B0C = arg0->m_masterLeft;
        arg0->m_unk1B10 = arg0->m_masterRight;
        break;
    case 1:
    case 2:
        if (arg0->m_unk1B0C > 0 && arg0->m_masterLeft > 0) {
            arg0->m_unk1AFC = (int)((float)arg1 / ((float)arg0->m_masterLeft / (float)arg0->m_unk1B0C));
        } else {
            arg0->m_unk1AFC = 0;
        }
        arg0->m_unk1AF8 = 1;
        arg0->m_unk1B00 = arg1;
        break;
    }
}

extern "C" void func_0017F3B8(SndMan *arg0)
{
    switch (arg0->m_unk1AF8) {
    case 0:
        break;
    case 1: {
        int t = arg0->m_unk1AFC;
        if (t > 0) {
            arg0->m_unk1AFC = t - 1;
            arg0->m_unk1B0C = (int)(((float)arg0->m_masterLeft / (float)arg0->m_unk1B00) * (float)t);
            arg0->m_unk1B10 = (int)(((float)arg0->m_masterRight / (float)arg0->m_unk1B00) * (float)t);
        } else {
            arg0->m_unk1B0C = 0;
            arg0->m_unk1B10 = 0;
            arg0->m_unk1AF8 = 0;
        }
        rxSndSetMasterVolume(arg0->m_unk1B0C, arg0->m_unk1B10);
        break;
    }
    case 2: {
        int t = arg0->m_unk1AFC;
        int n = arg0->m_unk1B00;
        if (t < n) {
            float fn = (float)n;
            float ft = (float)t;
            arg0->m_unk1AFC = t + 1;
            arg0->m_unk1B0C = (int)(((float)arg0->m_masterLeft / fn) * ft);
            arg0->m_unk1B10 = (int)(((float)arg0->m_masterRight / fn) * ft);
        } else {
            arg0->m_unk1B0C = arg0->m_masterLeft;
            arg0->m_unk1B10 = arg0->m_masterRight;
            arg0->m_unk1AF8 = 0;
        }
        rxSndSetMasterVolume(arg0->m_unk1B0C, arg0->m_unk1B10);
        break;
    }
    }
}

extern "C" void func_0017F514(SndMan *arg0, SndSlot *arg1)
{
    arg1->m_unk00 = -1;
    arg1->m_unk04 = -1;
    arg1->m_unk08 = -1;
    arg1->m_unk0C = -1;
    arg1->m_unk10 = -1;
}

extern "C" void func_0017F530(SndMan *arg0)
{
    SndSlot *p = arg0->m_slots;
    int i;
    for (i = 0x2F; i >= 0; i--) {
        func_0017F514(arg0, p);
        p++;
    }
}

extern "C" SndSlot *func_0017F584(SndMan *arg0, int arg1)
{
    if (arg1 < 0) {
        return 0;
    }
    if (arg1 >= 0x30) {
        return 0;
    }
    for (int i = 0; i < 0x30; i++) {
        if (arg1 == arg0->m_slots[i].m_unk04) {
            return &arg0->m_slots[i];
        }
    }
    return 0;
}

extern "C" void func_0017F5E8(SndMan *arg0, int arg1)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        SndSlot *p = func_0017F584(arg0, i);
        if (p != 0) {
            switch (arg1 & p->m_unk00) {
            case 1:
                p->m_unk10 = 7;
                break;
            case 8: {
                int v = p->m_unk14;
                p->m_unk10 = 7;
                if (v >= 0) {
                    rxSndSeStop(v, 1);
                }
                p->m_unk14 = -1;
                func_0017FAC4(arg0, p->m_unk04);
                func_0017FBA4(arg0, p);
                break;
            }
            }
        }
    }
}

extern "C" void func_0017F6B8(SndMan *arg0)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        SndSlot *p = func_0017F584(arg0, i);
        if (p != 0) {
            switch (p->m_unk00) {
            case 2:
                break;
            case 4:
                break;
            case 1:
                if (func_00180230(arg0, p) < 0) {
                    func_0017FAC4(arg0, p->m_unk04);
                    func_0017FC74(arg0, p);
                }
                break;
            case 8:
                if (func_00180F44(arg0, p) < 0) {
                    func_0017FAC4(arg0, p->m_unk04);
                    func_0017FBA4(arg0, p);
                }
                break;
            }
        }
    }
}

extern "C" int func_0017F7AC(SndMan *arg0, int arg1, int arg2)
{
    SND_PARAM *v;
    if (func_001E4908(getSnd(&D_007812C0), arg1, &v, 1) == 0) {
        return -1;
    }
    return func_001809D8(arg0, v->m_unk20, v, arg2);
}

extern "C" int func_0017F81C(SndMan *arg0, int arg1)
{
    SND_PARAM *v;
    if (func_001E4908(getSnd(&D_007812C0), arg1, &v, 1) == 0) {
        return -1;
    }
    return func_00180A90(arg0, v->m_unk20);
}

extern "C" void func_0017F878(SndMan *arg0, unsigned char *arg1, int arg2)
{
    char buf[3];

    buf[0] = arg1[3];
    buf[1] = arg1[4];
    buf[2] = 0;
    int n = atoi(buf);
    arg0->m_unk1AF4 = n;
    func_001809D8(arg0, n, arg1, arg2);
}

extern "C" int func_0017F8E4(SndMan *arg0)
{
    return func_00180A90(arg0, arg0->m_unk1AF4);
}

extern "C" int func_0017F8FC(SndMan *arg0, int arg1)
{
    SND_PARAM *p;
    int id = sndConvertId(arg1);
    GamSndMan *snd = getSnd(&D_007812C0);
    if (func_001E435C(snd, id) == 0) {
        return -1;
    }
    func_001E4908(snd, id, &p, 1);
    if (func_001E4908(snd, id, &p, 1) == 0) {
        return -1;
    }
    return func_00180BE4(arg0, p->m_unk20, p->m_unk22, p->m_unk24);
}

extern "C" int func_0017F9AC(SndMan *arg0, int arg1)
{
    int i;

    switch (arg1) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (((arg0->m_unk24[0] >> i) & 1) == 0) {
                return i;
            }
        }
        return -1;
    case 1:
        for (i = 2; i < 0x20; i++) {
            if (((arg0->m_unk24[0] >> i) & 1) == 0) {
                return i;
            }
        }
    default:
        for (i = 0; i < 0x10; i++) {
            if (((arg0->m_unk24[1] >> i) & 1) == 0) {
                return i + 0x20;
            }
        }
        return -1;
    }
}

extern "C" int func_0017FA5C(SndMan *arg0, int arg1, int arg2)
{
    switch (arg1) {
    case 0:
        return ((((arg0->m_unk24[0] >> arg2) & 1) == 0) ? arg2 : -1);
    case 1:
        return -1;
    default:
        return -1;
    }
}

// NON_MATCHING: 10/12 differ (size 0x30, game 0x34), 3 edits
#ifdef NON_MATCHING
extern "C" void func_0017FA90(SndMan *arg0, int arg1)
{
    unsigned int mask = 1 << arg1;
    if (arg1 < 0x20) {
        register unsigned int m PS2_REG("$5") = mask;
        arg0->m_unk24[0] |= m;
    } else {
        arg0->m_unk24[1] |= mask;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/snd/sndman", func_0017FA90);
#endif

// NON_MATCHING: 11/14 differ (size 0x38, game 0x3C), 4 edits
#ifdef NON_MATCHING
extern "C" void func_0017FAC4(SndMan *arg0, int arg1)
{
    register SndMan *s PS2_REG("$6") = arg0;
    unsigned int bit = 1 << arg1;
    register int cond PS2_REG("$4") = (arg1 < 0x20);
    unsigned int mask = ~bit;
    if (cond) {
        register unsigned int m PS2_REG("$5") = mask;
        s->m_unk24[0] &= m;
    } else {
        register unsigned int m2 PS2_REG("$3") = mask;
        s->m_unk24[1] &= m2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/snd/sndman", func_0017FAC4);
#endif

extern "C" void func_0017FB00(SndMan *arg0, SndSlot *arg1)
{
    arg1->m_unk00 = 1;
    arg1->m_unk0C = 0;
    arg1->m_unk10 = 5;
    arg1->m_unk14 = -1;
    arg1->m_adpcm.m_fileHandle = -1;
    arg1->m_adpcm.m_unk1C = -1;
    arg1->m_adpcm.m_unk20 = 0;
    arg1->m_adpcm.m_adpcmHandle = -1;
    arg1->m_adpcm.m_unk28 = 1;
    arg1->m_adpcm.m_leftVolume = 0x80;
    arg1->m_adpcm.m_rightVolume = 0x80;
    arg1->m_adpcm.m_reverb = 0;
    arg1->m_adpcm.m_fileSize = 0;
    arg1->m_adpcm.m_pitch = 1.0f;
    arg1->m_adpcm.m_buf = 0;
    arg1->m_adpcm.m_name[0] = 0;
}

extern "C" SndSlot *func_0017FB5C(SndMan *arg0)
{
    int i;
    for (i = 0; i < 0x30; i++) {
        if (arg0->m_slots[i].m_unk04 == -1) {
            return &arg0->m_slots[i];
        }
    }
    return 0;
}

extern "C" void func_0017FBA4(SndMan *arg0, SndSlot *arg1)
{
    if (arg1 != 0) {
        func_0017F514(arg0, arg1);
    }
}

extern "C" SndSlot *func_0017FBC4(SndMan *arg0, int arg1)
{
    SndSlot *slot = func_0017FB5C(arg0);
    if (slot != 0) {
        func_0017FB00(arg0, slot);
        if (arg1 == 0) {
            slot->m_adpcm.m_buf = (void *)((unsigned int)&D_006689BF & ~0x3FU);
        } else {
            slot->m_adpcm.m_buf = (void *)((unsigned int)&D_006A8DBF & ~0x3FU);
        }
        if (slot->m_adpcm.m_buf == 0) {
            func_0017FBA4(arg0, slot);
            return 0;
        }
        memset(slot->m_adpcm.m_buf, 0, 0x40000);
        return slot;
    }
    return slot;
}

extern "C" void func_0017FC74(SndMan *arg0, SndSlot *arg1)
{
    func_0017FBA4(arg0, arg1);
}

extern "C" int func_0017FC90(SndMan *arg0)
{
    int count = 0;
    for (int i = 0; i < 0x30; i++) {
        if ((arg0->m_unk24[i >> 5] >> (i & 0x1F)) & 1) {
            SndSlot *p = func_0017F584(arg0, i);
            if (p != 0 && p->m_unk00 == 1) {
                count++;
            }
        }
    }
    return count;
}

extern "C" int func_0017FD1C(SndMan *arg0, const char *arg1)
{
    return func_0017FD58(arg0, arg1, 1, -1, 0);
}

extern "C" int func_0017FD3C(SndMan *arg0, const char *arg1, int arg2)
{
    return func_0017FD58(arg0, arg1, arg2, -1, 0);
}

extern "C" int func_0017FD58(SndMan *arg0, const char *arg1, int arg2, int arg3, int arg4)
{
    GamSndMessage msg;
    int slotId = -1;
    int reuse = 0;
    SndSlot *slot;

    if (arg3 == -1) {
        slotId = func_0017F9AC(arg0, 0);
        if (slotId < 0) {
            slotId = 1;
            reuse = 1;
        }
    } else {
        slotId = func_0017FA5C(arg0, 0, arg3);
        if (slotId < 0) {
            slotId = arg3;
            reuse = 1;
        }
    }

    if (reuse == 1) {
        slot = func_0017F584(arg0, slotId);
        if (slot == 0) {
            return -1;
        }
        if (strcmp(slot->m_adpcm.m_name, arg1) == 0) {
            rxFileClose(slot->m_adpcm.m_fileHandle);
            rxSndAdpcmClose(slot->m_adpcm.m_adpcmHandle);
            slot->m_adpcm.m_adpcmHandle = -1;
            slot->m_adpcm.m_unk20 = 0;
        } else if (slot->m_adpcm.m_adpcmHandle != -1) {
            func_001801C8(arg0, slotId);
            msg.m_unk1C = (int)arg1;
            msg.m_unk2C = arg2;
            msg.m_unk28 = arg4;
            msg.m_unk0C = slotId;
            msg.m_unk30 = slotId;
            if (func_001E7D7C(&D_007A3D80, arg0->m_unk1B14) == 0) {
                TskSnd *task = (TskSnd *)operator new(0xC0);
                func_001F8FC0(task, 7, &msg);
                func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, &arg0->m_unk1B14, 0x11);
            }
            return slotId;
        }
    } else {
        slot = func_0017FBC4(arg0, slotId);
        if (slot == 0) {
            return -1;
        }
    }

    if (arg2 == 0) {
        slot->m_adpcm.m_unk28 = 0;
    } else if (arg2 == 1) {
        slot->m_adpcm.m_unk28 = 2;
    }

    if (strlen(arg1) < 0x40) {
        strcpy(slot->m_adpcm.m_name, arg1);
    } else {
        slot->m_adpcm.m_name[0] = 0;
    }

    func_0017FA90(arg0, slotId);
    slot->m_unk04 = slotId;
    slot->m_unk10 = 0;
    return slotId;
}

extern "C" int func_0017FF58(SndMan *arg0, float fparg0, int arg1, int arg2, int arg3, int arg4)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 1) {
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
    int v = p->m_unk10;
    if (v != 0) {
        if (v == 2) {
            p->m_unk10 = 3;
        }
    }
    return 0;
}

extern "C" int func_0018000C(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 1) {
        return -1;
    }
    if (arg2 != -0x400) {
        p->m_adpcm.m_reverb = arg2;
    }
    int state = p->m_unk10;
    if (state != 0) {
        if (state == 2) {
            p->m_unk10 = 3;
        }
    }
    return 0;
}

extern "C" int func_00180078(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 1) {
        return -1;
    }
    switch (arg2) {
    case 0:
        p->m_unk0C = 0;
        break;
    case 1:
        p->m_unk0C = 1;
        break;
    }
    return 0;
}

extern "C" int func_001800D0(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 == 1) {
        return p->m_unk10;
    }
    return -1;
}

// NON_MATCHING: 11/25 differ (size 0x64, game 0x60), 7 edits
#ifdef NON_MATCHING
extern "C" int func_00180108(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 1) {
        return -1;
    }
    switch (p->m_unk10) {
    case 2: {
        register int fh PS2_REG("$2") = p->m_adpcm.m_fileHandle;
        if (fh >= 0) {
            goto ok;
        }
        return -1;
    ok:
        register int st PS2_REG("$2") = 4;
        p->m_unk10 = st;
        return 0;
    }
    default:
        return -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/snd/sndman", func_00180108);
#endif

// NON_MATCHING: 11/23 differ (size 0x5C, game 0x60), 9 edits
#ifdef NON_MATCHING
extern "C" int func_00180168(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 1) {
        return -1;
    }
    switch (p->m_unk10) {
    case 5:
        if (p->m_adpcm.m_fileHandle < 0) {
            return -1;
        }
        p->m_unk10 = 6;
        break;
    default:
        return -1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/snd/sndman", func_00180168);
#endif

// NON_MATCHING: 2/26 differ, 2 edits
#ifdef NON_MATCHING
extern "C" int func_001801C8(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 1) {
        return -1;
    }
    switch (p->m_unk10) {
    case 2:
    case 5: {
        if (p->m_adpcm.m_fileHandle < 0) {
            return -1;
        }
        register int st PS2_REG("$2") = 7;
        p->m_unk10 = st;
        break;
    }
    default:
        return -1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/snd/sndman", func_001801C8);
#endif

// D_002F3148: the end of unk/WrdSrv's .rodata now (config/splits_manual.tsv)

// NON_MATCHING: 196/488 differ, 39 relocs differ (size 0x7A0, game 0x7A8), 30 edits
#ifdef NON_MATCHING
#define SND_ASSERT(cond, line, expr) ((cond) ? (void)0 : func_002155F4("snd/sndman.cpp", (line), (expr)))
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
static inline int clampAdpcmWrite(SndSlot *arg1, int avail)
{
    return SND_MAX(0, SND_MIN(avail, func_0023E240(arg1->m_adpcm.m_adpcmHandle)));
}

extern "C" int func_00180230(SndMan *arg0, SndSlot *arg1)
{
    char path[0x60];
    SndLoopParam loopParam;
    int ret = 0;
    int i;

    if (arg1->m_unk10 < 2) {
        if (arg1->m_unk10 >= 0) {
            goto state_ok;
        }
    }
    if (arg1->m_adpcm.m_adpcmHandle < 0) {
        return -1;
    }
state_ok:

    switch (arg1->m_unk10) {
    case 1:
        arg1->m_unk10 = 0;
    case 0: {
        arg1->m_adpcm.m_unk20 = 0;
        utlStrJoin(path, 0x60, "data/snd/xws/", arg1->m_adpcm.m_name);
        arg1->m_adpcm.m_fileSize = rxFileGetSize(path);
        if (arg1->m_adpcm.m_fileSize < 0) {
            return -1;
        }
        arg1->m_adpcm.m_fileHandle = rxFileOpenStr(path, arg1->m_adpcm.m_buf, 0x40000, 0x20000);
        if (arg1->m_adpcm.m_fileHandle < 0) {
            return -1;
        }
        switch (arg1->m_unk0C) {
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
        arg1->m_adpcm.m_adpcmHandle = rxSndAdpcmOpen(arg1->m_adpcm.m_unk28, 0xBB80, 0, 4, 0, 4);
        if (arg1->m_adpcm.m_adpcmHandle < 0) {
            rxFileClose(arg1->m_adpcm.m_fileHandle);
            return -1;
        }
        rxSndAdpcmSetVolume(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_leftVolume, arg1->m_adpcm.m_rightVolume);
        rxSndAdpcmSetPitch(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_pitch);
        rxSndAdpcmSetReverb(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_reverb);
        arg1->m_unk10 = 2;
        break;
    }
    case 2:
        break;
    case 3:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x547, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        arg1->m_unk10 = 2;
        rxSndAdpcmSetVolume(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_leftVolume, arg1->m_adpcm.m_rightVolume);
        rxSndAdpcmSetPitch(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_pitch);
        rxSndAdpcmSetReverb(arg1->m_adpcm.m_adpcmHandle, arg1->m_adpcm.m_reverb);
        break;
    case 4:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x54E, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        arg1->m_unk10 = 5;
        if (!(func_0023E158(arg1->m_adpcm.m_adpcmHandle) & 8)) {
            rxSndAdpcmPause(arg1->m_adpcm.m_adpcmHandle, 1);
        }
        break;
    case 5:
        break;
    case 6:
        SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x563, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
        arg1->m_unk10 = 2;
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
        arg1->m_unk10 = 1;
        return -1;
    }

    SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x588, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
    SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x589, "(0<=strSndInfo->uniPtr.sndFStream.fd)");

    switch (arg1->m_unk0C) {
    case 1:
        if (arg1->m_unk10 == 2) {
            if (func_0023E158(arg1->m_adpcm.m_adpcmHandle) & 4) {
                return 0;
            }
            for (i = 0; i < 2; i++) {
                SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x5B8, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x5B9, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                int left = rxFileGetStrLeft(arg1->m_adpcm.m_fileHandle);
                int avail = SND_MAX(0, SND_MIN(left, rxFileGetStrBufferSize(arg1->m_adpcm.m_fileHandle) - rxFileGetStrPtrOffset(arg1->m_adpcm.m_fileHandle)));
                int size = clampAdpcmWrite(arg1, avail);
                if (size > 0) {
                    func_0023EB10(arg1->m_adpcm.m_adpcmHandle, rxFileGetStrPtr(arg1->m_adpcm.m_fileHandle), 0, size);
                    func_00244028(arg1->m_adpcm.m_fileHandle, size);
                }
            }
        }
        break;
    case 0:
        if (arg1->m_unk10 == 2) {
            if (func_0023E158(arg1->m_adpcm.m_adpcmHandle) & 4) {
                SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x5DD, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x5DE, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                rxFileClose(arg1->m_adpcm.m_fileHandle);
                rxSndAdpcmClose(arg1->m_adpcm.m_adpcmHandle);
                arg1->m_adpcm.m_adpcmHandle = -1;
                arg1->m_adpcm.m_unk20 = 0;
                switch (arg1->m_unk0C) {
                case 0:
                    ret = -1;
                    break;
                case 1:
                    arg1->m_unk10 = 1;
                    break;
                }
                return ret;
            }
            for (i = 0; i < 2; i++) {
                SND_ASSERT(0 <= arg1->m_adpcm.m_adpcmHandle, 0x5F9, "(0<=strSndInfo->uniPtr.sndFStream.fStream)");
                SND_ASSERT(0 <= arg1->m_adpcm.m_fileHandle, 0x5FA, "(0<=strSndInfo->uniPtr.sndFStream.fd)");
                int left = rxFileGetStrLeft(arg1->m_adpcm.m_fileHandle);
                int avail = SND_MAX(0, SND_MIN(left, rxFileGetStrBufferSize(arg1->m_adpcm.m_fileHandle) - rxFileGetStrPtrOffset(arg1->m_adpcm.m_fileHandle)));
                int size = clampAdpcmWrite(arg1, avail);
                if (size > 0) {
                    func_0023EB10(arg1->m_adpcm.m_adpcmHandle, rxFileGetStrPtr(arg1->m_adpcm.m_fileHandle), 0, size);
                    func_00244028(arg1->m_adpcm.m_fileHandle, size);
                    arg1->m_adpcm.m_unk20 += size;
                    if (arg1->m_adpcm.m_unk20 >= arg1->m_adpcm.m_fileSize) {
                        rxSndAdpcmWriteTerm(arg1->m_adpcm.m_adpcmHandle);
                    }
                }
            }
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/snd/sndman", func_00180230);
#endif
