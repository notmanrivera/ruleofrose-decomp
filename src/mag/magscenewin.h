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
int sceneOpenWindow(MagScene *self, int theW, int theH, int theA, int theFlag);
void sceneCloseWindow(MagScene *self, int winNo);
void sceneSetWindowPos(MagScene *self, int winNo, int theX, int theY, int theZ);
void sceneSetWindowSize(MagScene *self, int winNo, int theW, int theH);
void sceneSetWindowTexRect(MagScene *self, int theN, int theX, int theY, int theW, int theH);
void sceneFadeInWindow(MagScene *self, int theN, int theA, int theB, int theC);
void sceneFadeOutWindow(MagScene *self, int theN, int theA, int theB, int theC);
void sceneHideWindow(MagScene *self, int winNo, int theHide);
void sceneSetPageBgColor(MagScene *self, int winNo, int theA);
void sceneSetPageAlpha(MagScene *self, int winNo, int theA);
int sceneGetTextWidth(MagScene *self, int theN, const char *theText);   // width of theText in window theN
void sceneClearPage(MagScene *self, int winNo);
}

extern "C" int scenePcIsAttackStance(MagScene *self);

extern "C" int scenePcMessage(MagScene *self, int theMsg, int theArg);

extern "C" void scenePcDamage(MagScene *self, int theA, int theB);

#endif
