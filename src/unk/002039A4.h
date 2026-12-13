// unk/002039A4.h: TskEnemyTurn sound/target helpers (0x002039A4..0x00203D93),
// GamTaskBase timer methods (0x00203D94..0x002040AB), and global init/shutdown
// entrypoints (0x002040AC..0x002043DB).
//
// Evidence:
// - TskEnemyTurn class name, vtable (_vt$12TskEnemyTurn), and linkonce methods
//   (get_task_type, ActiveTurn, InactiveTurn, set_random, set_rot_y,
//   get_dest_and_start_rot) come from symbols/ghidra_symbols.tsv and
//   src/unk/TskEnemyTurn.cpp; m_actor (+0x10) is DogActor * (m_motion_now at
//   +0x1E4, m_main.m_speed at +0x1E8, getNodeIndexByName from dog/dogmodel.h).
// - GamTaskBase is defined in game/gamsnd.h (ctor func_00203D94, dtor
//   func_00203DA8).
#ifndef UNK_002039A4_H
#define UNK_002039A4_H

#include "ror.h"
#include "sdk/math.h"
#include "sdk/sifdev.h"
#include "bed/bedmemory.h"
#include "task/cmnitask.h"
#include "dog/dogactor.h"
#include "mag/magsystem.h"
#include "mag/magscene.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
#include "unk/0020ED9C.h"

class TskEnemyTurn : public CmnITask {
public:
    int m_active;                       // +0x04
    int m_oid;                          // +0x08
    int m_chrID;                        // +0x0C
    DogActor *m_actor;                  // +0x10
    int *m_donePtr;                     // +0x14
    int m_targetOid;                    // +0x18
    float m_mtnSpeed;                   // +0x1C
    int m_curMtn;                       // +0x20
    int m_turnDir;                      // +0x24
    float m_stopAngle;                  // +0x28
    float m_targetPos[3];               // +0x2C..+0x37
    int m_unk38;                        // +0x38
    int m_sndHandle;                    // +0x3C
    int m_sndTimer;                     // +0x40
    int m_sndType;                      // +0x44
    int m_paused;                       // +0x48

    virtual int get_task_type() { return 0x15; }
    virtual void pause(bool);
    virtual void init();
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskEnemyTurn();
};
STATIC_ASSERT(sizeof(TskEnemyTurn) == 0x4C, TskEnemyTurn_size);

extern BedMemory D_006E9800;
extern DogActor D_006FE6A0[];
extern GamTaskMan D_007A3D80;
extern int D_007B2140;
extern SndMan D_007B2580;
extern int D_007B40C0;

extern "C" {
void __9BedMemory(BedMemory *);
void destroy__9BedMemory(BedMemory *);
void __9MagSystem(MagSystem *);
void func_0016265C(void *);
void func_0017F0D0(SndMan *);
void func_001810F4(void *);
void func_001C05C0(GamMan *);
void func_001E7094(GamTaskMan *);
void func_0020E454(void *);
void EmyManager__vfunc_06(void *, int);
void GamMan__vfunc_01(GamMan *, int);
void func_0017F13C(SndMan *, int);
void func_00181128(void *, int);
void func_001E70DC(GamTaskMan *, int);
void func_0020E63C(void *, int);
int func_00180CA8(SndMan *, int);
int func_00180EA8(SndMan *, int);
int func_0010423C(int, int);
int func_0016A8A4(int, int);
int func_00169A98(const float *, const float *, float);
void func_0016A594(int, float *);
int func_001D05F4(GamMan *, int, float *);
int func_001CBE38(GamMan *, int);
void func_001C0D44(GamMan *);
void func_001C0D70(GamMan *);
void func_0020E664(void *);
void func_0020E690(void *);
void rxGsVSync(int);
int LoadExecPS2(const char *, int, char **);

void func_002039A4(TskEnemyTurn *);
void func_00203A00(TskEnemyTurn *);
void func_00203A28(TskEnemyTurn *, const float *);
void func_00203B44(TskEnemyTurn *, int, float *);
void func_00203DD0(GamTaskBase *);
void func_00203EA8(GamTaskBase *);
void func_00203EFC(GamTaskBase *);
void func_00203F38(GamTaskBase *);
void func_00204014(GamTaskBase *);
void func_0020406C(GamTaskBase *, unsigned int);
void func_00204090(GamTaskBase *);
}

#endif
