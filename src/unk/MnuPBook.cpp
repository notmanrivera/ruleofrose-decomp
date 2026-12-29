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
extern PBookMapTable s_pbookMapCoordsTable;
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
extern PBookHeap *g_pbookHeap;
extern int s_pbookEntries;


extern "C" void __6MnuMap(MnuMap *obj)
{
    register MnuMap *self PS2_REG("$16") = obj;
    register char *winPtr PS2_REG("$17") = (char *)self->m_msgWin;
    int i = 1;
    mnuBaseCtor(self);
    SET_VTABLE(self, 0x10C, &_vt$6MnuMap);
    do {
        msgWinCtor((MnuMsgWin *)winPtr);
        winPtr += 0x3BC;
        i -= 1;
    } while (i != -1);
    self->m_type = 4;
    __builtin_memcpy(self->m_rpkPath, "data/mnurpk/mnumap.rpk", 0x17);
    asm volatile("" ::: "memory");
    self->m_titleWinId = i;
    self->m_iconWinId = i;
}

extern "C" void term__6MnuMap(MnuMap *);




extern "C" void dtor_6MnuMap(char *self, int flags)
{
    char *start = (char *)((MnuMap *)self)->m_msgWin;
    SET_VTABLE(self, 0x10C, &_vt$6MnuMap);
    term__6MnuMap((MnuMap *)self);
    if (start != 0) {
        char *winPtr = (char *)((MnuMap *)self)->m_msgWin + sizeof(((MnuMap *)self)->m_msgWin);
        if (start != winPtr) {
            do {
                winPtr -= 0x3BC;
                msgWinDtor((MsgWin *)winPtr, 2);
            } while (start != winPtr);
        }
    }
    dtor_7mnuBase((MnuBase *)self, 0);
    if (flags & 1) {
        return __builtin_delete(self);
    }
}

extern "C" void init__6MnuMapi(MnuMap *self, int allocArg)
{
    mnuBaseAllocSlots((MnuPBook *)self, allocArg, 0x1B, 0, 0, 0x1A);
    self->m_state = 0;
    self->vfunc10();
    mnuMapLoad((MnuMap *)self);
}

extern "C" void term__6MnuMap(MnuMap *self)
{
    int winId;

    winId = self->m_titleWinId;
    if (winId != -1) {
        sceneCloseWindow((MagScene *)self->m_scene, winId);
        self->m_titleWinId = -1;
    }
    mnuBasePutNoiseBack(reinterpret_cast<MnuBase *>(self));
    msgWinCloseAll((MsgWin *)self->m_msgWin);
    term__7mnuBase(self);
}


#include "game/gamtrg.h"   // GamMapMarker
#include "sdk/vu0copy.h"
#include "mag/magscenewin.h"
extern "C" int mapGetMarkers(GamMapObj *, int, GamMapMarker *);
extern "C" void sceneGetWindowCharH(MagScene *, int, int *);
extern "C" void mnuMapWorldToPicture(int, float *);
extern "C" void mnuMapClampView(MnuMap *, float *);
extern "C" int mnuMapStepTiles(MnuMap *);
extern MnuMapEntry s_pbookMapRooms[];

static inline void getPcPos(GamMan *game, float *dst) { vu0CopyVector(dst, game->m_pcPos); }
static inline void getPcRot(GamMan *game, float *dst) { vu0CopyVector(dst, game->m_pcRot); }
static inline void getDogPos(GamMan *game, float *dst) { vu0CopyVector(dst, game->m_dogPos); }

extern "C" void mnuMapLoad(MnuMap *self)
{
    GamMapMarker markers[0x80];
    float pos[4] __attribute__((aligned(16)));
    int height;
    GamMan *game = &g_gamMan;
    GamMapObj *mapObj = (GamMapObj *)game->getMapObjPtr();
    WrdRoom *room = wrdGetRoom(&g_wrdSrv, gamGetMapNo(game));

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
    for (self->m_hereEntry = s_pbookMapRooms; self->m_hereEntry->m_room != -1; self->m_hereEntry++) {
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
                getPcPos(&g_gamMan, pos);
                mnuMapWorldToPicture((int)self, pos);
                self->m_pcX = pos[0];
                self->m_pcY = pos[2];
            } else if (marker->m_kind == 2) {
                getDogPos(&g_gamMan, pos);
                mnuMapWorldToPicture((int)self, pos);
                self->m_dogX = pos[0];
                self->m_dogY = pos[2];
            }
        }
        getPcRot(&g_gamMan, pos);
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

