// Menu sprite operations, 0x18BD94..0x18F6DC. These symbols are unmangled;
// no MnuRpk vtable/RTTI is present in symbols/*.tsv. Layouts are shared with
// the existing menu classes, not additional views of the same objects.
#ifndef UNK_0018BD94_H
#define UNK_0018BD94_H

#include "mnu/mnucommon.h"
#include "sdk/stddef.h"

STATIC_ASSERT(offsetof(MnuRpk, m_sprTbl) == 0x4AC, MnuRpk_sprTbl_offset);
STATIC_ASSERT(offsetof(MnuRpk, m_font) == 0x4E4, MnuRpk_font_offset);
STATIC_ASSERT(offsetof(MnuSprElem, m_currentPos) == 0x7C, MnuSprElem_currentPos_offset);

extern "C" {
int func_0018BD94(MnuRpk *);
void func_0018BEF8(MnuRpk *);
int func_0018C068(MnuRpk *);
int func_0018C130(MnuRpk *);
void func_0018C190(MnuRpk *, MnuRpkInitEnt *);
int func_0018C2E4(MnuRpk *, const char *, int);
int func_0018C448(MnuRpk *, int, MnuSpriteTrack *);
int func_0018C4D8(MnuRpk *, int, int);
int func_0018C54C(MnuRpk *, MnuSprElem *, int);
int func_0018C5A8(MnuRpk *, int, int);
int func_0018C630(MnuRpk *, int, MnuMotionTrack *);
int func_0018C6C4(MnuRpk *, int, int);
int func_0018C738(MnuRpk *, MnuSprElem *, int);
int func_0018C794(MnuRpk *, int, int);
void func_0018C814(MnuRpk *, MnuSprElem *);
int func_0018C910(MnuRpk *, MnuSpriteTrack *);
int func_0018C990(MnuRpk *, MnuSpriteKey *);
int func_0018C9D8(MnuRpk *, MnuMotionTrack *);
int func_0018CA58(MnuRpk *, MnuMotionKey *);
float func_0018CA98(MnuRpk *, int, float);
void func_0018CAC8(MnuRpk *, int, int, MnuFixedVec3 *, MnuFixedVec3 *);
void func_0018CC54(MnuRpk *, int, int, MnuFixedVec3 *, MnuFixedVec3 *);
void func_0018CD88(MnuRpk *, MnuSprElem *, int, float *, float *);
void func_0018CEEC(MnuRpk *, MnuSprElem *, int, float *, float *);
void func_0018CFF0(MnuRpk *, int, int, float *, float *);
void func_0018D08C(MnuRpk *, MnuSprElem *);
void func_0018D1E8(MnuRpk *, MnuSprElem *);
void func_0018D640(MnuRpk *, MnuSprElem *);
int func_0018D7C8(MnuRpk *, int);
void func_0018D7EC(MnuRpk *, int, int, int, int *, int *);
void func_0018DAFC(MnuRpk *, MnuSprElem *);
void func_0018DF20(MnuRpk *, MnuSprElem *);
int func_0018DFDC(MnuRpk *, int);
int func_0018E028(MnuRpk *, int, int, int, int);
void func_0018E05C(MnuRpk *, MnuSprElem *, int);
void func_0018EA9C(MnuRpk *, MnuSprElem *, unsigned char *, int, int);
int func_0018EB30(MnuRpk *, unsigned char *);
void func_0018EBA4(MnuRpk *, unsigned char *, unsigned char *, int);
int func_0018EC58(MnuRpk *, const char *theText);   // the text's width in pixels
void func_0018ED44(MnuRpk *, MnuSprElem *, unsigned char *, int, int);
int func_0018EF40(MnuRpk *, int);
void func_0018EFF0(MnuRpk *, int);
void func_0018F024(MnuRpk *theRpk = 0);
void func_0018F060(MnuRpk *theRpk = 0);
void func_0018F09C(MnuRpk *);
void func_0018F0B4(MnuRpk *);
void func_0018F0EC(MnuRpk *, int, int, int);
void func_0018F1F4(MnuRpk *, int, int, int, int, int, int *, int *);
void func_0018F2E8(MnuRpk *, int, int, int, int *, int *);
void func_0018F338(MnuRpk *, int, int, int *, int *);
void func_0018F3E0(MnuRpk *, int);
void func_0018F41C(MnuRpk *, int, int);
void func_0018F4A0(MnuRpk *, int, int, int *, int *);
void func_0018F520(MnuRpk *, int, int, int *, int *);
void func_0018F5B0(SprTexture *);
void func_0018F5E4(void *, int);
void func_0018F60C(SprTexture *);
}

// Shared animation setup keeps the two input IDs in their argument homes.
static inline void applyAnimationIds(MnuRpk *arg0, int arg1, const int &sprite, const int &motion)
{
    int temp_v1;

    if (sprite != -1) {
        func_0018C4D8(arg0, arg1, sprite);
        temp_v1 = arg1;
        arg0->m_sprTbl[temp_v1].m_vis0C = 1;
        arg0->m_sprTbl[temp_v1].m_rgba[0] = 0x80;
        arg0->m_sprTbl[temp_v1].m_rgba[1] = 0x80;
        arg0->m_sprTbl[temp_v1].m_rgba[2] = 0x80;
        arg0->m_sprTbl[temp_v1].m_rgba[3] = 0x80;
    }
    // The game reloads the second ID in v0 before setting up the call.
    register int motionId PS2_REG("$2") = motion;
    bool hasMotion = motionId != -1;
    if (hasMotion) {
        func_0018C6C4(arg0, arg1, motionId);
        arg0->setSpr08(arg1, 5);
    }
    arg0->m_sprTbl[arg1].m_vis10 = 1;
}

// The two colour tables the menus hand to func_0018D7EC and func_0018F1F4
// as their last two arguments.
extern int D_002999B0[];
extern int D_00299990[];

#endif
