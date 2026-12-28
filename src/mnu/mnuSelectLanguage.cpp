#include "include_asm.h"
#include "ror.h"
#include "mnu/mnuSelectLanguage.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "spr/sprtexture.h"
#include "snd/sndman.h"
#include "msg/msgman.h"

struct SndMan;
class GamSndMan;

extern "C" {
int mnuRpkInit(MnuRpk *theRpk, int theN);
void func_0018BC18(MnuRpk *theRpk, int theFlags);
int mnuRpkDraw(MnuRpk *theRpk);
int mnuRpkStep(MnuRpk *theRpk);
int mnuRpkTerm(MnuRpk *theRpk);
void mnuRpkInitSprites(MnuRpk *theRpk, MnuRpkInitEnt *theInit);
void mnuSaveNoise(MnuRpk *theRpk);
void mnuKeepNoiseState(MnuRpk *theRpk);
void mnuPutNoiseStateBack(MnuRpk *theRpk);
int gamApplySetting(GamMan *theGam, unsigned int theA, int theB);
void gamSndResetVolumes(GamSndMan *theSnd);
}

extern MnuRpkEntry D_002B89E0[];
extern int D_002B8A10[];
extern MnuRpkInitEnt D_002B8BF0[];
extern const char *D_002B8C90[];
extern const char D_002FB330[];
extern const char D_002FB350[];
extern MagScene D_006FBD80;
extern int D_006FE04C;

static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline int isSceneFadeEnd(MagScene *scene) { return getFadeState(scene) >= 5; }
static inline void fadeOutScene(MagSystem *sys, int a, int b, int c) { requestFadeOut(&sys->m_scene, a, b, c); }

MnuSelectLanguage::MnuSelectLanguage()
{
    m_open = 0;
    m_unk1080 = 0;
    selectLanguageResetCursor(this);
}

extern "C" void selectLanguageDtor(MnuSelectLanguage *self, int flags)
{
    selectLanguageClose(self);

    if (self->m_unk1080 != 0) {
        selectLanguageTerm(self);
    }

    MnuMsgWin *p = &self->m_msgWin[2];
    MnuMsgWin *start = &self->m_msgWin[0];

    register int two PS2_REG("$5") = 2;
    func_0018BC18(&self->m_rpk, two);

    if (start != 0) {
        if (start != p) {
            do {
                p--;
                p->~MnuMsgWin();
            } while (start != p);
        }
    }

    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void selectLanguageInit(MnuSelectLanguage *self, DogTexInfo *theTexInfo)
{
    D_006FE04C = 0;
    mnuRpkInit(&self->m_rpk, 2);
    self->m_rpk.m_loader.m_texInfo = theTexInfo;
    selectLanguageOpen(self);
    self->m_unk1080 = 1;
}

extern "C" void selectLanguageTerm(MnuSelectLanguage *self)
{
    if (self->m_unk1080 != 0) {
        mnuRpkTerm(&self->m_rpk);
        selectLanguageClose(self);
        self->m_unk1080 = 0;
    }
}

extern "C" int selectLanguageIsActive(MnuSelectLanguage *self)
{
    return self->m_unk1080;
}

extern "C" void selectLanguageOpenWindow(MnuSelectLanguage *self)
{
    int win;

    if (self->m_scene == 0) {
        ror_assert(D_002FB330, 0xA0, D_002FB350);
    }
    func_0018741C(&self->m_msgWin[0]);
    win = sceneOpenWindow(self->m_scene, 0x200, 0x100, 0, -1);
    self->m_unk1084 = win;
    sceneClearPage(self->m_scene, (unsigned int)win);
    sceneSetWindowPos(self->m_scene, (unsigned int)self->m_unk1084, 0xDC, 0x78, 0x7FFF);
    sceneSetWindowSize(self->m_scene, (unsigned int)self->m_unk1084, 0x200, 0x100);
    sceneHideWindow(self->m_scene, (unsigned int)self->m_unk1084, 0);
}

extern "C" void selectLanguageCloseWindow(MnuSelectLanguage *self)
{
    int win;

    if (self->m_scene == 0) {
        ror_assert(D_002FB330, 0xB5, D_002FB350);
    }
    win = self->m_unk1084;
    if (win >= 0) {
        sceneClearPage(self->m_scene, (unsigned int)win);
        sceneCloseWindow(self->m_scene, (unsigned int)self->m_unk1084);
        self->m_unk1084 = -1;
    }
    func_00187464(&self->m_msgWin[0]);
}

extern "C" void selectLanguageShowText(MnuSelectLanguage *self)
{
    MnuMsgWin *msgWin = &self->m_msgWin[0];

    if (self->m_scene == 0) {
        ror_assert(D_002FB330, 0xCC, D_002FB350);
    }
    if (msgWinGetState(msgWin, self->m_unk1084) != 0) {
        func_00187464(msgWin);
    }
    func_0018741C(msgWin);
    func_001874F4(msgWin, self->m_unk1084, D_002B8C90[self->m_unk107C], 0);
    func_001874AC(msgWin);
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB1A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB1B0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB1C0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB1C8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB210);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB258);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB2A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB2E8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB330);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnuSelectLanguage", D_002FB350);