extern "C" void mnuMapStart(MnuMap *self) throw()
{
    mnuBaseSetCamera(self, 256.0f, 1.57079616189003f);
    mnuBaseHoldNoise(self);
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
extern "C" int exec__6MnuMapP6BedPad(MnuMap *self, BedPad *pad)
{
    float baseX;
    float baseY;
    int animLen;
    register int nextFrame PS2_REG("$2");
    register int animFrame PS2_REG("$3");
    int fadeDir;
    int rawFade;
    int curFlags;
    int pageFlags;
    int nextFade;
    int tileIdx;
    int finished;
    unsigned int barFrame;
    unsigned int state;
    unsigned int nextState;
    int transitionDir;
    MnuMapEntry *nextEntry;

    animFrame = self->m_animFrame;
    animLen = self->m_animLen;
    finished = 0;
    if (animFrame < animLen) {
        nextFrame = animFrame + 1;
        asm("" : "+r"(nextFrame));
        self->m_animFrame = nextFrame;
        if (nextFrame == animLen) {
            self->m_flags = self->m_flags & 0xFFF9FFFD;
        }
    }
    barFrame = (unsigned int)self->m_barFrame;
    if (barFrame < 0x12U) {
        self->m_barFrame = (int)(barFrame + 1);
    }
    fadeDir = self->m_fadeDir;
    if (fadeDir != 0) {
        nextFade = 0xF;
        rawFade = self->m_fadeFrame + fadeDir;
        self->m_fadeFrame = rawFade;
        if (rawFade < 0x10) {
            nextFade = (rawFade < 0) ? 0 : rawFade;
        }
        self->m_fadeFrame = nextFade;
        if ((unsigned int)(nextFade - 1) >= 0xEU) {
            self->m_fadeDir = 0;
        }
    }
    mnuBaseStepLoading(self);
    state = (unsigned int)self->m_state;
    self->m_drawState = (int)state;
    switch (state) {
    case 0:
        if (Map05Ready(self->m_scene)) {
            self->m_state = 1;
        }
        break;
    case 1:
        if (Map05_Xiii_mnuBaseHasTexture(self, 1) != 0) {
            if (Map05_Xiii_mnuBaseHasTexture(self, 0) != 0) {
                mnuMapStart(self);
                requestFadeIn((MagScene *)self->m_scene, 0xF, 7, 0);
                self->m_barFrame = 0;
                sndPlaySe(&g_sndMan, 5);
                self->m_state = 2;
                break;
            }
        } else {
            break;
        }
        break;
    case 2:
        if (Map05Ready(self->m_scene)) {
            if (self->m_barFrame >= 0x12) {
                if (self->m_resUsed == 0) {
                    transitionDir = 1;
                    nextState = 3;
                    goto block_48;
                }
                break;
            }
        }
        break;
    case 3:
        if (self->m_fadeDir == 0) {
            sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_titleWinId, 0);
            msgWinOpenAll((MsgWin *)self->m_msgWin);
            mnuMapShowIcons(self, 1);
            int flags = self->m_flags & ~2;
            self->m_state = 4;
            self->m_flags = flags;
        }
        break;
    case 4:
        if (mapRun(self, pad) == 0) {
            requestFadeOut((MagScene *)self->m_scene, 0xF, 7, 0);
            sndPlaySe(&g_sndMan, 2);
            sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_titleWinId, 1);
            mnuMapShowIcons(self, 0);
            self->m_state = 5;
        }
        break;
    case 5:
        if (Map05Ready(self->m_scene)) {
            self->m_state = 0xA;
        }
        break;
    case 6:
        mnuBaseCancelAll(self);
        sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_titleWinId, 1);
        self->m_fadeDir = -1;
        self->m_state = 7;
        break;
    case 7:
        if (self->m_fadeFrame == 0) {
            if (self->m_resUsed == 0) {
                curFlags = self->m_flags;
                if (curFlags & 0x200000) {
                    baseX = self->m_pcX;
                    baseY = self->m_pcY;
                    register float *position PS2_REG("$5") = &self->m_viewX;
                    if (!(curFlags & 0x10000)) {
                        *position = baseX - 384.0f;
                        self->m_viewY = baseY - 256.0f;
                    } else {
                        *position = baseX - 192.0f;
                        self->m_viewY = baseY - 128.0f;
                    }
                    mnuMapClampView(self, position);
                } else {
                    tileIdx = 0;
                    if (self->m_curEntry->m_tileCount > 0) {
                        do {
                            mnuBaseFreeTexture(self, tileIdx + 2);
                            tileIdx += 1;
                        } while (tileIdx < self->m_curEntry->m_tileCount);
                    }
                    pageFlags = self->m_flags;
                    if (pageFlags & 0x80000) {
                        nextEntry = self->m_curEntry + 1;
                    } else if (pageFlags & 0x100000) {
                        nextEntry = self->m_curEntry - 1;
                    } else {
                        goto page_unchanged;
                    }
                    self->m_curEntry = nextEntry;
page_unchanged:;
                }
                mnuMapStepTiles(self);
                self->m_state = 8;
                break;
            }
        }
        break;
    case 8:
        if (self->m_resUsed == 0) {
            transitionDir = 1;
            nextState = 9;
block_48:
            self->m_fadeDir = transitionDir;
            self->m_state = (int)nextState;
        }
        break;
    case 9:
        if (self->m_fadeFrame == 0xF) {
            self->m_flags = self->m_flags & 0xFFC7FFFD;
            if (mnuMapIsHereShown(self) != 0) {
                sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_titleWinId, 0);
            }
            self->m_state = 4;
            break;
        }
        break;
    case 10:
        finished = 1;
        self->restoreCamera();
        self->vfunc03();
        break;
    }
    return finished;
}

