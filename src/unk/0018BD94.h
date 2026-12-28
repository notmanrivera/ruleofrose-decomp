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
int mnuRpkDraw(MnuRpk *);
void mnuRpkDrawLastPicture(MnuRpk *);
int mnuRpkStep(MnuRpk *);
int mnuRpkTerm(MnuRpk *);
void mnuRpkInitSprites(MnuRpk *, MnuRpkInitEnt *);
int mnuRpkOpenFont(MnuRpk *, const char *, int);
int sprSetTracks(MnuRpk *, int, MnuSpriteTrack *);
int sprSetTrackNo(MnuRpk *, int, int);
int sprSetTrackNoOf(MnuRpk *, MnuSprElem *, int);
int sprSetKey(MnuRpk *, int, int);
int sprSetMotionTracks(MnuRpk *, int, MnuMotionTrack *);
int sprSetMotionNo(MnuRpk *, int, int);
int sprSetMotionNoOf(MnuRpk *, MnuSprElem *, int);
int sprSetMotionKey(MnuRpk *, int, int);
void sprClear(MnuRpk *, MnuSprElem *);
int sprCountTracks(MnuRpk *, MnuSpriteTrack *);
int sprCountKeys(MnuRpk *, MnuSpriteKey *);
int sprCountMotionTracks(MnuRpk *, MnuMotionTrack *);
int sprCountMotionKeys(MnuRpk *, MnuMotionKey *);
float sprAccelForWay(MnuRpk *, int, float);
void sprSetEase(MnuRpk *, int, int, MnuFixedVec3 *, MnuFixedVec3 *);
void sprSetSlide(MnuRpk *, int, int, MnuFixedVec3 *, MnuFixedVec3 *);
void sprSetEaseF(MnuRpk *, MnuSprElem *, int, float *, float *);
void sprSetSlideF(MnuRpk *, MnuSprElem *, int, float *, float *);
void sprSetAccelMove(MnuRpk *, int, int, float *, float *);
void sprStartMotionKey(MnuRpk *, MnuSprElem *);
void sprStepMove(MnuRpk *, MnuSprElem *);
void sprStepAnim(MnuRpk *, MnuSprElem *);
int sprGetColorMode(MnuRpk *, int);
void sprSetColorFade(MnuRpk *, int, int, int, int *, int *);
void sprStepColor(MnuRpk *, MnuSprElem *);
void sprStepTexFrame(MnuRpk *, MnuSprElem *);
int sprGetPixels(MnuRpk *, int);
int sprIsOnScreen(MnuRpk *, int, int, int, int);
void sprDraw(MnuRpk *, MnuSprElem *, int);
void sprClearTextBox(MnuRpk *, MnuSprElem *, unsigned char *, int, int);
int textCountLines(MnuRpk *, unsigned char *);
void textGetLine(MnuRpk *, unsigned char *, unsigned char *, int);
int mnuRpkGetTextWidth(MnuRpk *, const char *theText);   // the text's width in pixels
void sprDrawText(MnuRpk *, MnuSprElem *, unsigned char *, int, int);
int mnuRpkBeginPacket(MnuRpk *, int);
void mnuRpkEndPacket(MnuRpk *, int);
void mnuRestoreNoise(MnuRpk *theRpk = 0);
void mnuSaveNoise(MnuRpk *theRpk = 0);
void mnuKeepNoiseState(MnuRpk *);
void mnuPutNoiseStateBack(MnuRpk *);
void sprSetTrackAndMotion(MnuRpk *, int, int, int);
void sprFadeInWithTrack(MnuRpk *, int, int, int, int, int, int *, int *);
void sprFadeIn(MnuRpk *, int, int, int, int *, int *);
void sprFadeInIfHidden(MnuRpk *, int, int, int *, int *);
void sprHide(MnuRpk *, int);
void sprFadeOut(MnuRpk *, int, int);
void sprFadeOutColors(MnuRpk *, int, int, int *, int *);
void sprFadeOutIfShown(MnuRpk *, int, int, int *, int *);
void sprTexCtor(SprTexture *);
void sprTexDtor(void *, int);
void sprTexInit(SprTexture *);
}

// Shared animation setup keeps the two input IDs in their argument homes.
static inline void applyAnimationIds(MnuRpk *arg0, int arg1, const int &sprite, const int &motion)
{
    int temp_v1;

    if (sprite != -1) {
        sprSetTrackNo(arg0, arg1, sprite);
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
        sprSetMotionNo(arg0, arg1, motionId);
        arg0->setSpr08(arg1, 5);
    }
    arg0->m_sprTbl[arg1].m_vis10 = 1;
}

// The two colour tables the menus hand to sprSetColorFade and sprFadeInWithTrack
// as their last two arguments.
extern int g_sprClearWhiteRgba[];
extern int g_sprOpaqueWhiteRgba[];

#endif
