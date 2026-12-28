#include "include_asm.h"
#include "vtable.h"
#include "snd/sndman.h"
#include "unk/mnuBase.h"
#include "bed/bedpfh.h"
#include "bed/bedpad.h"
#include "bed/bedmemory.h"
#include "dog/dogtexinfo.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
#include "unk/00106658.h"
#include "sdk/stdio.h"
#include "game/gamman.h"
#include "unk/0020ED9C.h"
#include "game/gamstat.h"
#include "unk/WrdSrv.h"
#include "msg/msgman.h"
#include "utl/filereader.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#define SHOWN(text) ror_text(text)
#else
#define SHOWN(text) text
#endif
extern "C" void mnuBaseSetCamera(MnuBase *, float, float);
extern "C" void mnuBaseHoldNoise(MnuBase *);
extern "C" void mnuBaseAllocSlots(MnuBase *, int, int, int, int, int);
extern "C" int gamLookUpItem(GamMan *, int, int, int);

extern int D_002F80F0;
struct PBookPageLabel { char text[3]; };
extern "C" void pbookTurnPaper(MnuPBook *, int, int);
#line 43
static inline int PBookButton(unsigned int buttons, int bit)
{
    return (buttons >> bit) & 1;
}
struct PBookMapCoords { float v[8]; };
struct PBookMapTable { PBookMapCoords row[13]; };
extern PBookMapTable D_002F7DC0;
struct GamMapObj;
extern "C" int mapGetFloor(GamMapObj *);
extern "C" int gamGetMapNo(GamMan *);
static inline int PBookMapObject(int game)
{
    return (int)((GamMan *)game)->m_mapObj;
}
extern "C" void pbookSetPaperTex(MnuPBook *, int, int, int);
extern "C" int mnuBaseHasTexture(MnuBase *, int);
extern "C" void mnuBasePutNoiseBack(MnuBase *);
extern "C" void mnuBaseCtor(MnuBase *);
extern "C" void msgWinCtor(MnuMsgWin *);
#ifdef TARGET_PC
extern int _vt$6MnuMap;
extern int _vt$8MnuPBook;
#endif
struct PBookHdr {
    int unk00;
    int unk04;
    unsigned short unk08;
};
struct PBookItem {
    int pad[7];
    int m_texIdx;
};
struct PBookElem10 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
};
struct PBookElem20 {
    char *unk00;
    int pad[7];
};
extern "C" void mnuMapGetViewSize(MnuMap *, float *);
extern "C" void mnuBaseBindAnim(MnuBase *, int, int);
extern "C" void mnuMapLoad(MnuMap *);
struct MnuTexCtx {
    int m_unk00;
    int m_unk04;
    int m_unk08;
};
extern "C" void mnuBaseFree(int, int);
// Translated mechanically from m2c drafts: only what matches byte for byte.
struct PBookHeap;
extern PBookHeap *D_0029BFB4;
extern int D_0029C0F8;


extern "C" void __6MnuMap(MnuMap *arg0)
{
    register MnuMap *self PS2_REG("$16") = arg0;
    register char *p PS2_REG("$17") = (char *)self->m_msgWin;
    int i = 1;
    mnuBaseCtor(self);
    SET_VTABLE(self, 0x10C, &_vt$6MnuMap);
    do {
        msgWinCtor((MnuMsgWin *)p);
        p += 0x3BC;
        i -= 1;
    } while (i != -1);
    self->m_type = 4;
    __builtin_memcpy(self->m_rpkPath, "data/mnurpk/mnumap.rpk", 0x17);
    asm volatile("" ::: "memory");
    self->m_titleWinId = i;
    self->m_iconWinId = i;
}

extern "C" void term__6MnuMap(MnuMap *);




extern "C" void dtor_6MnuMap(char *arg0, int arg1)
{
    char *start = (char *)((MnuMap *)arg0)->m_msgWin;
    SET_VTABLE(arg0, 0x10C, &_vt$6MnuMap);
    term__6MnuMap((MnuMap *)arg0);
    if (start != 0) {
        char *p = (char *)((MnuMap *)arg0)->m_msgWin + sizeof(((MnuMap *)arg0)->m_msgWin);
        if (start != p) {
            do {
                p -= 0x3BC;
                msgWinDtor((MsgWin *)p, 2);
            } while (start != p);
        }
    }
    dtor_7mnuBase((MnuBase *)arg0, 0);
    if (arg1 & 1) {
        return __builtin_delete(arg0);
    }
}

extern "C" void init__6MnuMapi(MnuMap *arg0, int arg1)
{
    mnuBaseAllocSlots((MnuPBook *)arg0, arg1, 0x1B, 0, 0, 0x1A);
    arg0->m_state = 0;
    arg0->vfunc10();
    mnuMapLoad((MnuMap *)arg0);
}

extern "C" void term__6MnuMap(MnuMap *arg0)
{
    int temp_v0;

    temp_v0 = arg0->m_titleWinId;
    if (temp_v0 != -1) {
        sceneCloseWindow((MagScene *)arg0->m_scene, temp_v0);
        arg0->m_titleWinId = -1;
    }
    mnuBasePutNoiseBack(reinterpret_cast<MnuBase *>(arg0));
    msgWinCloseAll((MsgWin *)arg0->m_msgWin);
    term__7mnuBase(arg0);
}


#include "game/gamtrg.h"   // GamMapMarker
#include "sdk/vu0copy.h"
#include "mag/magscenewin.h"
extern "C" int mapGetMarkers(GamMapObj *, int, GamMapMarker *);
extern "C" void sceneGetWindowCharH(MagScene *, int, int *);
extern "C" void mnuMapWorldToPicture(int, float *);
extern "C" void mnuMapClampView(MnuMap *, float *);
extern "C" int mnuMapStepTiles(MnuMap *);
extern MnuMapEntry D_0029BFB8[];

static inline void getPcPos(GamMan *g, float *dst) { vu0CopyVector(dst, g->m_pcPos); }
static inline void getPcRot(GamMan *g, float *dst) { vu0CopyVector(dst, g->m_pcRot); }
static inline void getDogPos(GamMan *g, float *dst) { vu0CopyVector(dst, g->m_dogPos); }

