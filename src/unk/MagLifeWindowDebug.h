// unk/MagLifeWindowDebug.h: the debug window's hooks into the scene's BWN
// controller (unk/MagLifeWindowDebug.cpp); each forwards to a MagLifeBwnCtrl
// call on D_006FBD80.m_bwn_ctrl.
#ifndef UNK_MAGLIFEWINDOWDEBUG_H
#define UNK_MAGLIFEWINDOWDEBUG_H

// The scene's fog as func_00143D7C, func_00143EEC and func_00143FD0 see it:
// a MagScene (from +0x2AAE0) whose fog moves to a new value, at once or over
// unk64 frames (unk60 counts them). The 8 floats are four fog distances,
// then r, g, b, a (unk/EffFire1.cpp's FogParam2934 builds one).
struct HfmRect3 { float f[8]; } __attribute__((aligned(8)));
struct HfmObj3 {
    char pad[0x2AAE0];
    HfmRect3 prev;                  // +0x2AAE0
    HfmRect3 pad2;                  // +0x2AB00
    HfmRect3 saved;                 // +0x2AB20
    HfmRect3 rect;                  // +0x2AB40
    int unk60;                      // +0x2AB60
    int unk64;                      // +0x2AB64
};

// Sets theScene's fog to *theRect: at once when theFrames <= 0, otherwise
// from the current one over theFrames frames.
extern "C" void func_00143D7C(HfmObj3 *theScene, HfmRect3 *theRect, int theFrames);

// func_00143D7C with the current fog plus theDelta's 8 floats.
extern "C" void func_00143EEC(HfmObj3 *theScene, float *theDelta, int theFrames);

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
