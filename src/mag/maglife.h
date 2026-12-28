// mag/maglife.h: the base classes of every "life" object of a scene
// (MagLife0, MagLife) and MagLifeControlChara, the life that drives a
// DogActor, with MagLifeBillboard. The hierarchy is the game's RTTI
// (notes/class_hierarchy.txt):
//
//   MagLife0 -> MagLife -> MagLifeControlChara -> MagLifeBillboard
//                                              -> MagLifeBwn, MagLifePC,
//                                                 MagLifeTest
//                       -> MagLifeBwnCtrl, MagLifeFader, MagLifeNoise,
//                          MagLifeFadeKeyHole, MagLifeMenuBase (menus),
//                          MagLifePos -> MagLifeWindow, S2dBg, ...
//
// Every method of MagLife0 and MagLife, and all of MagLifeControlChara's
// but vfunc09, is inline: their out-of-line copies are linkonce
// (asm/inline/), and every file that emits a MagLife class's RTTI also
// emits "8MagLife0" (and "7MagLife" when it emits a direct child's). The
// bodies below are those copies. vfunc09 is MagLifeControlChara's key
// method and live is MagLifeBillboard's: mag/maglife.cpp defines both, so it
// emits both classes' vtables and RTTI names ("19MagLifeControlChara",
// "16MagLifeBillboard", "8MagLife0", "7MagLife" close its .rodata).
//
// Layout: g++ 2.96 puts the vptr after the first polymorphic class's data,
// so it sits at +0x14 for all of them. MagLife's fields are +0x18..+0x2F:
// every MagLife constructor zeroes +0x20 and +0x24 (setHide/getHide), and
// the classes derived from MagLife start their own fields at +0x30.
#ifndef MAG_MAGLIFE_H
#define MAG_MAGLIFE_H

// Partial files can retain the original RTTI and its strings in asm. The
// class layout and method bodies are shared with fully translated files.
#if defined(TARGET_PS2) && defined(MAGLIFE_EXTERNAL_RTTI)
#pragma interface
#endif

#include "ror.h"
#include "dog/dogactor.h"

class MagLifeManager;
class MagScene;
struct tag_I3dRenderStage_s;

class MagLife0 {
public:
    int m_no;                       // +0x00: current mode; MagLifeControlChara::vfunc09 sets it and saves the old one only if nonzero
    int m_frame;                    // +0x04: frames in the current mode (-1 on a mode change, ++ in live)
    int m_data;                     // +0x08: argument set with the mode (vfunc09 second argument)
    int m_param;                    // +0x0C: saved with m_data into m_last3; role unclear
    int m_mask;                     // +0x10: live() runs when m_mask & MagLifeManager's mask
    // +0x14: vtable

    MagLife0()
    {
#ifdef TARGET_PS2
        *(u_long128 *)&m_no = 0;
#else
        m_no = m_frame = m_data = m_param = 0;
#endif
        m_frame = -1;
        m_no = 0;
        m_mask = 1;
    }

    virtual ~MagLife0() {}
    virtual void live() { m_frame++; }
    virtual void attached(MagLifeManager *theMan) {}
    virtual int getLevel() { return 0; }
    virtual const char *getName() = 0;
};

class MagLife : public MagLife0 {
public:
    int m_unk18;                    // +0x18
    int m_unk1C;                    // +0x1C
    // Named by MagLifeBillboard::live's assert; every MagLife constructor
    // zeroes it, but the menus keep their scene at +0x30 instead.
    MagScene *m_scene;              // +0x20
    int m_hide;                     // +0x24
    int m_unk28;                    // +0x28
    int m_unk2C;                    // +0x2C

    MagLife() { m_hide = 0; m_scene = 0; }

    virtual void live() { m_frame++; }
    virtual const char *getName() { return 0; }
    virtual void render(tag_I3dRenderStage_s *theStage) {}
    virtual void setHide(bool theHide) { m_hide = theHide; }
    virtual int getHide() { return m_hide; }
};

// One entry of a MagLifeControlChara's motion-state table. The table is a
// 0x18-byte stride; the assert strings name m_state_id, m_next_state and
// m_motion_state (the table itself).
struct MagLifeMotionState {
    int m_state_id;                 // +0x00
    const char *m_motion;           // +0x04
    short m_blendFrames;                  // +0x08
    short m_count;                  // +0x0A
    short m_speed;                  // +0x0C
    short m_unk0E;                  // +0x0E
    short m_flag;                   // +0x10
    short m_next_state;             // +0x12
    int m_sound;                    // +0x14
};