extern "C" void mnuMapLoad(MnuMap *self)
{
    GamMapMarker markers[0x80];
    float pos[4] __attribute__((aligned(16)));
    int height;
    GamMan *game = &D_007812C0;
    GamMapObj *mapObj = (GamMapObj *)game->getMapObjPtr();
    WrdRoom *room = wrdGetRoom(&D_00298EE0, gamGetMapNo(game));

    self->m_prevViewX = self->m_prevViewY = 0.0f;
    self->m_animLen = 1;
    self->m_animFrame = 1;
    self->m_flags |= 2;
    self->m_barFrame = -1;
    self->m_fadeFrame = 0;
    self->m_fadeDir = 0;
    self->m_unk140 = 0;
    int area = gamGetPlaceNo(game);
    int floor = mapGetFloor(mapObj);
    if (room->m_floorPlace[0] == 0) {
        floor = 0;
    }
    for (self->m_hereEntry = D_0029BFB8; self->m_hereEntry->m_room != -1; self->m_hereEntry++) {
        if (self->m_hereEntry->m_room == area && self->m_hereEntry->m_floor == floor) {
            break;
        }
    }
    self->m_curEntry = self->m_hereEntry;
    if (self->m_curEntry->m_room == -1) {
        self->m_flags |= 0x01000000;
    }
    self->m_mapW = self->m_curEntry->m_tileCount << 7;
    self->m_mapH = 0x200;
    int count = mapGetMarkers(mapObj, self->m_curEntry->m_floor, markers);
    self->m_dogX = self->m_dogY = self->m_pcX = self->m_pcY = -100000.0f;
    if (!(self->m_flags & 0x01000000)) {
        GamMapMarker *marker = markers;
        for (int i = 0; i < count; i++, marker++) {
            if (marker->m_kind == 1) {
                getPcPos(&D_007812C0, pos);
                mnuMapWorldToPicture((int)self, pos);
                self->m_pcX = pos[0];
                self->m_pcY = pos[2];
            } else if (marker->m_kind == 2) {
                getDogPos(&D_007812C0, pos);
                mnuMapWorldToPicture((int)self, pos);
                self->m_dogX = pos[0];
                self->m_dogY = pos[2];
            }
        }
        getPcRot(&D_007812C0, pos);
        self->m_pcRot = pos[1] + 3.1415925f;
        while (self->m_pcRot < -3.1415925f) {
            self->m_pcRot += 6.283185f;
        }
        while (self->m_pcRot >= 3.1415925f) {
            self->m_pcRot -= 6.283185f;
        }
    }
    float *view = &self->m_viewX;
    mnuMapGetViewSize(self, view);
    view[0] = self->m_pcX - view[0] * 0.5f;
    self->m_viewY = self->m_pcY - self->m_viewY * 0.5f;
    mnuMapClampView(self, view);
    if (!(self->m_flags & 0x01000000)) {
        height = 0;
        self->m_titleWinId = sceneOpenWindow((MagScene *)self->m_scene, 0x100, 0x20, 0, -1);
        int width = sceneGetTextWidth((MagScene *)self->m_scene, self->m_titleWinId, room->m_strings[2]);
        sceneGetWindowCharH((MagScene *)self->m_scene, self->m_titleWinId, &height);
        sceneSetWindowPos((MagScene *)self->m_scene, self->m_titleWinId, (0x200 - width) / 2, 0x188 - height, 0x7FFF);
        sceneSetWindowSize((MagScene *)self->m_scene, self->m_titleWinId, 0x100, 0x20);
        sceneSetWindowTexRect((MagScene *)self->m_scene, self->m_titleWinId, 0, 0, 0x100, 0x20);
        sceneSetPageAlpha((MagScene *)self->m_scene, self->m_titleWinId, 1);
        sceneSetPageBgColor((MagScene *)self->m_scene, self->m_titleWinId, 0);
        sceneClearPage((MagScene *)self->m_scene, self->m_titleWinId);
        sceneHideWindow((MagScene *)self->m_scene, self->m_titleWinId, 1);
        ((MagScene *)self->m_scene)->drawWindowText(self->m_titleWinId, 0, 0, (int)SHOWN(room->m_strings[2]), 0);
    }
    if (self->m_flags & 0x01000000) {
        char *text = (char *)markers;
        strcpy(text, "N O     M A P");
        height = 0;
        self->m_titleWinId = sceneOpenWindow((MagScene *)self->m_scene, 0x100, 0x20, 0, -1);
        int width = sceneGetTextWidth((MagScene *)self->m_scene, self->m_titleWinId, text);
        sceneGetWindowCharH((MagScene *)self->m_scene, self->m_titleWinId, &height);
        sceneSetWindowPos((MagScene *)self->m_scene, self->m_titleWinId, (0x200 - width) / 2, 0xF0 - height / 2, 0x7FFF);
        sceneSetWindowSize((MagScene *)self->m_scene, self->m_titleWinId, 0x100, 0x20);
        sceneSetWindowTexRect((MagScene *)self->m_scene, self->m_titleWinId, 0, 0, 0x100, 0x20);
        sceneSetPageAlpha((MagScene *)self->m_scene, self->m_titleWinId, 1);
        sceneSetPageBgColor((MagScene *)self->m_scene, self->m_titleWinId, 0);
        sceneClearPage((MagScene *)self->m_scene, self->m_titleWinId);
        sceneHideWindow((MagScene *)self->m_scene, self->m_titleWinId, 1);
        ((MagScene *)self->m_scene)->drawWindowText(self->m_titleWinId, 0, 0, (int)text, 0);
    }
    mnuBaseRequestFile(self, "map01_tcc.tm2", 4, 0);
    mnuBaseRequestFile(self, "map_bg_tcc.tm2", 4, 1);
    mnuMapStepTiles(self);
}

extern "C" void mnuMapStart(MnuMap *arg0) throw()
{
    mnuBaseSetCamera(arg0, 256.0f, 1.57079616189003f);
    mnuBaseHoldNoise(arg0);
}

extern "C" void mnuBaseStepLoading(MnuBase *);
extern "C" void mnuBaseCancelAll(MnuBase *);
extern "C" void mnuMapStart(MnuMap *) throw();
// mnuBaseHasTexture again by an asm label: called by its own name (defined above),
// the first test below compiles to beq where the game has beql.
extern "C" int Map05_Xiii_mnuBaseHasTexture(MnuMap *, int) asm("mnuBaseHasTexture");
extern "C" int mnuMapStepTiles(MnuMap *);
extern "C" int mnuMapIsHereShown(MnuMap *);
extern "C" void mnuBaseFreeTexture(MnuBase *, int);
extern "C" int mapRun(MnuMap *, BedPad *);
extern "C" void mnuMapClampView(MnuMap *, float *);
extern "C" void mnuMapShowIcons(MnuMap *, int);
static inline bool Map05Ready(int object) { return getFadeState((MagScene *)object) >= 5; }
extern "C" int exec__6MnuMapP6BedPad(MnuMap *arg0, BedPad *arg1)
{
    float baseX;
    float baseY;
    int temp_a0;
    register int temp_v0 PS2_REG("$2");
    register int temp_v1 PS2_REG("$3");
    int temp_v1_3;
    int temp_v1_4;
    int temp_v1_6;
    int temp_v1_7;
    int var_a0;
    int var_s1;
    int var_s2;
    unsigned int temp_v1_2;
    unsigned int temp_v1_5;
    unsigned int var_v0_2;
    int transitionDir;
    MnuMapEntry *var_v0_3;

    temp_v1 = arg0->m_animFrame;
    temp_a0 = arg0->m_animLen;
    var_s2 = 0;
    if (temp_v1 < temp_a0) {
        temp_v0 = temp_v1 + 1;
        asm("" : "+r"(temp_v0));
        arg0->m_animFrame = temp_v0;
        if (temp_v0 == temp_a0) {
            arg0->m_flags = arg0->m_flags & 0xFFF9FFFD;
        }
    }
    temp_v1_2 = (unsigned int)arg0->m_barFrame;
    if (temp_v1_2 < 0x12U) {
        arg0->m_barFrame = (int)(temp_v1_2 + 1);
    }
    temp_v1_3 = arg0->m_fadeDir;
    if (temp_v1_3 != 0) {
        var_a0 = 0xF;
        temp_v1_4 = arg0->m_fadeFrame + temp_v1_3;
        arg0->m_fadeFrame = temp_v1_4;
        if (temp_v1_4 < 0x10) {
            var_a0 = (temp_v1_4 < 0) ? 0 : temp_v1_4;
        }
        arg0->m_fadeFrame = var_a0;
        if ((unsigned int)(var_a0 - 1) >= 0xEU) {
            arg0->m_fadeDir = 0;
        }
    }
    mnuBaseStepLoading(arg0);
    temp_v1_5 = (unsigned int)arg0->m_state;
    arg0->m_drawState = (int)temp_v1_5;
    switch (temp_v1_5) {
    case 0:
        if (Map05Ready(arg0->m_scene)) {
            arg0->m_state = 1;
        }
        break;
    case 1:
        if (Map05_Xiii_mnuBaseHasTexture(arg0, 1) != 0) {
            if (Map05_Xiii_mnuBaseHasTexture(arg0, 0) != 0) {
                mnuMapStart(arg0);
                requestFadeIn((MagScene *)arg0->m_scene, 0xF, 7, 0);
                arg0->m_barFrame = 0;
                sndPlaySe(&D_007B2580, 5);
                arg0->m_state = 2;
                break;
            }
        } else {
            break;
        }
        break;
    case 2:
        if (Map05Ready(arg0->m_scene)) {
            if (arg0->m_barFrame >= 0x12) {
                if (arg0->m_resUsed == 0) {
                    transitionDir = 1;
                    var_v0_2 = 3;
                    goto block_48;
                }
                break;
            }
        }
        break;
    case 3:
        if (arg0->m_fadeDir == 0) {
            sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_titleWinId, 0);
            msgWinOpenAll((MsgWin *)arg0->m_msgWin);
            mnuMapShowIcons(arg0, 1);
            int flags = arg0->m_flags & ~2;
            arg0->m_state = 4;
            arg0->m_flags = flags;
        }
        break;
    case 4:
        if (mapRun(arg0, arg1) == 0) {
            requestFadeOut((MagScene *)arg0->m_scene, 0xF, 7, 0);
            sndPlaySe(&D_007B2580, 2);
            sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_titleWinId, 1);
            mnuMapShowIcons(arg0, 0);
            arg0->m_state = 5;
        }
        break;
    case 5:
        if (Map05Ready(arg0->m_scene)) {
            arg0->m_state = 0xA;
        }
        break;
    case 6:
        mnuBaseCancelAll(arg0);
        sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_titleWinId, 1);
        arg0->m_fadeDir = -1;
        arg0->m_state = 7;
        break;
    case 7:
        if (arg0->m_fadeFrame == 0) {
            if (arg0->m_resUsed == 0) {
                temp_v1_6 = arg0->m_flags;
                if (temp_v1_6 & 0x200000) {
                    baseX = arg0->m_pcX;
                    baseY = arg0->m_pcY;
                    register float *position PS2_REG("$5") = &arg0->m_viewX;
                    if (!(temp_v1_6 & 0x10000)) {
                        *position = baseX - 384.0f;
                        arg0->m_viewY = baseY - 256.0f;
                    } else {
                        *position = baseX - 192.0f;
                        arg0->m_viewY = baseY - 128.0f;
                    }
                    mnuMapClampView(arg0, position);
                } else {
                    var_s1 = 0;
                    if (arg0->m_curEntry->m_tileCount > 0) {
                        do {
                            mnuBaseFreeTexture(arg0, var_s1 + 2);
                            var_s1 += 1;
                        } while (var_s1 < arg0->m_curEntry->m_tileCount);
                    }
                    temp_v1_7 = arg0->m_flags;
                    if (temp_v1_7 & 0x80000) {
                        var_v0_3 = arg0->m_curEntry + 1;
                    } else if (temp_v1_7 & 0x100000) {
                        var_v0_3 = arg0->m_curEntry - 1;
                    } else {
                        goto page_unchanged;
                    }
                    arg0->m_curEntry = var_v0_3;
page_unchanged:;
                }
                mnuMapStepTiles(arg0);
                arg0->m_state = 8;
                break;
            }
        }
        break;
    case 8:
        if (arg0->m_resUsed == 0) {
            transitionDir = 1;
            var_v0_2 = 9;
block_48:
            arg0->m_fadeDir = transitionDir;
            arg0->m_state = (int)var_v0_2;
        }
        break;
    case 9:
        if (arg0->m_fadeFrame == 0xF) {
            arg0->m_flags = arg0->m_flags & 0xFFC7FFFD;
            if (mnuMapIsHereShown(arg0) != 0) {
                sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_titleWinId, 0);
            }
            arg0->m_state = 4;
            break;
        }
        break;
    case 10:
        var_s2 = 1;
        arg0->restoreCamera();
        arg0->vfunc03();
        break;
    }
    return var_s2;
}

