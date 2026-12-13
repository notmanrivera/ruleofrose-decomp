#include "include_asm.h"
#include "ror.h"
#include "mnu/mnuSelectLanguage.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "spr/sprtexture.h"

struct SndMan;
class GamSndMan;

extern "C" {
void func_001311BC(MagScene *theScene, int theA, int theB, int theC);
int func_00131550(MagScene *theScene);
int func_00134730(MagScene *theScene, int theW, int theH, int theC, int theD);
void func_001348B0(MagScene *theScene, unsigned int theWin);
void func_00134A00(MagScene *theScene, unsigned int theWin, int theX, int theY, int theZ);
void func_00134AB8(MagScene *theScene, unsigned int theWin, int theW, int theH);
void func_001351B0(MagScene *theScene, unsigned int theWin, int theFlag);
void func_00135594(MagScene *theScene, unsigned int theWin);
int func_0017F8FC(SndMan *theSnd, int theId);
void func_0018741C(MnuMsgWin *theWin);
void func_00187464(MnuMsgWin *theWin);
void func_001874AC(MnuMsgWin *theWin);
void func_001874F4(MnuMsgWin *theWin, int theWinNo, const char *theText, int theFlag);
int func_001875C0(MnuMsgWin *theWin, int theWinNo);
int func_0018BCC0(MnuRpk *theRpk, int theN);
void func_0018BC18(MnuRpk *theRpk, int theFlags);
int func_0018BD94(MnuRpk *theRpk);
int func_0018C068(MnuRpk *theRpk);
int func_0018C130(MnuRpk *theRpk);
void func_0018C190(MnuRpk *theRpk, MnuRpkInitEnt *theInit);
void func_0018F060(MnuRpk *theRpk);
void func_0018F09C(MnuRpk *theRpk);
void func_0018F0B4(MnuRpk *theRpk);
void func_001C6CCC(GamMan *theGam, int theA, int *theOut);
int func_001C9C1C(GamMan *theGam, unsigned int theA, int theB);
void func_001E107C(GamSndMan *theSnd);
}

extern MnuRpkEntry D_002B89E0[];
extern int D_002B8A10[];
extern MnuRpkInitEnt D_002B8BF0[];
extern const char *D_002B8C90[];
extern const char D_002FB330[];
extern const char D_002FB350[];
extern MagScene D_006FBD80;
extern int D_006FE04C;
extern SndMan D_007B2580;

static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline int isSceneFadeEnd(MagScene *scene) { return func_00131550(scene) >= 5; }
static inline void fadeOutScene(MagSystem *sys, int a, int b, int c) { func_001311BC(&sys->m_scene, a, b, c); }

MnuSelectLanguage::MnuSelectLanguage()
{
    m_open = 0;
    m_unk1080 = 0;
    func_001BE0C0(this);
}

