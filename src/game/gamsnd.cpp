#include "game/gamman.h"
#include "sdk/vu0copy.h"
#include "game/gamtrg.h"
#include "mag/magscene.h"
#include "sdk/math.h"
#include "game/gamsnd.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "snd/sndman.h"
#include "snd/rxmpeg.h"
#include "ror.h"
#include "include_asm.h"
#include "task/cmnitask.h"
#include "utl/filereader.h"
#include "unk/WrdSrv.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif


void *operator new(unsigned int);
void operator delete(void *);
extern GamTaskMan D_007A3D80;
extern unsigned int D_007A320C;
extern BedMemory D_006E9800;
extern MagScene D_006FBD80;
extern const char D_002FD770[];
extern int _vt$9GamSndMan;
extern "C" {
int atoi(const char *);
int abs(int);
int snprintf(char *, unsigned int, const char *, ...);
int gamGetMapNo(GamMan *);
void mapConvertPos(GamMapObj *, unsigned int, float *, int);
int sndGetStreamState(SndMan *, int);
int sndPauseStream(SndMan *, int);
int sndResumeStream(SndMan *, int);
int sndOpenBank(SndMan *, int, void *, int);
int sndSeGetState(SndMan *, int);
void tskSndCtor(TskSnd *, unsigned int, GamSndMessage *);
void func_0023A080(int);
void rxSndReverbSetDepth(int, int);
}

// The generic byte-copy inline preserves the unaligned default-record copy.
static inline GamSndChannel *channelAt(GamSndChannels *channels, int byteOffset)
{
    return (GamSndChannel *)((char *)channels->m_begin + byteOffset);
}
static inline void copySoundParam(void *dst, const void *src) { memcpy(dst, src, sizeof(SND_PARAM)); }
static inline DogEntityEx *soundCamera(MagScene *scene) { return &scene->m_camera; }
static inline GamMapObj *soundMap(GamMan *game) { return (GamMapObj *)game->m_mapObj; }
static inline bool soundDisabled(const unsigned int *flags, unsigned int mask) { return (*flags & mask) != 0; }
extern "C" int trgIsInList2(GamTrgMan *arg0, int arg1)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    it = GamList<GamTrgElem>::iterator(arg0->m_list2.m_used.m_head.m_next);
    last = arg0->m_list2.end();
    while (it != last) {
        if ((*it).m_id == arg1)
            return 1;
        ++it;
    }
    return 0;
}

extern "C" int trgFlagOp(GamTrgMan *arg0, int arg1, int arg2, unsigned int arg3)
{
    GamPool<GamTrgElem, 0x100> *base = &arg0->m_list1;
    int count = base->m_used.m_num;
    if (count == 0)
        return 0;
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    it = GamList<GamTrgElem>::iterator(base->m_used.m_head.m_next);
    last = base->end();
    do {
        if ((*it).m_id == arg2 || arg2 == 0) {
            switch (arg1) {
            case 1:
                (*it).m_flg = arg3;
                break;
            case 2:
                (*it).m_flg |= arg3;
                break;
            case 3:
                (*it).m_flg &= ~arg3;
                break;
            case 4:
                return ((*it).m_flg & arg3) != 0;
            case 5:
                if ((*it).m_flg & 0x20000000) {
                    gamControlOff(&D_007812C0, 0x8000);
                    (*it).m_flg &= ~0x20000000;
                    return 1;
                }
                return 0;
            }
            if (arg2 != 0)
                return 1;
        }
        ++it;
    } while (--count != 0);
    return arg2 == 0;
}

extern "C" int trgListHas(GamList<GamTrgElem> *arg0, int arg1)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    if (arg0->m_used.m_num == 0)
        return 0;
    it = GamList<GamTrgElem>::iterator(arg0->m_used.m_head.m_next);
    last = arg0->end();
    while (it != last) {
        if ((*it).m_id == arg1)
            return 1;
        ++it;
    }
    return 0;
}

extern "C" void __9GamSndMan(GamSndMan *arg0)
{
    GamSndChannels *r;

    arg0->m_vtable = &_vt$9GamSndMan;
    arg0->m_queue.initPool(arg0->m_queue.m_nodes, 0x20);
    r = &arg0->m_channels;
    r->m_end = arg0->m_channels.m_buf;
    r->m_max = 0x30;
    r->m_begin = arg0->m_channels.m_buf;
}