extern MnuMapEntry D_0029BFB8[];
extern "C" int mapRun(MnuMap *arg0, BedPad *arg1)
{
    float sp[2];
    int flags;
    int var_s2;
    unsigned int trig;

#ifdef ROR_ENHANCE
    ror_keys_screen(ROR_SCREEN_MAP, arg0->m_flags & 0x10000);
#endif
    msgWinStepAll((MsgWin *)arg0->m_msgWin);
    flags = arg0->m_flags;
    if (!(flags & 2)) {
        trig = arg1->m_trigger;
        if (PBookButton(trig, 13) || PBookButton(trig, 0)) {
            arg0->m_flags = flags | 2;
            return 0;
        }
        if (PBookButton(trig, 11)) {
            MnuMapEntry *cur = arg0->m_curEntry;
            if (cur[0].m_room == cur[1].m_room && !(flags & 0x01000000)) {
                arg0->m_state = 6;
                arg0->m_flags = flags | 0x80002;
                sndPlaySe(&D_007B2580, 4);
            } else {
                sndPlaySe(&D_007B2580, 3);
            }
        } else if (PBookButton(trig, 10)) {
            MnuMapEntry *cur = arg0->m_curEntry;
            if ((unsigned int)D_0029BFB8 < (unsigned int)cur && cur[0].m_room == cur[-1].m_room && !(flags & 0x01000000)) {
                arg0->m_state = 6;
                arg0->m_flags = flags | 0x100002;
                sndPlaySe(&D_007B2580, 4);
            } else {
                sndPlaySe(&D_007B2580, 3);
            }
        } else if ((trig >> 15) != 0) {
            if (!(flags & 0x01000000)) {
                float x = arg0->m_viewX;
                float y = arg0->m_viewY;
                int newFlags = (flags | 0x20002) ^ 0x10000;
                arg0->m_animLen = 0x12;
                arg0->m_animFrame = 0;
                arg0->m_flags = newFlags;
                arg0->m_prevViewX = x;
                arg0->m_prevViewY = y;
                if (!(newFlags & 0x10000)) {
                    arg0->m_viewX = x + -192.0f;
                    arg0->m_viewY = y + -128.0f;
                } else {
                    arg0->m_viewX = x + 192.0f;
                    arg0->m_viewY = y + 128.0f;
                }
                mnuMapClampView(arg0, &arg0->m_viewX);
                sndPlaySe(&D_007B2580, 4);
            } else {
                sndPlaySe(&D_007B2580, 3);
            }
        } else if (PBookButton(trig, 12)) {
            if (mnuMapIsHereShown(arg0) != 0 && !(arg0->m_flags & 0x01000000)) {
                arg0->m_state = 6;
                arg0->m_flags |= 0x200002;
                sndPlaySe(&D_007B2580, 4);
            } else {
                sndPlaySe(&D_007B2580, 3);
            }
        } else {
            var_s2 = 1;
            sp[0] = arg1->getLeftX() * 16.0f;
            sp[1] = arg1->getLeftY() * 16.0f;
            if (sp[0] == 0.0f && sp[1] == 0.0f) {
                int dx = (arg1->m_press & 0x20) != 0;
                float vx;
                if ((arg1->m_press >> 7) & 1) {
                    vx = (float)(dx - 1) * 16.0f;
                } else {
                    vx = (float)dx * 16.0f;
                }
                sp[0] = vx;
                int dy = (arg1->m_press & 0x40) != 0;
                float vy;
                if ((arg1->m_press >> 4) & 1) {
                    vy = 16.0f * (float)(dy - 1);
                } else {
                    vy = (float)dy * 16.0f;
                }
                sp[1] = vy;
            }
#ifdef ROR_ENHANCE
            {
                float view[2];
                mnuMapGetViewSize(arg0, view);
                ror_map_drag(&sp[0], &sp[1], view[0], view[1]);
            }
#endif
            sp[0] += arg0->m_viewX;
            sp[1] += arg0->m_viewY;
            mnuMapClampView(arg0, sp);
            float dx = sp[0] - arg0->m_viewX;
            if (dx >= 0.5f) {
                arg0->m_viewX = sp[0];
                var_s2 = 0;
                arg0->m_flags |= 0x400000;
            } else if (dx <= -0.5f) {
                arg0->m_viewX = sp[0];
                var_s2 = 0;
                arg0->m_flags &= 0xFFBFFFFF;
            }
            float dy = sp[1] - arg0->m_viewY;
            if (dy >= 0.5f) {
                arg0->m_viewY = sp[1];
                var_s2 = 0;
                arg0->m_flags |= 0x800000;
            } else if (dy <= -0.5f) {
                arg0->m_viewY = sp[1];
                var_s2 = 0;
                arg0->m_flags &= 0xFF7FFFFF;
            }
            if (var_s2 != 0) {
                arg0->m_unk140 = 0;
            } else {
                arg0->m_unk140 = (arg0->m_unk140 + 1) % 12;
            }
        }
    }
    mnuMapStepTiles(arg0);
    return 1;
}

extern "C" void mnuMapClampView(MnuMap *arg0, float *arg1)
{
    float sp[2];
    float target;
    float ratio;
    float d;

    mnuMapGetViewSize(arg0, sp);

    target = (float)arg0->m_mapW;
    ratio = sp[0];
    if (ratio <= target) {
        if (arg1[0] < 0.0f) {
            arg1[0] = 0.0f;
        } else {
            d = target - ratio;
            if (d < arg1[0]) {
                arg1[0] = d;
            }
        }
    } else {
        arg1[0] = target * 0.5f - ratio * 0.5f;
    }

    target = (float)arg0->m_mapH;
    ratio = sp[1];
    if (ratio <= target) {
        if (arg1[1] < 0.0f) {
            arg1[1] = 0.0f;
        } else {
            d = target - ratio;
            if (d < arg1[1]) {
                arg1[1] = d;
            }
        }
    } else {
        arg1[1] = target * 0.5f - ratio * 0.5f;
    }
}

extern "C" int mnuMapIsViewInside(MnuMap *arg0, float fparg0, float fparg1)
{
    float sp[2];
    int var_v0;

    mnuMapGetViewSize(arg0, sp);
    var_v0 = 0;
    if (!(fparg0 < 0.0f) && !(((float)arg0->m_mapW - sp[0]) < fparg0) && !(fparg1 < 0.0f) && !(((float)arg0->m_mapH - sp[1]) < fparg1)) {
        var_v0 = 1;
    }
    return var_v0;
}

extern "C" void mnuMapGetViewSize(MnuMap *arg0, float *arg1)
{
    float var_f0;
    float var_f1;

    if (!(arg0->m_flags & 0x10000)) {
        var_f1 = 768.0f;
        var_f0 = 512.0f;
    } else {
        var_f1 = 384.0f;
        var_f0 = 256.0f;
    }
    arg1[1] = var_f0;
    arg1[0] = var_f1;
}

