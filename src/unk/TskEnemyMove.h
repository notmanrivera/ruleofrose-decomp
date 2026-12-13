// unk/TskEnemyMove.h: TskEnemyMove (enemy pathfinding/movement task, inherits CmnITask)
// and TskEnemyAct (shared enemy attack/damage task layout used by 0x001FD424..0x002005B8).
//
// Evidence:
// - Vtable _vt$12TskEnemyMove (0x002E5040): CmnITask slots 1..5 plus virtual dtor at slot 6.
// - Inline linkonce methods (asm/inline/*12TskEnemyMove*.s): ActiveMove, set_rot_y,
//   set_random, get_dest_and_start_rot.
// - Layout recovered from func_002006B0..func_0020313C and tools/layouts.py.
#ifndef UNK_TSKENEMYMOVE_H
#define UNK_TSKENEMYMOVE_H

#include "ror.h"

#ifdef TARGET_PS2
#pragma interface
#endif

#include "sdk/math.h"
#include "sdk/string.h"
#include "task/cmnitask.h"
#include "dog/dogactor.h"
#include "mag/magsystem.h"
#include "mag/magscene.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "emy/emy.h"
#include "snd/sndman.h"
#include "unk/WrdSrv.h"
#include "unk/TskMsgMan.h"

struct TskEnemyMoveParam {
    unsigned int m_oid;                 // +0x00
    int *m_donePtr;                     // +0x04
    int m_unk08;                        // +0x08
    float m_speedScale;                 // +0x0C
    float m_walkSpeed;                  // +0x10
    float m_unk14;                      // +0x14
    float m_unk18;                      // +0x18
    float m_unk1C;                      // +0x1C
    int m_moveMode;                     // +0x20
    int m_unk24;                        // +0x24
    int m_targetOid;                    // +0x28
    float m_unk2C;                      // +0x2C
    float m_unk30;                      // +0x30
    float m_unk34;                      // +0x34
    float m_unk38;                      // +0x38
    float m_stopAngle;                  // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50
    int m_sndType;                      // +0x54
    float m_unk58;                      // +0x58
    float m_stopMargin;                 // +0x5C
}; // size 0x60

// Shared layout of the enemy attack/damage task callbacks (0x001FD424..0x002005B8).
// Dispatched via TskAttack / TskDamage m_func PTMF slot (+0x04).
class TskEnemyAct : public CmnITask {
public:
    int (TskEnemyAct::*m_func)();       // +0x04 (8 bytes)
    int m_flags;                        // +0x0C
    unsigned int m_oid;                 // +0x10
    int m_chrID;                        // +0x14
    ACHRstat *m_obj;                    // +0x18
    int m_timer;                        // +0x1C
    int m_step;                         // +0x20
    int m_mtnNo;                        // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
    int m_unk30;                        // +0x30
    unsigned int m_targetOid;           // +0x34
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    float m_unk40;                      // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    DogActor *m_unk50;                  // +0x50
    union {
        int m_unk54;                    // +0x54 (node index in func_001FF25C)
        float m_unk54f;                 // +0x54 (angle in func_001FD9BC)
    };
    float m_unk58[4];                   // +0x58..+0x67 ([0] speed in 1FD9BC; matrix row 3 in 1FF25C)
    float m_unk68[4];                   // +0x68..+0x77 (matrix row 2 in 1FF25C)
    int m_unk78[2];                     // +0x78..+0x7F
}; // size 0x80

struct TskEnemyMoveWork {
    int m_moveState;                    // +0x000 (+0x02C)
    int *m_donePtr;                     // +0x004 (+0x030)
    int m_unk34;                        // +0x008 (+0x034)
    int m_targetOid;                    // +0x00C (+0x038)
    float m_unk3C;                      // +0x010 (+0x03C)
    float m_unk40;                      // +0x014 (+0x040)
    float m_unk44;                      // +0x018 (+0x044)
    float m_unk48;                      // +0x01C (+0x048)
    float m_mtnSpeed;                   // +0x020 (+0x04C)
    float m_walkSpeed;                  // +0x024 (+0x050)
    float m_unk54;                      // +0x028 (+0x054)
    float m_unk58;                      // +0x02C (+0x058)
    int m_curMtn;                       // +0x030 (+0x05C)
    int m_unk60;                        // +0x034 (+0x060)
    int m_unk64;                        // +0x038 (+0x064)
    int m_unk68;                        // +0x03C (+0x068)
    int m_unk6C;                        // +0x040 (+0x06C)
    int m_unk70;                        // +0x044 (+0x070)
    int m_pathCount;                    // +0x048 (+0x074)
    float m_targetPos[4];               // +0x04C (+0x078..+0x087)
    SctCellPath m_cellPath;             // +0x05C (+0x088..+0x287)
    float m_pathPts[127][4];            // +0x25C (+0x288..+0xA77)
    int m_pathNum;                      // +0xA4C (+0xA78)
    int m_pathIdx;                      // +0xA50 (+0xA7C)
}; // size 0xA54