extern "C" int selectLanguageStep(MnuSelectLanguage *self, BedPad *thePad)
{
    int val;
    int ret = 0;

    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_step) {
    case 0:
        mnuKeepNoiseState(&self->m_rpk);
        mnuSaveNoise(&self->m_rpk);
        gamApplySetting(&D_007812C0, 0, 4);
        gamSndResetVolumes((GamSndMan *)D_007812C0.m_snd);
        self->m_step = 1;
        break;
    case 1:
        selectLanguageLoad(self);
        self->m_step = 2;
        break;
    case 2:
        selectLanguageInitSprites(self);
        self->m_step = 3;
    case 3:
        gamApplySetting(&D_007812C0, 0, 4);
        self->m_step = 4;
    case 4:
        if (selectLanguageRun(self, thePad) == 1) {
            self->m_step = 5;
        }
        mnuRpkStep(&self->m_rpk);
        break;
    case 5:
        self->m_step = 6;
    case 6:
    default:
        self->m_rpk.setUnk04(0);
        self->m_step = 0;
        self->m_mode = 0;
        ret = -1;
        mnuPutNoiseStateBack(&self->m_rpk);
        D_007812C0.m_cursolInitFlgItem = 1;
        D_007812C0.m_cursolInitFlgStock = 1;
        gamQuery(&D_007812C0, 0x10, &val);
        gamApplySetting(&D_007812C0, 0, val);
        break;
    }
    return ret;
}

extern "C" void selectLanguageDraw(MnuSelectLanguage *self, I3dRenderStage *theRenderCtx)
{
    if (theRenderCtx != 0) {
        self->m_rpk.setRenderCtx(theRenderCtx);
        mnuRpkDraw(&self->m_rpk);
    }
}

extern "C" void selectLanguageLoad(MnuSelectLanguage *self)
{
    SprTexture *loader = &self->m_rpk.m_loader;
    sprTexStartLoad(loader, D_002B89E0, "data/mnurpk/mnusllg.rpk");
    do {

    } while (sprTexStep(loader) == 0);
}

extern "C" int selectLanguageOpen(MnuSelectLanguage *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_step = 0;
    self->m_mode = 0;
    selectLanguageOpenWindow(self);
    return 0;
}

extern "C" int selectLanguageClose(MnuSelectLanguage *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    selectLanguageCloseWindow(self);
    self->m_open = 0;
    return 0;
}

extern "C" int selectLanguageResetCursor(MnuSelectLanguage *self)
{
    self->m_unk107C = 0;
    return 0;
}

extern "C" void selectLanguageInitSprites(MnuSelectLanguage *self)
{
    MnuRpk *rpk = &self->m_rpk;
    rpk->setTbl(D_002B8A10);
    mnuRpkInitSprites(rpk, D_002B8BF0);
    rpk->setUnk04(1);
}

extern "C" int selectLanguageRun(MnuSelectLanguage *self, BedPad *thePad)
{
    int *cur;
    int ret = 0;

    switch (self->m_mode) {
    case 0:
        self->m_mode = 1;
    case 1:
        if (thePad->m_dpadRepeat & BEDPAD_UP) {
            cur = &self->m_unk107C;
            if (*cur > 0) {
                (*cur)--;
            }
            func_0017F8FC(&D_007B2580, 1);
            sceneClearPage(self->m_scene, (unsigned int)self->m_unk1084);
        } else if (thePad->m_dpadRepeat & BEDPAD_DOWN) {
            if (self->m_unk107C < 4) {
                self->m_unk107C++;
            }
            func_0017F8FC(&D_007B2580, 1);
            sceneClearPage(self->m_scene, (unsigned int)self->m_unk1084);
        }
        if ((padTriggerU(thePad) >> BEDPAD_BIT_CROSS) & 1) {
            D_006E9840.startSequence(self->m_unk107C);
            func_0017F8FC(&D_007B2580, 4);
            self->m_mode = 2;
        }
        selectLanguageShowText(self);
        break;
    case 2:
        fadeOutScene(&D_006E9840, 7, 7, 0);
        sceneClearPage(self->m_scene, (unsigned int)self->m_unk1084);
        self->m_mode = 3;
        break;
    case 3:
        if (isSceneFadeEnd(&D_006FBD80) == 1) {
            self->m_rpk.setSprVis10(1, 0);
            self->m_mode = 0;
            ret = 1;
        }
        break;
    }
    return ret;
}