extern "C" float mapZoomRatio(MnuMap *arg0);
extern "C" int mnuMapStepTiles(MnuMap *arg0)
{
    float t;
    float v;
    int count;
    int limit;
    int i;
    char sp[0x20];

    t = mapZoomRatio(arg0);
    v = arg0->m_prevViewX + (arg0->m_viewX - arg0->m_prevViewX) * t;
    count = (int)v / 0x80;
    limit = count - 3;
    i = 0;
    while (i < limit) {
        mnuBaseFreeTexture(arg0, i + 2);
        i++;
    }
    limit = count + 6;
    i = count + 9;
    while (i < arg0->m_curEntry->m_tileCount) {
        mnuBaseFreeTexture(arg0, i + 2);
        i++;
    }
    int first = count - 2;
    i = 0;
    if (count > 0) {
        i = first;
    }
    // a copy: with limit itself the compiler moves limit + 2 out of the loop
    int end = limit;
    while (i < end + 2 && i < arg0->m_curEntry->m_tileCount) {
        if (mnuBaseHasTexture(arg0, i + 2) == 0) {
            sprintf(sp, "%s_%02d.tm2\0\0\0\0", arg0->m_curEntry->m_texPrefix, i + 1);
            mnuBaseRequestFile(arg0, (char *)sp, 4, i + 2);
        }
        i++;
    }
    return 1;
}