// Virtual slots 1 to 8 are MagLife0's and MagLife's; this class adds 9 to 15
// (_vt$19MagLifeControlChara). Slot 16 is not its: MagLifeBwn, MagLifePC and
// MagLifeTest each add their own, with different parameters.
class MagLifeControlChara : public MagLife {
public:
    int m_last0;                    // +0x30: the previous mode (vfunc09)
    int m_last1;                    // +0x34
    int m_last2;                    // +0x38
    int m_last3;                    // +0x3C
    int m_state;                    // +0x40
    int m_count;                    // +0x44
    int m_mode;                     // +0x48
    int m_unk4C;                    // +0x4C
    int m_unk50;                    // +0x50: setActor's second argument
    int m_ctrlMode;                    // +0x54: setActor's third argument
    DogActor *m_actor;              // +0x58
    MagLifeMotionState *m_tbl_motion_state; // +0x5C
    int m_sctPos[4];                // +0x60
    int m_sctFlag;                  // +0x70
    int m_unk74;                    // +0x74
    int m_zeroLink;                 // +0x78
    int m_unk7C;                    // +0x7C

    virtual ~MagLifeControlChara() {}
    virtual void live() { m_frame++; }
    virtual const char *getName() { return 0; }
    virtual void vfunc09(int theA, int theB) asm("MagLifeControlChara__vfunc_09");
    virtual void setActor(DogActor *theActor, int theA, int theB)
    {
        m_actor = theActor;
        m_unk50 = theA;
        m_ctrlMode = theB;
    }
    virtual DogActor *getActor() { return m_actor; }
    virtual void reset4MapJump()
    {
#ifdef TARGET_PS2
        *(u_long128 *)&m_last0 = 0;
#else
        m_last0 = m_last1 = m_last2 = m_last3 = 0;
#endif
        clearSector();
    }
    virtual void termWorld() {}
    virtual int message(int theMsg, int theArg, void *theData) { return 0; }
    virtual void renderPostProcess()
    {
        if (m_actor)
            stepMotionState();
    }

    int getMotionStateCount() const { return m_count; }
    int getLastMode() const { return m_last0; }
    int getSctFlag() const { return m_sctFlag; }
    void clearZeroLink() { m_zeroLink = 0; }
    void setZeroLink() { m_zeroLink = 1; }
    int *getSctPos() { return m_sctPos; }

    void clearSector() asm("clearSector");
    int checkStepAhead(DogVector *theOut, float theRot) asm("checkStepAhead");
    int checkSectorAhead(float theRot, DogVector *theOut = 0) asm("checkSectorAhead");
    float adjustGroundHeight() asm("adjustGroundHeight");
    void getPosOfActor(DogVector *theOut) asm("getPosOfActor");
    DogVector *getActorPosPtr() asm("getActorPosPtr");
    float getActorRotY() asm("getActorRotY");
    void resetMotionState(int theState) asm("resetMotionState");
    int getMotionState() asm("getMotionState");
    void setMotionStarted() asm("setMotionStarted");
    void setMotionEnded() asm("setMotionEnded");
    int isMotionStarted() asm("isMotionStarted");
    int isMotionEnded() asm("isMotionEnded");
    int isMotionChainLoop() asm("isMotionChainLoop");
    void clearMotionState() asm("clearMotionState");
    void setMotionStateTable(MagLifeMotionState *theTable) asm("setMotionStateTable");
    void stepMotionState() asm("stepMotionState");
    void startNextMotionState(int theState, int theArg) asm("startNextMotionState");
    void changeMotionState(int theState, int theArg) asm("changeMotionState");
    int playMotionByName(const char *theMotion, int theFlag, float theSpeed,
                      int theInterp, int theNext) asm("playMotionByName");
    int *getSector() asm("getSector");
    void updateSector() asm("updateSector");
    void playSoundAtActor(int theSound) asm("playSoundAtActor");
    void playFootstep(int *theSounds) asm("playFootstep");
    // The constructor (it stores this class's vtable); construct() is the same
    // function called as a plain method until its body is a real constructor.
    MagLifeControlChara();
    void construct() asm("__19MagLifeControlChara");
};

class MagLifeBillboard : public MagLifeControlChara {
public:
    float m_distance;               // +0x80

    virtual ~MagLifeBillboard() {}
    virtual void live();
    void setDistance(float theDistance) { m_distance = theDistance; }
    float getDistance() const { return m_distance; }
};

#endif