extern "C" void GamSndMan__vfunc_01(GamSndMan *arg0, int arg1)
{
    GamSndChannels *r;
    GamSndChannel *p;
    GamSndChannel *e;

    arg0->m_vtable = &_vt$9GamSndMan;
    r = &arg0->m_channels;
    e = (GamSndChannel *)r->m_end;
    p = (GamSndChannel *)r->m_begin;
    while (p != e) {
        p->~GamSndChannel();
        p++;
    }
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void gamSndInit(GamSndMan *arg0)
{
    gamSndResetVolumes(arg0);
    gamSndClear(arg0);
    arg0->m_seTable = (SND_PARAM *)D_006E9800.alloc( 0xE000, D_002FD770, 0x51, 0, 1);
    arg0->m_streamTable = (SND_PARAM *)D_006E9800.alloc( 0xC4E0, D_002FD770, 0x52, 0, 1);
    arg0->m_default.m_vol = 0x80;
    arg0->m_default.m_pan = 0x80;
    arg0->m_default.m_nearDist = 0x6A4;
    arg0->m_default.m_farDist = 0x64;
    arg0->m_default.m_nearVol = 0x80;
    arg0->m_default.m_farVol = 0;
    arg0->m_bgmSlots[4].m_bgmStrId = -1;
    arg0->m_mstFade = -1;
    arg0->m_seFadeTask = -1;
    arg0->m_adpcmFadeTask = -1;
    arg0->m_currentBgm = -1;
    arg0->m_bgmSlots[0].m_bgmStrId = -1;
    arg0->m_bgmSlots[4].m_bgmSeId = 0;
    arg0->m_bgmSlots[0].m_bgmSeId = 0;
    arg0->m_placedVolScale = 0.5F;
    memset(arg0->m_bankIds, -1, 0x104);
}

extern "C" void gamSndStep3D(GamSndMan *arg0, EffVec3 *v)
{
    EffVec3 tmp;
    DogEntityEx *src;

    if (arg0->m_queue.m_used.m_num != 0) {
        if (arg0->m_mode == 1) {
            src = soundCamera(&D_006FBD80);
            tmp.x = src->m_pos.m_x;
            tmp.y = src->m_pos.m_y;
            tmp.z = src->m_pos.m_z;
            gamSndUpdatePlaced(arg0, &tmp);
        } else {
            gamSndUpdatePlaced(arg0, v);
        }
    }
}

extern "C" void gamSndResetVolumes(GamSndMan *arg0)
{
    arg0->m_reverbType = 4;
    arg0->m_reverbLeft = 0x80;
    arg0->m_reverbRight = 0x80;
    arg0->m_mode = 0;
    gamSndCommand(arg0, 0xD, 0x80, 0x80, 0, -1);
    arg0->m_adpcmLeft = 0x80;
    arg0->m_adpcmRight = 0x80;
    arg0->m_seLeft = 0x80;
    arg0->m_seRight = 0x80;
    gamSndCommand(arg0, 0xE, 0x80, 0x80, 0, -1);
    gamSndCommand(arg0, 0xF, 0x80, 0x80, 0, -1);
}

extern "C" int sndFadeGetTarget(TskSnd *, int *, int *);
extern "C" void gamSndKeepPlaying(GamSndMan *self, int mode)
{
    SND_PARAM *param;
    if (self->m_currentBgm < 0) {
        self->m_ambientNum = 0;
        ++self->m_currentBgm;
        self->m_bgmSlots[self->m_currentBgm].m_bgmSeId = 0;
        self->m_bgmSlots[self->m_currentBgm].m_bgmStrId = -1;
        self->m_bgmSlots[self->m_currentBgm].m_placedStrId = -1;
        self->m_stream[self->m_currentBgm].m_seId = 0;
        int offset = 0;
        int remaining = 47;
        do {
            GamSndChannels *entries = &self->m_channels;
            GamSndChannel *channel = channelAt(entries, offset);
            unsigned int flags = channel->flags;
            if (!(flags & 0x80)) {
                if (flags & 1) {
                    if (mode != 1) {
                        unsigned int id = channel->m_strId;
                        if (id != -1U && (flags & 0x100)) {
                            int status = gamSndIsStreamOn(self, id, channel->m_hnd);
                            if (status != 5 && status != -1) {
                                self->m_bgmSlots[self->m_currentBgm].m_bgmStrId = channelAt(entries, offset)->m_strId;
                                if (taskIsAlive(&D_007A3D80, self->m_adpcmFadeTask)) {
                                    TskSnd *task = (TskSnd *)taskFind(&D_007A3D80, self->m_adpcmFadeTask);
                                    sndFadeGetTarget(task, &self->m_bgmSlots[self->m_currentBgm].m_bgmStrLeft, &self->m_bgmSlots[self->m_currentBgm].m_bgmStrRight);
                                } else {
                                    self->m_bgmSlots[self->m_currentBgm].m_bgmStrLeft = channelAt(entries, offset)->m_left;
                                    self->m_bgmSlots[self->m_currentBgm].m_bgmStrRight = channelAt(entries, offset)->m_right;
                                }
                            }
                            int index = self->m_currentBgm;
                            if (self->m_bgmSlots[index].m_bgmStrLeft == 0 && self->m_bgmSlots[index].m_bgmStrRight == 0 && index > 0) {
                                self->m_bgmSlots[index].m_bgmStrId = self->m_bgmSlots[index-1].m_bgmStrId;
                                self->m_bgmSlots[self->m_currentBgm].m_bgmStrLeft = self->m_bgmSlots[self->m_currentBgm-1].m_bgmStrLeft;
                                self->m_bgmSlots[self->m_currentBgm].m_bgmStrRight = self->m_bgmSlots[self->m_currentBgm-1].m_bgmStrRight;
                            }
                        }
                    }
                } else if (mode != 2) {
                    unsigned int id = channel->m_seId;
                    if (id != 0 && id != 0x0B030352 && gamSndIsSeOn(self, id, channel->m_hnd)) {
                        GamSndChannel *active = channelAt(entries, offset);
                        id = active->m_seId;
                        if ((id >> 24) == 0xB) {
                            int index = self->m_currentBgm;
                            if (self->m_bgmSlots[index].m_bgmSeId == 0) {
                                self->m_bgmSlots[index].m_bgmSeId = id;
                                if (taskIsAlive(&D_007A3D80, self->m_seFadeTask)) {
                                    TskSnd *task = (TskSnd *)taskFind(&D_007A3D80, self->m_seFadeTask);
                                    sndFadeGetTarget(task, &self->m_bgmSlots[self->m_currentBgm].m_bgmSeLeft, &self->m_bgmSlots[self->m_currentBgm].m_bgmSeRight);
                                } else {
                                    self->m_bgmSlots[self->m_currentBgm].m_bgmSeLeft = channelAt(entries, offset)->m_left;
                                    self->m_bgmSlots[self->m_currentBgm].m_bgmSeRight = channelAt(entries, offset)->m_right;
                                }
                            } else {
                                self->m_stream[index].m_seId = id;
                                self->m_stream[self->m_currentBgm].m_left = channelAt(entries, offset)->m_left;
                                self->m_stream[self->m_currentBgm].m_right = channelAt(entries, offset)->m_right;
                            }
                        } else {
                            param = 0;
                            gamSndFindSe(self, active->m_seId, &param, 1);
                            GamSndChannel *entry = channelAt(entries, offset);
                            if ((entry->flags & 0x10) || (param && param->m_isAmbient)) {
                                self->m_ambient[self->m_ambientNum].m_seId = entry->m_seId;
                                self->m_ambient[self->m_ambientNum].m_left = channelAt(entries, offset)->m_left;
                                self->m_ambient[self->m_ambientNum].m_right = channelAt(entries, offset)->m_right;
                                ++self->m_ambientNum;
                            }
                        }
                    }
                }
            }
            --remaining;
            offset += sizeof(GamSndChannel);
        } while (remaining >= 0);
    }
}

extern "C" void gamSndSetKept(GamSndMan *arg0, const GamSndBgm *arg1)
{
    arg0->m_currentBgm = 0;
    arg0->m_bgmSlots[0] = *arg1;
}

// Existing address-preparation debt: retain until the original inline is identified.
static inline int *relative1620(char *base, int offset) { return (int *)(base + offset); }
extern "C" void gamSndForgetKept(GamSndMan *arg0, int arg1, int arg2, int arg3) {
    if (arg0->m_currentBgm < 0) {
        return;
    }
    arg0->m_currentBgm = 0;

    if (arg1 != 1) {
        int *p = &arg0->m_bgmSlots[0].m_bgmStrId;
        if (arg3 != -1) {
            if (arg3 != *p) {
                goto after_if1;
            }
            *p = -1;
        } else {
            *p = arg3;
        }
        arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmStrLeft = 0;
        arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmStrRight = 0;
    }
after_if1:

    if (arg1 != 2) {
        char *base20 = (char *)arg0 + 0x20;
        register int index PS2_REG("$3") = arg0->m_currentBgm;
        char *base14 = (char *)arg0 + 0x14;
        if (arg2 != 0) {
            if (arg2 == *relative1620(base20, index * 0x24 + 0x1580)) {
                *relative1620(base20, arg0->m_currentBgm * 0x24 + 0x1580) = 0;
                arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmSeLeft = 0;
                arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmSeRight = 0;
            }
            if (arg2 == *relative1620(base14, arg0->m_currentBgm * 0xC + 0x1640)) {
                *relative1620(base14, arg0->m_currentBgm * 0xC + 0x1640) = 0;
                goto clear_1658;
            }
        } else {
            *relative1620(base20, index * 0x24 + 0x1580) = 0;
            arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmSeLeft = 0;
            arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmSeRight = 0;
            *relative1620(base14, arg0->m_currentBgm * 0xC + 0x1640) = 0;
        clear_1658:
            arg0->m_stream[arg0->m_currentBgm].m_left = 0;
            arg0->m_stream[arg0->m_currentBgm].m_right = 0;
        }
    }
}

extern "C" void gamSndFadeOutKept(GamSndMan *arg0, int arg1)
{
    GamSndMessage msg;

    gamSndKeepPlaying(arg0, 0);
    int val = arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmStrId;
    if (val != -1 && arg1 != 1) {
        msg.m_frames = 0x1E;
        msg.m_volL = 0;
        msg.m_volR = 0;
        gamSndStreamMessage(arg0, val, 0x1B, &msg);
    }
    if (arg1 != 2) {
        int val2 = arg0->m_bgmSlots[arg0->m_currentBgm].m_bgmSeId;
        if (val2 != 0) {
            msg.m_frames = 0x1E;
            msg.m_volL = 0;
            msg.m_volR = 0;
            gamSndSeMessage(arg0, val2, 0x13, &msg);
        }
        int val3 = arg0->m_stream[arg0->m_currentBgm].m_seId;
        if (val3 != 0) {
            msg.m_frames = 0x1E;
            msg.m_volL = 0;
            msg.m_volR = 0;
            gamSndSeMessage(arg0, val3, 0x14, &msg);
        }
    }
    for (int i = 0; i < arg0->m_ambientNum; i++) {
        msg.m_frames = 0x1E;
        msg.m_volL = 0;
        msg.m_volR = 0;
        gamSndSeMessage(arg0, arg0->m_ambient[i].m_seId, 0x15, &msg);
    }
    gamSndFadeOutPlaced(arg0);
    arg0->m_stateFlg |= 1;
}

extern const int D_002FD780[2];
extern "C" void gamSndPlayKept(GamSndMan *self, int restart, int mode, int reset)
{
    GamSndMessage fade;
    int volume[2] ALIGNED(16);
    int query[2] ALIGNED(16);
    self->m_stateFlg &= ~1;
    if (self->m_currentBgm >= 0) {
        if (reset) self->m_currentBgm = 0;
        memcpy(volume, D_002FD780, sizeof(D_002FD780));
        if (mode != 1) {
            int id = self->m_bgmSlots[self->m_currentBgm].m_bgmStrId;
            if (id != -1) {
                if (restart || !gamSndStreamMessage(self, id, 0x16, 0)) {
                    gamSndPlayStreamAt(self, self->m_bgmSlots[self->m_currentBgm].m_bgmStrId, 0, 0, 0, 0x100);
                    gamSndStreamMessage(self, self->m_bgmSlots[self->m_currentBgm].m_bgmStrId, 4, (GamSndMessage *)1);
                } else gamSndStreamMessage(self, self->m_bgmSlots[self->m_currentBgm].m_bgmStrId, 0x18, 0);
                gamSndStreamMessage(self, self->m_bgmSlots[self->m_currentBgm].m_bgmStrId, 2, (GamSndMessage *)volume);
                fade.m_volL = self->m_bgmSlots[self->m_currentBgm].m_bgmStrLeft;
                fade.m_volR = self->m_bgmSlots[self->m_currentBgm].m_bgmStrRight;
                fade.m_frames = 30;
                gamSndStreamMessage(self, self->m_bgmSlots[self->m_currentBgm].m_bgmStrId, 0x13, &fade);
                self->m_bgmSlots[self->m_currentBgm].m_bgmStrId = -1;
            }
            if (self->m_bgmSlots[self->m_currentBgm].m_placedStrId != -1) {
                gamSndStreamMessage(self, self->m_bgmSlots[self->m_currentBgm].m_placedStrId, 0x18, 0);
                gamSndStreamMessage(self, self->m_bgmSlots[self->m_currentBgm].m_placedStrId, 2, (GamSndMessage *)volume);
                fade.m_volL = self->m_bgmSlots[self->m_currentBgm].m_placedStrLeft;
                fade.m_volR = self->m_bgmSlots[self->m_currentBgm].m_placedStrRight;
                fade.m_frames = 30;
                gamSndStreamMessage(self, self->m_bgmSlots[self->m_currentBgm].m_placedStrId, 0x14, &fade);
                self->m_bgmSlots[self->m_currentBgm].m_placedStrId = -1;
            }
        }
        if (mode != 2) {
            int id = self->m_bgmSlots[self->m_currentBgm].m_bgmSeId;
            if (id) {
                if (!gamSndSeMessage(self, id, 0x16, 0)) gamSndPlaySeAt(self, self->m_bgmSlots[self->m_currentBgm].m_bgmSeId, 0, 0, 0);
                if (self->m_bgmSlots[self->m_currentBgm].m_bgmSeId == 0x0B030352) gamSndSeMessage(self, 0x0B030352, 4, 0);
                query[0] = self->m_bgmSlots[self->m_currentBgm].m_bgmSeLeft;
                query[1] = self->m_bgmSlots[self->m_currentBgm].m_bgmSeRight;
                if (!gamSndSeMessage(self, self->m_bgmSlots[self->m_currentBgm].m_bgmSeId, 0x21, (GamSndMessage *)query)) {
                    gamSndSeMessage(self, self->m_bgmSlots[self->m_currentBgm].m_bgmSeId, 2, (GamSndMessage *)volume);
                    fade.m_volL = self->m_bgmSlots[self->m_currentBgm].m_bgmSeLeft;
                    fade.m_volR = self->m_bgmSlots[self->m_currentBgm].m_bgmSeRight;
                    fade.m_frames = 30;
                    gamSndSeMessage(self, self->m_bgmSlots[self->m_currentBgm].m_bgmSeId, 0x13, &fade);
                }
                self->m_bgmSlots[self->m_currentBgm].m_bgmSeId = 0;
            }
            id = self->m_stream[self->m_currentBgm].m_seId;
            if (id) {
                if (!gamSndSeMessage(self, id, 0x16, 0)) gamSndPlaySeAt(self, self->m_stream[self->m_currentBgm].m_seId, 0, 0, 0);
                if (self->m_stream[self->m_currentBgm].m_seId == 0x0B030352) gamSndSeMessage(self, 0x0B030352, 4, 0);
                query[0] = self->m_stream[self->m_currentBgm].m_left;
                query[1] = self->m_stream[self->m_currentBgm].m_right;
                if (!gamSndSeMessage(self, self->m_stream[self->m_currentBgm].m_seId, 0x21, (GamSndMessage *)query)) {
                    gamSndSeMessage(self, self->m_stream[self->m_currentBgm].m_seId, 2, (GamSndMessage *)volume);
                    fade.m_volL = self->m_stream[self->m_currentBgm].m_left;
                    fade.m_volR = self->m_stream[self->m_currentBgm].m_right;
                    fade.m_frames = 30;
                    gamSndSeMessage(self, self->m_stream[self->m_currentBgm].m_seId, 0x14, &fade);
                }
                self->m_stream[self->m_currentBgm].m_seId = 0;
            }
        }
        if (self->m_ambientNum > 0) {
            for (int i = 0; i < self->m_ambientNum; i++) {
                if (!gamSndSeMessage(self, self->m_ambient[i].m_seId, 0x16, 0)) gamSndPlaySeAt(self, self->m_ambient[self->m_currentBgm].m_seId, 0, 0, 0);
                gamSndSeMessage(self, self->m_ambient[i].m_seId, 4, (GamSndMessage *)1);
                gamSndSeMessage(self, self->m_ambient[i].m_seId, 2, (GamSndMessage *)volume);
                fade.m_volL = self->m_ambient[i].m_left;
                fade.m_volR = self->m_ambient[i].m_right;
                fade.m_frames = 30;
                gamSndSeMessage(self, self->m_ambient[i].m_seId, 0x15, &fade);
            }
            self->m_ambientNum = 0;
        }
        --self->m_currentBgm;
    }
}

extern "C" void gamSndClear(GamSndMan *self)
{
    int i;
    self->m_currentBgm = -1;
    self->m_ambientNum = 0;
    for (i = 0; i < 4; i++) {
        self->m_bgmSlots[i].m_bgmStrId = -1;
        self->m_bgmSlots[i].m_bgmSeId = 0;
    }
    for (i = 0; i < 48; i++) {
        GamSndChannels *entries = &self->m_channels;
        channelAt(entries, i * sizeof(GamSndChannel))->flags = 0;
        channelAt(entries, i * sizeof(GamSndChannel))->m_seId = 0;
        channelAt(entries, i * sizeof(GamSndChannel))->m_hnd = -1;
        channelAt(entries, i * sizeof(GamSndChannel))->m_left = 0;
        channelAt(entries, i * sizeof(GamSndChannel))->m_right = 0;
    }
    if (taskIsAlive(&D_007A3D80, self->m_mstFade)) taskKill(&D_007A3D80, self->m_mstFade);
    if (taskIsAlive(&D_007A3D80, self->m_seFadeTask)) taskKill(&D_007A3D80, self->m_seFadeTask);
    if (taskIsAlive(&D_007A3D80, self->m_adpcmFadeTask)) taskKill(&D_007A3D80, self->m_adpcmFadeTask);
    self->m_mstFade = -1;
    self->m_seFadeTask = -1;
    self->m_adpcmFadeTask = -1;
    self->m_channels.clear(self->m_channels.m_buf);
    self->m_queue.clearUsed();
}

extern "C" void gamSndLeaveMap(GamSndMan *self)
{
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator end;
    it = self->m_queue.begin();
    end = self->m_queue.end();
    while (it != end) {
        if ((*it).flags & 2) {
            if ((*it).flags & 1) gamSndStreamMessage(self, (*it).id, 1, 0);
            it = self->m_queue.erase(it);
        } else if ((*it).flags & 4) {
            gamSndStopSe(self, (*it).id, (*it).handle);
            (*it).handle = -1;
            it = self->m_queue.erase(it);
        } else ++it;
    }
}

extern "C" void gamSnd3DSetRelative(GamSndMan *, GamSnd3D *item, const TskVec4 *point, const EffVec3 *origin, float distance)
{
    item->distance = distance;
    register const TskVec4 *source PS2_REG("$2") = point;
    if (origin != 0) {
        item->m_relativePosition.f[0] = source->f[0] - origin->x;
        item->m_relativePosition.f[1] = source->f[1] - origin->y;
        item->m_relativePosition.f[2] = source->f[2] - origin->z;
        return;
    }
    // Keep the full-vector copy in a2 while source remains in v0.
    register u_long128 copy PS2_REG("$6") = *(const u_long128 *)source;
    *(u_long128 *)&item->m_relativePosition = copy;
}

extern "C" void gamSndAddSeAt(GamSndMan *self, unsigned int id, EffVec3 *position, int scene, int flags)
{
    if (scene == -1) scene = gamGetMapNo(&D_007812C0);
    WrdRoom *entry = wrdGetRoom(&D_00298EE0, scene);
    if (entry) {
        GamSnd3D item;
        item.scene = scene;
        item.distance = 3000.0f;
        item.handle = -1;
        item.flags = flags;
        item.id = id;
        item.zero = 0;
        item.a = 0;
        item.b = 0;
        item.position.x = position->x + entry->m_origin[0];
        item.position.y = position->y + entry->m_origin[1];
        item.position.z = position->z + entry->m_origin[2];
        float horizontal = sqrtf(item.position.x * item.position.x + item.position.z * item.position.z);
        float distance = sqrtf(item.position.y * item.position.y + horizontal * horizontal);
        gamSndFindSe(self, id, &item.data, 1);
        if (item.data) {
            if (flags & 0x20) {
                if (gamSndSeMessage(self, item.id, 0x16, 0) != 0) return;
                item.flags |= 0x200;
                item.handle = gamSndPlaySeAt(self, item.id, 0, (EffVec4 *)position, 0x80);
            }
            GamList<GamSnd3D> *queue = &self->m_queue;
            GamList<GamSnd3D>::iterator it;
            GamList<GamSnd3D>::iterator last;
            it = queue->begin();
            last = queue->end();
            while (it != last) {
                if (distance <= (*it).distance) {
                    queue->insert(it, item);
                    return;
                }
                ++it;
            }
            queue->push_back(item);
        }
    }
}

extern "C" void gamSndAddSeOn(GamSndMan *self, unsigned int id, int key, int flags)
{
    GamSnd3D item;
    item.distance = 3000.0f;
    item.flags = flags | 4;
    item.id = id;
    item.zero = key;
    item.scene = gamGetMapNo(&D_007812C0);
    item.handle = -1;
    mapConvertPos((GamMapObj *)D_007812C0.m_mapObj, 2, &item.position.x, 0);
    gamSndFindSe(self, id, &item.data, 1);
    float horizontal = sqrtf(item.position.x * item.position.x + item.position.z * item.position.z);
    float distance = sqrtf(item.position.y * item.position.y + horizontal * horizontal);
    if (flags & 0x20) {
        if (gamSndSeMessage(self, item.id, 0x16, 0) != 0) return;
        item.flags |= 0x200;
        item.handle = gamSndPlaySe(self, item.id, 1, 1, 1.0f, 1, 0, 0x80);
    }
    GamList<GamSnd3D> *queue = &self->m_queue;
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = queue->begin();
    last = queue->end();
    while (it != last) {
        if ((*it).zero == key && (*it).id == id) return;
        ++it;
    }
    {
    GamList<GamSnd3D> *queue = &self->m_queue;
    it = queue->begin();
    last = queue->end();
    while (it != last) {
        if (distance <= (*it).distance) {
            queue->insert(it, item);
            return;
        }
        ++it;
    }
    queue->push_back(item);
    }
}
extern "C" void gamSndRemoveSeAt(GamSndMan *arg0, unsigned int arg1, int arg2) {
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = arg0->m_queue.begin();
    last = arg0->m_queue.end();
    while (it != last) {
        if ((*it).id == arg1 && (arg2 == -1 || (*it).scene == arg2)) {
            gamSndStopSe(arg0, (*it).id, (*it).handle);
            (*it).handle = -1;
            it = arg0->m_queue.erase(it);
        } else {
            ++it;
        }
    }
}
extern "C" void gamSndRemoveSeOn(GamSndMan *arg0, int arg1) {
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = arg0->m_queue.begin();
    last = arg0->m_queue.end();
    while (it != last) {
        if ((*it).zero == arg1) {
            gamSndStopSe(arg0, (*it).id, (*it).handle);
            (*it).handle = -1;
            it = arg0->m_queue.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" void gamSndAddStreamAt(GamSndMan *self, unsigned int id, EffVec3 *position, int scene, int flags)
{
    if (scene == -1) scene = gamGetMapNo(&D_007812C0);
    WrdRoom *entry = wrdGetRoom(&D_00298EE0, scene);
    if (entry) {
        GamSnd3D item;
        item.flags = flags | 1;
        item.distance = 3000.0f;
        item.scene = scene;
        item.handle = -1;
        item.id = id;
        item.zero = 0;
        item.position.x = position->x + entry->m_origin[0];
        item.position.y = position->y + entry->m_origin[1];
        item.position.z = position->z + entry->m_origin[2];
        SND_PARAM *data;
        if (gamSndFindStream(self, id, &data)) item.data = data;
        else item.data = 0;
        float horizontal = sqrtf(item.position.x * item.position.x + item.position.z * item.position.z);
        float distance = sqrtf(item.position.y * item.position.y + horizontal * horizontal);
        GamList<GamSnd3D> *queue = &self->m_queue;
        GamList<GamSnd3D>::iterator it;
        GamList<GamSnd3D>::iterator last;
        it = queue->begin();
        last = queue->end();
        if (flags & 0x20) {
            if (gamSndStreamMessage(self, item.id, 0x16, 0) != 0) return;
            item.flags |= 0x200;
            item.handle = gamSndPlayStreamAt(self, item.id, 1, (EffVec4 *)position, 0, 0x80);
        }
            while (it != last) {
                if (distance <= (*it).distance) {
                    queue->insert(it, item);
                    return;
                }
                ++it;
            }
            queue->push_back(item);
    }
}

extern "C" void gamSndAddStreamOn(GamSndMan *self, unsigned int id, unsigned int key, int flags)
{
    unsigned int kind = (key >> 30) ^ 2;
    GamSnd3D item;
    item.flags = flags | 5;
    item.distance = 3000.0f;
    item.id = id;
    item.zero = key;
    item.handle = -1;
    if (kind == 0) item.scene = gamGetMapNo(&D_007812C0);
    else item.scene = -1;
    register GamMapObj *world PS2_REG("$4") = soundMap(&D_007812C0);
    mapConvertPos(world, 2, &item.position.x, 0);
    item.data = 0;
    float horizontal = sqrtf(item.position.x * item.position.x + item.position.z * item.position.z);
    float distance = sqrtf(item.position.y * item.position.y + horizontal * horizontal);
    GamList<GamSnd3D> *queue = &self->m_queue;
    register GamList<GamSnd3D>::Node *sentinel PS2_REG("$21") = &queue->m_used.m_head;
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = queue->begin();
    last = GamList<GamSnd3D>::iterator(sentinel);
    while (it != last) {
        if ((unsigned int)(*it).zero == key && (*it).id == id) return;
        ++it;
    }
    if (flags & 0x20) {
        if (gamSndStreamMessage(self, item.id, 0x16, 0) != 0) return;
        item.flags |= 0x200;
        item.handle = gamSndPlayStream(self, item.id, 1, 1, 0, 1, 0, 1.0f);
    }
    it = queue->begin();
    last = GamList<GamSnd3D>::iterator(sentinel);
    while (it != last) {
        if (distance <= (*it).distance) {
            queue->insert(it, item);
            return;
        }
        ++it;
    }
    queue->push_back(item);
}
extern "C" void gamSndRemoveStreamAt(GamSndMan *arg0, int arg1, int arg2) {
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = arg0->m_queue.begin();
    last = arg0->m_queue.end();
    while (it != last) {
        if ((*it).id == arg1 && (arg2 == -1 || (*it).scene == arg2)) {
            gamSndStreamMessage(arg0, arg1, 1, 0);
            it = arg0->m_queue.erase(it);
            func_001E4CBC(arg0, arg1);
        } else {
            ++it;
        }
    }
}

extern "C" void gamSndRemoveStreamOn(GamSndMan *self, int key)
{
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator end;
    it = self->m_queue.begin();
    end = self->m_queue.end();
    while (it != end) {
        if ((*it).zero == key) {
            gamSndStreamMessage(self, (*it).id, 1, 0);
            it = self->m_queue.erase(it);
        } else ++it;
    }
}

extern "C" void gamSndClearPlaced(GamSndMan *arg0)
{
    arg0->m_queue.clearUsed();
}
extern "C" void gamSnd3DSetVolume(GamSndMan *self, GamSnd3D *item)
{
    int left, right;
    int oldLeft = 0;
    int oldRight = 0;
    int handle = item->handle;
    register int flags PS2_REG("$9") = item->flags;
    SND_PARAM *data = item->data;
    int mode = self->m_mode;
    float distance = item->distance;
    if (handle != -1) {
        GamSndChannel *entry = &self->m_channels.m_begin[handle];
        oldLeft = entry->m_left;
        oldRight = entry->m_right;
    }
    // Keep the flag test in v0; t1 holds the cached flags.
    register int is3D PS2_REG("$2") = item->flags & 1;
    if (is3D) {
        if (data) {
            gamSndCalcVolumes(mode, item, data, &left, &right, distance);
        } else {
            gamSndCalcVolumes(mode, item, &self->m_default, &left, &right, distance);
        }
        if (!left || abs(left - oldLeft) >= 33) left = (int)((left + oldLeft) * 0.75f);
        if (!right || abs(right - oldRight) >= 33) right = (int)((right + oldRight) * 0.75f);
        if (item->scene != gamGetMapNo(&D_007812C0)) {
            float factor = self->m_placedVolScale;
            left = (int)((float)left * factor);
            right = (int)((float)right * factor);
        }
        item->a = left;
        item->b = right;
        if (!gamSndIsStreamOn(self, item->id, item->handle)) {
            if ((*(long long *)&item->flags & 0x60) == 0x60 || (item->flags & 0x200)) {
                gamSndRemoveStreamAt(self, item->id, -1);
            } else {
                item->handle = gamSndPlayStream(self, item->id, left, right, 0, 1, 0x80, 1.0f);
                item->flags |= 0x40;
            }
        }
        gamSndSetStreamVolume(self, item->id, item->handle, left, right);
        return;
    }
        if (data) {
            gamSndCalcVolumes(mode, item, data, &left, &right, distance);
        } else {
            gamSndCalcVolumes(mode, item, &self->m_default, &left, &right, distance);
        }
        if (!left || abs(left - oldLeft) >= 33) left = (int)((left + oldLeft) * 0.75f);
        if (!right || abs(right - oldRight) >= 33) right = (int)((right + oldRight) * 0.75f);
        if (item->scene != gamGetMapNo(&D_007812C0)) {
            float factor = self->m_placedVolScale;
            left = (int)((float)left * factor);
            right = (int)((float)right * factor);
        }
        left = (unsigned int)left >= 256 ? 0 : left;
        right = (unsigned int)right >= 256 ? 0 : right;
        item->a = left;
        item->b = right;
        if (!gamSndIsSeOn(self, item->id, item->handle)) {
            if ((*(long long *)&item->flags & 0x60) == 0x60 || (item->flags & 0x200)) {
                gamSndRemoveSeAt(self, item->id, -1);
            } else {
                item->handle = gamSndPlaySe(self, item->id, left, right, 1.0f, 1, 0, 0x80);
                item->flags |= 0x40;
            }
        }
        gamSndSetSeVolume(self, item->id, item->handle, left, right);
#ifdef ROR_ENHANCE
        ror_enhance_sound(self, item->id, left, right);
#endif
}

extern "C" void gamSndUpdatePlaced(GamSndMan *self, EffVec3 *position)
{
    GamSnd3D *nearest[4];
    TskVec4 v;
    int i;
    if (self->m_stateFlg&1) return;
    if ((int)D_007812C0.m_sysFlg2>=0) {
        int scene=gamGetMapNo(&D_007812C0);
        WrdRoom *obj=wrdGetRoom(&D_00298EE0,scene);
        if (obj) {
            memset(nearest,0,0x10);
            GamList<GamSnd3D>::iterator it, end;
            it=self->m_queue.begin();
            end=self->m_queue.end();
            while(it!=end) {
                float distance;
                if ((*it).zero) {
                    if (!gamGetPos(&D_007812C0,(*it).zero,(float *)&v) || (((*it).flags&2) && (*it).scene!=scene)) {
                        ++it;
                        continue;
                    }
                    distance=(v.f[0]-position->x)+(v.f[1]-position->y)+(v.f[2]-position->z);
                    gamSnd3DSetRelative(self,&*it,(const TskVec4 *)&v,0,distance);
                } else {
                    float x=((*it).position.x-obj->m_origin[0])-position->x;
                    float ax;
                    if(x<0.0f) ax=-x; else ax=x;
                    v.f[0]=((*it).position.x-obj->m_origin[0])-position->x;
                    v.f[1]=((*it).position.y-obj->m_origin[1])-position->y;
                    v.f[2]=((*it).position.z-obj->m_origin[2])-position->z;
                    distance=ax;
                    gamSnd3DSetRelative(self,&*it,(const TskVec4 *)&(*it).position,(const EffVec3 *)obj->m_origin,ax);
                }
                float dx=(*it).m_relativePosition.f[0]-position->x;
                float dz;
                if ((dx<0.0f ? dx < -15000.0f : dx > 15000.0f)
                    || (dz=(*it).m_relativePosition.f[2]-position->z, dz<0.0f ? dz < -15000.0f : dz > 15000.0f)) {
                    GamSnd3D *p=&*it;
                    int handle=p->handle;
                    if(handle!=-1) {
                        if(p->flags&1) {
                            GamSndMessage msg;
                            msg.m_hnd=handle;
                            GamSndChannel *entry=&self->m_channels.m_begin[handle];
                            msg.m_startL=entry->m_left; msg.m_startR=entry->m_right; msg.m_volL=0; msg.m_volR=0; msg.m_frames=10;
                            if(taskIsAlive(&D_007A3D80,self->m_adpcmFadeTask)) {
                                taskKill(&D_007A3D80,self->m_adpcmFadeTask);
                                self->m_adpcmFadeTask=-1;
                            }
                            TskSnd *task=(TskSnd *)operator new(0xC0);
                            tskSndCtor(task,1,&msg);
                            taskAdd(&D_007A3D80,1,-1,1,0,(CmnITask *)task,0,&self->m_adpcmFadeTask,0x11);
                        } else gamSndStopSe(self,p->id,handle);
                        (*it).handle=-1;
                    }
                } else {
                    int count=((*it).flags&1)?4:3;
                    for(i=0;i<count;i++) {
                        if(!nearest[i]) { nearest[i]=&*it; break; }
                        if(distance<nearest[i]->distance) {
                            for(int j=count-1;i<j;j--) if(nearest[j-1]) nearest[j]=nearest[j-1];
                            nearest[i]=&*it;
                            break;
                        }
                    }
                }
                ++it;
            }
            for(i=0;i<4;i++) if(nearest[i]) gamSnd3DSetVolume(self,nearest[i]);
        }
    }
}

extern "C" void gamSndFadeOutPlaced(GamSndMan *self)
{
    GamList<GamSnd3D>::iterator it, last;
    GamSndMessage msg;
    it = self->m_queue.begin();
    last = self->m_queue.end();
    while (it != last) {
        GamSnd3D *item = &*it;
        unsigned int id = item->id;
        int handle = item->handle;
        if (item->flags & 1) {
            if (gamSndIsStreamOn(self, id, handle)) {
                unsigned int id = (*it).id;
                int offset = handle * sizeof(GamSndChannel);
                GamSndChannels *channels = &self->m_channels;
                GamSndChannel *channel = channelAt(channels, offset);
                msg.m_u00 = id;
                msg.m_hnd = channel->m_hnd;
                msg.m_startL = channel->m_left;
                msg.m_startR = channel->m_right;
                msg.m_frames = 30;
                msg.m_volL = 0;
                msg.m_volR = 0;
                self->m_bgmSlots[self->m_currentBgm].m_placedStrId = (*it).id;
                self->m_bgmSlots[self->m_currentBgm].m_placedStrLeft = channelAt(channels, offset)->m_left;
                self->m_bgmSlots[self->m_currentBgm].m_placedStrRight = channelAt(channels, offset)->m_right;
                gamSndStreamMessage(self, id, 0x15, &msg);
            }
        } else if (gamSndIsSeOn(self, id, handle)) {
            GamSndChannel *channel = &self->m_channels.m_begin[handle];
            msg.m_u00 = (*it).id;
            msg.m_hnd = channel->m_hnd;
            msg.m_startL = channel->m_left;
            msg.m_startR = channel->m_right;
            msg.m_frames = 60;
            msg.m_volL = 0;
            msg.m_volR = 0;
            msg.m_fadeMode = 0;
            TskSnd *task = (TskSnd *)operator new(0xC0);
            tskSndCtor(task, 0, &msg);
            taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, 0, 1);
        }
        ++it;
    }
}

extern "C" void func_001E4354(void) {
}

extern "C" int gamSndIsReady(GamSndMan *arg0, int arg1)
{
    SND_PARAM *p;
    int r;

    r = gamSndFindSe(arg0, arg1, &p, 1);
    if (r != 0) {
        r = gamSndIsBankLoaded(arg0, p->m_bank,
                          p->m_unk32, 1);
    }
    return r;
}

extern "C" int gamSndIsBankLoaded(GamSndMan *self, unsigned int bank, int, unsigned int check)
{
    // The result stays in a0 until the final boolean normalization.
    register int result PS2_REG("$4") = 1;
    if (bank >= 65U) result = 0;
    else if (check != 0) {
        register int value PS2_REG("$2") = self->m_bankIds[bank];
        value = ~value;
        result = value != 0;
    }
    return result != 0;
}

extern "C" void gamSndReadBankName(GamSndMan *arg0, char *arg1, int *arg2, int *arg3)
{
    char buf[4];

    buf[0] = arg1[2];
    buf[1] = arg1[3];
    buf[2] = 0;
    *arg3 = atoi(buf);
    buf[2] = 0;
    buf[0] = arg1[0];
    buf[1] = arg1[1];
    *arg2 = atoi(buf);
}

extern "C" void gamSndOpenBankByName(GamSndMan *arg0, char *arg1, void *arg2, int arg3)
{
    int a;
    int b;

    gamSndReadBankName(arg0, arg1, &a, &b);
    gamSndOpenBank(arg0, a, b, arg2, arg3);
}

extern "C" void gamSndOpenBank(GamSndMan *arg0, int arg1, int arg2, void *arg3, int arg4)
{
    gamSndCommand(arg0, 0x11, 0, 0, 0, -1);
    sndOpenBank(&D_007B2580, arg1, arg3, arg4);
    arg0->m_bankIds[arg1] = arg2;
}

extern const char D_002FD770[] __attribute__((section(".rodata"), aligned(16))) = "game/gamsnd.cpp";

INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", D_002FD780);

extern "C" void gamSndLoadBank(GamSndMan *arg0, char *arg1, int arg2) {
    char path[0x40];
    int bank;
    int val;
    void *buf;
    char *name;

    gamSndCommand(arg0, 0x11, 0, 0, 0, -1);
    FileReader reader;
    buf = D_006E9800.alloc( 0x80040, D_002FD770, 0x616, 0, 1);
    gamSndReadBankName(arg0, arg1, &bank, &val);
    name = arg0->m_filename;
    strcpy(name, arg1);
    arg0->m_filename[4] = '.';
    arg0->m_filename[5] = 's';
    arg0->m_filename[6] = 'e';
    arg0->m_filename[7] = '\0';
    snprintf(path, 0x40, "data/snd/xv/%s", name);
    FileReadReq req;
    req.init();
    req.m_unk08 = 1;
    req.m_name = path;
    req.m_seekMode = 0;
    req.m_offset = 0;
    req.m_buf = buf;
    req.m_size = 0x80000;
    req.m_closeOnEnd = 1;
    reader.beginRead(&req, 0);
    gamSndOpenBank(arg0, bank, val, buf, arg2);
    arg0->m_bankIds[bank] = val;
    heapFree(buf);
}


extern "C" void gamSndCloseBank(GamSndMan *arg0, int arg1)
{
    sndCloseBank(&D_007B2580, arg1);
    arg0->m_bankIds[arg1] = -1;
}

extern "C" void gamSndCloseGameBanks(GamSndMan *arg0)
{
    sndStopKinds(&D_007B2580, 8);
    gamSndCloseBank(arg0, 0);
    gamSndCloseBank(arg0, 0xA);
    gamSndCloseBank(arg0, 0xB);
    gamSndCloseBank(arg0, 0xC);
    gamSndCloseBank(arg0, 0x1F);
    gamSndCloseBank(arg0, 0x20);
    gamSndCloseBank(arg0, 0x21);
    gamSndCloseBank(arg0, 0x40);
}

extern "C" void gamSndSetSeTable(GamSndMan *arg0, int arg1, const GamSndSETable *arg2)
{
    *(GamSndSETable *)arg0->m_seTable = *arg2;
}

extern "C" void gamSndSetStreamTable(GamSndMan *arg0, int arg1, const GamSndStreamTable *arg2)
{
    *(GamSndStreamTable *)arg0->m_streamTable = *arg2;
}

extern "C" int gamSndFindSe(GamSndMan *arg0, int arg1, SND_PARAM **arg2, int arg3)
{
    SND_PARAM *e = arg0->m_seTable;
    if (e == 0) {
        return 0;
    }
    int i = 1;
    if (e->id != 0) {
        do {
            if (arg1 == e->id) {
                *(SND_PARAM **)arg2 = e;
                return 1;
            }
            e++;
            if (i++ >= 0x400) {
                break;
            }
        } while (e->id != 0);
    }
    *(SND_PARAM **)arg2 = 0;
    return 0;
}

extern "C" int gamSndFindSeByName(GamSndMan *arg0, const char *arg1, SND_PARAM **arg2)
{
    SND_PARAM *p = arg0->m_seTable;
    if (p == 0) {
        return 0;
    }
    int i = 0;
    while (i++ < 0x400 && p->id != 0) {
        if (strcmp(arg1, p->name) == 0) {
            *arg2 = p;
            return 1;
        }
        p++;
    }
    *arg2 = 0;
    return 0;
}

extern "C" int gamSndGetSeIdRaw(GamSndMan *arg0, const char *arg1)
{
    SND_PARAM *p = arg0->m_seTable;
    if (*arg1 == '.' || *arg1 == '*') {
        arg1++;
    }
    if (p == 0) {
        return 0;
    }
    int i = 0;
    while (i++ < 0x400 && p->id != -1) {
        if (strcmp(arg1, p->name) == 0) {
            return p->id;
        }
        p++;
    }
    return 0;
}

extern "C" int gamSndGetStreamId(GamSndMan *arg0, const char *arg1)
{
    SND_PARAM *p = arg0->m_streamTable;
    if (p == 0) {
        return 0;
    }
    int i = 0;
    while (i++ < 0x384 && p->id != -1) {
        if (strcmp(arg1, p->name) == 0) {
            return p->id;
        }
        p++;
    }
    return 0;
}

extern "C" int gamSndSetStreamParam(GamSndMan *arg0, int arg1, SND_PARAM *arg2)
{
    int idx = (arg1 % 100000) / 2;
    for (int i = 0; i < 0x384; i++, idx++) {
        if (arg0->m_streamTable[idx].id == -1 || idx >= 0x385) {
            idx = 0;
        }
        if (arg0->m_streamTable[idx].id == arg1) {
            arg2->id = arg1;
            arg0->m_streamTable[idx] = *arg2;
            return 1;
        }
    }
    return 0;
}

extern "C" int gamSndFindStream(GamSndMan *arg0, int arg1, SND_PARAM **arg2)
{
    int idx = (arg1 % 100000) / 2;
    for (int i = 0; i < 0x384; i++, idx++) {
        if (arg0->m_streamTable[idx].id == -1 || idx >= 0x385) {
            idx = 0;
        }
        if (arg0->m_streamTable[idx].id == arg1) {
            *arg2 = &arg0->m_streamTable[idx];
            return 1;
        }
    }
    *arg2 = 0;
    return 0;
}

extern "C" int func_001E4CBC(GamSndMan *, int)
{
    return 0;
}

extern "C" void gamSndSetReverb(GamSndMan *arg0, int arg1, int arg2, int arg3)
{
    arg0->m_reverbLeft = arg2;
    arg0->m_reverbRight = arg3;
    arg0->m_reverbType = arg1;
    func_0023A080(arg1);
    rxSndReverbSetDepth(arg0->m_reverbLeft, arg0->m_reverbRight);
}

extern "C" int gamSndGetSeId(GamSndMan *arg0, const char *name)
{
    return gamSndGetSeIdRaw(arg0, name);
}

extern "C" void gamSndStopAll(GamSndMan *arg0, int arg1)
{
    if (arg1 == 0) {
        return;
    }
    if (arg1 == 1) {
        for (int i = 0; i < 0x30; i++) {
            if (arg1 == 1) {
                GamSndChannel *e = &arg0->m_channels.m_begin[i];
                if ((e->m_seId >> 24) != 0xB) {
                    gamSndStopSe(arg0, e->m_seId, e->m_hnd);
                }
            }
        }
    }
}

extern "C" int gamSndPlaySeByName(GamSndMan *arg0, int arg1, int arg2, int arg3)
{
    int temp_v0;

    temp_v0 = gamSndGetSeId(arg0, (const char *)arg1);
    if (temp_v0 != 0) {
        return gamSndPlaySeAt(arg0, temp_v0, arg2, (EffVec4 *)arg3, 0);
    }
    return -1;
}

extern "C" int gamSndPlaySeVolumeByName(GamSndMan *arg0, int arg1, int arg2, int arg3, int arg4, float fparg0)
{
    int temp_v0 = gamSndGetSeId(arg0, (const char *)arg1);
    if (temp_v0 != 0) {
        return gamSndPlaySe(arg0, temp_v0, arg2, arg3, fparg0, arg4, 0, 0);
    }
    return -1;
}

extern "C" int gamSndPlaySeAt(GamSndMan *self, unsigned int id, int pan, EffVec4 *position, int flags)
{
    struct { int left, right; SND_PARAM *param; TskVec4 vec; } stack;
    int handle;
    if (soundDisabled(&D_007A320C, 1)) return -1;
    if (!gamSndFindSe(self, id, &stack.param, 1)) return -1;
    if (position) {
        stack.vec.f[0] = position->x; stack.vec.f[1] = position->y;
        stack.vec.f[2] = position->z; stack.vec.f[3] = position->w;
        gamSndCalcVolumes(self->m_mode, &stack.vec, stack.param, &stack.left, &stack.right, 100.0f);
        handle = sndPlaySe(&D_007B2580, id);
        sndSeSet(&D_007B2580, handle, stack.left, stack.right, -1024.0f, 0);
    } else {
        handle = sndPlaySe(&D_007B2580, id);
        if (pan) {
            float factor = (float)stack.param->m_pan * 0.00390625f;
            stack.left = (int)((float)stack.param->m_vol * factor);
            stack.right = (int)((float)stack.param->m_vol * (1.0f - factor));
        } else { stack.left = 100; stack.right = 100; }
        sndSeSet(&D_007B2580, handle, stack.left, stack.right, -1024.0f, 0);
    }
    GamSndChannels *channels = &self->m_channels;
    int offset = handle * sizeof(GamSndChannel);
    channelAt(channels, offset)->flags = flags;
    channelAt(channels, offset)->m_seId = id;
    channelAt(channels, offset)->m_hnd = handle;
    channelAt(channels, offset)->m_left = stack.left;
    channelAt(channels, offset)->m_right = stack.right;
#ifdef ROR_ENHANCE
    ror_enhance_sound(self, id, stack.left, stack.right);
#endif
    return handle;
}

extern "C" int gamSndPlaySe(GamSndMan *arg0, int arg1, int arg2, int arg3, float fparg0, int arg4, int arg5, int arg6) {
    GamSndMessage msg;
    if (arg5 != 0) {
        msg.m_id = arg1;
        msg.m_volL = arg2;
        msg.m_volR = arg3;
        msg.m_pitch = fparg0;
        msg.m_reverb = arg4;
        int prio = D_007A3D80.m_base.m_stepCount + arg5;
        TskSnd *node = (TskSnd *)operator new(0xC0);
        tskSndCtor(node, 5, &msg);
        taskAdd(&D_007A3D80, 1, prio, 1, 0, (CmnITask *)node, 0, 0, 1);
        return -1;
    }
    if (soundDisabled(&D_007A320C, 1)) {
        return -1;
    }
    int idx = sndPlaySe(&D_007B2580, arg1);
    sndSeSet(&D_007B2580, idx, arg2, arg3, fparg0, arg4);
    GamSndChannels *r = &arg0->m_channels;
    int off = idx * sizeof(GamSndChannel);
    ((GamSndChannel *)((char *)r->m_begin + off))->flags = arg6;
    ((GamSndChannel *)((char *)r->m_begin + off))->m_seId = arg1;
    ((GamSndChannel *)((char *)r->m_begin + off))->m_hnd = idx;
    ((GamSndChannel *)((char *)r->m_begin + off))->m_left = arg2;
    ((GamSndChannel *)((char *)r->m_begin + off))->m_right = arg3;
#ifdef ROR_ENHANCE
    ror_enhance_sound(arg0, arg1, arg2, arg3);
#endif
    return idx;
}

extern "C" int gamSndPlayStreamAt(GamSndMan *arg0, int arg1, int arg2, EffVec4 *arg3, int arg4, int arg5) {
    char buf[0x40];
    int sp40;
    int sp44;
    SND_PARAM *sp48;
    int s1;

    snprintf(buf, 0x40, "s%06d.str", arg1);
    if (arg3 != 0) {
        if (!gamSndFindStream(arg0, arg1, &sp48)) {
            return -1;
        }
        EffVec4 v;
        v.x = arg3->x;
        v.y = arg3->y;
        v.z = arg3->z;
        v.w = arg3->w;
        gamSndCalcVolumes(arg0->m_mode, &v, sp48, &sp40, &sp44, 100.0f);
        s1 = sndOpenStreamIn(&D_007B2580, buf, arg1 > 0x1869F, arg2, (arg5 >> 8) & 1);
        sndSetStreamLoop(&D_007B2580, s1, 0);
        sndSetStream(&D_007B2580, s1, sp40, sp44, -1024.0f, 0);
    } else {
        s1 = sndOpenStreamIn(&D_007B2580, buf, arg1 > 0x1869F, arg2, (arg5 >> 8) & 1);
        sp40 = 0x80;
        sp44 = 0x80;
    }
    GamSndChannels *sub = &arg0->m_channels;
    int off = s1 * sizeof(GamSndChannel);
    ((GamSndChannel *)((char *)sub->m_begin + off))->flags = (arg4 != 0) ? (arg5 | 9) : (arg5 | 1);
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId = arg1;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = s1;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = sp40;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = sp44;
    return s1;
}

extern "C" int gamSndPlayStream(GamSndMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, float fparg0)
{
    int idx = gamSndPlayStreamAt(arg0, arg1, arg5, 0, 0, arg6);
    sndSetStream(&D_007B2580, idx, arg2, arg3, fparg0, 0);
    sndSetStreamLoop(&D_007B2580, idx, arg4);
    GamSndChannels *sub = &arg0->m_channels;
    int off = idx * sizeof(GamSndChannel);
    ((GamSndChannel *)((char *)sub->m_begin + off))->flags = arg6 | 1;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId = arg1;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = idx;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = arg2;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = arg3;
    return idx;
}

extern "C" void gamSndSetStreamRange(GamSndMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    SND_PARAM *p;
    SND_PARAM tmp;

    if (gamSndFindStream(arg0, arg1, &p) != 0) {
        p->m_nearDist = arg2;
        p->m_farDist = arg3;
        p->m_nearVol = arg4;
        p->m_farVol = arg5;
        return;
    }
    copySoundParam(&tmp, &arg0->m_default);
    tmp.m_nearDist = arg2;
    tmp.m_farDist = arg3;
    tmp.m_nearVol = arg4;
    tmp.m_farVol = arg5;
    gamSndSetStreamParam(arg0, arg1, &tmp);
}

static inline GamSndChannel *channelPtr(GamSndChannel *begin, int idx)
{
    return (GamSndChannel *)((char *)begin + idx * sizeof(GamSndChannel));
}
extern "C" int gamSndStreamMessage(GamSndMan *arg0, unsigned int arg1, int arg2, GamSndMessage *arg3)
{
    for (int i = 0; i < 0x30; i++) {
        GamSndChannels *channels = &arg0->m_channels;
        GamSndChannel *begin = channels->m_begin;
        GamSndChannel *ch = channelPtr(begin, i);
        if (!ch->isFree() && ch->m_strId != -1) {
            switch (arg2) {
            case 23:
                if (ch->m_strId == (int)arg1 && ch->m_hnd != -1) {
                    sndPauseStream(&D_007B2580, ch->m_hnd);
                }
                break;
            case 24:
                if (ch->m_strId == (int)arg1 && ch->m_hnd != -1) {
                    sndResumeStream(&D_007B2580, ch->m_hnd);
                }
                break;
            case 4:
                if (ch->m_strId == (int)arg1 && ch->m_hnd != -1) {
                    sndSetStreamLoop(&D_007B2580, ch->m_hnd, (int)arg3);
                }
                return 0;
            default:
            {
                GamSndChannels *chans = &arg0->m_channels;
                GamSndChannel *begin2 = chans->m_begin;
                GamSndChannel *ch2 = channelPtr(begin2, i);
                if (ch2->m_strId == (int)arg1) {
                    if (arg2 == 0x1A) {
                        return sndGetStreamState(&D_007B2580, ch2->m_hnd) == 5;
                    }
                    int status = sndGetStreamState(&D_007B2580, ch2->m_hnd);
                    if (status == -1) {
                        channelPtr(channels->m_begin, i)->m_strId = -1;
                    } else {
                        switch (arg2) {
                        case 1:
                        case 8:
                            sndStopStream(&D_007B2580, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd);
                            channelAt(channels, i * sizeof(GamSndChannel))->m_strId = -1;
                            channelAt(channels, i * sizeof(GamSndChannel))->m_hnd = -1;
                            if (arg2 == 1) {
                                return 0;
                            }
                            break;
                        case 2:
                        case 9:
                            if (arg3 == 0) {
                                return 0;
                            }
                            channelAt(channels, i * sizeof(GamSndChannel))->m_right = arg3->m_u00;
                            channelAt(channels, i * sizeof(GamSndChannel))->m_left = arg3->m_volL;
                            sndSetStream(&D_007B2580, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd, arg3->m_u00, arg3->m_volL, -1024.0f, 0);
                            if (arg2 == 2) {
                                return 0;
                            }
                            break;
                        case 3:
                        case 10:
                            if (arg3 == 0) {
                                return 0;
                            }
                            sndSetStream(&D_007B2580, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd, -0x400U, -0x400, arg3->m_f00, 0);
                            if (arg2 == 3) {
                                return 0;
                            }
                            break;
                        case 5:
                        case 11:
                            if (arg3 == 0) {
                                return 0;
                            }
                            channelAt(channels, i * sizeof(GamSndChannel))->m_right = arg3->m_u00;
                            channelAt(channels, i * sizeof(GamSndChannel))->m_left = arg3->m_volL;
                            sndSetStream(&D_007B2580, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd, arg3->m_u00, arg3->m_volL, arg3->m_f08, 0);
                            if (arg2 == 5) {
                                return 0;
                            }
                            break;
                        case 19:
                        {
                            arg3->m_u00 = arg1;
                            arg3->m_hnd = channelAt(channels, i * sizeof(GamSndChannel))->m_hnd;
                            arg3->m_startL = channelAt(channels, i * sizeof(GamSndChannel))->m_left;
                            int right = channelAt(channels, i * sizeof(GamSndChannel))->m_right;
                            arg3->m_fadeMode = 0;
                            arg3->m_startR = right;
                            if (taskIsAlive(&D_007A3D80, arg0->m_adpcmFadeTask) != 0) {
                                taskKill(&D_007A3D80, arg0->m_adpcmFadeTask);
                                arg0->m_adpcmFadeTask = -1;
                            }
                            TskSnd *tsk = (TskSnd *)operator new(0xC0);
                            tskSndCtor(tsk, 1, arg3);
                            taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)tsk, 0, &arg0->m_adpcmFadeTask, 0x11);
                            return arg0->m_adpcmFadeTask;
                        }
                        case 27:
                        {
                            arg3->m_u00 = arg1;
                            arg3->m_hnd = channelAt(channels, i * sizeof(GamSndChannel))->m_hnd;
                            arg3->m_startL = channelAt(channels, i * sizeof(GamSndChannel))->m_left;
                            int right = channelAt(channels, i * sizeof(GamSndChannel))->m_right;
                            arg3->m_fadeMode = 1;
                            arg3->m_startR = right;
                            if (taskIsAlive(&D_007A3D80, arg0->m_adpcmFadeTask) != 0) {
                                taskKill(&D_007A3D80, arg0->m_adpcmFadeTask);
                                arg0->m_adpcmFadeTask = -1;
                            }
                            TskSnd *tsk = (TskSnd *)operator new(0xC0);
                            tskSndCtor(tsk, 1, arg3);
                            taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)tsk, 0, &arg0->m_adpcmFadeTask, 0x11);
                            return arg0->m_adpcmFadeTask;
                        }
                        case 21:
                        {
                            arg3->m_u00 = arg1;
                            arg3->m_hnd = channelAt(channels, i * sizeof(GamSndChannel))->m_hnd;
                            arg3->m_startL = channelAt(channels, i * sizeof(GamSndChannel))->m_left;
                            int right = channelAt(channels, i * sizeof(GamSndChannel))->m_right;
                            arg3->m_fadeMode = 1;
                            arg3->m_startR = right;
                            TskSnd *tsk = (TskSnd *)operator new(0xC0);
                            tskSndCtor(tsk, 1, arg3);
                            taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)tsk, 0, 0, 1);
                            return 0;
                        }
                        case 22:
                            return 1;
                        }
                    }
                }
                break;
            }
            }
        }
    }
    return 0;
}