class TskEnemyMove : public CmnITask {
public:
    int m_active;                       // +0x004
    unsigned int m_oid;                 // +0x008
    int m_chrID;                        // +0x00C
    int m_unk10;                        // +0x010
    int m_sectaId;                      // +0x014
    SctCell *m_hitTbl[4];               // +0x018..+0x027
    DogActor *m_actor;                  // +0x028
    TskEnemyMoveWork m_work;            // +0x02C..+0xA7F
    int m_turnDir;                      // +0xA80
    float m_stopAngle;                  // +0xA84
    float m_selfRadius;                 // +0xA88
    float m_stopDist;                   // +0xA8C
    float m_unkA90;                     // +0xA90
    float m_unkA94;                     // +0xA94
    int m_unkA98;                       // +0xA98
    int m_unkA9C;                       // +0xA9C
    int m_unkAA0;                       // +0xAA0
    int m_unkAA4;                       // +0xAA4
    int m_unkAA8;                       // +0xAA8
    int m_unkAAC;                       // +0xAAC
    int m_unkAB0;                       // +0xAB0
    float m_unkAB4;                     // +0xAB4
    int m_sndHandle;                    // +0xAB8
    int m_sndTimer;                     // +0xABC
    int m_sndType;                      // +0xAC0
    int m_paused;                       // +0xAC4

    TskEnemyMove() asm("func_002006B0");
    virtual int get_task_type() { return 0x14; }
    virtual void pause(bool);
    virtual void init();
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskEnemyMove() asm("TskEnemyMove__vfunc_06");

    void ActiveMove() { m_active = 1; }
    inline int set_random(int v);
    inline void set_rot_y(float y);
    inline void get_dest_and_start_rot(float *pos, float &destRot, float &startRot);
}; // size 0xAC8

#ifdef TARGET_PS2
STATIC_ASSERT(sizeof(TskEnemyMove) == 0xAC8, TskEnemyMove_size);
STATIC_ASSERT(sizeof(TskEnemyAct) == 0x80, TskEnemyAct_size);
STATIC_ASSERT(sizeof(TskEnemyMoveParam) == 0x60, TskEnemyMoveParam_size);
#endif

// Globals used across unk/TskEnemyMove.
extern MagSystem D_006E9840;
extern MagScene D_006FBD80;
extern DogActor D_006FE6A0[];
extern GamTaskMan D_007A3D80;
extern EmyManager D_007B2140;
extern SndMan D_007B2580;
extern float D_006E97D8[];

// C++ helper (utl/utlmisc).
void vecTurnY(float *vec, float angle);

