// mag/magscenewin.h: MagScene's window and menu helpers (mag/magscene.cpp),
// called by address from the menus, the message windows and the enemies.
// Kept apart from mag/magscene.h so that files which cannot include the
// whole scene yet can still declare them once.
#ifndef MAG_MAGSCENEWIN_H
#define MAG_MAGSCENEWIN_H

class MagScene;

// winNo is a MagLifeWindow index.
extern "C" {
void requestFadeIn(MagScene *self, int theA, int theB, int theC);
void requestFadeOut(MagScene *self, int theA, int theB, int theC);
int getFadeState(MagScene *self);
int func_00134730(MagScene *self, int theW, int theH, int theA, int theFlag);
void func_001348B0(MagScene *self, int winNo);
void func_00134A00(MagScene *self, int winNo, int theX, int theY, int theZ);
void func_00134AB8(MagScene *self, int winNo, int theW, int theH);
void func_00134CD0(MagScene *self, int theN, int theX, int theY, int theW, int theH);
void func_00135088(MagScene *self, int theN, int theA, int theB, int theC);
void func_0013511C(MagScene *self, int theN, int theA, int theB, int theC);
void func_001351B0(MagScene *self, int winNo, int theHide);
void func_00135418(MagScene *self, int winNo, int theA);
void func_00135494(MagScene *self, int winNo, int theA);
int func_0013555C(MagScene *self, int theN, const char *theText);   // width of theText in window theN
void func_00135594(MagScene *self, int winNo);
}

extern "C" int func_0013164C(MagScene *self);

extern "C" int scenePcMessage(MagScene *self, int theMsg, int theArg);

extern "C" void func_00131690(MagScene *self, int theA, int theB);

#endif