extern "C" int gamSndIsStreamOn(GamSndMan *arg0, int arg1, int arg2)
{
    if (arg2 < 0) {
        return 0;
    }
    if (sndGetStreamState(&D_007B2580, arg2) == -1) {
        return 0;
    }
    GamSndChannels *sub = &arg0->m_channels;
    int off = arg2 * sizeof(GamSndChannel);
    return ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId == arg1;
}

extern "C" int gamSndGetStreamIn(GamSndMan *arg0, int arg1)
{
    if (arg1 < 0) {
        return -1;
    }
    if (sndGetStreamState(&D_007B2580, arg1) == -1) {
        return -1;
    }
    GamSndChannels *sub = &arg0->m_channels;
    int off = arg1 * sizeof(GamSndChannel);
    return ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId;
}

extern "C" int gamSndSetStreamVolume(GamSndMan *arg0, int arg1, int arg2, int arg3, int arg4)
{
    if (arg2 < 0) {
        return 0;
    }
    if (sndGetStreamState(&D_007B2580, arg2) == -1) {
        return 0;
    }
    GamSndChannels *sub = &arg0->m_channels;
    int off = arg2 * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_strId != arg1) {
        return 0;
    }
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = arg3;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = arg4;
    sndSetStream(&D_007B2580, arg2, arg3, arg4, -1024.0f, 0);
    return 1;
}

