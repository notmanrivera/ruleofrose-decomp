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
extern GamTaskMan g_gamTaskMan;
extern unsigned int D_007A320C;
extern BedMemory g_bedMemory;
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
void rxSndReverbSetType(int);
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
extern "C" int trgIsInList2(GamTrgMan *self, int id)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    it = GamList<GamTrgElem>::iterator(self->m_list2.m_used.m_head.m_next);
    last = self->m_list2.end();
    while (it != last) {
        if ((*it).m_id == id)
            return 1;
        ++it;
    }
    return 0;
}

extern "C" int trgFlagOp(GamTrgMan *self, int op, int id, unsigned int flags)
{
    GamPool<GamTrgElem, 0x100> *base = &self->m_list1;
    int count = base->m_used.m_num;
    if (count == 0)
        return 0;
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;
    it = GamList<GamTrgElem>::iterator(base->m_used.m_head.m_next);
    last = base->end();
    do {
        if ((*it).m_id == id || id == 0) {
            switch (op) {
            case 1:
                (*it).m_flg = flags;
                break;
            case 2:
                (*it).m_flg |= flags;
                break;
            case 3:
                (*it).m_flg &= ~flags;
                break;
            case 4:
                return ((*it).m_flg & flags) != 0;
            case 5:
                if ((*it).m_flg & 0x20000000) {
                    gamControlOff(&g_gamMan, 0x8000);
                    (*it).m_flg &= ~0x20000000;
                    return 1;
                }
                return 0;
            }
            if (id != 0)
                return 1;
        }
        ++it;
    } while (--count != 0);
    return id == 0;
}

extern "C" int trgListHas(GamList<GamTrgElem> *list, int id)
{
    GamList<GamTrgElem>::iterator it;
    GamList<GamTrgElem>::iterator last;

    if (list->m_used.m_num == 0)
        return 0;
    it = GamList<GamTrgElem>::iterator(list->m_used.m_head.m_next);
    last = list->end();
    while (it != last) {
        if ((*it).m_id == id)
            return 1;
        ++it;
    }
    return 0;
}

extern "C" void __9GamSndMan(GamSndMan *self)
{
    GamSndChannels *channels;

    self->m_vtable = &_vt$9GamSndMan;
    self->m_queue.initPool(self->m_queue.m_nodes, 0x20);
    channels = &self->m_channels;
    channels->m_end = self->m_channels.m_buf;
    channels->m_max = 0x30;
    channels->m_begin = self->m_channels.m_buf;
}

