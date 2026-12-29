// mnu/mnucommon.h: Shared menu UI helper components embedded across mnu/* and unk/Mnu*:
//   MnuRpkEntry (0x018): RPK table entry
//   MnuSprElem  (0x154): Sprite/text element in MnuRpk::m_sprTbl
//   MnuRpk      (0x8EC): RPK/sprite manager (ctor mnuRpkClear, dtor mnuRpkDtor)
//   MnuMsgWin   (0x3BC): Message window (ctor msgWinCtor, dtor msgWinDtor)
//   MnuSelect   (0x104): Selection sub-menu (ctor mnuSelectCtor, dtor mnuSelectDtor,
//                        implemented in mnu/mnuselect.cpp and mnu/mnudlg.cpp)
#ifndef MNU_MNUCOMMON_H
#define MNU_MNUCOMMON_H

#include "msg/msgman.h"
#include "spr/sprloader.h"
#include "utl/fntcanvas.h"
struct tag_I3dRenderStage_s; typedef struct tag_I3dRenderStage_s I3dRenderStage; struct I3dRenderNode;
struct MnuFixedVec3 { int x, y, z; };
struct MnuColor { int v[4]; };

// Sprite keys have a packed ID/flags word followed by six fixed-point values.
struct MnuSpriteKey {
    union {
        unsigned int m_flags;
        unsigned short m_id;
    };
    int m_values[6];
}; // size 0x1C

struct MnuMotionKey {
    int m_kind;
    int m_frames;
    union {
        struct { float m_from[3], m_to[3]; };
        int m_values[6];                // control-key payload
    };
}; // size 0x20

// One picture of a sprite sheet (MnuRpk::m_tbl; name ours). m_tex is a texture
// of m_loader, or -1 nothing, -98 a plain rectangle, -99 the frame buffer.
struct MnuSprCell {
    int m_tex;                          // +0x00
    int m_u, m_v, m_w, m_h;             // +0x04..+0x13: 1/16 pixel
}; // size 0x14

struct MnuSpriteTrack {
    int m_id;
    int m_count;
    MnuSpriteKey *m_keys;
}; // size 0x0C

struct MnuMotionTrack {
    int m_id;
    int m_count;
    MnuMotionKey *m_keys;
}; // size 0x0C

struct MnuRpkInitEnt {
    int m_id, m_iconId, m_layer, m_unk0C, m_unk10;
    int m_vis0C, m_frame, m_vis10, m_unk20;
    MnuFixedVec3 m_position;
    MnuSpriteTrack *m_tracks;
}; // size 0x34

struct MnuTextBox { int m_x, m_y, m_w, m_h; };

struct MnuRpkEntry {
    int m_id;                           // +0x00
    const char *m_name;                 // +0x04
    const char *m_texName;              // +0x08
    int m_size;                        // +0x0C
    int m_flags;                        // +0x10
    void *m_data;                       // +0x14
}; // size 0x18

struct MnuSprElem {
    int m_layer;                        // +0x000: draw pass; -1 none, 0 first pass, > 0 second pass
    int m_flags;                        // +0x004: bit 1 (0x2) hides the element
    int m_mode;                         // +0x008: move mode; 0 idle, 1 eased from/to, 2 velocity, 3 stop, 5 motion track
    int m_vis0C;                        // +0x00C
    int m_vis10;                        // +0x010
    int m_type;                         // +0x014: colour fade type 1..5, 0x100 bit repeats
    int m_rgba[4];                      // +0x018..0x027
    MnuColor m_colorFrom;               // +0x028
    MnuColor m_colorTo;                 // +0x038
    int m_savedRgba[4];                     // +0x048..0x057
    int m_shiftX;                        // +0x058
    int m_shiftY;                        // +0x05C
    int m_shiftZ;                        // +0x060
    int m_basePos[3];                   // +0x064
    int m_offsetPos[3];                 // +0x070
    float m_currentPos[3];              // +0x07C
    float m_velocity[3];                // +0x088
    float m_acceleration[3];            // +0x094
    MnuFixedVec3 m_from;                // +0x0A0
    MnuFixedVec3 m_to;                  // +0x0AC
    int m_u;                        // +0x0B8
    int m_v;                        // +0x0BC
    int m_texW;                        // +0x0C0
    int m_texH;                        // +0x0C4
    int m_drawW;                        // +0x0C8
    int m_drawH;                        // +0x0CC
    int m_forceW;                        // +0x0D0
    int m_forceH;                        // +0x0D4
    int m_iconId;                       // +0x0D8
    float m_colorRate[4];               // +0x0DC..0x0EB
    int m_colorFrames;                  // +0x0EC
    int m_colorTotal;                   // +0x0F0
    int m_frame;                        // +0x0F4: id of the current sprite key
    int m_frames;                       // +0x0F8: frames left in the current move
    int m_max;                          // +0x0FC: frames of the whole move
    int m_time;                         // +0x100: frames of the fade-in/out set with m_vis10
    int m_motion;                       // +0x104: current motion track (index into m_motionTracks)
    int m_step;                         // +0x108: current key of that motion track
    int m_texId;                       // +0x10C
    int m_no;                           // +0x110: current sprite track (index into m_sprites)
    int m_key;                          // +0x114: current key of that sprite track
    int m_attr;                         // +0x118: flags & 0xFF0000 of the current sprite key
    int m_texAnimVal;                       // +0x11C
    int m_texAnimCount;                       // +0x120
    int m_texAnimStep;                       // +0x124
    int m_unk128;                       // +0x128
    int m_texAnimMax;                       // +0x12C
    int m_texAnimPeriod;                       // +0x130
    int m_num;                          // +0x134: number of sprite tracks
    MnuSpriteTrack *m_sprites;          // +0x138: sprite tracks
    int m_max_motion;                   // +0x13C: number of motion tracks
    MnuMotionTrack *m_motionTracks;     // +0x140: motion tracks
    int m_textX;                       // +0x144
    int m_textY;                       // +0x148
    char *m_text;                       // +0x14C
    void *m_color;                      // +0x150
}; // size 0x154