extern "C" int gamSndStopStream(GamSndMan *arg0, int arg1, int arg2)
{
    if (arg2 < 0) {
        return 0;
    }
    if (sndGetStreamState(&D_007B2580, arg2) == -1) {
        return 0;
    }
    GamSndChannels *sub = &arg0->m_channels;
    int off = arg2 * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_strId != arg1) {
        return 0;
    }
    sndStopStream(&D_007B2580, arg2);
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId = -1;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = -1;
    return 1;
}

extern "C" void gamSndSetSeRange(GamSndMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int p[4];

    if (gamSndFindSe(arg0, arg1, (SND_PARAM **)p, 1) != 0) {
        *(short *)(p[0] + 0x2A) = arg2;
        *(short *)(p[0] + 0x2C) = arg3;
        *(short *)(p[0] + 0x2E) = arg4;
        *(short *)(p[0] + 0x30) = arg5;
    }
}

extern "C" int gamSndSeMessage(GamSndMan *arg0, unsigned int arg1, int arg2, GamSndMessage *arg3) {
    GamSndMessage *sp10 = 0;
    for (int i = 0; i < 0x30; i++) {
        GamSndChannels *chans = &arg0->m_channels;
        int offset = i * sizeof(GamSndChannel);
        GamSndChannel *ch = channelAt(chans, offset);
        if ((ch->flags & 1) == 0 && ch->m_seId != 0 && ch->m_seId == arg1) {
            if (sndSeGetState(&D_007B2580, ch->m_hnd) == -1) {
                channelAt(chans, offset)->m_seId = 0;
            } else {
                // The original command-6 path reads the saved pointer before case 5 sets it.
                switch (arg2) {
                case 22:
                    return 1;
                case 1:
                case 8:
                {
                    int off = i * sizeof(GamSndChannel);
                    GamSndChannel *ch2 = channelAt(chans, off);
                    if (!(ch2->flags & 0x80)) {
                        sndSeStop(&D_007B2580, ch2->m_hnd);
                        channelAt(chans, off)->m_seId = 0;
                        channelAt(chans, off)->m_hnd = -1;
                        channelAt(chans, off)->m_left = 0;
                        channelAt(chans, off)->m_right = 0;
                        if (arg2 == 1) {
                            return 0;
                        }
                    }
                    break;
                }
                case 2:
                case 9:
                {
                    int off = i * sizeof(GamSndChannel);
                    channelAt(chans, off)->m_left = arg3->m_u00;
                    channelAt(chans, off)->m_right = arg3->m_volL;
                    sndSeSet(&D_007B2580, channelAt(chans, off)->m_hnd, arg3->m_u00, arg3->m_volL, -1024.0f, 0);
                    if (arg2 == 2) {
                        return 0;
                    }
                    break;
                }
                case 3:
                case 10:
                    sndSeSet(&D_007B2580, channelAt(chans, i * sizeof(GamSndChannel))->m_hnd, -1024, -1024, arg3->m_f00, 0);
                    if (arg2 == 3) {
                        return 0;
                    }
                    break;
                case 5:
                case 11:
                {
                    int off = i * sizeof(GamSndChannel);
                    channelAt(chans, off)->m_right = arg3->m_volL;
                    sp10 = arg3;
                    channelAt(chans, off)->m_left = arg3->m_u00;
                    sndSeSet(&D_007B2580, channelAt(chans, off)->m_hnd, arg3->m_u00, arg3->m_volL, arg3->m_f08, arg3->m_reverb);
                    if (arg2 == 5) {
                        return 0;
                    }
                    break;
                }
                case 6:
                case 12:
                    sndSeSet(&D_007B2580, channelAt(chans, i * sizeof(GamSndChannel))->m_hnd, -1024, -1024, -1024.0f, sp10->m_reverb);
                    return 0;
                case 19:
                {
                    arg3->m_u00 = arg1;
                    int off = i * sizeof(GamSndChannel);
                    arg3->m_hnd = channelAt(chans, off)->m_hnd;
                    arg3->m_startL = channelAt(chans, off)->m_left;
                    arg3->m_startR = channelAt(chans, off)->m_right;
                    if (taskIsAlive(&D_007A3D80, arg0->m_seFadeTask) != 0) {
                        taskKill(&D_007A3D80, arg0->m_seFadeTask);
                        arg0->m_seFadeTask = -1;
                    }
                    int *fadeTask = &arg0->m_seFadeTask;
                    TskSnd *tsk = (TskSnd *)operator new(0xC0);
                    tskSndCtor(tsk, 0, arg3);
                    taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)tsk, 0, fadeTask, 0x11);
                    return *fadeTask;
                }
                case 21:
                {
                    arg3->m_u00 = arg1;
                    int off = i * sizeof(GamSndChannel);
                    arg3->m_hnd = channelAt(chans, off)->m_hnd;
                    arg3->m_startL = channelAt(chans, off)->m_left;
                    arg3->m_startR = channelAt(chans, off)->m_right;
                    TskSnd *tsk = (TskSnd *)operator new(0xC0);
                    tskSndCtor(tsk, 0, arg3);
                    taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)tsk, 0, 0, 1);
                    return arg0->m_seFadeTask;
                }
                case 20:
                {
                    arg3->m_u00 = arg1;
                    int off = i * sizeof(GamSndChannel);
                    arg3->m_hnd = channelAt(chans, off)->m_hnd;
                    arg3->m_startL = channelAt(chans, off)->m_left;
                    arg3->m_startR = channelAt(chans, off)->m_right;
                    if (taskIsAlive(&D_007A3D80, arg0->m_altSeFadeTask) != 0) {
                        taskKill(&D_007A3D80, arg0->m_altSeFadeTask);
                        arg0->m_altSeFadeTask = -1;
                    }
                    int *fadeTask = &arg0->m_altSeFadeTask;
                    TskSnd *tsk = (TskSnd *)operator new(0xC0);
                    tskSndCtor(tsk, 0, arg3);
                    taskAdd(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)tsk, 0, fadeTask, 0x11);
                    return *fadeTask;
                }
                case 4:
                {
                    int off = i * sizeof(GamSndChannel);
                    channelAt(chans, off)->flags |= 0x10;
                    sndSeSetLoop(&D_007B2580, channelAt(chans, off)->m_hnd, (int)arg3);
                    break;
                }
                case 33:
                {
                    GamSndChannel *ch2 = channelAt(chans, i * sizeof(GamSndChannel));
                    if (ch2->m_left == arg3->m_u00 && ch2->m_right == arg3->m_volL) {
                        return 1;
                    }
                    return 0;
                }
                }
            }
        }
    }
    return 0;
}