extern "C" void mnuMapShowIcons(MnuMap *arg0, int arg1)
{
    int temp_a1;
    int temp_s0;

    if (arg1 != 0) {
        gamSetIconPos(&D_007812C0, 7, 0x10, 0x198);
        gamFadeInIcon(&D_007812C0, 7, 0);
        gamShowIcon(&D_007812C0, 7, 1, 0);
        gamSetIconPos(&D_007812C0, 6, 0x88, 0x198);
        gamFadeInIcon(&D_007812C0, 6, 0);
        gamShowIcon(&D_007812C0, 6, 1, 0);
        gamSetIconPos(&D_007812C0, 0xC, 0xFC, 0x198);
        gamFadeInIcon(&D_007812C0, 0xC, 0);
        gamShowIcon(&D_007812C0, 0xC, 1, 0);
        gamSetIconPos(&D_007812C0, 0xA, 0x118, 0x198);
        gamFadeInIcon(&D_007812C0, 0xA, 0);
        gamShowIcon(&D_007812C0, 0xA, 1, 0);
        gamSetIconPos(&D_007812C0, 9, 0x184, 0x198);
        gamFadeInIcon(&D_007812C0, 9, 0);
        gamShowIcon(&D_007812C0, 9, 1, 0);
        gamSetIconPos(&D_007812C0, 4, 0x1A8, 0x198);
        gamFadeInIcon(&D_007812C0, 4, 0);
        gamShowIcon(&D_007812C0, 4, 1, 0);
        if (arg0->m_iconWinId == -1) {
            arg0->m_iconWinId = sceneOpenWindow((MagScene *)arg0->m_scene, 0x200, 0x20, 0, -1);
        }
        int ctrl = (int)arg0->m_msgWin;
        sceneSetWindowPos((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId, 0, 0x19A, 0x7FFF);
        sceneSetWindowSize((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId, 0x200, 0x20);
        sceneSetWindowTexRect((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId, 0, 0, 0x200, 0x20);
        sceneSetPageAlpha((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId, 1);
        sceneSetPageBgColor((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId, 0);
        sceneClearPage((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId);
        sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId, 0);
        temp_s0 = arg0->m_iconWinId;
        int texture = (int)msgGetText(0x18U);
        msgWinShowText((MsgWin *)ctrl, temp_s0, (const char *)texture, 0);
        return;
    }
    gamShowIcon(&D_007812C0, 7, 0, 0);
    gamShowIcon(&D_007812C0, 6, 0, 0);
    gamShowIcon(&D_007812C0, 0xC, 0, 0);
    gamShowIcon(&D_007812C0, 0xA, 0, 0);
    gamShowIcon(&D_007812C0, 9, 0, 0);
    gamShowIcon(&D_007812C0, 4, 0, 0);
    sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_iconWinId, 1);
    temp_a1 = arg0->m_iconWinId;
    if (temp_a1 != -1) {
        sceneCloseWindow((MagScene *)arg0->m_scene, (unsigned int)temp_a1);
        arg0->m_iconWinId = -1;
    }
}

extern "C" void mnuBaseBeginDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseEndDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseSetTexture(MnuBase *, int);
extern "C" void mnuBaseDrawQuad(MnuBase *, float, float, const MnuQuad *);
extern "C" float mapZoomRatio(MnuMap *);
extern "C" float mnuMapGetEase(MnuMap *);
extern "C" int mnuMapIsHereShown(MnuMap *);
extern "C" void MnuMap__vfunc_06(MnuMap *self, I3dRenderStage *stage)
{
    if ((unsigned int)(self->m_drawState - 2) < 8U) {
        float view[2];
        MnuQuad q;
        float t;
        float scale = (self->m_flags & 0x10000) ? 1.0f : 0.5f;

        if (self->m_flags & 0x20000) {
            t = mnuMapGetEase(self);
            view[0] = self->m_prevViewX + (self->m_viewX - self->m_prevViewX) * t;
            view[1] = self->m_prevViewY + (self->m_viewY - self->m_prevViewY) * t;
            if (self->m_flags & 0x10000) {
                scale = t * 0.5f + 0.5f;
            } else {
                scale = t * -0.5f + 1.0f;
            }
        } else if (self->m_flags & 0x40000) {
            t = mapZoomRatio(self);
            view[0] = self->m_prevViewX + (self->m_viewX - self->m_prevViewX) * t;
            view[1] = self->m_prevViewY + (self->m_viewY - self->m_prevViewY) * t;
        } else {
            view[0] = self->m_viewX;
            view[1] = self->m_viewY;
        }
        mnuBaseBeginDraw(self, stage);
        self->m_pkt = func_0021B550(self->m_pkt, 0x42, 0x44);
        if (self->m_fadeFrame > 0) {
            q.m_x = 0.0f;
            q.m_y = 0.0f;
            q.m_w = scale * 128.0f;
            q.m_h = scale * 512.0f;
            q.m_uv[0] = 0.0078125f;
            q.m_uv[1] = 0.001953125f;
            q.m_uv[2] = 0.9921875f;
            q.m_uv[3] = 0.998046875f;
            q.m_rot = 0.0f;
            q.m_color[0] = 1.0f;
            q.m_color[1] = 1.0f;
            q.m_color[2] = 1.0f;
            q.m_color[3] = self->m_fadeFrame / 15.0f;
            for (int i = 0; i < self->m_curEntry->m_tileCount; i++) {
                if (mnuBaseHasTexture(self, i + 2) != 0) {
                    mnuBaseSetTexture(self, i + 2);
                    mnuBaseDrawQuad(self, (i * 128.0f - view[0]) * scale + 64.0f, -view[1] * scale + 112.0f, &q);
                }
            }
        }
        if (self->m_fadeFrame == 15 && mnuMapIsHereShown(self) != 0) {
            mnuBaseSetTexture(self, 0);
            q.m_x = scale * 16.0f;
            q.m_y = scale * 12.0f;
            q.m_w = scale * 32.0f;
            q.m_h = scale * 32.0f;
            q.m_rot = self->m_pcRot;
            q.m_uv[0] = 0.375f;
            q.m_uv[1] = 0.46875f;
            q.m_uv[2] = 0.4375f;
            q.m_uv[3] = 0.59375f;
            q.m_color[0] = 1.0f;
            q.m_color[1] = 1.0f;
            q.m_color[2] = 1.0f;
            q.m_color[3] = 1.0f;
            mnuBaseDrawQuad(self, (self->m_pcX - view[0]) * scale + 64.0f, (self->m_pcY - view[1]) * scale + 112.0f, &q);
            if (D_007B2060->chkFlag(34)) {
                q.m_x = scale * 16.0f;
                q.m_y = scale * 16.0f;
                q.m_rot = 0.0f;
                q.m_uv[0] = 0.25f;
                q.m_uv[1] = 0.46875f;
                q.m_uv[2] = 0.3125f;
                q.m_uv[3] = 0.59375f;
                mnuBaseDrawQuad(self, (self->m_dogX - view[0]) * scale + 64.0f, (self->m_dogY - view[1]) * scale + 112.0f, &q);
            }
        }
#ifdef ROR_ENHANCE
        if (self->m_fadeFrame == 15 && !(self->m_flags & 0x01060000))
            ror_enhance_map(self->m_curEntry, view, scale);
        if (self->m_fadeFrame == 15) ror_enhance_goal();
#endif
        mnuBaseSetTexture(self, 1);
        q.m_w = 513.0f;
        q.m_h = 449.0f;
        q.m_x = 256.5f;
        q.m_y = 224.5f;
        q.m_rot = 0.0f;
        q.m_uv[0] = 0.0f;
        q.m_uv[1] = 0.0f;
        q.m_uv[2] = q.m_w / 512.0f;
        q.m_uv[3] = q.m_h / 512.0f;
        q.m_color[0] = 1.0f;
        q.m_color[1] = 1.0f;
        q.m_color[2] = 1.0f;
        q.m_color[3] = 1.0f;
        mnuBaseDrawQuad(self, 256.5f, 224.5f, &q);
        mnuBaseSetTexture(self, 0);
        if (!(self->m_flags & 0x01000000)) {
            q.m_x = 0.0f;
            q.m_y = 0.0f;
            q.m_w = 320.0f;
            q.m_h = 40.0f;
            q.m_uv[0] = 128.0f / 512.0f;
            q.m_uv[2] = (128.0f + q.m_w) / 512.0f;
            q.m_uv[1] = self->m_curEntry->m_room * 40.0f / 256.0f;
            q.m_uv[3] = (self->m_curEntry->m_room + 1) * 40.0f / 256.0f;
            mnuBaseDrawQuad(self, 24.0f, 24.0f, &q);
            q.m_w = 128.0f;
            q.m_h = 20.0f;
            q.m_uv[0] = 0.0f;
            q.m_uv[2] = (q.m_uv[0] + q.m_w) / 512.0f;
            q.m_uv[1] = self->m_curEntry->m_nameRow * 20.0f / 256.0f;
            q.m_uv[3] = (self->m_curEntry->m_nameRow + 1) * 20.0f / 256.0f;
            mnuBaseDrawQuad(self, 80.0f, 78.0f, &q);
        }
        q.m_x = 0.0f;
        q.m_y = 0.0f;
        q.m_w = 8.0f;
        q.m_h = 16.0f;
        q.m_uv[0] = 128.0f / 512.0f;
        q.m_uv[1] = 152.0f / 256.0f;
        q.m_uv[2] = (128.0f + q.m_w) / 512.0f;
        q.m_uv[3] = (152.0f + q.m_h) / 256.0f;
        mnuBaseDrawQuad(self, 72.0f, 80.0f, &q);
        q.m_uv[0] = 136.0f / 512.0f;
        q.m_uv[2] = (136.0f + q.m_w) / 512.0f;
        mnuBaseDrawQuad(self, 208.0f, 80.0f, &q);
        if (self->m_barFrame >= 0) {
            q.m_w = self->m_barFrame * 144.0f / 18.0f;
            q.m_h = 12.0f;
            q.m_uv[0] = 0.0f;
            q.m_uv[1] = 196.0f / 256.0f;
            q.m_uv[2] = (q.m_w + q.m_uv[0]) / 512.0f;
            q.m_uv[3] = (196.0f + q.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 190.0f, 392.0f, &q);
        }
        if (self->m_barFrame >= 0) {
            q.m_w = self->m_barFrame * 448.0f / 18.0f;
            q.m_h = 12.0f;
            q.m_uv[0] = 0.0f;
            q.m_uv[1] = 232.0f / 256.0f;
            q.m_uv[2] = (q.m_w + q.m_uv[0]) / 512.0f;
            q.m_uv[3] = (232.0f + q.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 32.0f, 106.0f, &q);
            q.m_uv[1] = 244.0f / 256.0f;
            q.m_uv[3] = (244.0f + q.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 32.0f, 362.0f, &q);
            q.m_w = self->m_barFrame * 304.0f / 18.0f;
            q.m_h = 12.0f;
            q.m_rot = 1.57079625f;
            q.m_uv[0] = 0.0f;
            q.m_uv[1] = 208.0f / 256.0f;
            q.m_uv[2] = (q.m_w + q.m_uv[0]) / 512.0f;
            q.m_uv[3] = (208.0f + q.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 454.0f, 88.0f, &q);
            q.m_uv[1] = 220.0f / 256.0f;
            q.m_uv[3] = (220.0f + q.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 70.0f, 88.0f, &q);
        }
        mnuBaseEndDraw(self, stage);
    }
}

extern "C" int mnuMapIsHereShown(MnuMap *arg0)
{
    int var_a2;
    MnuMapEntry *temp_a0;
    MnuMapEntry *temp_a1;

    temp_a0 = arg0->m_hereEntry;
    temp_a1 = arg0->m_curEntry;
    var_a2 = 0;
    if (temp_a0->m_room == temp_a1->m_room) {
        var_a2 = temp_a0->m_floor == temp_a1->m_floor;
    }
    return var_a2;
}

extern "C" float mapZoomRatio(MnuMap *arg0)
{
    return (-cosf(((((float)arg0->m_animFrame * 180.0f) / (float)arg0->m_animLen) * 3.141592562198639f) / 180.0f) * 0.5f) + 0.5f;
}

extern "C" float mnuMapGetEase(MnuMap *arg0)
{
    return (-cosf(((((float)arg0->m_animFrame * 180.0f) / (float)arg0->m_animLen) * 3.141592562198639f) / 180.0f) * 0.5f) + 0.5f;
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuPBook", D_002F7DC0);


extern "C" void mnuMapWorldToPicture(int arg0, float *arg1)
{
    PBookMapTable table = D_002F7DC0;
    int mapObj = PBookMapObject((int)&D_007812C0);
    int map = gamGetPlaceNo(&D_007812C0);
    int mode = mapGetFloor((GamMapObj *)mapObj);
    int id = gamGetMapNo(reinterpret_cast<GamMan *>(&D_007812C0));
    WrdRoom *obj = wrdGetRoom(&D_00298EE0, id);
    if (map != -1) {
        PBookMapCoords *row = &table.row[map];
        if (map == 0 && mode == 3) {
            switch (id) {
            case 0x63: row = &table.row[3]; break;
            case 0x64: row = &table.row[4]; break;
            case 0x65: row = &table.row[5]; break;
            case 0x66: row = &table.row[6]; break;
            case 0x67: row = &table.row[7]; break;
            case 0x68: row = &table.row[8]; break;
            case 0x69: row = &table.row[9]; break;
            case 0x6A: row = &table.row[10]; break;
            case 0x33: row = &table.row[11]; break;
            case 0x32: row = &table.row[12]; break;
            }
        }
        arg1[0] = row->v[2] * -(arg1[0] + obj->m_origin[0]) / row->v[0] + row->v[4];
        arg1[2] = row->v[3] * (arg1[2] + obj->m_origin[2]) / row->v[1] + row->v[5];
    }
}

struct PBookMsg6A9C {
    unsigned char m_data[0x3BC];
    PBookMsg6A9C() asm("msgWinCtor");
};
inline void *operator new(unsigned int, void *p) { return p; }
MnuPBook::MnuPBook()
{
    int i = 1;
    register PBookMsg6A9C *p PS2_REG("$18") = (PBookMsg6A9C *)m_msgWin;
    do { new (p) PBookMsg6A9C; p++; } while (--i != -1);
    m_winId = i;
    m_msgId = i;
    m_itemId = i;
    m_bookId = i;
    m_maxVarPage = -1;
    m_lastPage = i;
    m_type = 7;
    m_textBuf = 0;
    m_info = 0;
    m_pages = 0;
}

extern "C" void term__8MnuPBook(MnuPBook *);


extern "C" void dtor_8MnuPBook(char *arg0, int arg1) asm("_$_8MnuPBook");
extern "C" void dtor_8MnuPBook(char *arg0, int arg1)
{
    char *start = (char *)((MnuPBook *)arg0)->m_msgWin;
    SET_VTABLE(arg0, 0x10C, &_vt$8MnuPBook);
    term__8MnuPBook((MnuPBook *)arg0);
    if (start != 0) {
        char *p = (char *)((MnuPBook *)arg0)->m_msgWin + sizeof(((MnuPBook *)arg0)->m_msgWin);
        if (start != p) {
            do {
                p -= 0x3BC;
                msgWinDtor((MsgWin *)p, 2);
            } while (start != p);
        }
    }
    dtor_7mnuBase((MnuBase *)arg0, 0);
    if (arg1 & 1) {
        return __builtin_delete(arg0);
    }
}


INCLUDE_RODATA("asm/nonmatchings/unk/MnuPBook", D_002F8048);

extern "C" void init__8MnuPBooki(MnuPBook *self, int arg1)
{
    mnuBaseAllocSlots(self, arg1, 0x40, 0x20, 0x40, 0x22);
    self->m_bookId = gamLookUpItem(&D_007812C0, 1, self->m_itemId, 0);
    self->m_maxVarPage = *(((GamSysWork *)D_007A4440.m_varBufA)->m_var + gamLookUpItem(&D_007812C0, 1, self->m_itemId, 4));
    unsigned int bit = gamLookUpItem(&D_007812C0, 1, self->m_itemId, 6);
    if (*(((MagGameFlags *)D_007A4440.m_varBufB)->m_words + (bit >> 5)) & (1 << (bit & 0x1F))) {
        self->m_flags |= 0x40000;
    }
    int page = *(((GamSysWork *)D_007A4440.m_varBufA)->m_var + gamLookUpItem(&D_007812C0, 1, self->m_itemId, 7));
    int cur = page - 1;
    self->m_curPage = cur;
    if ((cur & 1) == 0) {
        self->m_curPage = page - 2;
    }
    self->m_arrowTick = 0;
    self->m_turnTimer = 0;
    self->m_state = 0;
    self->m_textBuf = mnuHeapAlloc(0x200);
    __builtin_memcpy(self->m_rpkPath, "data/mnurpk/mnupbook/mnupbook.rpk", 34);
    self->vfunc10();
    self->loadEhonTextures();
}

extern "C" void term__8MnuPBook(MnuPBook *arg0)
{
    char *temp_v0;
    MnuBookPage *temp_a0;
    int temp_v0_2;
    int temp_a1;

    temp_v0 = arg0->m_textBuf;
    if (temp_v0 != 0) {
        mnuHeapFree(temp_v0);
        arg0->m_textBuf = 0;
    }
    temp_a0 = arg0->m_pages;
    if (temp_a0 != 0) {
        mnuHeapFree((char *)temp_a0);
        arg0->m_pages = 0;
    }
    arg0->m_pageNum = 0;
    mnuBasePutNoiseBack(reinterpret_cast<MnuBase *>(arg0));
    temp_v0_2 = arg0->m_winId;
    if (temp_v0_2 != -1) {
        sceneCloseWindow((MagScene *)arg0->m_scene, temp_v0_2);
        arg0->m_winId = -1;
    }
    temp_a1 = arg0->m_msgId;
    if (temp_a1 != -1) {
        sceneCloseWindow((MagScene *)arg0->m_scene, temp_a1);
        arg0->m_msgId = -1;
    }
    msgWinCloseAll((MsgWin *)arg0->m_msgWin);
    arg0->m_info = 0;
    arg0->m_itemId = -1;
    arg0->m_bookId = -1;
    arg0->m_maxVarPage = -1;
    arg0->m_lastPage = -1;
    term__7mnuBase(arg0);
}

extern "C" int pbookFind(MnuPBook *arg0, int arg1)
{
    for (arg0->m_info = (MnuPBookInfo *)&D_0029C0F8; arg0->m_info->m_itemId != -1; arg0->m_info++) {
        if (arg0->m_info->m_itemId == arg1) {
            break;
        }
    }
    if (arg0->m_info->m_itemId == -1) {
        return 0;
    }
    arg0->m_itemId = arg1;
    return 1;
}

void MnuPBook::loadEhonTextures()
{
    m_flags = m_flags | 2;
    mnuBaseRequestFile(this, (char *)"ehonbg", 4, 1);
    mnuBaseRequestFile(this, (char *)"ehontex01_tcc", 4, 0);
}

// NON_MATCHING: 23/204 differ, 28 edits
// The paper a page is printed on, and a paper's left page.
static inline int pbookPaperOf(int page) { return (page >= 0) ? (page / 2) : -1; }
static inline int pbookLeftPage(int paper) { return (paper >= 0) ? (paper * 2) : -1; }

extern "C" void pbookRequestFiles(MnuPBook *self)
{
    char buf[0x20];
    int i;
    MnuBookPage *p;

    self->m_pageNum = (self->m_info->m_pageCount + 1) / 2;
    self->m_pages = (MnuBookPage *)mnuHeapAlloc(self->m_pageNum * sizeof(MnuBookPage));
    int split = pbookPaperOf(self->m_curPage);
    p = self->m_pages;
    for (i = 0; i <= split; i++, p++) {
        p->m_flags = 3;
        p->m_rightTex = -1;
        p->m_leftTex = -1;
        p->m_animIdx = i * 2 + 1;
        p->m_frame = 0;
    }
    for (; i < self->m_pageNum; i++, p++) {
        p->m_flags = 3;
        p->m_rightTex = -1;
        p->m_leftTex = -1;
        p->m_animIdx = i * 2;
        p->m_frame = 0;
    }
    self->m_lastPage = self->m_info->m_pageCount - 1;
    if (self->m_info->m_flags0C & 2) {
        if (self->m_maxVarPage > 0) {
            for (i = 0, p = self->m_pages; i < self->m_pageNum; i++, p++) {
                int page = pbookLeftPage(i);
                if (page >= self->m_maxVarPage) {
                    p->m_flags |= 4;
                }
                page++;
                if (page >= self->m_maxVarPage) {
                    p->m_flags |= 8;
                }
            }
            self->m_lastPage = self->m_maxVarPage;
        }
    } else if (self->m_info->m_flags0C & 1) {
        if (self->m_maxVarPage == 0) {
            p = &self->m_pages[7];
            p->m_flags |= 0x30;
        } else {
            self->m_lastPage = self->m_maxVarPage;
        }
    }
    if (self->m_curPage + 1 >= self->m_lastPage) {
        self->m_flags |= 0x40000;
    }
    mnuBaseRequestFile(self, "pb_pagedmy00_tcc", 0x14, 0x20);
    mnuBaseRequestFile(self, "pb_pagedmy01_tcc", 0x14, 0x21);
    for (i = 0; i < self->m_pageNum; i++) {
        sprintf(buf, "%s%d_base.i3s", self->m_info->m_prefix, i);
        mnuBaseRequestFile(self, buf, 0x11, i);
    }
    for (i = 0; i <= split; i++) {
        sprintf(buf, "%s%d_turn_l.i3s", self->m_info->m_prefix, i);
        mnuBaseRequestFile(self, buf, 0x12, i * 2 + 1);
        pbookLoadPaperTex(self, i, 0, 1);
    }
    for (; i < self->m_pageNum; i++) {
        sprintf(buf, "%s%d_turn_r.i3s", self->m_info->m_prefix, i);
        mnuBaseRequestFile(self, buf, 0x12, i * 2);
        pbookLoadPaperTex(self, i, 1, 0);
    }
}

extern "C" void pbookStart(MnuPBook *self)
{
    char buf[0x20];
    int split = pbookPaperOf(self->m_curPage);
    int i;
    MnuBookPage *p;

    mnuBaseSetCamera(self, 512.0f, 0.785398080945015f);
    mnuBaseHoldNoise(self);
    for (i = 0; i <= split; i++) {
        self->m_animSlots[i * 2 + 1].m_len *= 2;
    }
    for (; i < self->m_pageNum; i++) {
        self->m_animSlots[i * 2].m_len *= 2;
    }
    for (i = 0, p = self->m_pages; i < self->m_pageNum; i++, p++) {
        p->m_frame = self->m_animSlots[p->m_animIdx].m_len;
        mnuBaseBindAnim(self, i, p->m_animIdx);
    }
    for (i = 0; i <= split; i++) {
        sprintf(buf, "%s%d_turn_r.i3s", self->m_info->m_prefix, i);
        mnuBaseRequestFile(self, buf, 2, i * 2);
    }
    for (; i < self->m_pageNum; i++) {
        sprintf(buf, "%s%d_turn_l.i3s", self->m_info->m_prefix, i);
        mnuBaseRequestFile(self, buf, 2, i * 2 + 1);
    }
}

extern "C" void pbookOpenWindow(MnuPBook *arg0)
{
    int temp_v0;
    int temp_v0_2;
    int temp_v1;
    int var_s0;
    int var_s1;
    int temp_s1;
    char *temp_v1_6;

    temp_v1 = arg0->m_curPage;
    if (temp_v1 >= 0) {
        var_s1 = (int)(temp_v1 + ((unsigned int)temp_v1 >> 0x1F)) >> 1;
    } else {
        var_s1 = -1;
    }
    for (var_s0 = 0; var_s0 <= var_s1; var_s0++) {
        pbookLoadPaperTex(arg0, var_s0, 1, 0);
    }
    for (; var_s0 < arg0->m_pageNum; var_s0++) {
        pbookLoadPaperTex(arg0, var_s0, 0, 1);
    }
    for (var_s0 = 0; var_s0 <= var_s1; var_s0++) {
        MnuAnimSlot *row = (MnuAnimSlot *)((var_s0 << 5) + (int)arg0->m_animSlots);
        row->m_len *= 2;
    }
    for (; var_s0 < arg0->m_pageNum; var_s0++) {
        // Each page has two animation slots; this is the second.
        MnuAnimSlot *row = (MnuAnimSlot *)((var_s0 << 5) + (int)arg0->m_animSlots) + 1;
        row->m_len *= 2;
    }
    temp_v1_6 = arg0->m_textBuf;
    temp_s1 = (int)arg0->m_msgWin;
    *(PBookPageLabel *)temp_v1_6 = *(PBookPageLabel *)&D_002F80F0;
    msgWinOpenAll((MsgWin *)temp_s1);
    temp_v0 = sceneOpenWindow((MagScene *)arg0->m_scene, 0x200, 0x100, 0, -1);
    arg0->m_msgId = temp_v0;
    sceneSetWindowPos((MagScene *)arg0->m_scene, (unsigned int)temp_v0, 0, 0x20, 0x7FFF);
    sceneSetWindowTexRect((MagScene *)arg0->m_scene, (unsigned int)arg0->m_msgId, 0, 0, 0x200, 0x100);
    sceneSetPageAlpha((MagScene *)arg0->m_scene, (unsigned int)arg0->m_msgId, 1);
    sceneSetPageBgColor((MagScene *)arg0->m_scene, (unsigned int)arg0->m_msgId, 0);
    sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_msgId, 0);
    sceneClearPage((MagScene *)arg0->m_scene, (unsigned int)arg0->m_msgId);
    pbookShowText(arg0, (unsigned int)arg0->m_curPage);
    gamSetIconPos(&D_007812C0, 4, 0xDC, 0x198);
    gamFadeInIcon(&D_007812C0, 4, 0);
    gamShowIcon(&D_007812C0, 4, 0, 0);
    msgWinOpenAll((MsgWin *)temp_s1);
    temp_v0_2 = sceneOpenWindow((MagScene *)arg0->m_scene, 0x40, 0x20, 0, -1);
    arg0->m_winId = temp_v0_2;
    sceneSetWindowPos((MagScene *)arg0->m_scene, (unsigned int)temp_v0_2, 0xF6, 0x19A, 0x7FFF);
    sceneSetWindowTexRect((MagScene *)arg0->m_scene, (unsigned int)arg0->m_winId, 0, 0, 0x40, 0x20);
    sceneSetPageAlpha((MagScene *)arg0->m_scene, (unsigned int)arg0->m_winId, 1);
    sceneSetPageBgColor((MagScene *)arg0->m_scene, (unsigned int)arg0->m_winId, 0);
    sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_winId, 1);
    sceneClearPage((MagScene *)arg0->m_scene, (unsigned int)arg0->m_winId);
    int texture = (int)msgGetText(0x1AU);
    msgWinShowText((MsgWin *)temp_s1, arg0->m_winId, (const char *)texture, 0);
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuPBook", D_002F80F0);

extern "C" void pbookRequestFiles(MnuPBook *);
extern "C" void pbookStart(MnuPBook *);
extern "C" void pbookOpenWindow(MnuPBook *);
extern "C" void pbookStepPages(MnuPBook *);
extern "C" int pbookRun(MnuPBook *, BedPad *);
static inline bool PBookStateReady(int object) { return getFadeState((MagScene *)object) >= 5; }
static inline GamSysWork *PBookStateObject1(ScrMan *game) { return (GamSysWork *)game->m_varBufA; }
static inline unsigned int *PBookStateObject2(ScrMan *game) { return ((MagGameFlags *)game->m_varBufB)->m_words; }
static inline void PBookStateSetPage(GamSysWork *object, int value) { object->m_ehonPage = value; }
static inline void PBookStateClear(unsigned int *address, int mask) { *address &= ~mask; }
static inline void PBookStateSet(unsigned int *address, int mask) { *address |= mask; }
static inline void PBookStateBitClear(unsigned int *array, unsigned int bit) { array[bit >> 5] &= ~(1U << (bit & 31)); }
extern "C" int exec__8MnuPBookP6BedPad(MnuPBook *arg0, BedPad *arg1)
{
    int temp_a0;
    int temp_v1_2;
    int var_s2;
    unsigned int temp_v0_3;
    unsigned int temp_v1;

    var_s2 = 0;
    mnuBaseStepLoading(arg0);
    pbookStepPages(arg0);
    temp_v1 = (unsigned int)arg0->m_state;
    arg0->m_drawState = (int)temp_v1;
    switch (temp_v1) {
    case 0:
        if (!(arg0->m_flags & 0x20000) && (PBookStateReady(arg0->m_scene))) {
            arg0->m_flags = arg0->m_flags | 0x20000;
        }
        temp_v1_2 = arg0->m_flags;
        if (!(temp_v1_2 & 0x10000) && (arg0->m_resUsed == 0)) {
            arg0->m_flags = temp_v1_2 | 0x10000;
            arg0->vfunc11();
            sprintf(arg0->m_rpkPath, "data/mnurpk/mnupbook/%s.rpk", arg0->m_info->m_prefix);
            arg0->vfunc10();
            pbookRequestFiles(arg0);
            arg0->m_flags = arg0->m_flags | 0x20000;
        }
        if ((arg0->m_flags & 0x30000) == 0x30000) {
            arg0->m_state = 1;
        }
        break;
    case 1:
        if (arg0->m_resUsed == 0) {
            pbookStart(arg0);
            requestFadeIn((MagScene *)arg0->m_scene, 0xF, 7, 0);
            int flags = arg0->m_flags;
            arg0->m_state = 2;
            arg0->m_flags = flags & 0xFFFCFFFF;
        }
        break;
    case 2:
        if (!(arg0->m_flags & 0x20000)) {
            if (PBookStateReady(arg0->m_scene)) {
                arg0->m_flags = arg0->m_flags | 0x20000;
            }
        }
        if (!(arg0->m_flags & 0x10000) && (arg0->m_resUsed == 0)) {
            pbookOpenWindow(arg0);
            arg0->m_flags = arg0->m_flags | 0x10000;
        }
        temp_a0 = arg0->m_flags;
        if ((temp_a0 & 0x30000) == 0x30000) {
            arg0->m_state = 3;
            arg0->m_flags = temp_a0 & ~2;
        }
        break;
    case 3:
        if (pbookRun(arg0, arg1) == 0) {
            requestFadeOut((MagScene *)arg0->m_scene, 0xF, 7, 0);
            sndPlaySe(&D_007B2580, 2);
            gamShowIcon(&D_007812C0, 4, 0, 0);
            sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_winId, 1);
            arg0->m_state = 4;
        }
        break;
    case 4:
        if (PBookStateReady(arg0->m_scene)) {
            arg0->m_state = 5;
        }
        break;
    case 5: {
        PBookStateObject1(&D_007A4440)->m_useItemUid = gamLookUpItem(&D_007812C0, 1, arg0->m_itemId, 2);
        int page = arg0->m_bookId;
        PBookStateSetPage(PBookStateObject1(&D_007A4440), page);
        PBookStateClear(PBookStateObject2(&D_007A4440) + 1, 0x04000000);
        if (gamHasEhonCallback(&D_007812C0) != 0) {
            PBookStateSet(PBookStateObject2(&D_007A4440) + 1, 0x02000000);
        }
        temp_v0_3 = gamLookUpItem(&D_007812C0, 1, arg0->m_itemId, 6);
        PBookStateBitClear(PBookStateObject2(&D_007A4440), temp_v0_3);
        var_s2 = 1;
        arg0->restoreCamera();
        arg0->vfunc03();
        break;
    }
    }
    return var_s2;
}

extern "C" int pbookRun(MnuPBook *arg0, BedPad *arg1)
{
    int temp_v0;
    int temp_v1;
    int temp_v1_3;
    int var_a1;
    int var_a1_2;
    unsigned int temp_v1_2;

    if (arg0->m_flags & 0x40000) {
        gamShowIcon(&D_007812C0, 4, 1, 0);
        sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_winId, 0);
    }
    temp_v0 = arg0->m_turnTimer;
    if (temp_v0 > 0) {
        temp_v0--;
        arg0->m_turnTimer = temp_v0;
        if (temp_v0 == 0) {
            arg0->m_flags = arg0->m_flags & 0xFFE7FFFD;
            pbookShowText(arg0, (unsigned int)arg0->m_curPage);
            if ((arg0->m_curPage + 1) >= arg0->m_lastPage) {
                arg0->m_flags = arg0->m_flags | 0x40000;
            }
        }
    }
    msgWinStepAll((MsgWin *)arg0->m_msgWin);
    temp_v1 = arg0->m_flags;
    if (!(temp_v1 & 2)) {
        if (PBookButton(arg1->m_trigger, 13) && (temp_v1 & 0x40000)) {
            sceneHideWindow((MagScene *)arg0->m_scene, (unsigned int)arg0->m_msgId, 1);
            arg0->m_flags = arg0->m_flags | 2;
            return 0;
        }
        if (arg0->m_turnTimer == 0) {
            if ((((arg1->m_press >> 5) & 1 & 0xFFFF) || arg1->getLeftX() >= 0.75f) && pbookCanTurn(arg0, 1)) {
                temp_v1_3 = arg0->m_curPage + 2;
                arg0->m_curPage = temp_v1_3;
                if (temp_v1_3 >= 0) {
                    var_a1_2 = temp_v1_3 / 2;
                } else {
                    var_a1_2 = -1;
                }
                pbookTurnPaper(arg0, var_a1_2, 1);
                arg0->m_flags |= 0x100002;
                sndPlaySe(&D_007B2580, 8);
                pbookShowText(arg0, -0x63U);
            } else if ((((arg1->m_press >> 7) & 1 & 0xFFFF) || arg1->getLeftX() <= -0.75f) && pbookCanTurn(arg0, 0)) {
                temp_v1_2 = (unsigned int)arg0->m_curPage;
                if ((int)temp_v1_2 >= 0) {
                    var_a1 = (int)temp_v1_2 / 2;
                } else {
                    var_a1 = -1;
                }
                pbookTurnPaper(arg0, var_a1, 0);
                arg0->m_curPage -= 2;
                arg0->m_flags |= 0x80002;
                sndPlaySe(&D_007B2580, 8);
                pbookShowText(arg0, -0x63U);
            }
        }
        if (!(arg0->m_flags & 2)) {
            goto done;
        }
    }
block_30:
    arg0->m_arrowTick = (int)(((unsigned int)arg0->m_arrowTick + 1) % 300U);
done:
    return 1;
}

extern "C" void pbookStepPages(MnuPBook *arg0)
{
    register MnuPBook *self PS2_REG("$17");
    register MnuBookPage *p PS2_REG("$16");
    register int i PS2_REG("$18");
    int temp_v0;

    self = arg0;
    temp_v0 = self->m_pageNum;
    if (temp_v0 != 0) {
        p = self->m_pages;
        i = 0;
        if (temp_v0 > 0) {
            do {
                if (p->m_frame < ((MnuAnimSlot *)((int)self->m_animSlots + (p->m_animIdx << 4)))->m_len) {
                    p->m_frame++;
                }
                i += 1;
                p++;
            } while (i < self->m_pageNum);
        }
        i = 0;
        p = self->m_pages;
        if (self->m_pageNum > 0) {
            do {
                if (p->m_flags & 1) {
                    if (p->m_leftTex != -1) {
                        if (mnuBaseHasTexture(self, p->m_leftTex) != 0) {
                            pbookSetPaperTex(self, i, p->m_leftTex, 0);
                            p->m_flags = p->m_flags & ~1;
                        }
                    }
                }
                if (p->m_flags & 2) {
                    if (p->m_rightTex != -1) {
                        if (mnuBaseHasTexture(self, p->m_rightTex) != 0) {
                            pbookSetPaperTex(self, i, p->m_rightTex, 1);
                            p->m_flags = p->m_flags & ~2;
                        }
                    }
                }
                i += 1;
                p++;
            } while (i < self->m_pageNum);
        }
    }
}

extern "C" void pbookSetPaperTex(MnuPBook *arg0, int arg1, int arg2, int arg3)
{
    PBookHdr **p = (PBookHdr **)func_0022AED8(arg0->m_models[arg1].m_data + 0x10, arg3 != 0);
    PBookItem *item = *(PBookItem **)func_0022AAD0(p, 0);
    MnuTexSlot *base = arg0->m_texSlots;
    if (arg2 == -1) {
        item->m_texIdx = (arg3 ? (base + 0x21) : (base + 0x20))->m_texId;
    } else {
        item->m_texIdx = (base + arg2)->m_texId;
    }
    (*p)->unk08++;
}

extern "C" void pbookTurnPaper(MnuPBook *arg0, int arg1, int arg2)
{
    int t;
    int v;
    MnuBookPage *base;

    base = &arg0->m_pages[arg1];
    v = arg1 * 2;
    t = v;
    if (arg2 != 0)
        t = v + 1;
    base->m_frame = 0;
    base->m_animIdx = t;
    mnuBaseBindAnim(arg0, arg1, t);
    arg0->m_turnTimer = 0xA;
}

// NON_MATCHING: 12/200 differ, 7 edits: the scheduler still puts the sp18
// store before sp20, and var_s0 = 0 lands in the delay slot of the
// mnuBaseEndDraw call instead of the func_0021B550 call.
extern "C" void mnuBaseBeginDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseEndDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseSetTexture(MnuBase *, int);
extern "C" void mnuBaseDrawQuad(MnuBase *, float, float, const MnuQuad *);
extern "C" void mnuBaseDrawModelMatrix(MnuBase *, int, float (*)[4], int, int, int);
extern "C" void MnuPBook__vfunc_06(MnuPBook *arg0, int arg1)
{
    if ((unsigned int)(arg0->m_drawState - 2) < 3U) {
        MnuQuad q;
        int i;

        mnuBaseBeginDraw(arg0, (I3dRenderStage *)arg1);
        mnuBaseSetTexture(arg0, 1);
        q.m_x = 0.0f;
        q.m_y = 0.0f;
        q.m_rot = 0.0f;
        q.m_uv[0] = 0.0f;
        q.m_uv[1] = 0.0f;
        q.m_w = 512.0f;
        q.m_h = 448.0f;
        q.m_uv[3] = 0.875f;
        q.m_color[0] = q.m_color[1] = q.m_color[2] = q.m_color[3] = q.m_uv[2] = 1.0f;
        mnuBaseDrawQuad(arg0, 0.0f, 0.0f, &q);
        mnuBaseSetTexture(arg0, 0);
        if (arg0->m_curPage - 1 >= 0) {
            if (arg0->m_flags & 0x80000) {
                i = ((unsigned int)arg0->m_arrowTick >> 1) % 3U;
            } else {
                i = 0;
            }
            float v = i * 16.0f + 48.0f;
            q.m_w = 28.0f;
            q.m_h = 16.0f;
            q.m_uv[0] = 0.0f;
            q.m_uv[1] = v / 128.0f;
            q.m_uv[2] = 0.21875f;
            q.m_uv[3] = (v + 16.0f) / 128.0f;
            mnuBaseDrawQuad(arg0, 100.0f, 412.0f, &q);
        }
        if (arg0->m_curPage + 2 < arg0->m_info->m_pageCount) {
            if (arg0->m_flags & 0x100000) {
                i = ((unsigned int)arg0->m_arrowTick >> 1) % 3U;
            } else {
                i = 0;
            }
            q.m_uv[0] = 0.0f;
            float v = i * 16.0f + 0.0f;
            q.m_w = 28.0f;
            q.m_h = 16.0f;
            q.m_uv[1] = v / 128.0f;
            q.m_uv[2] = 0.21875f;
            q.m_uv[3] = (v + 16.0f) / 128.0f;
            mnuBaseDrawQuad(arg0, 384.0f, 412.0f, &q);
        }
        arg0->m_pkt = func_0021B550(arg0->m_pkt, 0x47, 0x503FDULL);
        mnuBaseEndDraw(arg0, (I3dRenderStage *)arg1);
        UtlVector rot = { -1.0471975f, 3.1415925f, 0.0f, 0.0f };
        float mat[4][4];
        func_00237340(mat);
        func_002378B0(mat, mat, &rot.x);
        mat[3][0] = 25.0f;
        mat[3][1] = 8.0f;
        mat[3][2] = 220.0f;
        MnuBookPage *page = arg0->m_pages;
        for (i = 0; i < arg0->m_pageNum; i++, page++) {
            mnuBaseDrawModelMatrix(arg0, arg1, mat, i, page->m_animIdx, page->m_frame);
        }
    }
}

#include "mw/i3dbuild.h"

extern "C" void MnuPBook__vfunc_07(MnuPBook *arg0, I3dRenderStage *arg1)
{
    int arr[16];
    int q[6];
    MnuTexSlot *p1;
    MnuTexSlot *p2;
    I3dRenderNode *v;
    int c;

    p1 = arg0->m_texSlots;
    arr[0] = p1[0].m_texId;
    p1[0].m_texSlot = 0;
    p2 = arg0->m_texSlots;
    arr[1] = p2[1].m_texId;
    c = 1;
    p2[1].m_texSlot = c;
    c = 2;
    q[2] = c;
    q[0] = 0;
    q[1] = (int)arr;
    q[3] = 0;
    q[4] = 0;
    q[5] = 0;
    v = func_00223558(arg1, (const Arg223558 *)q);
    arg0->m_renderNode = v;
    func_00223228(arg1, v);
}

