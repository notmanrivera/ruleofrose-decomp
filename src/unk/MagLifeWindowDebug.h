// unk/MagLifeWindowDebug.h: the debug window's hooks into the scene's BWN
// controller (unk/MagLifeWindowDebug.cpp); each forwards to a MagLifeBwnCtrl
// call on D_006FBD80.m_bwn_ctrl.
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
extern "C" void func_00144308(int theArg);

// bwnCtrlSetLevel with level 0 (theOn) or 2
extern "C" void func_00144334(int theOn);

// bwnCtrlSetLevel with level 1 (theOn) or 0
extern "C" void func_0014457C(int theOn);

// bwnCtrlSetFind(theArg, 0, 0)
extern "C" void func_00144500(int theArg);

// bwnCtrlGetPos and bwnCtrlGetRot: the x, y, z they give (from 0, 0, 0, 1)
extern "C" void func_00144418(float *theOut);

extern "C" void func_0014448C(float *theOut);

#endif
