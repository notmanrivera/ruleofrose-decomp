// mnu/mnuSelectLanguage.h: language selection menu (0x001BDAE4..0x001BE2CC).
//
// No RTTI/vtable symbols exist for MnuSelectLanguage in symbols/*.tsv;
// struct and field names are ours, deduced from mnu/mnuSelectLanguage.cpp
// and the embedded MnuMsgWin[2] (+0x14) and MnuRpk (+0x78C) members.
#ifndef MNU_MNUSELECTLANGUAGE_H
#define MNU_MNUSELECTLANGUAGE_H

#include "ror.h"
#include "bed/bedpad.h"
#include "mnu/mnucommon.h"

class DogTexInfo;
class MagScene;

struct MnuSelectLanguage {
    int m_open;                     // +0x000
    int m_unk04;                    // +0x004
    int m_unk08;                    // +0x008
    int m_step;                     // +0x00C
    int m_mode;                     // +0x010
    MnuMsgWin m_msgWin[2];          // +0x014..+0x78B (2 * 0x3BC)
    MnuRpk m_rpk;                   // +0x78C..+0x1077 (size 0x8EC)
    MagScene *m_scene;              // +0x1078
    int m_unk107C;                  // +0x107C: selected language index (0..4)
    int m_unk1080;                  // +0x1080: initialized/active flag
    int m_unk1084;                  // +0x1084: scene window handle (-1 when closed)

    MnuSelectLanguage() asm("selectLanguageCtor");
};
STATIC_ASSERT(sizeof(MnuSelectLanguage) == 0x1088, MnuSelectLanguage_size);

extern "C" {
void selectLanguageDtor(MnuSelectLanguage *self, int flags);
void selectLanguageInit(MnuSelectLanguage *self, DogTexInfo *theTexInfo);
void selectLanguageTerm(MnuSelectLanguage *self);
int selectLanguageIsActive(MnuSelectLanguage *self);
void selectLanguageOpenWindow(MnuSelectLanguage *self);
void selectLanguageCloseWindow(MnuSelectLanguage *self);
void selectLanguageShowText(MnuSelectLanguage *self);
int selectLanguageStep(MnuSelectLanguage *self, BedPad *thePad);
void selectLanguageDraw(MnuSelectLanguage *self, I3dRenderStage *theRenderCtx);
void selectLanguageLoad(MnuSelectLanguage *self);
int selectLanguageOpen(MnuSelectLanguage *self);
int selectLanguageClose(MnuSelectLanguage *self);
int selectLanguageResetCursor(MnuSelectLanguage *self);
void selectLanguageInitSprites(MnuSelectLanguage *self);
int selectLanguageRun(MnuSelectLanguage *self, BedPad *thePad);
}

#endif // MNU_MNUSELECTLANGUAGE_H