extern "C" int gamSndIsSeOn(GamSndMan *arg0, int arg1, int arg2)
{
    if (arg2 < 0) {
        return 0;
    }
    GamSndChannels *sub = &arg0->m_channels;
    int off = arg2 * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_seId != arg1) {
        return 0;
    }
    return sndSeGetState(&D_007B2580, arg2) != -1;
}

extern "C" int gamSndSetSeVolume(GamSndMan *arg0, int arg1, int arg2, int arg3, int arg4)
{
    if (arg2 < 0) {
        return 0;
    }
    GamSndChannels *sub = &arg0->m_channels;
    int off = arg2 * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_seId != arg1) {
        return 0;
    }
    if (sndSeGetState(&D_007B2580, arg2) == -1) {
        return 0;
    }
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = arg3;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = arg4;
    sndSeSet(&D_007B2580, arg2, arg3, arg4, -1024.0f, 0);
    return 1;
}

extern "C" int gamSndStopSe(GamSndMan *arg0, unsigned int arg1, int arg2)
{
    register int scaled PS2_REG("$2") = arg2 * 5;
    int off = scaled << 3;
    GamSndChannels *sub = &arg0->m_channels;
    if (arg2 < 0) {
        return 0;
    }
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_seId != arg1) {
        return 0;
    }
    if (sndSeGetState(&D_007B2580, arg2) == -1) {
        return 0;
    }
    sndSeStop(&D_007B2580, arg2);
    register int result PS2_REG("$2") = 1;
    {
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = 0;
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = 0;
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_seId = 0;
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = -1;
    }
    return result;
}