struct MnuRpk {
    int m_unk00;                        // +0x000
    int m_active;                       // +0x004: 1 once the element table is set up; update and draw do nothing while 0
    SprTexture m_loader;                // +0x008..+0x43F
    FntCanvas m_canvas[1];              // +0x440..+0x4AB
    MnuSprElem *m_sprTbl;               // +0x4AC
    void *m_tbl;                        // +0x4B0: MnuSprCell[]
    int m_sprCount;                     // +0x4B4
    int m_spareMin;                       // +0x4B8
    int m_spareMax;                       // +0x4BC
    int m_spareCur;                       // +0x4C0
    int m_fadeLuma;                       // +0x4C4
    int m_noiseState;                       // +0x4C8
    int m_unk4CC;                       // +0x4CC
    I3dRenderStage *m_renderCtx[2];     // +0x4D0..+0x4D7
    unsigned long long *m_packet;       // +0x4D8
    I3dRenderNode *m_packetByCtx[2];    // +0x4DC..+0x4E3
    FntDataHdr *m_font;                 // +0x4E4 (constructor initializes one font)
    char m_textBuf[8][0x80];            // +0x4E8..+0x8E7: texts the sprites point at
    int m_useOwnFont;                       // +0x8E8

    MnuRpk() asm("mnuRpkClear");
    ~MnuRpk() asm("mnuRpkDtor");

    inline void setUnk04(int v) { m_active = v; }
    inline void setUnk8E8(int v) { m_useOwnFont = v; }
    inline void setTbl(void *p) { m_tbl = p; }
    inline void setRenderCtx(I3dRenderStage *v) { m_renderCtx[0] = v; }
    inline void setSpr08(int idx, int v) { m_sprTbl[idx].m_mode = v; }
    inline void setSprVis0C(int idx, int v) { m_sprTbl[idx].m_vis0C = v; }
    inline void setSprVis10(int idx, int v) { m_sprTbl[idx].m_vis10 = v; }
    inline void setText(int idx, char *str) {
        m_sprTbl[idx].m_textX = 0x20;
        m_sprTbl[idx].m_textY = 0;
        m_sprTbl[idx].m_text = str;
    }
}; // size 0x8EC

typedef MsgWin MnuMsgWin; // shared message-window type, size 0x3BC

struct MnuSelectBase {
    int m_open;                         // +0x000
}; // size 0x004

// Selection sub-menu (ctor mnuSelectCtor, dtor mnuSelectDtor, size 0x104)
// Offsets are this struct's own: 4 more inside MnuSelect, after m_open.
struct MnuSelectBody {
    int m_cursor[7];                    // +0x000
    int m_max[3];                       // +0x01C
    int m_pad2C[4];                     // +0x028
    int m_step;                         // +0x038
    int m_mode;                         // +0x03C
    int m_subStep;                      // +0x040
    int m_pad48[3];                     // +0x044
    int m_winX;                        // +0x050
    int m_winY;                        // +0x054
    int m_winZ;                        // +0x058
    int m_winId;                        // +0x05C
    int m_result;                       // +0x060
    int m_isHoriz;                        // +0x064
    int m_lineMask;                        // +0x068
    int m_active;                       // +0x06C
    int m_canCancel;                        // +0x070: bit 18 of the open flags
    int m_lineNum;                      // +0x074: lines split from the text
    int m_pitch;                        // +0x078: pixels from line to line
    int m_unk80;                        // +0x07C
    void *m_lines[32];                  // +0x080

    const char *getLine(int theNo) const { return (const char *)m_lines[theNo]; }
}; // size 0x100

struct MnuSelect : public MnuSelectBase, public MnuSelectBody {
}; // size 0x104

// Opens the selection menu on a text whose lines "#0#0" separates
// (mnu/mnudlg.cpp).
extern "C" void mnuSelectSetText(MnuSelect *self, const char *theText, int theFlags);

// The selection menu's empty step hook (mnu/mnudlg.cpp): always 0.
extern "C" int func_001A0BDC(MnuSelect *self, int theArg);

// One step of the selection menu: 1 on the step that closes it.
class BedPad;
extern "C" int mnuSelectRunChoice(MnuSelect *self, const BedPad *thePad);

typedef char MnuRpkEntry_size_check[sizeof(MnuRpkEntry) == 0x18 ? 1 : -1];
typedef char MnuSprElem_size_check[sizeof(MnuSprElem) == 0x154 ? 1 : -1];
typedef char MnuSpriteKey_size_check[sizeof(MnuSpriteKey) == 0x1C ? 1 : -1];
typedef char MnuMotionKey_size_check[sizeof(MnuMotionKey) == 0x20 ? 1 : -1];
typedef char MnuRpkInitEnt_size_check[sizeof(MnuRpkInitEnt) == 0x34 ? 1 : -1];
typedef char MnuRpk_size_check[sizeof(MnuRpk) == 0x8EC ? 1 : -1];
typedef char MnuMsgWin_size_check[sizeof(MnuMsgWin) == 0x3BC ? 1 : -1];
typedef char MnuSub104_size_check[sizeof(MnuSelect) == 0x104 ? 1 : -1];

#endif
