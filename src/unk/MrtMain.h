#ifndef UNK_MRTMAIN_H
#define UNK_MRTMAIN_H

#include "emy/emy.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "mag/magsystem.h"
#include "snd/sndman.h"

struct MrtMain : public EmyMain {
    unsigned char m_canSee;             // +0x204
    unsigned char m_pad205[0x03];       // +0x205..+0x207
    int m_stateActive[12];              // +0x208..+0x237
    unsigned char m_unk238;             // +0x238
    unsigned char m_pad239[0x03];       // +0x239..+0x23B

    ~MrtMain();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(MrtMain) == 0x23C, MrtMain_size);

struct MrtOutYyy : public EmyOut {
    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutYyy) == 0x38, MrtOutYyy_size);

struct MrtOutSerch : public EmyOut {
    int m_unk38;                        // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutSerch) == 0x3C, MrtOutSerch_size);

struct MrtOutAtk : public EmyOut {
    int m_hitPc;                        // +0x38
    int m_hitDog;                        // +0x3C
    float m_targetPos[4];                   // +0x40..+0x4F

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutAtk) == 0x50, MrtOutAtk_size);

struct MrtOutWin : public EmyOut {
    float m_stopDist;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutWin) == 0x3C, MrtOutWin_size);

struct MrtPadBits {
    unsigned short m_pad : 12;
    unsigned short m_b12 : 1;
};

extern int _vt$7MrtMain;
extern int _vt$11MrtOutSerch;
extern int _vt$9MrtOutAtk;
extern int _vt$9MrtOutWin;
extern MrtPadBits D_006E98FA;
extern GamTaskMan g_gamTaskMan;

extern "C" {

float utlRandFloat(float, float);
int sceneGetMotionNo(MagScene *, int);

bool mrtCheckPadTriangle(MrtMain *);
int func_0014D320(MrtMain *);
int mrtCheckPcState1(MrtMain *);
int mrtCheckPcAiming(MrtMain *);
int mrtCheckPcState7(MrtMain *);
int mrtCheckNear(MrtMain *);
int mrtSerchCheckReach(EmyOut *);
int mrtSerchCheckReach2(EmyOut *);



void chrRotCtor(void *, unsigned int, int, int, float, float, float, int, int);
int objIsNear(unsigned int, unsigned int, float);
float atan2f(float, float);

}

#endif // UNK_MRTMAIN_H