extern "C" {

// Math / utility helpers.
int func_0010423C(int minVal, int maxVal);
float func_001044B8(float minVal, float maxVal);
float func_0026CB00(float x, float z);

// MagScene / Effect helpers.
void func_001331F4(MagScene *, int, int, int, int, int, float);
void func_00176CC8(void *, void *);

// EmyManager / enemy helpers.
void func_00163ACC(EmyManager *, unsigned int, int);
int func_00163BE4(EmyManager *, unsigned int);
int func_00163C74(EmyManager *, unsigned int, int);
int func_00163DB8(EmyManager *, unsigned int);
void func_00163EE4(EmyManager *, unsigned int, int);
void func_0016404C(EmyManager *, unsigned int);
void func_001640AC(EmyManager *, unsigned int, int);
int func_001640E8(EmyManager *);
int func_00169A98(const float *, const float *, float);
int func_00169F94(unsigned int, unsigned short, unsigned int, float);
void func_0016A594(unsigned int, float *);
int func_0016A8A4(unsigned int, int);

// SctMap / SctLayer navigation.
void func_0017C340(SctMap *, float *, SctCell **, int, float, float);
int func_0017D298(SctLayer *, SctPathReq *);

// SndMan.
int func_00180CA8(SndMan *, int);
void func_00180EA8(SndMan *, int);

// GamMan / ObjStat / ACHRstat / GamUnqMan.
int func_001CBE38(GamMan *, unsigned int);
unsigned short func_001CBEDC(GamMan *, unsigned int);
void func_001CFBE4(GamMan *, unsigned int, float *);
void func_001CFE78(GamMan *, unsigned int, float *);
int func_001D046C(GamMan *, unsigned int);
int func_001D05F4(GamMan *, unsigned int, float *);
void func_001D06B8(GamMan *, unsigned int, float *);
void func_001D1410(GamMan *, unsigned int, unsigned int);
int func_001D19A8(GamMan *, unsigned int);
void func_001D1C80(GamMan *, unsigned int, int, void *);
ACHRstat *func_001D2B8C(GamMan *, unsigned int);
float func_001D4A3C(GamMan *, unsigned int, int);
float func_001D4AEC(GamMan *, unsigned int, int);
int func_001D5A0C(GamMan *, float *, unsigned int, int, int, void *);
int func_001D7F48(GamMan *, float *, int);
int func_001D890C(ACHRstat *, float *);
void func_001D8964(ACHRstat *, float *);
void func_001DA228(ACHRstat *, int, void *);
void func_001DA740(ACHRstat *, int, void *);
int func_001DC48C(void *, unsigned short, int, void *);

// Task / motion / attack / damage helpers.
void func_001EEAEC(void *, unsigned int, void *);
int func_001F5410(unsigned int, unsigned int, const char *, float);
int func_001F5BDC(unsigned int, int, int, int, int, float, float);
unsigned int func_001F6578(unsigned short, float *, float *);
void func_001F97C8(int, int);
int func_001FAC60(unsigned int, unsigned int, int, int, int, unsigned int, int);
int func_001FBB04(TskEnemyAct *);

// Functions in unk/TskEnemyMove.cpp.
int func_001FD424(TskEnemyAct *);
int func_001FD6BC(TskEnemyAct *);
int func_001FD9BC(TskEnemyAct *);
int func_001FDDB8(TskEnemyAct *);
int func_001FDF8C(TskEnemyAct *);
int func_001FE160(TskEnemyAct *);
void func_001FE87C(ACHRstat *, unsigned int, int, unsigned short, int);
void func_001FEB38(TskEnemyAct *, ACHRstat *, int);
void func_001FF25C(TskEnemyAct *);
int func_001FF2E0(TskEnemyAct *);
int func_001FF494(TskEnemyAct *);
int func_001FF664(TskEnemyAct *);
int func_001FF830(TskEnemyAct *);
int func_001FF9FC(TskEnemyAct *);
int func_001FFBC0(TskEnemyAct *);
int func_001FFCE0(TskEnemyAct *);
int func_001FFFC0(TskEnemyAct *);
int func_0020014C(TskEnemyAct *);
int func_002002CC(TskEnemyAct *);
int func_00200444(TskEnemyAct *);
int func_002005B8(TskEnemyAct *);
void func_00200700(TskEnemyMove *, TskEnemyMoveParam *);
int func_00200988(TskEnemyMove *, float *);
int func_00200BC4(TskEnemyMove *);
void func_00200D18(TskEnemyMove *, float *);
int func_00201164(TskEnemyMove *, float *);
void func_00201524(TskEnemyMove *, float *);
void func_002019D0(TskEnemyMove *);
unsigned int func_00201D58(TskEnemyMove *, float *);
int func_00201FA4(TskEnemyMove *, float *, float, float);
int func_00202138(TskEnemyMove *, float *);
int func_00202234(TskEnemyMove *, float *);
int func_00202380(TskEnemyMove *, float);
int func_00202638(TskEnemyMove *);
void func_00202874(TskEnemyMove *, float);
void func_00202900(TskEnemyMove *, float *, float);
int func_00202E20(TskEnemyMove *, float *, float *, int);
void func_00202F10(TskEnemyMove *);
void func_00202F60(TskEnemyMove *);
void func_00202FBC(TskEnemyMove *);
void func_00202FE4(TskEnemyMove *, float *);
void func_0020313C(TskEnemyMove *, unsigned int, float *);

} // extern "C"

inline int TskEnemyMove::set_random(int v)
{
    return func_0010423C(v * 80, v * 120) / 100;
}

inline void TskEnemyMove::set_rot_y(float y)
{
    m_actor->m_unk50.m_y = y;
    m_actor->normalizeRot();
    m_actor->m_unk90 = 1;
    m_actor->func_0010ED2C(y);
    m_actor->setRotOffset(0.0f, 0.0f, 0.0f);
}

inline void TskEnemyMove::get_dest_and_start_rot(float *pos, float &destRot, float &startRot)
{
    destRot = func_0026CB00(m_work.m_pathPts[m_work.m_pathIdx][0] - pos[0], m_work.m_pathPts[m_work.m_pathIdx][2] - pos[2]);
    startRot = m_actor->func_0010A650();
}

#endif