extern "C" void GamSndMan__vfunc_01(GamSndMan *self, int flags)
{
    GamSndChannels *channels;
    GamSndChannel *chan;
    GamSndChannel *end;

    self->m_vtable = &_vt$9GamSndMan;
    channels = &self->m_channels;
    end = (GamSndChannel *)channels->m_end;
    chan = (GamSndChannel *)channels->m_begin;
    while (chan != end) {
        chan->~GamSndChannel();
        chan++;
    }
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void gamSndInit(GamSndMan *self)
{
    gamSndResetVolumes(self);
    gamSndClear(self);
    self->m_seTable = (SND_PARAM *)g_bedMemory.alloc( 0xE000, D_002FD770, 0x51, 0, 1);
    self->m_streamTable = (SND_PARAM *)g_bedMemory.alloc( 0xC4E0, D_002FD770, 0x52, 0, 1);
    self->m_default.m_vol = 0x80;
    self->m_default.m_pan = 0x80;
    self->m_default.m_nearDist = 0x6A4;
    self->m_default.m_farDist = 0x64;
    self->m_default.m_nearVol = 0x80;
    self->m_default.m_farVol = 0;
    self->m_bgmSlots[4].m_bgmStrId = -1;
    self->m_mstFade = -1;
    self->m_seFadeTask = -1;
    self->m_adpcmFadeTask = -1;
    self->m_currentBgm = -1;
    self->m_bgmSlots[0].m_bgmStrId = -1;
    self->m_bgmSlots[4].m_bgmSeId = 0;
    self->m_bgmSlots[0].m_bgmSeId = 0;
    self->m_placedVolScale = 0.5F;
    memset(self->m_bankIds, -1, 0x104);
}

extern "C" void gamSndStep3D(GamSndMan *self, EffVec3 *listenerPos)
{
    EffVec3 camPos;
    DogEntityEx *src;

    if (self->m_queue.m_used.m_num != 0) {
        if (self->m_mode == 1) {
            src = soundCamera(&D_006FBD80);
            camPos.x = src->m_pos.m_x;
            camPos.y = src->m_pos.m_y;
            camPos.z = src->m_pos.m_z;
            gamSndUpdatePlaced(self, &camPos);
        } else {
            gamSndUpdatePlaced(self, listenerPos);
        }
    }
}

extern "C" void gamSndResetVolumes(GamSndMan *self)
{
    self->m_reverbType = 4;
    self->m_reverbLeft = 0x80;
    self->m_reverbRight = 0x80;
    self->m_mode = 0;
    gamSndCommand(self, 0xD, 0x80, 0x80, 0, -1);
    self->m_adpcmLeft = 0x80;
    self->m_adpcmRight = 0x80;
    self->m_seLeft = 0x80;
    self->m_seRight = 0x80;
    gamSndCommand(self, 0xE, 0x80, 0x80, 0, -1);
    gamSndCommand(self, 0xF, 0x80, 0x80, 0, -1);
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
                                if (taskIsAlive(&g_gamTaskMan, self->m_adpcmFadeTask)) {
                                    TskSnd *task = (TskSnd *)taskFind(&g_gamTaskMan, self->m_adpcmFadeTask);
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
                                if (taskIsAlive(&g_gamTaskMan, self->m_seFadeTask)) {
                                    TskSnd *task = (TskSnd *)taskFind(&g_gamTaskMan, self->m_seFadeTask);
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

extern "C" void gamSndSetKept(GamSndMan *self, const GamSndBgm *bgm)
{
    self->m_currentBgm = 0;
    self->m_bgmSlots[0] = *bgm;
}

// Existing address-preparation debt: retain until the original inline is identified.
static inline int *relative1620(char *base, int offset) { return (int *)(base + offset); }
extern "C" void gamSndForgetKept(GamSndMan *self, int mode, int seId, int strId) {
    if (self->m_currentBgm < 0) {
        return;
    }
    self->m_currentBgm = 0;

    if (mode != 1) {
        int *strIdPtr = &self->m_bgmSlots[0].m_bgmStrId;
        if (strId != -1) {
            if (strId != *strIdPtr) {
                goto after_if1;
            }
            *strIdPtr = -1;
        } else {
            *strIdPtr = strId;
        }
        self->m_bgmSlots[self->m_currentBgm].m_bgmStrLeft = 0;
        self->m_bgmSlots[self->m_currentBgm].m_bgmStrRight = 0;
    }
after_if1:

    if (mode != 2) {
        char *base20 = (char *)self + 0x20;
        register int index PS2_REG("$3") = self->m_currentBgm;
        char *base14 = (char *)self + 0x14;
        if (seId != 0) {
            if (seId == *relative1620(base20, index * 0x24 + 0x1580)) {
                *relative1620(base20, self->m_currentBgm * 0x24 + 0x1580) = 0;
                self->m_bgmSlots[self->m_currentBgm].m_bgmSeLeft = 0;
                self->m_bgmSlots[self->m_currentBgm].m_bgmSeRight = 0;
            }
            if (seId == *relative1620(base14, self->m_currentBgm * 0xC + 0x1640)) {
                *relative1620(base14, self->m_currentBgm * 0xC + 0x1640) = 0;
                goto clear_1658;
            }
        } else {
            *relative1620(base20, index * 0x24 + 0x1580) = 0;
            self->m_bgmSlots[self->m_currentBgm].m_bgmSeLeft = 0;
            self->m_bgmSlots[self->m_currentBgm].m_bgmSeRight = 0;
            *relative1620(base14, self->m_currentBgm * 0xC + 0x1640) = 0;
        clear_1658:
            self->m_stream[self->m_currentBgm].m_left = 0;
            self->m_stream[self->m_currentBgm].m_right = 0;
        }
    }
}

extern "C" void gamSndFadeOutKept(GamSndMan *self, int mode)
{
    GamSndMessage msg;

    gamSndKeepPlaying(self, 0);
    int strId = self->m_bgmSlots[self->m_currentBgm].m_bgmStrId;
    if (strId != -1 && mode != 1) {
        msg.m_frames = 0x1E;
        msg.m_volL = 0;
        msg.m_volR = 0;
        gamSndStreamMessage(self, strId, 0x1B, &msg);
    }
    if (mode != 2) {
        int bgmSeId = self->m_bgmSlots[self->m_currentBgm].m_bgmSeId;
        if (bgmSeId != 0) {
            msg.m_frames = 0x1E;
            msg.m_volL = 0;
            msg.m_volR = 0;
            gamSndSeMessage(self, bgmSeId, 0x13, &msg);
        }
        int subSeId = self->m_stream[self->m_currentBgm].m_seId;
        if (subSeId != 0) {
            msg.m_frames = 0x1E;
            msg.m_volL = 0;
            msg.m_volR = 0;
            gamSndSeMessage(self, subSeId, 0x14, &msg);
        }
    }
    for (int i = 0; i < self->m_ambientNum; i++) {
        msg.m_frames = 0x1E;
        msg.m_volL = 0;
        msg.m_volR = 0;
        gamSndSeMessage(self, self->m_ambient[i].m_seId, 0x15, &msg);
    }
    gamSndFadeOutPlaced(self);
    self->m_stateFlg |= 1;
}

extern const int s_gamSndDefaultVolPair[2];
extern "C" void gamSndPlayKept(GamSndMan *self, int restart, int mode, int reset)
{
    GamSndMessage fade;
    int volume[2] ALIGNED(16);
    int query[2] ALIGNED(16);
    self->m_stateFlg &= ~1;
    if (self->m_currentBgm >= 0) {
        if (reset) self->m_currentBgm = 0;
        memcpy(volume, s_gamSndDefaultVolPair, sizeof(s_gamSndDefaultVolPair));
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
    if (taskIsAlive(&g_gamTaskMan, self->m_mstFade)) taskKill(&g_gamTaskMan, self->m_mstFade);
    if (taskIsAlive(&g_gamTaskMan, self->m_seFadeTask)) taskKill(&g_gamTaskMan, self->m_seFadeTask);
    if (taskIsAlive(&g_gamTaskMan, self->m_adpcmFadeTask)) taskKill(&g_gamTaskMan, self->m_adpcmFadeTask);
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
    if (scene == -1) scene = gamGetMapNo(&g_gamMan);
    WrdRoom *entry = wrdGetRoom(&g_wrdSrv, scene);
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
    item.scene = gamGetMapNo(&g_gamMan);
    item.handle = -1;
    mapConvertPos((GamMapObj *)g_gamMan.m_mapObj, 2, &item.position.x, 0);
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
extern "C" void gamSndRemoveSeAt(GamSndMan *self, unsigned int id, int scene) {
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = self->m_queue.begin();
    last = self->m_queue.end();
    while (it != last) {
        if ((*it).id == id && (scene == -1 || (*it).scene == scene)) {
            gamSndStopSe(self, (*it).id, (*it).handle);
            (*it).handle = -1;
            it = self->m_queue.erase(it);
        } else {
            ++it;
        }
    }
}
extern "C" void gamSndRemoveSeOn(GamSndMan *self, int key) {
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = self->m_queue.begin();
    last = self->m_queue.end();
    while (it != last) {
        if ((*it).zero == key) {
            gamSndStopSe(self, (*it).id, (*it).handle);
            (*it).handle = -1;
            it = self->m_queue.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" void gamSndAddStreamAt(GamSndMan *self, unsigned int id, EffVec3 *position, int scene, int flags)
{
    if (scene == -1) scene = gamGetMapNo(&g_gamMan);
    WrdRoom *entry = wrdGetRoom(&g_wrdSrv, scene);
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
    if (kind == 0) item.scene = gamGetMapNo(&g_gamMan);
    else item.scene = -1;
    register GamMapObj *world PS2_REG("$4") = soundMap(&g_gamMan);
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
extern "C" void gamSndRemoveStreamAt(GamSndMan *self, int id, int scene) {
    GamList<GamSnd3D>::iterator it;
    GamList<GamSnd3D>::iterator last;
    it = self->m_queue.begin();
    last = self->m_queue.end();
    while (it != last) {
        if ((*it).id == id && (scene == -1 || (*it).scene == scene)) {
            gamSndStreamMessage(self, id, 1, 0);
            it = self->m_queue.erase(it);
            func_001E4CBC(self, id);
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

extern "C" void gamSndClearPlaced(GamSndMan *self)
{
    self->m_queue.clearUsed();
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
        if (item->scene != gamGetMapNo(&g_gamMan)) {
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
        if (item->scene != gamGetMapNo(&g_gamMan)) {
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
    TskVec4 targetPos;
    int i;
    if (self->m_stateFlg&1) return;
    if ((int)g_gamMan.m_sysFlg2>=0) {
        int scene=gamGetMapNo(&g_gamMan);
        WrdRoom *obj=wrdGetRoom(&g_wrdSrv,scene);
        if (obj) {
            memset(nearest,0,0x10);
            GamList<GamSnd3D>::iterator it, end;
            it=self->m_queue.begin();
            end=self->m_queue.end();
            while(it!=end) {
                float distance;
                if ((*it).zero) {
                    if (!gamGetPos(&g_gamMan,(*it).zero,(float *)&targetPos) || (((*it).flags&2) && (*it).scene!=scene)) {
                        ++it;
                        continue;
                    }
                    distance=(targetPos.f[0]-position->x)+(targetPos.f[1]-position->y)+(targetPos.f[2]-position->z);
                    gamSnd3DSetRelative(self,&*it,(const TskVec4 *)&targetPos,0,distance);
                } else {
                    float x=((*it).position.x-obj->m_origin[0])-position->x;
                    float absX;
                    if(x<0.0f) absX=-x; else absX=x;
                    targetPos.f[0]=((*it).position.x-obj->m_origin[0])-position->x;
                    targetPos.f[1]=((*it).position.y-obj->m_origin[1])-position->y;
                    targetPos.f[2]=((*it).position.z-obj->m_origin[2])-position->z;
                    distance=absX;
                    gamSnd3DSetRelative(self,&*it,(const TskVec4 *)&(*it).position,(const EffVec3 *)obj->m_origin,absX);
                }
                float dx=(*it).m_relativePosition.f[0]-position->x;
                float dz;
                if ((dx<0.0f ? dx < -15000.0f : dx > 15000.0f)
                    || (dz=(*it).m_relativePosition.f[2]-position->z, dz<0.0f ? dz < -15000.0f : dz > 15000.0f)) {
                    GamSnd3D *item=&*it;
                    int handle=item->handle;
                    if(handle!=-1) {
                        if(item->flags&1) {
                            GamSndMessage msg;
                            msg.m_hnd=handle;
                            GamSndChannel *entry=&self->m_channels.m_begin[handle];
                            msg.m_startL=entry->m_left; msg.m_startR=entry->m_right; msg.m_volL=0; msg.m_volR=0; msg.m_frames=10;
                            if(taskIsAlive(&g_gamTaskMan,self->m_adpcmFadeTask)) {
                                taskKill(&g_gamTaskMan,self->m_adpcmFadeTask);
                                self->m_adpcmFadeTask=-1;
                            }
                            TskSnd *task=(TskSnd *)operator new(0xC0);
                            tskSndCtor(task,1,&msg);
                            taskAdd(&g_gamTaskMan,1,-1,1,0,(CmnITask *)task,0,&self->m_adpcmFadeTask,0x11);
                        } else gamSndStopSe(self,item->id,handle);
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
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, 0, 1);
        }
        ++it;
    }
}

extern "C" void func_001E4354(void) {
}

extern "C" int gamSndIsReady(GamSndMan *self, int id)
{
    SND_PARAM *seInfo;
    int found;

    found = gamSndFindSe(self, id, &seInfo, 1);
    if (found != 0) {
        found = gamSndIsBankLoaded(self, seInfo->m_bank,
                          seInfo->m_unk32, 1);
    }
    return found;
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

extern "C" void gamSndReadBankName(GamSndMan *self, char *name, int *outBank, int *outId)
{
    char buf[4];

    buf[0] = name[2];
    buf[1] = name[3];
    buf[2] = 0;
    *outId = atoi(buf);
    buf[2] = 0;
    buf[0] = name[0];
    buf[1] = name[1];
    *outBank = atoi(buf);
}

extern "C" void gamSndOpenBankByName(GamSndMan *self, char *name, void *buf, int size)
{
    int bank;
    int bankId;

    gamSndReadBankName(self, name, &bank, &bankId);
    gamSndOpenBank(self, bank, bankId, buf, size);
}

extern "C" void gamSndOpenBank(GamSndMan *self, int bank, int bankId, void *buf, int size)
{
    gamSndCommand(self, 0x11, 0, 0, 0, -1);
    sndOpenBank(&g_sndMan, bank, buf, size);
    self->m_bankIds[bank] = bankId;
}

extern const char D_002FD770[] __attribute__((section(".rodata"), aligned(16))) = "game/gamsnd.cpp";

INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", s_gamSndDefaultVolPair);

extern "C" void gamSndLoadBank(GamSndMan *self, char *bankName, int size) {
    char path[0x40];
    int bank;
    int bankId;
    void *buf;
    char *name;

    gamSndCommand(self, 0x11, 0, 0, 0, -1);
    FileReader reader;
    buf = g_bedMemory.alloc( 0x80040, D_002FD770, 0x616, 0, 1);
    gamSndReadBankName(self, bankName, &bank, &bankId);
    name = self->m_filename;
    strcpy(name, bankName);
    self->m_filename[4] = '.';
    self->m_filename[5] = 's';
    self->m_filename[6] = 'e';
    self->m_filename[7] = '\0';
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
    gamSndOpenBank(self, bank, bankId, buf, size);
    self->m_bankIds[bank] = bankId;
    heapFree(buf);
}


extern "C" void gamSndCloseBank(GamSndMan *self, int bank)
{
    sndCloseBank(&g_sndMan, bank);
    self->m_bankIds[bank] = -1;
}

extern "C" void gamSndCloseGameBanks(GamSndMan *self)
{
    sndStopKinds(&g_sndMan, 8);
    gamSndCloseBank(self, 0);
    gamSndCloseBank(self, 0xA);
    gamSndCloseBank(self, 0xB);
    gamSndCloseBank(self, 0xC);
    gamSndCloseBank(self, 0x1F);
    gamSndCloseBank(self, 0x20);
    gamSndCloseBank(self, 0x21);
    gamSndCloseBank(self, 0x40);
}

extern "C" void gamSndSetSeTable(GamSndMan *self, int arg1, const GamSndSETable *table)
{
    *(GamSndSETable *)self->m_seTable = *table;
}

extern "C" void gamSndSetStreamTable(GamSndMan *self, int arg1, const GamSndStreamTable *table)
{
    *(GamSndStreamTable *)self->m_streamTable = *table;
}

extern "C" int gamSndFindSe(GamSndMan *self, int id, SND_PARAM **outParam, int arg3)
{
    SND_PARAM *entry = self->m_seTable;
    if (entry == 0) {
        return 0;
    }
    int i = 1;
    if (entry->id != 0) {
        do {
            if (id == entry->id) {
                *(SND_PARAM **)outParam = entry;
                return 1;
            }
            entry++;
            if (i++ >= 0x400) {
                break;
            }
        } while (entry->id != 0);
    }
    *(SND_PARAM **)outParam = 0;
    return 0;
}

extern "C" int gamSndFindSeByName(GamSndMan *self, const char *name, SND_PARAM **outParam)
{
    SND_PARAM *entry = self->m_seTable;
    if (entry == 0) {
        return 0;
    }
    int i = 0;
    while (i++ < 0x400 && entry->id != 0) {
        if (strcmp(name, entry->name) == 0) {
            *outParam = entry;
            return 1;
        }
        entry++;
    }
    *outParam = 0;
    return 0;
}

extern "C" int gamSndGetSeIdRaw(GamSndMan *self, const char *name)
{
    SND_PARAM *entry = self->m_seTable;
    if (*name == '.' || *name == '*') {
        name++;
    }
    if (entry == 0) {
        return 0;
    }
    int i = 0;
    while (i++ < 0x400 && entry->id != -1) {
        if (strcmp(name, entry->name) == 0) {
            return entry->id;
        }
        entry++;
    }
    return 0;
}

extern "C" int gamSndGetStreamId(GamSndMan *self, const char *name)
{
    SND_PARAM *entry = self->m_streamTable;
    if (entry == 0) {
        return 0;
    }
    int i = 0;
    while (i++ < 0x384 && entry->id != -1) {
        if (strcmp(name, entry->name) == 0) {
            return entry->id;
        }
        entry++;
    }
    return 0;
}

extern "C" int gamSndSetStreamParam(GamSndMan *self, int id, SND_PARAM *streamInfo)
{
    int idx = (id % 100000) / 2;
    for (int i = 0; i < 0x384; i++, idx++) {
        if (self->m_streamTable[idx].id == -1 || idx >= 0x385) {
            idx = 0;
        }
        if (self->m_streamTable[idx].id == id) {
            streamInfo->id = id;
            self->m_streamTable[idx] = *streamInfo;
            return 1;
        }
    }
    return 0;
}

extern "C" int gamSndFindStream(GamSndMan *self, int id, SND_PARAM **outParam)
{
    int idx = (id % 100000) / 2;
    for (int i = 0; i < 0x384; i++, idx++) {
        if (self->m_streamTable[idx].id == -1 || idx >= 0x385) {
            idx = 0;
        }
        if (self->m_streamTable[idx].id == id) {
            *outParam = &self->m_streamTable[idx];
            return 1;
        }
    }
    *outParam = 0;
    return 0;
}

extern "C" int func_001E4CBC(GamSndMan *, int)
{
    return 0;
}

extern "C" void gamSndSetReverb(GamSndMan *self, int type, int left, int right)
{
    self->m_reverbLeft = left;
    self->m_reverbRight = right;
    self->m_reverbType = type;
    rxSndReverbSetType(type);
    rxSndReverbSetDepth(self->m_reverbLeft, self->m_reverbRight);
}

extern "C" int gamSndGetSeId(GamSndMan *self, const char *name)
{
    return gamSndGetSeIdRaw(self, name);
}

extern "C" void gamSndStopAll(GamSndMan *self, int stopSe)
{
    if (stopSe == 0) {
        return;
    }
    if (stopSe == 1) {
        for (int i = 0; i < 0x30; i++) {
            if (stopSe == 1) {
                GamSndChannel *chan = &self->m_channels.m_begin[i];
                if ((chan->m_seId >> 24) != 0xB) {
                    gamSndStopSe(self, chan->m_seId, chan->m_hnd);
                }
            }
        }
    }
}

extern "C" int gamSndPlaySeByName(GamSndMan *self, int name, int pan, int pos)
{
    int id;

    id = gamSndGetSeId(self, (const char *)name);
    if (id != 0) {
        return gamSndPlaySeAt(self, id, pan, (EffVec4 *)pos, 0);
    }
    return -1;
}

extern "C" int gamSndPlaySeVolumeByName(GamSndMan *self, int name, int volL, int volR, int reverb, float fparg0)
{
    int id = gamSndGetSeId(self, (const char *)name);
    if (id != 0) {
        return gamSndPlaySe(self, id, volL, volR, fparg0, reverb, 0, 0);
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
        handle = sndPlaySe(&g_sndMan, id);
        sndSeSet(&g_sndMan, handle, stack.left, stack.right, -1024.0f, 0);
    } else {
        handle = sndPlaySe(&g_sndMan, id);
        if (pan) {
            float factor = (float)stack.param->m_pan * 0.00390625f;
            stack.left = (int)((float)stack.param->m_vol * factor);
            stack.right = (int)((float)stack.param->m_vol * (1.0f - factor));
        } else { stack.left = 100; stack.right = 100; }
        sndSeSet(&g_sndMan, handle, stack.left, stack.right, -1024.0f, 0);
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

extern "C" int gamSndPlaySe(GamSndMan *self, int id, int volL, int volR, float fparg0, int reverb, int delayFrames, int flags) {
    GamSndMessage msg;
    if (delayFrames != 0) {
        msg.m_id = id;
        msg.m_volL = volL;
        msg.m_volR = volR;
        msg.m_pitch = fparg0;
        msg.m_reverb = reverb;
        int prio = g_gamTaskMan.m_base.m_stepCount + delayFrames;
        TskSnd *node = (TskSnd *)operator new(0xC0);
        tskSndCtor(node, 5, &msg);
        taskAdd(&g_gamTaskMan, 1, prio, 1, 0, (CmnITask *)node, 0, 0, 1);
        return -1;
    }
    if (soundDisabled(&D_007A320C, 1)) {
        return -1;
    }
    int idx = sndPlaySe(&g_sndMan, id);
    sndSeSet(&g_sndMan, idx, volL, volR, fparg0, reverb);
    GamSndChannels *channels = &self->m_channels;
    int off = idx * sizeof(GamSndChannel);
    ((GamSndChannel *)((char *)channels->m_begin + off))->flags = flags;
    ((GamSndChannel *)((char *)channels->m_begin + off))->m_seId = id;
    ((GamSndChannel *)((char *)channels->m_begin + off))->m_hnd = idx;
    ((GamSndChannel *)((char *)channels->m_begin + off))->m_left = volL;
    ((GamSndChannel *)((char *)channels->m_begin + off))->m_right = volR;
#ifdef ROR_ENHANCE
    ror_enhance_sound(self, id, volL, volR);
#endif
    return idx;
}

extern "C" int gamSndPlayStreamAt(GamSndMan *self, int id, int streamSlot, EffVec4 *pos, int isVoice, int flags) {
    char buf[0x40];
    int left;
    int right;
    SND_PARAM *streamInfo;
    int handle;

    snprintf(buf, 0x40, "s%06d.str", id);
    if (pos != 0) {
        if (!gamSndFindStream(self, id, &streamInfo)) {
            return -1;
        }
        EffVec4 posVec;
        posVec.x = pos->x;
        posVec.y = pos->y;
        posVec.z = pos->z;
        posVec.w = pos->w;
        gamSndCalcVolumes(self->m_mode, &posVec, streamInfo, &left, &right, 100.0f);
        handle = sndOpenStreamIn(&g_sndMan, buf, id > 0x1869F, streamSlot, (flags >> 8) & 1);
        sndSetStreamLoop(&g_sndMan, handle, 0);
        sndSetStream(&g_sndMan, handle, left, right, -1024.0f, 0);
    } else {
        handle = sndOpenStreamIn(&g_sndMan, buf, id > 0x1869F, streamSlot, (flags >> 8) & 1);
        left = 0x80;
        right = 0x80;
    }
    GamSndChannels *sub = &self->m_channels;
    int off = handle * sizeof(GamSndChannel);
    ((GamSndChannel *)((char *)sub->m_begin + off))->flags = (isVoice != 0) ? (flags | 9) : (flags | 1);
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId = id;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = handle;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = left;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = right;
    return handle;
}

extern "C" int gamSndPlayStream(GamSndMan *self, int id, int volL, int volR, int loop, int streamSlot, int flags, float fparg0)
{
    int idx = gamSndPlayStreamAt(self, id, streamSlot, 0, 0, flags);
    sndSetStream(&g_sndMan, idx, volL, volR, fparg0, 0);
    sndSetStreamLoop(&g_sndMan, idx, loop);
    GamSndChannels *sub = &self->m_channels;
    int off = idx * sizeof(GamSndChannel);
    ((GamSndChannel *)((char *)sub->m_begin + off))->flags = flags | 1;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId = id;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = idx;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = volL;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = volR;
    return idx;
}

extern "C" void gamSndSetStreamRange(GamSndMan *self, int id, int nearDist, int farDist, int nearVol, int farVol)
{
    SND_PARAM *streamInfo;
    SND_PARAM defaultInfo;

    if (gamSndFindStream(self, id, &streamInfo) != 0) {
        streamInfo->m_nearDist = nearDist;
        streamInfo->m_farDist = farDist;
        streamInfo->m_nearVol = nearVol;
        streamInfo->m_farVol = farVol;
        return;
    }
    copySoundParam(&defaultInfo, &self->m_default);
    defaultInfo.m_nearDist = nearDist;
    defaultInfo.m_farDist = farDist;
    defaultInfo.m_nearVol = nearVol;
    defaultInfo.m_farVol = farVol;
    gamSndSetStreamParam(self, id, &defaultInfo);
}

static inline GamSndChannel *channelPtr(GamSndChannel *begin, int idx)
{
    return (GamSndChannel *)((char *)begin + idx * sizeof(GamSndChannel));
}
extern "C" int gamSndStreamMessage(GamSndMan *self, unsigned int id, int cmd, GamSndMessage *msg)
{
    for (int i = 0; i < 0x30; i++) {
        GamSndChannels *channels = &self->m_channels;
        GamSndChannel *begin = channels->m_begin;
        GamSndChannel *chan = channelPtr(begin, i);
        if (!chan->isFree() && chan->m_strId != -1) {
            switch (cmd) {
            case 23:
                if (chan->m_strId == (int)id && chan->m_hnd != -1) {
                    sndPauseStream(&g_sndMan, chan->m_hnd);
                }
                break;
            case 24:
                if (chan->m_strId == (int)id && chan->m_hnd != -1) {
                    sndResumeStream(&g_sndMan, chan->m_hnd);
                }
                break;
            case 4:
                if (chan->m_strId == (int)id && chan->m_hnd != -1) {
                    sndSetStreamLoop(&g_sndMan, chan->m_hnd, (int)msg);
                }
                return 0;
            default:
            {
                GamSndChannels *chans = &self->m_channels;
                GamSndChannel *begin2 = chans->m_begin;
                GamSndChannel *targetChan = channelPtr(begin2, i);
                if (targetChan->m_strId == (int)id) {
                    if (cmd == 0x1A) {
                        return sndGetStreamState(&g_sndMan, targetChan->m_hnd) == 5;
                    }
                    int status = sndGetStreamState(&g_sndMan, targetChan->m_hnd);
                    if (status == -1) {
                        channelPtr(channels->m_begin, i)->m_strId = -1;
                    } else {
                        switch (cmd) {
                        case 1:
                        case 8:
                            sndStopStream(&g_sndMan, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd);
                            channelAt(channels, i * sizeof(GamSndChannel))->m_strId = -1;
                            channelAt(channels, i * sizeof(GamSndChannel))->m_hnd = -1;
                            if (cmd == 1) {
                                return 0;
                            }
                            break;
                        case 2:
                        case 9:
                            if (msg == 0) {
                                return 0;
                            }
                            channelAt(channels, i * sizeof(GamSndChannel))->m_right = msg->m_u00;
                            channelAt(channels, i * sizeof(GamSndChannel))->m_left = msg->m_volL;
                            sndSetStream(&g_sndMan, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd, msg->m_u00, msg->m_volL, -1024.0f, 0);
                            if (cmd == 2) {
                                return 0;
                            }
                            break;
                        case 3:
                        case 10:
                            if (msg == 0) {
                                return 0;
                            }
                            sndSetStream(&g_sndMan, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd, -0x400U, -0x400, msg->m_f00, 0);
                            if (cmd == 3) {
                                return 0;
                            }
                            break;
                        case 5:
                        case 11:
                            if (msg == 0) {
                                return 0;
                            }
                            channelAt(channels, i * sizeof(GamSndChannel))->m_right = msg->m_u00;
                            channelAt(channels, i * sizeof(GamSndChannel))->m_left = msg->m_volL;
                            sndSetStream(&g_sndMan, channelAt(channels, i * sizeof(GamSndChannel))->m_hnd, msg->m_u00, msg->m_volL, msg->m_f08, 0);
                            if (cmd == 5) {
                                return 0;
                            }
                            break;
                        case 19:
                        {
                            msg->m_u00 = id;
                            msg->m_hnd = channelAt(channels, i * sizeof(GamSndChannel))->m_hnd;
                            msg->m_startL = channelAt(channels, i * sizeof(GamSndChannel))->m_left;
                            int right = channelAt(channels, i * sizeof(GamSndChannel))->m_right;
                            msg->m_fadeMode = 0;
                            msg->m_startR = right;
                            if (taskIsAlive(&g_gamTaskMan, self->m_adpcmFadeTask) != 0) {
                                taskKill(&g_gamTaskMan, self->m_adpcmFadeTask);
                                self->m_adpcmFadeTask = -1;
                            }
                            TskSnd *tsk = (TskSnd *)operator new(0xC0);
                            tskSndCtor(tsk, 1, msg);
                            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)tsk, 0, &self->m_adpcmFadeTask, 0x11);
                            return self->m_adpcmFadeTask;
                        }
                        case 27:
                        {
                            msg->m_u00 = id;
                            msg->m_hnd = channelAt(channels, i * sizeof(GamSndChannel))->m_hnd;
                            msg->m_startL = channelAt(channels, i * sizeof(GamSndChannel))->m_left;
                            int right = channelAt(channels, i * sizeof(GamSndChannel))->m_right;
                            msg->m_fadeMode = 1;
                            msg->m_startR = right;
                            if (taskIsAlive(&g_gamTaskMan, self->m_adpcmFadeTask) != 0) {
                                taskKill(&g_gamTaskMan, self->m_adpcmFadeTask);
                                self->m_adpcmFadeTask = -1;
                            }
                            TskSnd *tsk = (TskSnd *)operator new(0xC0);
                            tskSndCtor(tsk, 1, msg);
                            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)tsk, 0, &self->m_adpcmFadeTask, 0x11);
                            return self->m_adpcmFadeTask;
                        }
                        case 21:
                        {
                            msg->m_u00 = id;
                            msg->m_hnd = channelAt(channels, i * sizeof(GamSndChannel))->m_hnd;
                            msg->m_startL = channelAt(channels, i * sizeof(GamSndChannel))->m_left;
                            int right = channelAt(channels, i * sizeof(GamSndChannel))->m_right;
                            msg->m_fadeMode = 1;
                            msg->m_startR = right;
                            TskSnd *tsk = (TskSnd *)operator new(0xC0);
                            tskSndCtor(tsk, 1, msg);
                            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)tsk, 0, 0, 1);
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

extern "C" int gamSndIsStreamOn(GamSndMan *self, int id, int handle)
{
    if (handle < 0) {
        return 0;
    }
    if (sndGetStreamState(&g_sndMan, handle) == -1) {
        return 0;
    }
    GamSndChannels *sub = &self->m_channels;
    int off = handle * sizeof(GamSndChannel);
    return ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId == id;
}

extern "C" int gamSndGetStreamIn(GamSndMan *self, int handle)
{
    if (handle < 0) {
        return -1;
    }
    if (sndGetStreamState(&g_sndMan, handle) == -1) {
        return -1;
    }
    GamSndChannels *sub = &self->m_channels;
    int off = handle * sizeof(GamSndChannel);
    return ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId;
}

extern "C" int gamSndSetStreamVolume(GamSndMan *self, int id, int handle, int volL, int volR)
{
    if (handle < 0) {
        return 0;
    }
    if (sndGetStreamState(&g_sndMan, handle) == -1) {
        return 0;
    }
    GamSndChannels *sub = &self->m_channels;
    int off = handle * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_strId != id) {
        return 0;
    }
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = volL;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = volR;
    sndSetStream(&g_sndMan, handle, volL, volR, -1024.0f, 0);
    return 1;
}

extern "C" int gamSndStopStream(GamSndMan *self, int id, int handle)
{
    if (handle < 0) {
        return 0;
    }
    if (sndGetStreamState(&g_sndMan, handle) == -1) {
        return 0;
    }
    GamSndChannels *sub = &self->m_channels;
    int off = handle * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_strId != id) {
        return 0;
    }
    sndStopStream(&g_sndMan, handle);
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_strId = -1;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = -1;
    return 1;
}

extern "C" void gamSndSetSeRange(GamSndMan *self, int id, int nearDist, int farDist, int nearVol, int farVol)
{
    int seInfo[4];

    if (gamSndFindSe(self, id, (SND_PARAM **)seInfo, 1) != 0) {
        *(short *)(seInfo[0] + 0x2A) = nearDist;
        *(short *)(seInfo[0] + 0x2C) = farDist;
        *(short *)(seInfo[0] + 0x2E) = nearVol;
        *(short *)(seInfo[0] + 0x30) = farVol;
    }
}

extern "C" int gamSndSeMessage(GamSndMan *self, unsigned int id, int cmd, GamSndMessage *msg) {
    GamSndMessage *prevMsg = 0;
    for (int i = 0; i < 0x30; i++) {
        GamSndChannels *chans = &self->m_channels;
        int offset = i * sizeof(GamSndChannel);
        GamSndChannel *chan = channelAt(chans, offset);
        if ((chan->flags & 1) == 0 && chan->m_seId != 0 && chan->m_seId == id) {
            if (sndSeGetState(&g_sndMan, chan->m_hnd) == -1) {
                channelAt(chans, offset)->m_seId = 0;
            } else {
                // The original command-6 path reads the saved pointer before case 5 sets it.
                switch (cmd) {
                case 22:
                    return 1;
                case 1:
                case 8:
                {
                    int off = i * sizeof(GamSndChannel);
                    GamSndChannel *targetChan = channelAt(chans, off);
                    if (!(targetChan->flags & 0x80)) {
                        sndSeStop(&g_sndMan, targetChan->m_hnd);
                        channelAt(chans, off)->m_seId = 0;
                        channelAt(chans, off)->m_hnd = -1;
                        channelAt(chans, off)->m_left = 0;
                        channelAt(chans, off)->m_right = 0;
                        if (cmd == 1) {
                            return 0;
                        }
                    }
                    break;
                }
                case 2:
                case 9:
                {
                    int off = i * sizeof(GamSndChannel);
                    channelAt(chans, off)->m_left = msg->m_u00;
                    channelAt(chans, off)->m_right = msg->m_volL;
                    sndSeSet(&g_sndMan, channelAt(chans, off)->m_hnd, msg->m_u00, msg->m_volL, -1024.0f, 0);
                    if (cmd == 2) {
                        return 0;
                    }
                    break;
                }
                case 3:
                case 10:
                    sndSeSet(&g_sndMan, channelAt(chans, i * sizeof(GamSndChannel))->m_hnd, -1024, -1024, msg->m_f00, 0);
                    if (cmd == 3) {
                        return 0;
                    }
                    break;
                case 5:
                case 11:
                {
                    int off = i * sizeof(GamSndChannel);
                    channelAt(chans, off)->m_right = msg->m_volL;
                    prevMsg = msg;
                    channelAt(chans, off)->m_left = msg->m_u00;
                    sndSeSet(&g_sndMan, channelAt(chans, off)->m_hnd, msg->m_u00, msg->m_volL, msg->m_f08, msg->m_reverb);
                    if (cmd == 5) {
                        return 0;
                    }
                    break;
                }
                case 6:
                case 12:
                    sndSeSet(&g_sndMan, channelAt(chans, i * sizeof(GamSndChannel))->m_hnd, -1024, -1024, -1024.0f, prevMsg->m_reverb);
                    return 0;
                case 19:
                {
                    msg->m_u00 = id;
                    int off = i * sizeof(GamSndChannel);
                    msg->m_hnd = channelAt(chans, off)->m_hnd;
                    msg->m_startL = channelAt(chans, off)->m_left;
                    msg->m_startR = channelAt(chans, off)->m_right;
                    if (taskIsAlive(&g_gamTaskMan, self->m_seFadeTask) != 0) {
                        taskKill(&g_gamTaskMan, self->m_seFadeTask);
                        self->m_seFadeTask = -1;
                    }
                    int *fadeTask = &self->m_seFadeTask;
                    TskSnd *tsk = (TskSnd *)operator new(0xC0);
                    tskSndCtor(tsk, 0, msg);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)tsk, 0, fadeTask, 0x11);
                    return *fadeTask;
                }
                case 21:
                {
                    msg->m_u00 = id;
                    int off = i * sizeof(GamSndChannel);
                    msg->m_hnd = channelAt(chans, off)->m_hnd;
                    msg->m_startL = channelAt(chans, off)->m_left;
                    msg->m_startR = channelAt(chans, off)->m_right;
                    TskSnd *tsk = (TskSnd *)operator new(0xC0);
                    tskSndCtor(tsk, 0, msg);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)tsk, 0, 0, 1);
                    return self->m_seFadeTask;
                }
                case 20:
                {
                    msg->m_u00 = id;
                    int off = i * sizeof(GamSndChannel);
                    msg->m_hnd = channelAt(chans, off)->m_hnd;
                    msg->m_startL = channelAt(chans, off)->m_left;
                    msg->m_startR = channelAt(chans, off)->m_right;
                    if (taskIsAlive(&g_gamTaskMan, self->m_altSeFadeTask) != 0) {
                        taskKill(&g_gamTaskMan, self->m_altSeFadeTask);
                        self->m_altSeFadeTask = -1;
                    }
                    int *fadeTask = &self->m_altSeFadeTask;
                    TskSnd *tsk = (TskSnd *)operator new(0xC0);
                    tskSndCtor(tsk, 0, msg);
                    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)tsk, 0, fadeTask, 0x11);
                    return *fadeTask;
                }
                case 4:
                {
                    int off = i * sizeof(GamSndChannel);
                    channelAt(chans, off)->flags |= 0x10;
                    sndSeSetLoop(&g_sndMan, channelAt(chans, off)->m_hnd, (int)msg);
                    break;
                }
                case 33:
                {
                    GamSndChannel *targetChan = channelAt(chans, i * sizeof(GamSndChannel));
                    if (targetChan->m_left == msg->m_u00 && targetChan->m_right == msg->m_volL) {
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

extern "C" int gamSndIsSeOn(GamSndMan *self, int id, int handle)
{
    if (handle < 0) {
        return 0;
    }
    GamSndChannels *sub = &self->m_channels;
    int off = handle * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_seId != id) {
        return 0;
    }
    return sndSeGetState(&g_sndMan, handle) != -1;
}

extern "C" int gamSndSetSeVolume(GamSndMan *self, int id, int handle, int volL, int volR)
{
    if (handle < 0) {
        return 0;
    }
    GamSndChannels *sub = &self->m_channels;
    int off = handle * sizeof(GamSndChannel);
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_seId != id) {
        return 0;
    }
    if (sndSeGetState(&g_sndMan, handle) == -1) {
        return 0;
    }
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = volL;
    ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = volR;
    sndSeSet(&g_sndMan, handle, volL, volR, -1024.0f, 0);
    return 1;
}

extern "C" int gamSndStopSe(GamSndMan *self, unsigned int id, int handle)
{
    register int scaled PS2_REG("$2") = handle * 5;
    int off = scaled << 3;
    GamSndChannels *sub = &self->m_channels;
    if (handle < 0) {
        return 0;
    }
    if (((GamSndChannel *)((char *)sub->m_begin + off))->m_seId != id) {
        return 0;
    }
    if (sndSeGetState(&g_sndMan, handle) == -1) {
        return 0;
    }
    sndSeStop(&g_sndMan, handle);
    register int result PS2_REG("$2") = 1;
    {
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_left = 0;
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_right = 0;
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_seId = 0;
        ((GamSndChannel *)((char *)sub->m_begin + off))->m_hnd = -1;
    }
    return result;
}

extern "C" void gamSndClearChannels(GamSndMan *self, int mode) {
    GamSndChannel def;
    int i;
    switch (mode) {
    case 0:
        for (i = 0; i < 0x30; i++) {
            GamSndChannel *chan = self->m_channels.m_begin + i;
            *chan = def;
        }
        break;
    case 1:
        for (i = 0; i < 0x30; i++) {
            GamSndChannel *chan = self->m_channels.m_begin + i;
            if ((chan->flags & 1) == 0) {
                *chan = def;
            }
        }
        break;
    case 2:
        for (i = 0; i < 0x30; i++) {
            if (!self->m_channels.m_begin[i].isFree()) {
                self->m_channels.m_begin[i] = def;
            }
        }
        break;
    }
}

extern "C" void rxSndSetMasterVolume(int,int);
extern "C" void rxSndSeSetMasterVolume(int,int);
extern "C" void rxSndAdpcmSetMasterVolume(int,int);
extern "C" int gamApplySetting(GamMan *, unsigned int, int);
extern "C" void gamSndCommand(GamSndMan *self, int cmd, int leftVal, int rightVal, int frames, int bank) {
    GamSndMessage msg;

    switch (cmd) {
    case 13: {
        if (frames == 0) {
            g_sndMan.m_masterLeft = leftVal;
            g_sndMan.m_masterRight = rightVal;
            rxSndSetMasterVolume(leftVal, rightVal);
            self->m_masterLeft = leftVal;
            self->m_masterRight = rightVal;
            return;
        }
        GamTaskMan *man = &g_gamTaskMan;
        msg.m_startL = self->m_masterLeft;
        msg.m_startR = self->m_masterRight;
        msg.m_volL = leftVal;
        msg.m_volR = rightVal;
        msg.m_frames = frames;
        if (taskIsAlive(man, self->m_mstFade) != 0) {
            taskKill(man, self->m_mstFade);
            self->m_mstFade = -1;
        }
        TskSnd *task = (TskSnd *)operator new(0xC0);
        tskSndCtor(task, 2, &msg);
        taskAdd(man, 1, -1, 1, 0, (CmnITask *)task, 0, &self->m_mstFade, 0x11);
        break;
    }
    case 14: {
        self->m_seLeft = leftVal;
        self->m_seRight = rightVal;
        int level;
        gamApplySetting(&g_gamMan, 5, (int)&level);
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
        leftVal = (int)((float)leftVal * rate);
        rightVal = (int)((float)rightVal * rate);
        if (rightVal <= 10) rightVal = 10;
        if (leftVal <= 10) leftVal = 10;
        if (frames == 0) {
            rxSndSeSetMasterVolume(leftVal, rightVal);
            return;
        }
        GamTaskMan *man = &g_gamTaskMan;
        msg.m_startL = self->m_seLeft;
        msg.m_startR = self->m_seRight;
        msg.m_volL = leftVal;
        msg.m_volR = rightVal;
        msg.m_frames = frames;
        if (taskIsAlive(man, self->m_seFadeTask) != 0) {
            taskKill(man, self->m_seFadeTask);
            self->m_seFadeTask = -1;
        }
        TskSnd *task = (TskSnd *)operator new(0xC0);
        tskSndCtor(task, 3, &msg);
        taskAdd(man, 1, -1, 1, 0, (CmnITask *)task, 0, &self->m_seFadeTask, 0x11);
        break;
    }
    case 15: {
        self->m_adpcmLeft = leftVal;
        self->m_adpcmRight = rightVal;
        int level;
        gamApplySetting(&g_gamMan, 4, (int)&level);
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
        leftVal = (int)((float)leftVal * rate);
        rightVal = (int)((float)rightVal * rate);
        if (rightVal <= 10) rightVal = 10;
        if (leftVal <= 10) leftVal = 10;
        if (frames == 0) {
            rxSndAdpcmSetMasterVolume(leftVal, rightVal);
            return;
        }
        GamTaskMan *man = &g_gamTaskMan;
        msg.m_startL = self->m_adpcmLeft;
        msg.m_startR = self->m_adpcmRight;
        msg.m_volL = leftVal;
        msg.m_volR = rightVal;
        msg.m_frames = frames;
        if (taskIsAlive(man, self->m_adpcmFadeTask) != 0) {
            taskKill(man, self->m_adpcmFadeTask);
            self->m_adpcmFadeTask = -1;
        }
        TskSnd *task = (TskSnd *)operator new(0xC0);
        tskSndCtor(task, 4, &msg);
        taskAdd(man, 1, -1, 1, 0, (CmnITask *)task, 0, &self->m_adpcmFadeTask, 0x11);
        break;
    }
    case 16:
        sndStopKinds(&g_sndMan, 9);
        gamSndClearChannels(self, 0);
        break;
    case 17:
        sndStopKinds(&g_sndMan, 8);
        gamSndClearChannels(self, 1);
        break;
    case 18:
        sndStopKinds(&g_sndMan, 1);
        gamSndClearChannels(self, 2);
        break;
    case 25:
        sndStopKinds(&g_sndMan, 9);
        sndCloseBank(&g_sndMan, bank);
        break;
    case 28:
        if (leftVal < 0) {
            leftVal = 0;
        } else if (leftVal > 100) {
            leftVal = 100;
        }
        self->m_placedVolScale = (float)leftVal / 100.0f;
        break;
    case 29:
        gamSndKeepPlaying(self, leftVal);
        break;
    case 30:
        gamSndPlayKept(self, 1, leftVal, 0);
        break;
    case 31:
        gamSndKeepPlaying(self, leftVal);
        self->m_stateFlg |= 0x400;
        break;
    case 32:
        gamSndPlayKept(self, 1, leftVal, 0);
        self->m_stateFlg &= ~0x400;
        break;
    }
}

extern "C" int gamSndIsVoiceOn(GamSndMan *self)
{
    for (int i = 0; i < 0x30; i++) {
        GamSndChannel *chan = &self->m_channels.m_begin[i];
        if (!chan->isFree() && (chan->flags & 8)) {
            if (chan->m_strId != -1 && sndGetStreamState(&g_sndMan, chan->m_hnd) != -1) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" float gamSndGetEarVolume(GamSndPan *pan)
{
    float mat[4][4];
    char vec[0x10];

    i3dVuIdentityMatrix(mat);
    i3dVuRotateY(mat, mat, pan->m_angle);
    i3dVuRotateZxy(mat, mat, (const float *)pan->m_direction);
    i3dVuSubtractVector((float *)vec, (const float *)pan->m_source, (const float *)pan->m_position);
    i3dVuNormalizeVector((float *)vec, (const float *)vec);
    return ((i3dVecDot(mat[2], (const float *)vec) + 1.0f) * 0.5f * 0.7f) + 0.3f;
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
        const GamMan *game = &g_gamMan;
        vu0CopyVector(delta.f, game->m_pcPos);
        memcpy(&pos, &delta, sizeof(EffVec3));
        vu0CopyVector(delta.f, game->m_pcRot);
        memcpy(&dir, &delta, sizeof(EffVec3));
    }
    i3dVuSubtractVector((float *)&delta, (const float *)source, (const float *)&pos);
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
    GamTaskNode *node = head4;
    while (node != 0) {
        GamTaskNode *cur = node;
        node = node->next;
        taskDelete(this, cur);
    }
    node = head0;
    while (node != 0) {
        GamTaskNode *cur = node;
        node = node->next;
        taskDelete(this, cur);
    }
}

extern "C" void taskInsert(GamTaskMan *self, GamTaskNode *newNode)
{
    GamTaskNode *cur = self->head0;
    if (cur == 0) {
        newNode->next = 0;
        self->head0 = newNode;
        return;
    }
    if (cur->prio > newNode->prio) {
        newNode->next = cur;
        self->head0 = newNode;
        return;
    }
    GamTaskNode *prev = cur;
    while (prev != 0) {
        GamTaskNode *next = prev->next;
        if (next == 0) {
            newNode->next = 0;
            prev->next = newNode;
            return;
        }
        if (next->prio > newNode->prio) {
            newNode->next = next;
            prev->next = newNode;
            break;
        }
        prev = next;
    }
}

extern "C" void func_001E71F4(void) {
}

extern "C" int taskAdd(GamTaskMan *self, int arg1, int prio, int interval, int duration, CmnITask *obj, void *execParam, int *outId, int flags)
{
    if (prio == -1) {
        prio = self->m_base.m_stepCount;
    }
    GamTaskNode *node = (GamTaskNode *)operator new(sizeof(GamTaskNode));
    if (node == 0) {
        return 0;
    }
    node->obj = obj;
    node->next = self->head4;
    node->state = 0;
    node->flags = flags;
    node->id = self->m_nextId++;
    if (outId != 0) {
        node->m_unk10 = outId;
        *outId = node->id;
    }
    taskNoteId(self, node->id);
    node->m_execParam = execParam;
    node->m_unk20 = obj->get_task_type();
    node->m_interval = interval;
    node->m_unk24 = prio;
    if (duration == 0) {
        node->m_endPrio = 0;
    } else {
        node->m_endPrio = prio + duration - 1;
    }
    node->prio = prio;
    obj->init();
    taskInsert(self, node);
    return 1;
}

extern "C" void taskCallPause(GamTaskMan *self, GamTaskNode *node, int paused)
{
    int taskType = node->obj->get_task_type();
    if ((taskType == 0x10 || taskType == 5 || taskType == 0x13 || taskType == 0x14) && node->state != paused) {
        if (paused == 1) {
            node->obj->pause(1);
        } else if (paused == 0) {
            node->obj->pause(0);
        }
    }
}

extern "C" void taskPause(GamTaskMan *self, int id, int paused)
{
    if (id != -1) {
        GamTaskNode *node = self->head0;
        while (node != 0) {
            if (node->id == id) {
                taskCallPause(self, node, paused);
                node->state = paused;
                break;
            }
            node = node->next;
        }
    }
}

extern "C" void taskPauseTypes(GamTaskMan *self, int *types, int paused)
{
    for (GamTaskNode *node = self->head0; node != 0; node = node->next) {
        for (int *typePtr = types; *typePtr != -1; typePtr++) {
            if (node->obj->get_task_type() == *typePtr && node->state != 2) {
                taskCallPause(self, node, paused);
                node->state = paused;
            }
        }
    }
}

extern "C" void taskPauseAll(GamTaskMan *self, int paused)
{
    for (GamTaskNode *node = self->head0; node != 0; node = node->next) {
        int taskType = node->obj->get_task_type();
        if ((node->obj == 0 || (taskType != 1 && taskType != 0x12 && taskType != 2 && taskType != 7 && taskType != 0xF && taskType != 0x17 && taskType != 0x11 && taskType != 5)) && node->state != 2) {
            taskCallPause(self, node, paused);
            node->state = paused;
        }
    }
}

extern "C" void taskKillAll(GamTaskMan *self)
{
    for (GamTaskNode *node = self->head0; node != 0; node = node->next) {
        int taskType = node->obj->get_task_type();
        if (node->obj == 0 || (taskType != 1 && taskType != 2 && taskType != 3 && taskType != 0x11)) {
            node->state = 2;
        }
    }
}

extern "C" void taskForgetNode(GamTaskMan *self, GamTaskNode *node)
{
    if (node != 0) {
        taskForgetId(self, node->id);
    }
}

extern "C" int taskKillNow(GamTaskMan *self, int id)
{
    GamTaskNode *node = self->head0;
    int killed = 0;
    while (node != 0) {
        if (node->id == id && node->state != 2) {
            node->state = 2;
            taskForgetNode(self, node);
            killed = 1;
            break;
        }
        node = node->next;
    }
    return killed;
}

extern "C" void taskKill(GamTaskMan *self, int id)
{
    if (id != -1 && taskKillNow(self, id) == 0) {
        for (int *entry = self->arr; entry != self->end; entry++) {
            if (*entry == id) {
                return;
            }
        }
        *self->end = id;
        self->end++;
    }
}

extern "C" void taskKillType(GamTaskMan *self, int taskType)
{
    GamTaskNode *node = self->head0;
    while (node != 0) {
        if (node->state != 2) {
            CmnITask *obj = node->obj;
            if (obj != 0 && taskType == obj->get_task_type()) {
                taskEnd(self, node);
                node->state = 2;
                taskForgetNode(self, node);
            }
        }
        node = node->next;
    }
}

extern "C" void taskKillNoted(GamTaskMan *self)
{
    GamTaskNode *node = self->head0;
    while (node != 0 && self->end != self->arr) {
        int *idPtr = self->arr;
        if (node->state != 2) {
            do {
                if (node->id == *idPtr) {
                    taskEnd(self, node);
                    node->state = 2;
                    if (--self->end == self->arr) {
                        return;
                    }
                }
                idPtr++;
            } while (idPtr < self->end);
        }
        node = node->next;
    }
}

extern "C" void func_001E7908(void) {
}

// Stops (taskKill) every task whose type is in arg1, a list ended by
// -1. Its caller also passes the list's length, which it does not use.
extern "C" void taskKillTypes(GamTaskMan *self, int *types, int theCount)
{
    GamTaskNode *node = self->head0;
    while (node != 0) {
        GamTaskNode *next = node->next;
        for (int *typePtr = types; *typePtr != -1; typePtr++) {
            if (node->obj->get_task_type() == *typePtr) {
                taskKill(self, node->id);
            }
        }
        node = next;
    }
}

extern "C" CmnITask *taskFind(GamTaskMan *self, int id)
{
    GamTaskNode *node = self->head4;

    while (node != 0) {
        if (node->id == id) {
            return node->obj;
        }
        node = node->next;
    }
    node = self->head0;
    while (node != 0) {
        if (node->id == id) {
            return node->obj;
        }
        node = node->next;
    }
    return 0;
}

extern "C" void gamTaskSyncStepTime(GamTaskBase *);
extern "C" void gamStepPause(GamMan *);
extern "C" int taskStep(GamTaskMan *self)
{
    GamTaskBase *base = &self->m_base;
    GamTaskNode *retired = 0;
    GamTaskNode *current = 0;
    gamTaskSyncStepTime(base);
    self->end = self->arr;
    GamTaskNode *readyNode = self->head0;
    current = readyNode;
    if (readyNode != 0) {
        if ((unsigned int)base->m_stepCount >= readyNode->prio) {
            self->head0 = readyNode->next;
            readyNode->next = 0;
            current = readyNode;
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
    gamStepPause(&g_gamMan);
    return 0;
}

extern "C" void taskDelete(GamTaskMan *self, GamTaskNode *node)
{
    taskForgetNode(self, node);
    if (node->obj != 0) {
        node->obj->term();
        if (node->flags & 1) {
            operator delete(node->obj);
            node->flags &= ~1;
        }
        node->obj = 0;
    }
    memset(node, 0, 0x40);
    operator delete(node);
}

extern "C" void taskEnd(GamTaskMan *self, GamTaskNode *node)
{
    taskForgetNode(self, node);
    if (node->obj != 0) {
        node->obj->term();
        if (node->flags & 1) {
            operator delete(node->obj);
            node->flags &= ~1;
        }
        node->obj = 0;
    }
}

extern "C" int taskIsAlive(GamTaskMan *self, int id)
{
    if (id == -1) {
        return 0;
    }
    for (int i = 0; i < 0x100 && self->m_history[i] != -1; i++) {
        if (self->m_history[i] == id) {
            return 1;
        }
    }
    return 0;
}

extern "C" void taskForgetId(GamTaskMan *self, int id)
{
    if (id == -1) {
        return;
    }
    for (int i = 0; i < 0x100 && self->m_history[i] != -1; i++) {
        if (self->m_history[i] == id) {
            self->m_history[i] = -2;
        }
    }
}

extern "C" void taskNoteId(GamTaskMan *self, int id)
{
    if (id == -1) {
        return;
    }
    int i;
    for (i = 0; i < 0x100 && self->m_history[i] != -1; i++) {
        if (self->m_history[i] == id) {
            return;
        }
    }
    if (i < 0xFE) {
        self->m_history[i] = id;
        self->m_history[i + 1] = -1;
    }
}

int TskTest::exec(int, int, void *)
{
    return 0;
}

TskLogger::TskLogger(int chrId)
{
    m_unk04 = chrId;
    m_unk08 = gamGetChrID(&g_gamMan, (unsigned int)chrId);
}

int TskLogger::exec(int, int, void *)
{
    char debugBuffer[16];
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", D_002FD900);
INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", D_002FD910);
INCLUDE_RODATA("asm/nonmatchings/game/gamsnd", D_002FD920);