extern MnuMapEntry s_pbookMapRooms[];
extern "C" int mapRun(MnuMap *self, BedPad *pad)
{
    float scrollVec[2];
    int flags;
    int idle;
    unsigned int trig;

#ifdef ROR_ENHANCE
    ror_keys_screen(ROR_SCREEN_MAP, self->m_flags & 0x10000);
#endif
    msgWinStepAll((MsgWin *)self->m_msgWin);
    flags = self->m_flags;
    if (!(flags & 2)) {
        trig = pad->m_trigger;
        if (PBookButton(trig, 13) || PBookButton(trig, 0)) {
            self->m_flags = flags | 2;
            return 0;
        }
        if (PBookButton(trig, 11)) {
            MnuMapEntry *cur = self->m_curEntry;
            if (cur[0].m_room == cur[1].m_room && !(flags & 0x01000000)) {
                self->m_state = 6;
                self->m_flags = flags | 0x80002;
                sndPlaySe(&g_sndMan, 4);
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        } else if (PBookButton(trig, 10)) {
            MnuMapEntry *cur = self->m_curEntry;
            if ((unsigned int)s_pbookMapRooms < (unsigned int)cur && cur[0].m_room == cur[-1].m_room && !(flags & 0x01000000)) {
                self->m_state = 6;
                self->m_flags = flags | 0x100002;
                sndPlaySe(&g_sndMan, 4);
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        } else if ((trig >> 15) != 0) {
            if (!(flags & 0x01000000)) {
                float x = self->m_viewX;
                float y = self->m_viewY;
                int newFlags = (flags | 0x20002) ^ 0x10000;
                self->m_animLen = 0x12;
                self->m_animFrame = 0;
                self->m_flags = newFlags;
                self->m_prevViewX = x;
                self->m_prevViewY = y;
                if (!(newFlags & 0x10000)) {
                    self->m_viewX = x + -192.0f;
                    self->m_viewY = y + -128.0f;
                } else {
                    self->m_viewX = x + 192.0f;
                    self->m_viewY = y + 128.0f;
                }
                mnuMapClampView(self, &self->m_viewX);
                sndPlaySe(&g_sndMan, 4);
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        } else if (PBookButton(trig, 12)) {
            if (mnuMapIsHereShown(self) != 0 && !(self->m_flags & 0x01000000)) {
                self->m_state = 6;
                self->m_flags |= 0x200002;
                sndPlaySe(&g_sndMan, 4);
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        } else {
            idle = 1;
            scrollVec[0] = pad->getLeftX() * 16.0f;
            scrollVec[1] = pad->getLeftY() * 16.0f;
            if (scrollVec[0] == 0.0f && scrollVec[1] == 0.0f) {
                int dx = (pad->m_press & 0x20) != 0;
                float vx;
                if ((pad->m_press >> 7) & 1) {
                    vx = (float)(dx - 1) * 16.0f;
                } else {
                    vx = (float)dx * 16.0f;
                }
                scrollVec[0] = vx;
                int dy = (pad->m_press & 0x40) != 0;
                float vy;
                if ((pad->m_press >> 4) & 1) {
                    vy = 16.0f * (float)(dy - 1);
                } else {
                    vy = (float)dy * 16.0f;
                }
                scrollVec[1] = vy;
            }
#ifdef ROR_ENHANCE
            {
                float view[2];
                mnuMapGetViewSize(self, view);
                ror_map_drag(&scrollVec[0], &scrollVec[1], view[0], view[1]);
            }
#endif
            scrollVec[0] += self->m_viewX;
            scrollVec[1] += self->m_viewY;
            mnuMapClampView(self, scrollVec);
            float dx = scrollVec[0] - self->m_viewX;
            if (dx >= 0.5f) {
                self->m_viewX = scrollVec[0];
                idle = 0;
                self->m_flags |= 0x400000;
            } else if (dx <= -0.5f) {
                self->m_viewX = scrollVec[0];
                idle = 0;
                self->m_flags &= 0xFFBFFFFF;
            }
            float dy = scrollVec[1] - self->m_viewY;
            if (dy >= 0.5f) {
                self->m_viewY = scrollVec[1];
                idle = 0;
                self->m_flags |= 0x800000;
            } else if (dy <= -0.5f) {
                self->m_viewY = scrollVec[1];
                idle = 0;
                self->m_flags &= 0xFF7FFFFF;
            }
            if (idle != 0) {
                self->m_unk140 = 0;
            } else {
                self->m_unk140 = (self->m_unk140 + 1) % 12;
            }
        }
    }
    mnuMapStepTiles(self);
    return 1;
}

extern "C" void mnuMapClampView(MnuMap *self, float *view)
{
    float viewSize[2];
    float target;
    float ratio;
    float maxCoord;

    mnuMapGetViewSize(self, viewSize);

    target = (float)self->m_mapW;
    ratio = viewSize[0];
    if (ratio <= target) {
        if (view[0] < 0.0f) {
            view[0] = 0.0f;
        } else {
            maxCoord = target - ratio;
            if (maxCoord < view[0]) {
                view[0] = maxCoord;
            }
        }
    } else {
        view[0] = target * 0.5f - ratio * 0.5f;
    }

    target = (float)self->m_mapH;
    ratio = viewSize[1];
    if (ratio <= target) {
        if (view[1] < 0.0f) {
            view[1] = 0.0f;
        } else {
            maxCoord = target - ratio;
            if (maxCoord < view[1]) {
                view[1] = maxCoord;
            }
        }
    } else {
        view[1] = target * 0.5f - ratio * 0.5f;
    }
}

extern "C" int mnuMapIsViewInside(MnuMap *self, float fparg0, float fparg1)
{
    float viewSize[2];
    int inside;

    mnuMapGetViewSize(self, viewSize);
    inside = 0;
    if (!(fparg0 < 0.0f) && !(((float)self->m_mapW - viewSize[0]) < fparg0) && !(fparg1 < 0.0f) && !(((float)self->m_mapH - viewSize[1]) < fparg1)) {
        inside = 1;
    }
    return inside;
}

extern "C" void mnuMapGetViewSize(MnuMap *self, float *outSize)
{
    float viewH;
    float viewW;

    if (!(self->m_flags & 0x10000)) {
        viewW = 768.0f;
        viewH = 512.0f;
    } else {
        viewW = 384.0f;
        viewH = 256.0f;
    }
    outSize[1] = viewH;
    outSize[0] = viewW;
}

extern "C" float mapZoomRatio(MnuMap *self);
extern "C" int mnuMapStepTiles(MnuMap *self)
{
    float zoomRatio;
    float viewX;
    int count;
    int limit;
    int i;
    char path[0x20];

    zoomRatio = mapZoomRatio(self);
    viewX = self->m_prevViewX + (self->m_viewX - self->m_prevViewX) * zoomRatio;
    count = (int)viewX / 0x80;
    limit = count - 3;
    i = 0;
    while (i < limit) {
        mnuBaseFreeTexture(self, i + 2);
        i++;
    }
    limit = count + 6;
    i = count + 9;
    while (i < self->m_curEntry->m_tileCount) {
        mnuBaseFreeTexture(self, i + 2);
        i++;
    }
    int first = count - 2;
    i = 0;
    if (count > 0) {
        i = first;
    }
    // a copy: with limit itself the compiler moves limit + 2 out of the loop
    int end = limit;
    while (i < end + 2 && i < self->m_curEntry->m_tileCount) {
        if (mnuBaseHasTexture(self, i + 2) == 0) {
            sprintf(path, "%s_%02d.tm2\0\0\0\0", self->m_curEntry->m_texPrefix, i + 1);
            mnuBaseRequestFile(self, (char *)path, 4, i + 2);
        }
        i++;
    }
    return 1;
}

extern "C" void mnuMapShowIcons(MnuMap *self, int show)
{
    int winId;
    int iconWinId;

    if (show != 0) {
        gamSetIconPos(&g_gamMan, 7, 0x10, 0x198);
        gamFadeInIcon(&g_gamMan, 7, 0);
        gamShowIcon(&g_gamMan, 7, 1, 0);
        gamSetIconPos(&g_gamMan, 6, 0x88, 0x198);
        gamFadeInIcon(&g_gamMan, 6, 0);
        gamShowIcon(&g_gamMan, 6, 1, 0);
        gamSetIconPos(&g_gamMan, 0xC, 0xFC, 0x198);
        gamFadeInIcon(&g_gamMan, 0xC, 0);
        gamShowIcon(&g_gamMan, 0xC, 1, 0);
        gamSetIconPos(&g_gamMan, 0xA, 0x118, 0x198);
        gamFadeInIcon(&g_gamMan, 0xA, 0);
        gamShowIcon(&g_gamMan, 0xA, 1, 0);
        gamSetIconPos(&g_gamMan, 9, 0x184, 0x198);
        gamFadeInIcon(&g_gamMan, 9, 0);
        gamShowIcon(&g_gamMan, 9, 1, 0);
        gamSetIconPos(&g_gamMan, 4, 0x1A8, 0x198);
        gamFadeInIcon(&g_gamMan, 4, 0);
        gamShowIcon(&g_gamMan, 4, 1, 0);
        if (self->m_iconWinId == -1) {
            self->m_iconWinId = sceneOpenWindow((MagScene *)self->m_scene, 0x200, 0x20, 0, -1);
        }
        int ctrl = (int)self->m_msgWin;
        sceneSetWindowPos((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId, 0, 0x19A, 0x7FFF);
        sceneSetWindowSize((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId, 0x200, 0x20);
        sceneSetWindowTexRect((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId, 0, 0, 0x200, 0x20);
        sceneSetPageAlpha((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId, 1);
        sceneSetPageBgColor((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId, 0);
        sceneClearPage((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId);
        sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId, 0);
        iconWinId = self->m_iconWinId;
        int texture = (int)msgGetText(0x18U);
        msgWinShowText((MsgWin *)ctrl, iconWinId, (const char *)texture, 0);
        return;
    }
    gamShowIcon(&g_gamMan, 7, 0, 0);
    gamShowIcon(&g_gamMan, 6, 0, 0);
    gamShowIcon(&g_gamMan, 0xC, 0, 0);
    gamShowIcon(&g_gamMan, 0xA, 0, 0);
    gamShowIcon(&g_gamMan, 9, 0, 0);
    gamShowIcon(&g_gamMan, 4, 0, 0);
    sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_iconWinId, 1);
    winId = self->m_iconWinId;
    if (winId != -1) {
        sceneCloseWindow((MagScene *)self->m_scene, (unsigned int)winId);
        self->m_iconWinId = -1;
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
        MnuQuad quad;
        float ease;
        float scale = (self->m_flags & 0x10000) ? 1.0f : 0.5f;

        if (self->m_flags & 0x20000) {
            ease = mnuMapGetEase(self);
            view[0] = self->m_prevViewX + (self->m_viewX - self->m_prevViewX) * ease;
            view[1] = self->m_prevViewY + (self->m_viewY - self->m_prevViewY) * ease;
            if (self->m_flags & 0x10000) {
                scale = ease * 0.5f + 0.5f;
            } else {
                scale = ease * -0.5f + 1.0f;
            }
        } else if (self->m_flags & 0x40000) {
            ease = mapZoomRatio(self);
            view[0] = self->m_prevViewX + (self->m_viewX - self->m_prevViewX) * ease;
            view[1] = self->m_prevViewY + (self->m_viewY - self->m_prevViewY) * ease;
        } else {
            view[0] = self->m_viewX;
            view[1] = self->m_viewY;
        }
        mnuBaseBeginDraw(self, stage);
        self->m_pkt = i3dPackGsRegWrite(self->m_pkt, 0x42, 0x44);
        if (self->m_fadeFrame > 0) {
            quad.m_x = 0.0f;
            quad.m_y = 0.0f;
            quad.m_w = scale * 128.0f;
            quad.m_h = scale * 512.0f;
            quad.m_uv[0] = 0.0078125f;
            quad.m_uv[1] = 0.001953125f;
            quad.m_uv[2] = 0.9921875f;
            quad.m_uv[3] = 0.998046875f;
            quad.m_rot = 0.0f;
            quad.m_color[0] = 1.0f;
            quad.m_color[1] = 1.0f;
            quad.m_color[2] = 1.0f;
            quad.m_color[3] = self->m_fadeFrame / 15.0f;
            for (int i = 0; i < self->m_curEntry->m_tileCount; i++) {
                if (mnuBaseHasTexture(self, i + 2) != 0) {
                    mnuBaseSetTexture(self, i + 2);
                    mnuBaseDrawQuad(self, (i * 128.0f - view[0]) * scale + 64.0f, -view[1] * scale + 112.0f, &quad);
                }
            }
        }
        if (self->m_fadeFrame == 15 && mnuMapIsHereShown(self) != 0) {
            mnuBaseSetTexture(self, 0);
            quad.m_x = scale * 16.0f;
            quad.m_y = scale * 12.0f;
            quad.m_w = scale * 32.0f;
            quad.m_h = scale * 32.0f;
            quad.m_rot = self->m_pcRot;
            quad.m_uv[0] = 0.375f;
            quad.m_uv[1] = 0.46875f;
            quad.m_uv[2] = 0.4375f;
            quad.m_uv[3] = 0.59375f;
            quad.m_color[0] = 1.0f;
            quad.m_color[1] = 1.0f;
            quad.m_color[2] = 1.0f;
            quad.m_color[3] = 1.0f;
            mnuBaseDrawQuad(self, (self->m_pcX - view[0]) * scale + 64.0f, (self->m_pcY - view[1]) * scale + 112.0f, &quad);
            if (g_magGameBits->chkFlag(34)) {
                quad.m_x = scale * 16.0f;
                quad.m_y = scale * 16.0f;
                quad.m_rot = 0.0f;
                quad.m_uv[0] = 0.25f;
                quad.m_uv[1] = 0.46875f;
                quad.m_uv[2] = 0.3125f;
                quad.m_uv[3] = 0.59375f;
                mnuBaseDrawQuad(self, (self->m_dogX - view[0]) * scale + 64.0f, (self->m_dogY - view[1]) * scale + 112.0f, &quad);
            }
        }
#ifdef ROR_ENHANCE
        if (self->m_fadeFrame == 15 && !(self->m_flags & 0x01060000))
            ror_enhance_map(self->m_curEntry, view, scale);
        if (self->m_fadeFrame == 15) ror_enhance_goal();
#endif
        mnuBaseSetTexture(self, 1);
        quad.m_w = 513.0f;
        quad.m_h = 449.0f;
        quad.m_x = 256.5f;
        quad.m_y = 224.5f;
        quad.m_rot = 0.0f;
        quad.m_uv[0] = 0.0f;
        quad.m_uv[1] = 0.0f;
        quad.m_uv[2] = quad.m_w / 512.0f;
        quad.m_uv[3] = quad.m_h / 512.0f;
        quad.m_color[0] = 1.0f;
        quad.m_color[1] = 1.0f;
        quad.m_color[2] = 1.0f;
        quad.m_color[3] = 1.0f;
        mnuBaseDrawQuad(self, 256.5f, 224.5f, &quad);
        mnuBaseSetTexture(self, 0);
        if (!(self->m_flags & 0x01000000)) {
            quad.m_x = 0.0f;
            quad.m_y = 0.0f;
            quad.m_w = 320.0f;
            quad.m_h = 40.0f;
            quad.m_uv[0] = 128.0f / 512.0f;
            quad.m_uv[2] = (128.0f + quad.m_w) / 512.0f;
            quad.m_uv[1] = self->m_curEntry->m_room * 40.0f / 256.0f;
            quad.m_uv[3] = (self->m_curEntry->m_room + 1) * 40.0f / 256.0f;
            mnuBaseDrawQuad(self, 24.0f, 24.0f, &quad);
            quad.m_w = 128.0f;
            quad.m_h = 20.0f;
            quad.m_uv[0] = 0.0f;
            quad.m_uv[2] = (quad.m_uv[0] + quad.m_w) / 512.0f;
            quad.m_uv[1] = self->m_curEntry->m_nameRow * 20.0f / 256.0f;
            quad.m_uv[3] = (self->m_curEntry->m_nameRow + 1) * 20.0f / 256.0f;
            mnuBaseDrawQuad(self, 80.0f, 78.0f, &quad);
        }
        quad.m_x = 0.0f;
        quad.m_y = 0.0f;
        quad.m_w = 8.0f;
        quad.m_h = 16.0f;
        quad.m_uv[0] = 128.0f / 512.0f;
        quad.m_uv[1] = 152.0f / 256.0f;
        quad.m_uv[2] = (128.0f + quad.m_w) / 512.0f;
        quad.m_uv[3] = (152.0f + quad.m_h) / 256.0f;
        mnuBaseDrawQuad(self, 72.0f, 80.0f, &quad);
        quad.m_uv[0] = 136.0f / 512.0f;
        quad.m_uv[2] = (136.0f + quad.m_w) / 512.0f;
        mnuBaseDrawQuad(self, 208.0f, 80.0f, &quad);
        if (self->m_barFrame >= 0) {
            quad.m_w = self->m_barFrame * 144.0f / 18.0f;
            quad.m_h = 12.0f;
            quad.m_uv[0] = 0.0f;
            quad.m_uv[1] = 196.0f / 256.0f;
            quad.m_uv[2] = (quad.m_w + quad.m_uv[0]) / 512.0f;
            quad.m_uv[3] = (196.0f + quad.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 190.0f, 392.0f, &quad);
        }
        if (self->m_barFrame >= 0) {
            quad.m_w = self->m_barFrame * 448.0f / 18.0f;
            quad.m_h = 12.0f;
            quad.m_uv[0] = 0.0f;
            quad.m_uv[1] = 232.0f / 256.0f;
            quad.m_uv[2] = (quad.m_w + quad.m_uv[0]) / 512.0f;
            quad.m_uv[3] = (232.0f + quad.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 32.0f, 106.0f, &quad);
            quad.m_uv[1] = 244.0f / 256.0f;
            quad.m_uv[3] = (244.0f + quad.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 32.0f, 362.0f, &quad);
            quad.m_w = self->m_barFrame * 304.0f / 18.0f;
            quad.m_h = 12.0f;
            quad.m_rot = 1.57079625f;
            quad.m_uv[0] = 0.0f;
            quad.m_uv[1] = 208.0f / 256.0f;
            quad.m_uv[2] = (quad.m_w + quad.m_uv[0]) / 512.0f;
            quad.m_uv[3] = (208.0f + quad.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 454.0f, 88.0f, &quad);
            quad.m_uv[1] = 220.0f / 256.0f;
            quad.m_uv[3] = (220.0f + quad.m_h) / 256.0f;
            mnuBaseDrawQuad(self, 70.0f, 88.0f, &quad);
        }
        mnuBaseEndDraw(self, stage);
    }
}

extern "C" int mnuMapIsHereShown(MnuMap *self)
{
    int shown;
    MnuMapEntry *here;
    MnuMapEntry *cur;

    here = self->m_hereEntry;
    cur = self->m_curEntry;
    shown = 0;
    if (here->m_room == cur->m_room) {
        shown = here->m_floor == cur->m_floor;
    }
    return shown;
}

extern "C" float mapZoomRatio(MnuMap *self)
{
    return (-cosf(((((float)self->m_animFrame * 180.0f) / (float)self->m_animLen) * 3.141592562198639f) / 180.0f) * 0.5f) + 0.5f;
}

extern "C" float mnuMapGetEase(MnuMap *self)
{
    return (-cosf(((((float)self->m_animFrame * 180.0f) / (float)self->m_animLen) * 3.141592562198639f) / 180.0f) * 0.5f) + 0.5f;
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuPBook", s_pbookMapCoordsTable);


extern "C" void mnuMapWorldToPicture(int arg0, float *pos)
{
    PBookMapTable table = s_pbookMapCoordsTable;
    int mapObj = PBookMapObject((int)&g_gamMan);
    int map = gamGetPlaceNo(&g_gamMan);
    int mode = mapGetFloor((GamMapObj *)mapObj);
    int id = gamGetMapNo(reinterpret_cast<GamMan *>(&g_gamMan));
    WrdRoom *obj = wrdGetRoom(&g_wrdSrv, id);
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
        pos[0] = row->v[2] * -(pos[0] + obj->m_origin[0]) / row->v[0] + row->v[4];
        pos[2] = row->v[3] * (pos[2] + obj->m_origin[2]) / row->v[1] + row->v[5];
    }
}

struct PBookMsg6A9C {
    unsigned char m_data[0x3BC];
    PBookMsg6A9C() asm("msgWinCtor");
};
inline void *operator new(unsigned int, void *mem) { return mem; }
MnuPBook::MnuPBook()
{
    int i = 1;
    register PBookMsg6A9C *msgWin PS2_REG("$18") = (PBookMsg6A9C *)m_msgWin;
    do { new (msgWin) PBookMsg6A9C; msgWin++; } while (--i != -1);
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


extern "C" void dtor_8MnuPBook(char *self, int flags) asm("_$_8MnuPBook");
extern "C" void dtor_8MnuPBook(char *self, int flags)
{
    char *start = (char *)((MnuPBook *)self)->m_msgWin;
    SET_VTABLE(self, 0x10C, &_vt$8MnuPBook);
    term__8MnuPBook((MnuPBook *)self);
    if (start != 0) {
        char *winPtr = (char *)((MnuPBook *)self)->m_msgWin + sizeof(((MnuPBook *)self)->m_msgWin);
        if (start != winPtr) {
            do {
                winPtr -= 0x3BC;
                msgWinDtor((MsgWin *)winPtr, 2);
            } while (start != winPtr);
        }
    }
    dtor_7mnuBase((MnuBase *)self, 0);
    if (flags & 1) {
        return __builtin_delete(self);
    }
}


INCLUDE_RODATA("asm/nonmatchings/unk/MnuPBook", D_002F8048);

extern "C" void init__8MnuPBooki(MnuPBook *self, int allocArg)
{
    mnuBaseAllocSlots(self, allocArg, 0x40, 0x20, 0x40, 0x22);
    self->m_bookId = gamLookUpItem(&g_gamMan, 1, self->m_itemId, 0);
    self->m_maxVarPage = *(((GamSysWork *)g_scrMan.m_varBufA)->m_var + gamLookUpItem(&g_gamMan, 1, self->m_itemId, 4));
    unsigned int bit = gamLookUpItem(&g_gamMan, 1, self->m_itemId, 6);
    if (*(((MagGameFlags *)g_scrMan.m_varBufB)->m_words + (bit >> 5)) & (1 << (bit & 0x1F))) {
        self->m_flags |= 0x40000;
    }
    int page = *(((GamSysWork *)g_scrMan.m_varBufA)->m_var + gamLookUpItem(&g_gamMan, 1, self->m_itemId, 7));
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

extern "C" void term__8MnuPBook(MnuPBook *self)
{
    char *textBuf;
    MnuBookPage *pages;
    int winId;
    int msgId;

    textBuf = self->m_textBuf;
    if (textBuf != 0) {
        mnuHeapFree(textBuf);
        self->m_textBuf = 0;
    }
    pages = self->m_pages;
    if (pages != 0) {
        mnuHeapFree((char *)pages);
        self->m_pages = 0;
    }
    self->m_pageNum = 0;
    mnuBasePutNoiseBack(reinterpret_cast<MnuBase *>(self));
    winId = self->m_winId;
    if (winId != -1) {
        sceneCloseWindow((MagScene *)self->m_scene, winId);
        self->m_winId = -1;
    }
    msgId = self->m_msgId;
    if (msgId != -1) {
        sceneCloseWindow((MagScene *)self->m_scene, msgId);
        self->m_msgId = -1;
    }
    msgWinCloseAll((MsgWin *)self->m_msgWin);
    self->m_info = 0;
    self->m_itemId = -1;
    self->m_bookId = -1;
    self->m_maxVarPage = -1;
    self->m_lastPage = -1;
    term__7mnuBase(self);
}

extern "C" int pbookFind(MnuPBook *self, int itemId)
{
    for (self->m_info = (MnuPBookInfo *)&s_pbookEntries; self->m_info->m_itemId != -1; self->m_info++) {
        if (self->m_info->m_itemId == itemId) {
            break;
        }
    }
    if (self->m_info->m_itemId == -1) {
        return 0;
    }
    self->m_itemId = itemId;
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
    MnuBookPage *pageEntry;

    self->m_pageNum = (self->m_info->m_pageCount + 1) / 2;
    self->m_pages = (MnuBookPage *)mnuHeapAlloc(self->m_pageNum * sizeof(MnuBookPage));
    int curPaper = pbookPaperOf(self->m_curPage);
    pageEntry = self->m_pages;
    for (i = 0; i <= curPaper; i++, pageEntry++) {
        pageEntry->m_flags = 3;
        pageEntry->m_rightTex = -1;
        pageEntry->m_leftTex = -1;
        pageEntry->m_animIdx = i * 2 + 1;
        pageEntry->m_frame = 0;
    }
    for (; i < self->m_pageNum; i++, pageEntry++) {
        pageEntry->m_flags = 3;
        pageEntry->m_rightTex = -1;
        pageEntry->m_leftTex = -1;
        pageEntry->m_animIdx = i * 2;
        pageEntry->m_frame = 0;
    }
    self->m_lastPage = self->m_info->m_pageCount - 1;
    if (self->m_info->m_flags0C & 2) {
        if (self->m_maxVarPage > 0) {
            for (i = 0, pageEntry = self->m_pages; i < self->m_pageNum; i++, pageEntry++) {
                int page = pbookLeftPage(i);
                if (page >= self->m_maxVarPage) {
                    pageEntry->m_flags |= 4;
                }
                page++;
                if (page >= self->m_maxVarPage) {
                    pageEntry->m_flags |= 8;
                }
            }
            self->m_lastPage = self->m_maxVarPage;
        }
    } else if (self->m_info->m_flags0C & 1) {
        if (self->m_maxVarPage == 0) {
            pageEntry = &self->m_pages[7];
            pageEntry->m_flags |= 0x30;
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
    for (i = 0; i <= curPaper; i++) {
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
    int curPaper = pbookPaperOf(self->m_curPage);
    int i;
    MnuBookPage *pageEntry;

    mnuBaseSetCamera(self, 512.0f, 0.785398080945015f);
    mnuBaseHoldNoise(self);
    for (i = 0; i <= curPaper; i++) {
        self->m_animSlots[i * 2 + 1].m_len *= 2;
    }
    for (; i < self->m_pageNum; i++) {
        self->m_animSlots[i * 2].m_len *= 2;
    }
    for (i = 0, pageEntry = self->m_pages; i < self->m_pageNum; i++, pageEntry++) {
        pageEntry->m_frame = self->m_animSlots[pageEntry->m_animIdx].m_len;
        mnuBaseBindAnim(self, i, pageEntry->m_animIdx);
    }
    for (i = 0; i <= curPaper; i++) {
        sprintf(buf, "%s%d_turn_r.i3s", self->m_info->m_prefix, i);
        mnuBaseRequestFile(self, buf, 2, i * 2);
    }
    for (; i < self->m_pageNum; i++) {
        sprintf(buf, "%s%d_turn_l.i3s", self->m_info->m_prefix, i);
        mnuBaseRequestFile(self, buf, 2, i * 2 + 1);
    }
}

extern "C" void pbookOpenWindow(MnuPBook *self)
{
    int msgId;
    int winId;
    int curPage;
    int pageIdx;
    int curPaper;
    int msgWin;
    char *textBuf;

    curPage = self->m_curPage;
    if (curPage >= 0) {
        curPaper = (int)(curPage + ((unsigned int)curPage >> 0x1F)) >> 1;
    } else {
        curPaper = -1;
    }
    for (pageIdx = 0; pageIdx <= curPaper; pageIdx++) {
        pbookLoadPaperTex(self, pageIdx, 1, 0);
    }
    for (; pageIdx < self->m_pageNum; pageIdx++) {
        pbookLoadPaperTex(self, pageIdx, 0, 1);
    }
    for (pageIdx = 0; pageIdx <= curPaper; pageIdx++) {
        MnuAnimSlot *row = (MnuAnimSlot *)((pageIdx << 5) + (int)self->m_animSlots);
        row->m_len *= 2;
    }
    for (; pageIdx < self->m_pageNum; pageIdx++) {
        // Each page has two animation slots; this is the second.
        MnuAnimSlot *row = (MnuAnimSlot *)((pageIdx << 5) + (int)self->m_animSlots) + 1;
        row->m_len *= 2;
    }
    textBuf = self->m_textBuf;
    msgWin = (int)self->m_msgWin;
    *(PBookPageLabel *)textBuf = *(PBookPageLabel *)&D_002F80F0;
    msgWinOpenAll((MsgWin *)msgWin);
    msgId = sceneOpenWindow((MagScene *)self->m_scene, 0x200, 0x100, 0, -1);
    self->m_msgId = msgId;
    sceneSetWindowPos((MagScene *)self->m_scene, (unsigned int)msgId, 0, 0x20, 0x7FFF);
    sceneSetWindowTexRect((MagScene *)self->m_scene, (unsigned int)self->m_msgId, 0, 0, 0x200, 0x100);
    sceneSetPageAlpha((MagScene *)self->m_scene, (unsigned int)self->m_msgId, 1);
    sceneSetPageBgColor((MagScene *)self->m_scene, (unsigned int)self->m_msgId, 0);
    sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_msgId, 0);
    sceneClearPage((MagScene *)self->m_scene, (unsigned int)self->m_msgId);
    pbookShowText(self, (unsigned int)self->m_curPage);
    gamSetIconPos(&g_gamMan, 4, 0xDC, 0x198);
    gamFadeInIcon(&g_gamMan, 4, 0);
    gamShowIcon(&g_gamMan, 4, 0, 0);
    msgWinOpenAll((MsgWin *)msgWin);
    winId = sceneOpenWindow((MagScene *)self->m_scene, 0x40, 0x20, 0, -1);
    self->m_winId = winId;
    sceneSetWindowPos((MagScene *)self->m_scene, (unsigned int)winId, 0xF6, 0x19A, 0x7FFF);
    sceneSetWindowTexRect((MagScene *)self->m_scene, (unsigned int)self->m_winId, 0, 0, 0x40, 0x20);
    sceneSetPageAlpha((MagScene *)self->m_scene, (unsigned int)self->m_winId, 1);
    sceneSetPageBgColor((MagScene *)self->m_scene, (unsigned int)self->m_winId, 0);
    sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_winId, 1);
    sceneClearPage((MagScene *)self->m_scene, (unsigned int)self->m_winId);
    int texture = (int)msgGetText(0x1AU);
    msgWinShowText((MsgWin *)msgWin, self->m_winId, (const char *)texture, 0);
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
static inline void PBookStateSetPage(GamSysWork *object, int page) { object->m_ehonPage = page; }
static inline void PBookStateClear(unsigned int *address, int mask) { *address &= ~mask; }
static inline void PBookStateSet(unsigned int *address, int mask) { *address |= mask; }
static inline void PBookStateBitClear(unsigned int *array, unsigned int bit) { array[bit >> 5] &= ~(1U << (bit & 31)); }
extern "C" int exec__8MnuPBookP6BedPad(MnuPBook *self, BedPad *pad)
{
    int curFlags;
    int initFlags;
    int finished;
    unsigned int flagBit;
    unsigned int state;

    finished = 0;
    mnuBaseStepLoading(self);
    pbookStepPages(self);
    state = (unsigned int)self->m_state;
    self->m_drawState = (int)state;
    switch (state) {
    case 0:
        if (!(self->m_flags & 0x20000) && (PBookStateReady(self->m_scene))) {
            self->m_flags = self->m_flags | 0x20000;
        }
        initFlags = self->m_flags;
        if (!(initFlags & 0x10000) && (self->m_resUsed == 0)) {
            self->m_flags = initFlags | 0x10000;
            self->vfunc11();
            sprintf(self->m_rpkPath, "data/mnurpk/mnupbook/%s.rpk", self->m_info->m_prefix);
            self->vfunc10();
            pbookRequestFiles(self);
            self->m_flags = self->m_flags | 0x20000;
        }
        if ((self->m_flags & 0x30000) == 0x30000) {
            self->m_state = 1;
        }
        break;
    case 1:
        if (self->m_resUsed == 0) {
            pbookStart(self);
            requestFadeIn((MagScene *)self->m_scene, 0xF, 7, 0);
            int flags = self->m_flags;
            self->m_state = 2;
            self->m_flags = flags & 0xFFFCFFFF;
        }
        break;
    case 2:
        if (!(self->m_flags & 0x20000)) {
            if (PBookStateReady(self->m_scene)) {
                self->m_flags = self->m_flags | 0x20000;
            }
        }
        if (!(self->m_flags & 0x10000) && (self->m_resUsed == 0)) {
            pbookOpenWindow(self);
            self->m_flags = self->m_flags | 0x10000;
        }
        curFlags = self->m_flags;
        if ((curFlags & 0x30000) == 0x30000) {
            self->m_state = 3;
            self->m_flags = curFlags & ~2;
        }
        break;
    case 3:
        if (pbookRun(self, pad) == 0) {
            requestFadeOut((MagScene *)self->m_scene, 0xF, 7, 0);
            sndPlaySe(&g_sndMan, 2);
            gamShowIcon(&g_gamMan, 4, 0, 0);
            sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_winId, 1);
            self->m_state = 4;
        }
        break;
    case 4:
        if (PBookStateReady(self->m_scene)) {
            self->m_state = 5;
        }
        break;
    case 5: {
        PBookStateObject1(&g_scrMan)->m_useItemUid = gamLookUpItem(&g_gamMan, 1, self->m_itemId, 2);
        int page = self->m_bookId;
        PBookStateSetPage(PBookStateObject1(&g_scrMan), page);
        PBookStateClear(PBookStateObject2(&g_scrMan) + 1, 0x04000000);
        if (gamHasEhonCallback(&g_gamMan) != 0) {
            PBookStateSet(PBookStateObject2(&g_scrMan) + 1, 0x02000000);
        }
        flagBit = gamLookUpItem(&g_gamMan, 1, self->m_itemId, 6);
        PBookStateBitClear(PBookStateObject2(&g_scrMan), flagBit);
        finished = 1;
        self->restoreCamera();
        self->vfunc03();
        break;
    }
    }
    return finished;
}

extern "C" int pbookRun(MnuPBook *self, BedPad *pad)
{
    int timer;
    int flags;
    int nextPage;
    int curPaper;
    int nextPaper;
    unsigned int curPage;

    if (self->m_flags & 0x40000) {
        gamShowIcon(&g_gamMan, 4, 1, 0);
        sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_winId, 0);
    }
    timer = self->m_turnTimer;
    if (timer > 0) {
        timer--;
        self->m_turnTimer = timer;
        if (timer == 0) {
            self->m_flags = self->m_flags & 0xFFE7FFFD;
            pbookShowText(self, (unsigned int)self->m_curPage);
            if ((self->m_curPage + 1) >= self->m_lastPage) {
                self->m_flags = self->m_flags | 0x40000;
            }
        }
    }
    msgWinStepAll((MsgWin *)self->m_msgWin);
    flags = self->m_flags;
    if (!(flags & 2)) {
        if (PBookButton(pad->m_trigger, 13) && (flags & 0x40000)) {
            sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_msgId, 1);
            self->m_flags = self->m_flags | 2;
            return 0;
        }
        if (self->m_turnTimer == 0) {
            if ((((pad->m_press >> 5) & 1 & 0xFFFF) || pad->getLeftX() >= 0.75f) && pbookCanTurn(self, 1)) {
                nextPage = self->m_curPage + 2;
                self->m_curPage = nextPage;
                if (nextPage >= 0) {
                    nextPaper = nextPage / 2;
                } else {
                    nextPaper = -1;
                }
                pbookTurnPaper(self, nextPaper, 1);
                self->m_flags |= 0x100002;
                sndPlaySe(&g_sndMan, 8);
                pbookShowText(self, -0x63U);
            } else if ((((pad->m_press >> 7) & 1 & 0xFFFF) || pad->getLeftX() <= -0.75f) && pbookCanTurn(self, 0)) {
                curPage = (unsigned int)self->m_curPage;
                if ((int)curPage >= 0) {
                    curPaper = (int)curPage / 2;
                } else {
                    curPaper = -1;
                }
                pbookTurnPaper(self, curPaper, 0);
                self->m_curPage -= 2;
                self->m_flags |= 0x80002;
                sndPlaySe(&g_sndMan, 8);
                pbookShowText(self, -0x63U);
            }
        }
        if (!(self->m_flags & 2)) {
            goto done;
        }
    }
block_30:
    self->m_arrowTick = (int)(((unsigned int)self->m_arrowTick + 1) % 300U);
done:
    return 1;
}

extern "C" void pbookStepPages(MnuPBook *book)
{
    register MnuPBook *self PS2_REG("$17");
    register MnuBookPage *pageEntry PS2_REG("$16");
    register int i PS2_REG("$18");
    int pageNum;

    self = book;
    pageNum = self->m_pageNum;
    if (pageNum != 0) {
        pageEntry = self->m_pages;
        i = 0;
        if (pageNum > 0) {
            do {
                if (pageEntry->m_frame < ((MnuAnimSlot *)((int)self->m_animSlots + (pageEntry->m_animIdx << 4)))->m_len) {
                    pageEntry->m_frame++;
                }
                i += 1;
                pageEntry++;
            } while (i < self->m_pageNum);
        }
        i = 0;
        pageEntry = self->m_pages;
        if (self->m_pageNum > 0) {
            do {
                if (pageEntry->m_flags & 1) {
                    if (pageEntry->m_leftTex != -1) {
                        if (mnuBaseHasTexture(self, pageEntry->m_leftTex) != 0) {
                            pbookSetPaperTex(self, i, pageEntry->m_leftTex, 0);
                            pageEntry->m_flags = pageEntry->m_flags & ~1;
                        }
                    }
                }
                if (pageEntry->m_flags & 2) {
                    if (pageEntry->m_rightTex != -1) {
                        if (mnuBaseHasTexture(self, pageEntry->m_rightTex) != 0) {
                            pbookSetPaperTex(self, i, pageEntry->m_rightTex, 1);
                            pageEntry->m_flags = pageEntry->m_flags & ~2;
                        }
                    }
                }
                i += 1;
                pageEntry++;
            } while (i < self->m_pageNum);
        }
    }
}

extern "C" void pbookSetPaperTex(MnuPBook *self, int paperIdx, int texIdx, int isRight)
{
    PBookHdr **hdrPtr = (PBookHdr **)i3rItemGetRootMaterialAt(self->m_models[paperIdx].m_data + 0x10, isRight != 0);
    PBookItem *item = *(PBookItem **)i3rItemGetMaterialTexEntry(hdrPtr, 0);
    MnuTexSlot *base = self->m_texSlots;
    if (texIdx == -1) {
        item->m_texIdx = (isRight ? (base + 0x21) : (base + 0x20))->m_texId;
    } else {
        item->m_texIdx = (base + texIdx)->m_texId;
    }
    (*hdrPtr)->unk08++;
}

extern "C" void pbookTurnPaper(MnuPBook *self, int paperIdx, int forward)
{
    int animIdx;
    int baseAnim;
    MnuBookPage *base;

    base = &self->m_pages[paperIdx];
    baseAnim = paperIdx * 2;
    animIdx = baseAnim;
    if (forward != 0)
        animIdx = baseAnim + 1;
    base->m_frame = 0;
    base->m_animIdx = animIdx;
    mnuBaseBindAnim(self, paperIdx, animIdx);
    self->m_turnTimer = 0xA;
}

// NON_MATCHING: 12/200 differ, 7 edits: the scheduler still puts the sp18
// store before sp20, and var_s0 = 0 lands in the delay slot of the
// mnuBaseEndDraw call instead of the i3dPackGsRegWrite call.
extern "C" void mnuBaseBeginDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseEndDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseSetTexture(MnuBase *, int);
extern "C" void mnuBaseDrawQuad(MnuBase *, float, float, const MnuQuad *);
extern "C" void mnuBaseDrawModelMatrix(MnuBase *, int, float (*)[4], int, int, int);
extern "C" void MnuPBook__vfunc_06(MnuPBook *self, int stage)
{
    if ((unsigned int)(self->m_drawState - 2) < 3U) {
        MnuQuad quad;
        int i;

        mnuBaseBeginDraw(self, (I3dRenderStage *)stage);
        mnuBaseSetTexture(self, 1);
        quad.m_x = 0.0f;
        quad.m_y = 0.0f;
        quad.m_rot = 0.0f;
        quad.m_uv[0] = 0.0f;
        quad.m_uv[1] = 0.0f;
        quad.m_w = 512.0f;
        quad.m_h = 448.0f;
        quad.m_uv[3] = 0.875f;
        quad.m_color[0] = quad.m_color[1] = quad.m_color[2] = quad.m_color[3] = quad.m_uv[2] = 1.0f;
        mnuBaseDrawQuad(self, 0.0f, 0.0f, &quad);
        mnuBaseSetTexture(self, 0);
        if (self->m_curPage - 1 >= 0) {
            if (self->m_flags & 0x80000) {
                i = ((unsigned int)self->m_arrowTick >> 1) % 3U;
            } else {
                i = 0;
            }
            float texY = i * 16.0f + 48.0f;
            quad.m_w = 28.0f;
            quad.m_h = 16.0f;
            quad.m_uv[0] = 0.0f;
            quad.m_uv[1] = texY / 128.0f;
            quad.m_uv[2] = 0.21875f;
            quad.m_uv[3] = (texY + 16.0f) / 128.0f;
            mnuBaseDrawQuad(self, 100.0f, 412.0f, &quad);
        }
        if (self->m_curPage + 2 < self->m_info->m_pageCount) {
            if (self->m_flags & 0x100000) {
                i = ((unsigned int)self->m_arrowTick >> 1) % 3U;
            } else {
                i = 0;
            }
            quad.m_uv[0] = 0.0f;
            float texY = i * 16.0f + 0.0f;
            quad.m_w = 28.0f;
            quad.m_h = 16.0f;
            quad.m_uv[1] = texY / 128.0f;
            quad.m_uv[2] = 0.21875f;
            quad.m_uv[3] = (texY + 16.0f) / 128.0f;
            mnuBaseDrawQuad(self, 384.0f, 412.0f, &quad);
        }
        self->m_pkt = i3dPackGsRegWrite(self->m_pkt, 0x47, 0x503FDULL);
        mnuBaseEndDraw(self, (I3dRenderStage *)stage);
        UtlVector rot = { -1.0471975f, 3.1415925f, 0.0f, 0.0f };
        float mat[4][4];
        i3dVuIdentityMatrix(mat);
        i3dVuRotateZxy(mat, mat, &rot.x);
        mat[3][0] = 25.0f;
        mat[3][1] = 8.0f;
        mat[3][2] = 220.0f;
        MnuBookPage *page = self->m_pages;
        for (i = 0; i < self->m_pageNum; i++, page++) {
            mnuBaseDrawModelMatrix(self, stage, mat, i, page->m_animIdx, page->m_frame);
        }
    }
}

#include "mw/i3dbuild.h"

extern "C" void MnuPBook__vfunc_07(MnuPBook *self, I3dRenderStage *stage)
{
    int arr[16];
    int drawArg[6];
    MnuTexSlot *slots0;
    MnuTexSlot *slots1;
    I3dRenderNode *renderNode;
    int texCount;

    slots0 = self->m_texSlots;
    arr[0] = slots0[0].m_texId;
    slots0[0].m_texSlot = 0;
    slots1 = self->m_texSlots;
    arr[1] = slots1[1].m_texId;
    texCount = 1;
    slots1[1].m_texSlot = texCount;
    texCount = 2;
    drawArg[2] = texCount;
    drawArg[0] = 0;
    drawArg[1] = (int)arr;
    drawArg[3] = 0;
    drawArg[4] = 0;
    drawArg[5] = 0;
    renderNode = i3dRenderStageReserveRenderNode(stage, (const Arg223558 *)drawArg);
    self->m_renderNode = renderNode;
    i3dRenderStageSetRenderNode(stage, renderNode);
}

