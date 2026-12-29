// unk/MagLifeWindowDebug.h: the debug window's hooks into the scene's BWN
// controller (unk/MagLifeWindowDebug.cpp); each forwards to a MagLifeBwnCtrl
// call on g_magSystem.m_scene.m_bwn_ctrl.
#ifndef UNK_MAGLIFEWINDOWDEBUG_H
#define UNK_MAGLIFEWINDOWDEBUG_H

class MagScene;
union MagFogParam;

// Sets theScene's fog (MagScene::m_fogBlock) to *theFog: at once when
// theFrames <= 0, otherwise from the current one over theFrames frames.
extern "C" void sceneFadeFog(MagScene *theScene, MagFogParam *theFog, int theFrames);

// sceneFadeFog with the current fog plus theDelta's 8 floats.
extern "C" void sceneAddFog(MagScene *theScene, float *theDelta, int theFrames);

// bwnCtrlUnbite
extern "C" void bwnUnbite(int theArg);

// bwnCtrlSetLevel with level 0 (theOn) or 2
extern "C" void bwnSetAuto(int theOn);

// bwnCtrlSetLevel with level 1 (theOn) or 0
extern "C" void bwnSetScripted(int theOn);

// bwnCtrlSetFind(theArg, 0, 0)
extern "C" void bwnSetFind(int theArg);

// bwnCtrlGetPos and bwnCtrlGetRot: the x, y, z they give (from 0, 0, 0, 1)
extern "C" void bwnGetPos(float *theOut);

extern "C" void bwnGetRot(float *theOut);

#endif