extern "C" void gamSndClearChannels(GamSndMan *arg0, int arg1) {
    GamSndChannel def;
    int i;
    switch (arg1) {
    case 0:
        for (i = 0; i < 0x30; i++) {
            GamSndChannel *p = arg0->m_channels.m_begin + i;
            *p = def;
        }
        break;
    case 1:
        for (i = 0; i < 0x30; i++) {
            GamSndChannel *p = arg0->m_channels.m_begin + i;
            if ((p->flags & 1) == 0) {
                *p = def;
            }
        }
        break;
    case 2:
        for (i = 0; i < 0x30; i++) {
            if (!arg0->m_channels.m_begin[i].isFree()) {
                arg0->m_channels.m_begin[i] = def;
            }
        }
        break;
    }
}

extern "C" void rxSndSetMasterVolume(int,int);
extern "C" void rxSndSeSetMasterVolume(int,int);
extern "C" void rxSndAdpcmSetMasterVolume(int,int);
extern "C" int gamApplySetting(GamMan *, unsigned int, int);
extern "C" void gamSndCommand(GamSndMan *arg0, int arg1, int arg2, int arg3, int arg4, int arg5) {
    GamSndMessage msg;

    switch (arg1) {
    case 13: {
        if (arg4 == 0) {
            D_007B2580.m_masterLeft = arg2;
            D_007B2580.m_masterRight = arg3;
            rxSndSetMasterVolume(arg2, arg3);
            arg0->m_masterLeft = arg2;
            arg0->m_masterRight = arg3;
            return;
        }
        GamTaskMan *man = &D_007A3D80;
        msg.m_startL = arg0->m_masterLeft;
        msg.m_startR = arg0->m_masterRight;
        msg.m_volL = arg2;
        msg.m_volR = arg3;
        msg.m_frames = arg4;
        if (taskIsAlive(man, arg0->m_mstFade) != 0) {
            taskKill(man, arg0->m_mstFade);
            arg0->m_mstFade = -1;
        }
        TskSnd *task = (TskSnd *)operator new(0xC0);
        tskSndCtor(task, 2, &msg);
        taskAdd(man, 1, -1, 1, 0, (CmnITask *)task, 0, &arg0->m_mstFade, 0x11);
        break;
    }
    case 14: {
        arg0->m_seLeft = arg2;
        arg0->m_seRight = arg3;
        int level;
        gamApplySetting(&D_007812C0, 5, (int)&level);
        int percent;
        float rate;
        if (level < 7) {
            rate = (float)level / 6.0f;
            percent = (int)(rate * 90.0f) + 10;
        } else if (level < 9) {
            rate = (float)(level - 6) * 0.5f;
            percent = (int)(rate * 28.0f) + 100;
        } else {
            percent = 128;
        }
        rate = (float)percent * 0.0078125f;
        arg2 = (int)((float)arg2 * rate);
        arg3 = (int)((float)arg3 * rate);
        if (arg3 <= 10) arg3 = 10;
        if (arg2 <= 10) arg2 = 10;
        if (arg4 == 0) {
            rxSndSeSetMasterVolume(arg2, arg3);
            return;
        }
        GamTaskMan *man = &D_007A3D80;
        msg.m_startL = arg0->m_seLeft;
        msg.m_startR = arg0->m_seRight;
        msg.m_volL = arg2;
        msg.m_volR = arg3;
        msg.m_frames = arg4;
        if (taskIsAlive(man, arg0->m_seFadeTask) != 0) {
            taskKill(man, arg0->m_seFadeTask);
            arg0->m_seFadeTask = -1;
        }
        TskSnd *task = (TskSnd *)operator new(0xC0);
        tskSndCtor(task, 3, &msg);
        taskAdd(man, 1, -1, 1, 0, (CmnITask *)task, 0, &arg0->m_seFadeTask, 0x11);
        break;
    }
    case 15: {
        arg0->m_adpcmLeft = arg2;
        arg0->m_adpcmRight = arg3;
        int level;
        gamApplySetting(&D_007812C0, 4, (int)&level);
        int percent;
        float rate;
        if (level < 7) {
            rate = (float)level / 6.0f;
            percent = (int)(rate * 90.0f) + 10;
        } else if (level < 9) {
            rate = (float)(level - 6) * 0.5f;
            percent = (int)(rate * 28.0f) + 100;
        } else {
            percent = 128;
        }
        rate = (float)percent * 0.0078125f;
        arg2 = (int)((float)arg2 * rate);
        arg3 = (int)((float)arg3 * rate);
        if (arg3 <= 10) arg3 = 10;
        if (arg2 <= 10) arg2 = 10;
        if (arg4 == 0) {
            rxSndAdpcmSetMasterVolume(arg2, arg3);
            return;
        }
        GamTaskMan *man = &D_007A3D80;
        msg.m_startL = arg0->m_adpcmLeft;
        msg.m_startR = arg0->m_adpcmRight;
        msg.m_volL = arg2;
        msg.m_volR = arg3;
        msg.m_frames = arg4;
        if (taskIsAlive(man, arg0->m_adpcmFadeTask) != 0) {
            taskKill(man, arg0->m_adpcmFadeTask);
            arg0->m_adpcmFadeTask = -1;
        }
        TskSnd *task = (TskSnd *)operator new(0xC0);
        tskSndCtor(task, 4, &msg);
        taskAdd(man, 1, -1, 1, 0, (CmnITask *)task, 0, &arg0->m_adpcmFadeTask, 0x11);
        break;
    }
    case 16:
        sndStopKinds(&D_007B2580, 9);
        gamSndClearChannels(arg0, 0);
        break;
    case 17:
        sndStopKinds(&D_007B2580, 8);
        gamSndClearChannels(arg0, 1);
        break;
    case 18:
        sndStopKinds(&D_007B2580, 1);
        gamSndClearChannels(arg0, 2);
        break;
    case 25:
        sndStopKinds(&D_007B2580, 9);
        sndCloseBank(&D_007B2580, arg5);
        break;
    case 28:
        if (arg2 < 0) {
            arg2 = 0;
        } else if (arg2 > 100) {
            arg2 = 100;
        }
        arg0->m_placedVolScale = (float)arg2 / 100.0f;
        break;
    case 29:
        gamSndKeepPlaying(arg0, arg2);
        break;
    case 30:
        gamSndPlayKept(arg0, 1, arg2, 0);
        break;
    case 31:
        gamSndKeepPlaying(arg0, arg2);
        arg0->m_stateFlg |= 0x400;
        break;
    case 32:
        gamSndPlayKept(arg0, 1, arg2, 0);
        arg0->m_stateFlg &= ~0x400;
        break;
    }
}

