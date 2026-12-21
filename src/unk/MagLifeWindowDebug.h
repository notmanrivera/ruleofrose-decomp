// unk/MagLifeWindowDebug.h: the debug window's hooks into the scene's BWN
// controller (unk/MagLifeWindowDebug.cpp); each forwards to a MagLifeBwnCtrl
// call on D_006FBD80.m_bwn_ctrl.
#ifndef UNK_MAGLIFEWINDOWDEBUG_H
#define UNK_MAGLIFEWINDOWDEBUG_H

class MagScene;
union MagFogParam;

// Sets theScene's fog (MagScene::m_fogBlock) to *theFog: at once when
// theFrames <= 0, otherwise from the current one over theFrames frames.
extern "C" void func_00143D7C(MagScene *theScene, MagFogParam *theFog, int theFrames);

// func_00143D7C with the current fog plus theDelta's 8 floats.
extern "C" void func_00143EEC(MagScene *theScene, float *theDelta, int theFrames);

// func_0012A71C
extern "C" void func_00144308(int theArg);

// func_0012B7CC with level 0 (theOn) or 2
extern "C" void func_00144334(int theOn);

// func_0012B7CC with level 1 (theOn) or 0
extern "C" void func_0014457C(int theOn);

// func_0012A758(theArg, 0, 0)
extern "C" void func_00144500(int theArg);

// func_0012A974 and func_0012A9EC: the x, y, z they give (from 0, 0, 0, 1)
extern "C" void func_00144418(float *theOut);

extern "C" void func_0014448C(float *theOut);

#endif
