// unk/S2dMan.h: S2dMan, the loader of data/mnurpk/s2dman.rpk that also starts
// and stops the menu movies through RxMpegPlayer (g_rxMpegPlayer). One lives in
// MagScene at +0x84AA8.
//
// Evidence: the constructor (__6S2dMan, 0x0019226C) builds the MnuRpk at
// +0x18; open/close (0x00192318/0x0019237C) are called from MagScene's
// init/term; playMovie, startMovie and closeMovie from TskMovie and
// MnuMcd (unk/001A6830.cpp). Method names: Duet 2026-12.
#ifndef UNK_S2DMAN_H
#define UNK_S2DMAN_H

#include "mnu/mnucommon.h"

class MagScene;
class MagSystem;
struct I3dDraw;

struct S2dMan {
    int m_active;                       // +0x000
    int m_open;                         // +0x004
    unsigned int m_state;              // +0x008
    int m_pauseIdle;                        // +0x00C
    int m_idleState;                        // +0x010
    int m_unk14;                        // +0x014
    MnuRpk m_rpk;                       // +0x018
    MagSystem *m_system;                // +0x904
    MagScene *m_scene;                  // +0x908

    S2dMan();
    ~S2dMan();
    void open(I3dDraw *theDraw, MagScene *theScene);
    void close();
    int isOpen();
    void loadRpk();
    void playMovie(const char *thePath);
    void playMovieSized(const char *thePath, int theWidth, int theHeight);
    int startMovie();
    int closeMovie();
};

struct I3dLightState;
struct I3dViewState;
// S2dMan's render passes (unk/mnuBase.cpp): the movie at depth 890, then the
// sprites at depths 900 and 1000, with the scene's light and view state.
extern "C" void s2dManDrawFilm(S2dMan *self, I3dDraw *theDraw, I3dLightState *theLight, I3dViewState *theView);
extern "C" void s2dManDrawSprites(S2dMan *self, I3dDraw *theDraw, I3dLightState *theLight, I3dViewState *theView);
extern "C" tag_I3dRenderStage_s *s2dManOpenStage(S2dMan *self, I3dDraw *theDraw, float theDepth);

// The menu movie's state (movieIsOver on g_rxMpegPlayer); the S2dMan is not
// read (unk/mnuBase.cpp).
extern "C" int s2dIsMovieOver(S2dMan *self);
// The menu movie's state (movieIsReady on g_rxMpegPlayer); the S2dMan is not
// read (unk/mnuBase.cpp).
extern "C" int s2dIsMovieReady(S2dMan *self);

#endif // UNK_S2DMAN_H