extern "C" int gamSndIsVoiceOn(GamSndMan *arg0)
{
    for (int i = 0; i < 0x30; i++) {
        GamSndChannel *p = &arg0->m_channels.m_begin[i];
        if (!p->isFree() && (p->flags & 8)) {
            if (p->m_strId != -1 && sndGetStreamState(&D_007B2580, p->m_hnd) != -1) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" float gamSndGetEarVolume(GamSndPan *arg0)
{
    float mat[4][4];
    char vec[0x10];

    func_00237340(mat);
    func_00237830(mat, mat, arg0->m_angle);
    func_002378B0(mat, mat, (const float *)arg0->m_direction);
    func_00237408((float *)vec, (const float *)arg0->m_source, (const float *)arg0->m_position);
    func_002375D8((float *)vec, (const float *)vec);
    return ((func_00237580(mat[2], (const float *)vec) + 1.0f) * 0.5f * 0.7f) + 0.3f;
}

extern "C" void gamSndCalcVolumes(int mode, void *src, SND_PARAM *info, int *left, int *right, float)
{
    const TskVec4 *source = (const TskVec4 *)src;
    TskVec4 pos, dir;
    GamSndPan pan;
    TskVec4 delta;
    memset(&pos, 0, sizeof(pos));
    pos.f[3] = 1.0f;
    TskVec4 *direction = &dir;
    memset(direction, 0, sizeof(dir));
    float farVol = info->m_farVol;
    float nearVol = info->m_nearVol;
    float nearDist = info->m_nearDist;
    float farDist = info->m_farDist;
    if (mode != 0) {
        if (mode != 1) { *right = 64; *left = 64; return; }
        const DogEntityEx *camera = soundCamera(&D_006FBD80);
        float px = camera->m_pos.m_x, py = camera->m_pos.m_y, pz = camera->m_pos.m_z;
        float dx = camera->m_rot.m_x, dy = camera->m_rot.m_y, dz = camera->m_rot.m_z;
        pos.f[0] = px; pos.f[1] = py; pos.f[2] = pz;
        direction->f[0] = dx; dir.f[1] = dy; dir.f[2] = dz;
    } else {
        const GamMan *game = &D_007812C0;
        vu0CopyVector(delta.f, game->m_pcPos);
        memcpy(&pos, &delta, sizeof(EffVec3));
        vu0CopyVector(delta.f, game->m_pcRot);
        memcpy(&dir, &delta, sizeof(EffVec3));
    }
    func_00237408((float *)&delta, (const float *)source, (const float *)&pos);
    float distance = sqrtf(delta.f[0]*delta.f[0] + delta.f[1]*delta.f[1] + delta.f[2]*delta.f[2]);
    float volume;
    if (nearDist <= distance) {
        volume = farVol;
    } else if (distance <= farDist) {
        volume = nearVol;
    } else {
        volume = farVol + ((nearVol - farVol) * (distance - nearDist)) / (farDist - nearDist);
    }
    if (volume <= 0.0f) { *right = 0; *left = 0; return; }
    pan.m_position = &pos; pan.m_direction = direction;
    pan.m_source = source; pan.m_angle = -1.0471976f;
    *left = (int)(volume * gamSndGetEarVolume(&pan));
    pan.m_angle = 1.0471976f;
    *right = (int)(volume * gamSndGetEarVolume(&pan));
}

GamTaskMan::GamTaskMan()
{
    head4 = 0;
    m_history[0] = -1;
    m_nextId = 2;
    end = arr;
    head0 = 0;
}

GamTaskMan::~GamTaskMan()
{
    GamTaskNode *p = head4;
    while (p != 0) {
        GamTaskNode *cur = p;
        p = p->next;
        taskDelete(this, cur);
    }
    p = head0;
    while (p != 0) {
        GamTaskNode *cur = p;
        p = p->next;
        taskDelete(this, cur);
    }
}

extern "C" void taskInsert(GamTaskMan *arg0, GamTaskNode *arg1)
{
    GamTaskNode *cur = arg0->head0;
    if (cur == 0) {
        arg1->next = 0;
        arg0->head0 = arg1;
        return;
    }
    if (cur->prio > arg1->prio) {
        arg1->next = cur;
        arg0->head0 = arg1;
        return;
    }
    GamTaskNode *p = cur;
    while (p != 0) {
        GamTaskNode *next = p->next;
        if (next == 0) {
            arg1->next = 0;
            p->next = arg1;
            return;
        }
        if (next->prio > arg1->prio) {
            arg1->next = next;
            p->next = arg1;
            break;
        }
        p = next;
    }
}

extern "C" void func_001E71F4(void) {
}

extern "C" int taskAdd(GamTaskMan *arg0, int arg1, int arg2, int arg3, int arg4, CmnITask *arg5, void *arg6, int *arg7, int arg8)
{
    if (arg2 == -1) {
        arg2 = arg0->m_base.m_stepCount;
    }
    GamTaskNode *node = (GamTaskNode *)operator new(sizeof(GamTaskNode));
    if (node == 0) {
        return 0;
    }
    node->obj = arg5;
    node->next = arg0->head4;
    node->state = 0;
    node->flags = arg8;
    node->id = arg0->m_nextId++;
    if (arg7 != 0) {
        node->m_unk10 = arg7;
        *arg7 = node->id;
    }
    taskNoteId(arg0, node->id);
    node->m_execParam = arg6;
    node->m_unk20 = arg5->get_task_type();
    node->m_interval = arg3;
    node->m_unk24 = arg2;
    if (arg4 == 0) {
        node->m_endPrio = 0;
    } else {
        node->m_endPrio = arg2 + arg4 - 1;
    }
    node->prio = arg2;
    arg5->init();
    taskInsert(arg0, node);
    return 1;
}

extern "C" void taskCallPause(GamTaskMan *arg0, GamTaskNode *arg1, int arg2)
{
    int id = arg1->obj->get_task_type();
    if ((id == 0x10 || id == 5 || id == 0x13 || id == 0x14) && arg1->state != arg2) {
        if (arg2 == 1) {
            arg1->obj->pause(1);
        } else if (arg2 == 0) {
            arg1->obj->pause(0);
        }
    }
}

extern "C" void taskPause(GamTaskMan *arg0, int arg1, int arg2)
{
    if (arg1 != -1) {
        GamTaskNode *p = arg0->head0;
        while (p != 0) {
            if (p->id == arg1) {
                taskCallPause(arg0, p, arg2);
                p->state = arg2;
                break;
            }
            p = p->next;
        }
    }
}

extern "C" void taskPauseTypes(GamTaskMan *arg0, int *arg1, int arg2)
{
    for (GamTaskNode *node = arg0->head0; node != 0; node = node->next) {
        for (int *p = arg1; *p != -1; p++) {
            if (node->obj->get_task_type() == *p && node->state != 2) {
                taskCallPause(arg0, node, arg2);
                node->state = arg2;
            }
        }
    }
}

extern "C" void taskPauseAll(GamTaskMan *arg0, int arg1)
{
    for (GamTaskNode *node = arg0->head0; node != 0; node = node->next) {
        int id = node->obj->get_task_type();
        if ((node->obj == 0 || (id != 1 && id != 0x12 && id != 2 && id != 7 && id != 0xF && id != 0x17 && id != 0x11 && id != 5)) && node->state != 2) {
            taskCallPause(arg0, node, arg1);
            node->state = arg1;
        }
    }
}

extern "C" void taskKillAll(GamTaskMan *arg0)
{
    for (GamTaskNode *node = arg0->head0; node != 0; node = node->next) {
        int id = node->obj->get_task_type();
        if (node->obj == 0 || (id != 1 && id != 2 && id != 3 && id != 0x11)) {
            node->state = 2;
        }
    }
}

extern "C" void taskForgetNode(GamTaskMan *arg0, GamTaskNode *arg1)
{
    if (arg1 != 0) {
        taskForgetId(arg0, arg1->id);
    }
}

extern "C" int taskKillNow(GamTaskMan *arg0, int arg1)
{
    GamTaskNode *p = arg0->head0;
    int ret = 0;
    while (p != 0) {
        if (p->id == arg1 && p->state != 2) {
            p->state = 2;
            taskForgetNode(arg0, p);
            ret = 1;
            break;
        }
        p = p->next;
    }
    return ret;
}

extern "C" void taskKill(GamTaskMan *arg0, int arg1)
{
    if (arg1 != -1 && taskKillNow(arg0, arg1) == 0) {
        for (int *p = arg0->arr; p != arg0->end; p++) {
            if (*p == arg1) {
                return;
            }
        }
        *arg0->end = arg1;
        arg0->end++;
    }
}

extern "C" void taskKillType(GamTaskMan *arg0, int arg1)
{
    GamTaskNode *p = arg0->head0;
    while (p != 0) {
        if (p->state != 2) {
            CmnITask *obj = p->obj;
            if (obj != 0 && arg1 == obj->get_task_type()) {
                taskEnd(arg0, p);
                p->state = 2;
                taskForgetNode(arg0, p);
            }
        }
        p = p->next;
    }
}

extern "C" void taskKillNoted(GamTaskMan *arg0)
{
    GamTaskNode *node = arg0->head0;
    while (node != 0 && arg0->end != arg0->arr) {
        int *p = arg0->arr;
        if (node->state != 2) {
            do {
                if (node->id == *p) {
                    taskEnd(arg0, node);
                    node->state = 2;
                    if (--arg0->end == arg0->arr) {
                        return;
                    }
                }
                p++;
            } while (p < arg0->end);
        }
        node = node->next;
    }
}

extern "C" void func_001E7908(void) {
}

// Stops (taskKill) every task whose type is in arg1, a list ended by
// -1. Its caller also passes the list's length, which it does not use.
extern "C" void taskKillTypes(GamTaskMan *arg0, int *arg1, int theCount)
{
    GamTaskNode *node = arg0->head0;
    while (node != 0) {
        GamTaskNode *next = node->next;
        for (int *p = arg1; *p != -1; p++) {
            if (node->obj->get_task_type() == *p) {
                taskKill(arg0, node->id);
            }
        }
        node = next;
    }
}

extern "C" CmnITask *taskFind(GamTaskMan *arg0, int arg1)
{
    GamTaskNode *n = arg0->head4;

    while (n != 0) {
        if (n->id == arg1) {
            return n->obj;
        }
        n = n->next;
    }
    n = arg0->head0;
    while (n != 0) {
        if (n->id == arg1) {
            return n->obj;
        }
        n = n->next;
    }
    return 0;
}

extern "C" void func_00204090(GamTaskBase *);
extern "C" void gamStepPause(GamMan *);
extern "C" int taskStep(GamTaskMan *self)
{
    GamTaskBase *base = &self->m_base;
    GamTaskNode *retired = 0;
    GamTaskNode *current = 0;
    func_00204090(base);
    self->end = self->arr;
    GamTaskNode *p = self->head0;
    current = p;
    if (p != 0) {
        if ((unsigned int)base->m_stepCount >= p->prio) {
            self->head0 = p->next;
            p->next = 0;
            current = p;
        } else {
            current = 0;
        }
    } else {
        current = 0;
    }
    while (current != 0) {
        if (current->state == 0) {
            int result = current->obj->exec(current->id, self->m_base.m_stepTime, current->m_execParam);
            current->m_unk30 = current->prio;
            current->prio += current->m_interval;
            if (result == 0 && (current->m_endPrio == 0 || current->prio <= (unsigned int)current->m_endPrio)) {
                taskInsert(self, current);
            } else {
                retired = current;
            }
        } else if (current->state == 2) {
            retired = current;
        } else {
            current->m_unk30 = current->prio;
            current->prio += current->m_interval;
            taskInsert(self, current);
        }
        self->popReady(&current);
        if (retired != 0) {
            taskDelete(self, retired);
            retired = 0;
        }
    }
    if (self->end != self->arr) taskKillNoted(self);
    GamTaskNode *node = self->head0;
    int count = 0;
    GamTaskNode *previous = 0;
    while (node != 0) {
        if (node->state == 2) {
            GamTaskNode *old = node;
            node = node->next;
            if (old == self->head0) self->head0 = node;
            else if (previous == node) node->next = 0;
            else previous->next = node;
            taskDelete(self, old);
        } else {
            previous = node;
            self->m_history[count++] = node->id;
            node = node->next;
        }
    }
    self->m_history[count] = -1;
    gamStepPause(&D_007812C0);
    return 0;
}

extern "C" void taskDelete(GamTaskMan *arg0, GamTaskNode *arg1)
{
    taskForgetNode(arg0, arg1);
    if (arg1->obj != 0) {
        arg1->obj->term();
        if (arg1->flags & 1) {
            operator delete(arg1->obj);
            arg1->flags &= ~1;
        }
        arg1->obj = 0;
    }
    memset(arg1, 0, 0x40);
    operator delete(arg1);
}

extern "C" void taskEnd(GamTaskMan *arg0, GamTaskNode *arg1)
{
    taskForgetNode(arg0, arg1);
    if (arg1->obj != 0) {
        arg1->obj->term();
        if (arg1->flags & 1) {
            operator delete(arg1->obj);
            arg1->flags &= ~1;
        }
        arg1->obj = 0;
    }
}

extern "C" int taskIsAlive(GamTaskMan *arg0, int arg1)
{
    if (arg1 == -1) {
        return 0;
    }
    for (int i = 0; i < 0x100 && arg0->m_history[i] != -1; i++) {
        if (arg0->m_history[i] == arg1) {
            return 1;
        }
    }
    return 0;
}

extern "C" void taskForgetId(GamTaskMan *arg0, int arg1)
{
    if (arg1 == -1) {
        return;
    }
    for (int i = 0; i < 0x100 && arg0->m_history[i] != -1; i++) {
        if (arg0->m_history[i] == arg1) {
            arg0->m_history[i] = -2;
        }
    }
}

extern "C" void taskNoteId(GamTaskMan *arg0, int arg1)
{
    if (arg1 == -1) {
        return;
    }
    int i;
    for (i = 0; i < 0x100 && arg0->m_history[i] != -1; i++) {
        if (arg0->m_history[i] == arg1) {
            return;
        }
    }
    if (i < 0xFE) {
        arg0->m_history[i] = arg1;
        arg0->m_history[i + 1] = -1;
    }
}

int TskTest::exec(int, int, void *)
{
    return 0;
}

TskLogger::TskLogger(int arg1)
{
    m_unk04 = arg1;
    m_unk08 = gamGetChrID(&D_007812C0, (unsigned int)arg1);
}

int TskLogger::exec(int, int, void *)
{
    char debugBuffer[16];
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", D_002FD900);
INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", D_002FD910);
INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", D_002FD920);