extern "C" void func_001BDB4C(MnuSelectLanguage *self, int flags)
{
    func_001BE084(self);

    if (self->m_unk1080 != 0) {
        func_001BDC54(self);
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

extern "C" void func_001BDC00(MnuSelectLanguage *self, DogTexInfo *theTexInfo)
{
    D_006FE04C = 0;
    func_0018BCC0(&self->m_rpk, 2);
    self->m_rpk.m_loader.m_texInfo = theTexInfo;
    func_001BE048(self);
    self->m_unk1080 = 1;
}

extern "C" void func_001BDC54(MnuSelectLanguage *self)
{
    if (self->m_unk1080 != 0) {
        func_0018C130(&self->m_rpk);
        func_001BE084(self);
        self->m_unk1080 = 0;
    }
}

extern "C" int func_001BDC94(MnuSelectLanguage *self)
{
    return self->m_unk1080;
}

extern "C" void func_001BDC9C(MnuSelectLanguage *self)
{
    int win;

    if (self->m_scene == 0) {
        ror_assert(D_002FB330, 0xA0, D_002FB350);
    }
    func_0018741C(&self->m_msgWin[0]);
    win = func_00134730(self->m_scene, 0x200, 0x100, 0, -1);
    self->m_unk1084 = win;
    func_00135594(self->m_scene, (unsigned int)win);
    func_00134A00(self->m_scene, (unsigned int)self->m_unk1084, 0xDC, 0x78, 0x7FFF);
    func_00134AB8(self->m_scene, (unsigned int)self->m_unk1084, 0x200, 0x100);
    func_001351B0(self->m_scene, (unsigned int)self->m_unk1084, 0);
}

extern "C" void func_001BDD48(MnuSelectLanguage *self)
{
    int win;

    if (self->m_scene == 0) {
        ror_assert(D_002FB330, 0xB5, D_002FB350);
    }
    win = self->m_unk1084;
    if (win >= 0) {
        func_00135594(self->m_scene, (unsigned int)win);
        func_001348B0(self->m_scene, (unsigned int)self->m_unk1084);
        self->m_unk1084 = -1;
    }
    func_00187464(&self->m_msgWin[0]);
}

extern "C" void func_001BDDBC(MnuSelectLanguage *self)
{
    MnuMsgWin *msgWin = &self->m_msgWin[0];

    if (self->m_scene == 0) {
        ror_assert(D_002FB330, 0xCC, D_002FB350);
    }
    if (func_001875C0(msgWin, self->m_unk1084) != 0) {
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

extern "C" int func_001BDE58(MnuSelectLanguage *self, BedPad *thePad)
{
    int val;
    int ret = 0;

    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_step) {
    case 0:
        func_0018F09C(&self->m_rpk);
        func_0018F060(&self->m_rpk);
        func_001C9C1C(&D_007812C0, 0, 4);
        func_001E107C((GamSndMan *)D_007812C0.m_snd);
        self->m_step = 1;
        break;
    case 1:
        func_001BE004(self);
        self->m_step = 2;
        break;
    case 2:
        func_001BE0CC(self);
        self->m_step = 3;
    case 3:
        func_001C9C1C(&D_007812C0, 0, 4);
        self->m_step = 4;
    case 4:
        if (func_001BE110(self, thePad) == 1) {
            self->m_step = 5;
        }
        func_0018C068(&self->m_rpk);
        break;
    case 5:
        self->m_step = 6;
    case 6:
    default:
        self->m_rpk.setUnk04(0);
        self->m_step = 0;
        self->m_mode = 0;
        ret = -1;
        func_0018F0B4(&self->m_rpk);
        D_007812C0.m_cursolInitFlgItem = 1;
        D_007812C0.m_cursolInitFlgStock = 1;
        func_001C6CCC(&D_007812C0, 0x10, &val);
        func_001C9C1C(&D_007812C0, 0, val);
        break;
    }
    return ret;
}

extern "C" void func_001BDFE0(MnuSelectLanguage *self, void *theRenderCtx)
{
    if (theRenderCtx != 0) {
        self->m_rpk.setRenderCtx(theRenderCtx);
        func_0018BD94(&self->m_rpk);
    }
}

extern "C" void func_001BE004(MnuSelectLanguage *self)
{
    SprTexture *loader = &self->m_rpk.m_loader;
    func_0018F744(loader, D_002B89E0, "data/mnurpk/mnusllg.rpk");
    do {

    } while (func_0018FEBC(loader) == 0);
}

extern "C" int func_001BE048(MnuSelectLanguage *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_step = 0;
    self->m_mode = 0;
    func_001BDC9C(self);
    return 0;
}

extern "C" int func_001BE084(MnuSelectLanguage *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    func_001BDD48(self);
    self->m_open = 0;
    return 0;
}

extern "C" int func_001BE0C0(MnuSelectLanguage *self)
{
    self->m_unk107C = 0;
    return 0;
}

extern "C" void func_001BE0CC(MnuSelectLanguage *self)
{
    MnuRpk *rpk = &self->m_rpk;
    rpk->setTbl(D_002B8A10);
    func_0018C190(rpk, D_002B8BF0);
    rpk->setUnk04(1);
}

extern "C" int func_001BE110(MnuSelectLanguage *self, BedPad *thePad)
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
            func_00135594(self->m_scene, (unsigned int)self->m_unk1084);
        } else if (thePad->m_dpadRepeat & BEDPAD_DOWN) {
            if (self->m_unk107C < 4) {
                self->m_unk107C++;
            }
            func_0017F8FC(&D_007B2580, 1);
            func_00135594(self->m_scene, (unsigned int)self->m_unk1084);
        }
        if ((padTriggerU(thePad) >> BEDPAD_BIT_CROSS) & 1) {
            D_006E9840.startSequence(self->m_unk107C);
            func_0017F8FC(&D_007B2580, 4);
            self->m_mode = 2;
        }
        func_001BDDBC(self);
        break;
    case 2:
        fadeOutScene(&D_006E9840, 7, 7, 0);
        func_00135594(self->m_scene, (unsigned int)self->m_unk1084);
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
