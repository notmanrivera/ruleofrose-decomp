#include "include_asm.h"
#include "sdk/vu0copy.h"
#include "mag/maghit.h"
#include "utl/gamemath.h"
#include "m2c.h"
#include "utl/utlbtl.h"
#include "unk/0020ED9C.h"
#include "unk/TskMtnMove.h"
#include "game/gamflags.h"
#include "sdk/stddef.h"
#include "mag/magsystem.h"
#include "ror.h"
#include "unk/TskMsgMan.h"
#include "sdk/string.h"
#include "game/gamsnd.h"
#include "sdk/math.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamoid.h"
#include "unk/S2dMan.h"
#include "snd/sndman.h"
#include "snd/rxmpeg.h"
#include "msg/msgman.h"
#include "unk/001D3B44.h"
#include "unk/MagLifeWindowDebug.h"
#include "unk/DisplayMessage.h"
extern "C" int scePrintf(const char *, ...);
extern "C" int func_001913C4(S2dBg *, int, const char *);
extern "C" void func_0019143C(S2dBg *, int, int);
extern "C" void func_00191478(S2dBg *, int, int);
static inline S2dBg *getS2dBg(MagScene *scene)
{
    return &scene->m_bg;
}
static inline int s2dBgStart(S2dBg *p)
{
    int ret;
    if (p->m_loadState == 0) {
        p->m_loadState = 1;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
static inline int s2dBgNext(S2dBg *p)
{
    int ret;
    if (p->m_loadState == 2) {
        p->m_loadState = 3;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
static inline bool s2dBgIsState(S2dBg *p, unsigned int v)
{
    return p->m_loadState == v;
}
static inline bool isState5(int v)
{
    return v == 5;
}
static inline void s2dBgFinish(S2dBg *p)
{
    if (p->m_loadState == 5) {
        p->m_loadState = 6;
    }
}
static inline void s2dBgFinishWait(S2dBg *p)
{
    if (p->m_loadState == 6) {
        p->m_loadState = 7;
    }
}
struct SndMan;
extern "C" int func_001EAF00(TskMoveTypeGen *);
extern "C" int func_001EE7F0(unsigned int, unsigned short, float, float, int *, int, float);
extern "C" void func_001F1298(unsigned int, float, int, float);
extern "C" int func_0010456C(UtlHitLine *);
extern "C" void func_001311F4(MagScene *, int *);
extern "C" void func_001CB57C(GamMan *, float *);
extern "C" void func_001EAFB0(TskMoveTypeGen *, float);
extern "C" void func_001F1670(unsigned int, float, int, float, float, int, int);
extern "C" float func_001EA5EC(TskMoveTypeGen *);
extern "C" void func_001ED1D0(TskMoveSectaFindPath *);
extern "C" float func_001E9CB4(TskMoveTypeGen *);
extern "C" void func_001F0434(void *, unsigned int, int, int, float, float, float, int, int);
extern "C" void func_001C65E8(GamMan *, int);
extern "C" int func_001A074C(MnuSub104 *);
extern "C" void func_001A0684(MnuSub104 *, int);
extern "C" void func_00211BE4(ScrMan *, unsigned int, int, int, int);
extern "C" int func_00213D00(ScrMan *, unsigned int, int);
extern "C" void func_001CD044(GamMan *, int, int, int, int, int);
extern "C" void func_001C5D08(GamMan *, int);
extern "C" int func_001A0BA0(MnuSub104 *);
extern "C" int func_001A06D4(MnuSub104 *, int);
extern "C" void func_001CF95C(GamMan *);
extern "C" void sceVu0AddVector(float *, float *, const float *);
extern "C" int rand();
extern "C" void func_001F11A0(int, float, float, float);
extern "C" void func_001F0F9C(unsigned int, float, float);
extern "C" void func_001EC834(TskMovePointPath *);
extern "C" int func_00191F98(S2dMes *, int);
extern "C" int func_00191F44(S2dMes *, int);
extern "C" int func_00191E58(S2dMes *, int, int);
extern "C" float func_001F6C14(int, float);
extern "C" int func_001F6B8C(float, float);
extern "C" void func_001F6308(int, int, int, int, unsigned int, float, const char *);
extern "C" float func_001D4A3C(GamMan *, unsigned int, int *);
extern "C" float func_001333E4(MagScene *, int, int);
extern "C" void func_001331F4(MagScene *, int, int, int, int, int, float);
extern "C" int func_001D8B5C(ObjStat *, float *);
extern "C" void func_001D8B9C(ObjStat *, float *);
extern "C" float func_00217F10(float, float);
extern "C" void func_001F61EC(unsigned int);
extern "C" void func_0018761C(MsgWin *, int);
extern "C" const char D_002FDBF0[];
extern "C" float func_002180E4(float *outLen, float x, float y);
struct Ecbe0Targets { char pad[0x10]; int targets[128]; };
static inline void pause_v2(unsigned int no, MagSystem *sys)
{
    func_001351B0(&sys->m_scene, no, 1);
    S2dMes *s = &sys->m_scene.m_s2dMes;
    func_00191F44(s, 0);
    func_00191F44(s, 2);
    func_00191F44(s, 1);
    func_00191F44(s, 3);
    func_00191F44(s, 5);
    func_00191F44(s, 4);
    func_00191F44(s, 6);
    func_00191F44(s, 7);
    func_00191F44(s, 8);
    func_00191F44(s, 9);
    func_00191F44(s, 0xA);
    func_00191F44(s, 0xB);
    func_00191F44(s, 0xC);
    func_00191F44(s, 0xD);
}
static inline void resume_v2(unsigned int no, MagSystem *sys)
{
    func_001351B0(&sys->m_scene, no, 0);
    S2dMes *s = &sys->m_scene.m_s2dMes;
    func_00191F98(s, 0);
    func_00191F98(s, 2);
    func_00191F98(s, 1);
    func_00191F98(s, 3);
    func_00191F98(s, 5);
    func_00191F98(s, 4);
    func_00191F98(s, 6);
    func_00191F98(s, 7);
    func_00191F98(s, 8);
    func_00191F98(s, 9);
    func_00191F98(s, 0xA);
    func_00191F98(s, 0xB);
    func_00191F98(s, 0xC);
    func_00191F98(s, 0xD);
}
extern DogActor D_006FE6A0[];
extern int D_002FDFB0;
static inline DogActor *getDogActor(MagScene *scene, int idx)
{
    return &scene->m_actor[idx];
}
struct GamHitInfo {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    GamHitInfo() { unk10 = 0; }
};
#ifdef TARGET_PC
extern int _vt$9TskMsgMan;
extern int _vt$8TskMovie;
extern int _vt$10TskSysFunc;
extern int _vt$9TskRotAdj;
extern int _vt$16TskMoveTypeRound;
extern int _vt$14TskMoveTypeGen;
extern int _vt$12TskMoveSecta;
extern int _vt$20TskMoveSectaFindPath;
extern int _vt$16TskMovePointPath;
extern int _vt$13TskMovePhysic;
extern int _vt$10TskMoveAdj;
extern int _vt$9TskChrRot;
extern int _vt$12TskFrameFunc;
extern int _vt$12TskAvoidMove;
extern int _vt$9TskAttach;
extern int _vt$11TskSeqEvent;
#endif
extern int D_002FE590;
// u_long128: include/target.h
struct m2c_block8 { int w[2]; };
extern int D_002FE588;
extern int D_002FE5E0;
extern int D_002FE5E8;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern MagScene D_006FBD80;
extern int D_0073E91C;
extern GamTaskMan D_007A3D80;

// declarations from the code that moved to unk/TskMtnMove:

TskMoveTypeGen::TskMoveTypeGen(unsigned int theOid, int theType, int theTarget, int theMtn, float theA, float theB)
{
    m_oid = theOid;
    ObjStat *actor = D_007812C0.getACHRstat(theOid);
    m_obj = actor;
    int no = actor->getChrID();
    m_type = theType;
    m_chrID = no;
    m_targetOid = theTarget;
    m_baseSpeed = theA;
    m_unkA4 = theMtn;
    m_unk84 = 0;
    memset(&m_func, 0, 8);
    m_flg = 0;
    m_fixedCnt = 0;
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1100, &m_mtn);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1103, &m_mtnSpeed);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1101, &m_turnMtnPos);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1102, &m_turnMtnNeg);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1105, &m_unkB4);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1104, &m_rotSpeed);
    m_mtnSpeed *= (1.0f / 60.0f);
    int last = 5;
    bool isBad = false;
    if (last < m_type && (!(m_mtnSpeed > 0.0001f) || !(m_mtnSpeed < 1.0f))) isBad = true;
    if (isBad) m_mtnSpeed = (1.0f / 60.0f);
    if (m_obj->checkFlg(0x400000)) m_flg |= 1;
    float *rot = m_rot.f;
    float *pos = m_pos.f;
    { DogActor *d = D_006FBD80.getActor(m_chrID);
    rot[0] = d->m_rot.m_x; rot[1] = d->m_rot.m_y; rot[2] = d->m_rot.m_z; }
    { DogActor *d = D_006FBD80.getActor(m_chrID);
    pos[0] = d->m_pos.m_x; pos[1] = d->m_pos.m_y; pos[2] = d->m_pos.m_z; }
    DogActor *d = D_006FBD80.getActor(m_chrID);
    m_rot.f[0] = 0.0f;
    m_rot.f[1] = d->func_0010A650();
    m_rot.f[2] = 0.0f;
    do { func_001EAFB0(this, func_001E9CB4(this)); } while (0);
}

TskMoveTypeGen::~TskMoveTypeGen()
{
}

void TskMoveTypeGen::term()
{
}

// D_002FDA88: the end of unk/TskMtnMove's .rodata now (config/splits_manual.tsv)

// D_002FDA98: the end of unk/TskMtnMove's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDAC0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDAC8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDAD0);

extern int D_002FDAC0;
extern int D_002FDAC8;
extern int D_002FDAD0;

// The steps the types share: 0..7 walk; 8..14 do the same, their motion driven by a TskMtnMove.
static inline bool isRun(const int &type) { return type >= 8; }

// Sets up the steps for the type: m_targetOid is an object's id (types 3, 4),
// or the address of a velocity (0), a distance (1, 2) or a place (5, 6, 7).
extern "C" float func_001E9CB4(TskMoveTypeGen *arg0)
{
    float dist;
    float angle = 0.0f;
    vu0CopyVector(arg0->m_lastPos.f, arg0->m_pos.f);
    switch (arg0->m_type) {
    case 0:
    case 8: {
        const float *vel = (const float *)arg0->m_targetOid;
        arg0->m_vel.f[0] = vel[0];
        arg0->m_vel.f[1] = vel[1];
        arg0->m_vel.f[2] = vel[2];
        angle = func_00217F10(arg0->m_vel.f[0], arg0->m_vel.f[2]);
        arg0->m_cnt = (unsigned int)arg0->m_baseSpeed;
        if (isRun(arg0->m_type)) {
            arg0->m_unk84 = (int)func_001F59B4(arg0->m_oid, arg0->m_mtn, -1, 0x100, 0, arg0->m_mtnSpeed, angle);
            arg0->m_halfCnt = 0;
        } else {
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    }
    case 1:
    case 9: {
        angle = arg0->m_rot.f[1];
        arg0->m_cnt = (unsigned int)arg0->m_baseSpeed;
        arg0->m_speed = *(const float *)arg0->m_targetOid;
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        if (isRun(arg0->m_type)) {
            arg0->m_unk84 = 0;
            arg0->m_unk84 = (int)func_001F59B4(arg0->m_oid, arg0->m_mtn, -1, 0x100, 0, arg0->m_mtnSpeed, 32769.0f);
            arg0->m_halfCnt = 0;
        } else {
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    }
    case 3:
    case 4:
    case 11:
    case 12:
        arg0->m_curTargetOid = arg0->m_targetOid;
        arg0->m_speed = arg0->m_baseSpeed;
        func_001D05F4(&D_007812C0, arg0->m_targetOid, arg0->m_targetPos.f);
        angle = func_002180E4(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        angle = arg0->m_speed < 0.0f ? wrapPi(angle + 3.14159265358979323846) : wrapPi(angle);
        arg0->m_unk84 = 0;
        if (isRun(arg0->m_type)) {
            arg0->m_cnt = func_001EE7F0(arg0->m_oid, arg0->m_chrID, angle, dist, &arg0->m_unk84, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
            arg0->m_cnt = (int)(dist / arg0->m_speed);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        if (arg0->m_type == 4 || arg0->m_type == 12) {
            arg0->m_cnt = arg0->m_fixedCnt = arg0->m_unkA4;
        }
        break;
    case 5:
    case 13:
        arg0->m_speed = arg0->m_baseSpeed;
        { const float *to = (const float *)arg0->m_targetOid;
        arg0->m_targetPos.f[0] = to[0];
        arg0->m_targetPos.f[1] = to[1];
        arg0->m_targetPos.f[2] = to[2];
        arg0->m_targetPos.f[3] = to[3];
        }
        angle = func_002180E4(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        if (isRun(arg0->m_type)) {
            arg0->m_unk84 = 0;
            arg0->m_cnt = func_001EE7F0(arg0->m_oid, arg0->m_chrID, angle, dist, &arg0->m_unk84, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
            arg0->m_cnt = (int)(dist / arg0->m_speed);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    case 7:
        arg0->m_speed = arg0->m_baseSpeed;
        { const float *to = (const float *)arg0->m_targetOid;
        arg0->m_targetPos.f[0] = to[0];
        arg0->m_targetPos.f[1] = to[1];
        arg0->m_targetPos.f[2] = to[2];
        arg0->m_targetPos.f[3] = to[3];
        }
        angle = func_002180E4(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
        arg0->m_cnt = (int)(dist / arg0->m_speed);
        angle = wrapPi(angle);
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        break;
    case 2:
    case 10:
        arg0->m_unk18 = *(const float *)arg0->m_targetOid;
        angle = arg0->m_rot.f[1];
        arg0->m_cnt = (unsigned int)arg0->m_baseSpeed;
        arg0->m_speed = arg0->m_unk18 / arg0->m_cnt;
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        if (isRun(arg0->m_type)) {
            arg0->m_unk84 = (int)func_001F59B4(arg0->m_oid, arg0->m_mtn, -1, 0x100, 0, arg0->m_mtnSpeed, 32769.0f);
            arg0->m_halfCnt = 0;
        } else {
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    case 6:
    case 14:
        { const float *to = (const float *)arg0->m_targetOid;
        arg0->m_targetPos.f[0] = to[0];
        arg0->m_targetPos.f[1] = to[1];
        arg0->m_targetPos.f[2] = to[2];
        arg0->m_targetPos.f[3] = to[3];
        }
        angle = func_002180E4(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        if (isRun(arg0->m_type)) {
            arg0->m_cnt = func_001EE7F0(arg0->m_oid, arg0->m_chrID, angle, dist, &arg0->m_unk84, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            arg0->m_cnt = (int)arg0->m_baseSpeed;
            arg0->m_speed = (int)(dist / arg0->m_cnt);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    }
    if (isRun(arg0->m_type)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FDAC0;
    } else if (arg0->m_obj->checkFlg(0x40) && !arg0->m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FDAC8;
    } else {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FDAD0;
    }
    return angle;
}

extern "C" float func_001EA5EC(TskMoveTypeGen *arg0)
{
    float dist;
    float angle = 0.0f;
    float *pos = arg0->m_pos.f;
    DogActor *actor = getDogActor(&D_006FBD80, arg0->m_chrID);
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    int task = static_cast<ACHRstat *>(arg0->m_obj)->m_mtnTaskID;
    if (!func_001E7D7C(&D_007A3D80, task)) {
        actor = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *rot = arg0->m_rot.f;
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
    } else {
        arg0->m_rot.f[1] = static_cast<TskMtnMove *>(func_001E79C0(&D_007A3D80, task))->m_unk6C;
    }
    vu0CopyVector(arg0->m_lastPos.f, pos);
    switch (arg0->m_type) {
    case 3:
    case 4:
    case 11:
    case 12: {
        arg0->m_curTargetOid = arg0->m_targetOid;
        arg0->m_speed = arg0->m_baseSpeed;
        func_001D05F4(&D_007812C0, arg0->m_targetOid, arg0->m_targetPos.f);
        angle = func_002180E4(&dist, arg0->m_targetPos.f[0] - pos[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        angle = arg0->m_speed < 0.0f ? wrapPi(angle + 3.14159265358979323846) : wrapPi(angle);
        arg0->m_unk84 = 0;
        if (isRun(arg0->m_type)) {
            arg0->m_cnt = func_001EE7F0(arg0->m_oid, arg0->m_chrID, 32769.0f, dist, &arg0->m_unk84, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
            arg0->m_cnt = (int)(dist / arg0->m_speed);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        if (arg0->m_type == 4 || arg0->m_type == 12) arg0->m_cnt = arg0->m_fixedCnt;
        break;
    }
    }
    if (isRun(arg0->m_type)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FDAC0;
    } else if (arg0->m_obj->checkFlg(0x40) && !arg0->m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FDAC8;
    } else {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FDAD0;
    }
    return angle;
}

extern "C" int func_001EAA38(TskMoveTypeGen *arg0)
{
    if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0 ||
        arg0->m_cnt == 1) {
        func_001D8964(arg0->m_obj, arg0->m_rot.f);
        arg0->m_cnt = 2;
        return 0;
    }
    arg0->m_unk84 = 0;
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p30 = arg0->m_pos.f;
        p30[0] = d->m_pos.m_x;
        p30[1] = d->m_pos.m_y;
        p30[2] = d->m_pos.m_z;
    }
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p40 = arg0->m_rot.f;
        p40[0] = d->m_rot.m_x;
        p40[1] = d->m_rot.m_y;
        p40[2] = d->m_rot.m_z;
    }
    arg0->m_rot.f[1] = (getDogActor(&D_006FBD80, arg0->m_chrID))->func_0010A650();
    float f = func_001E9CB4((TskMoveTypeGen *)arg0);
    if (arg0->m_type < 8) {
        func_001F0F9C(arg0->m_oid, f, arg0->m_rotSpeed);
    } else {
        func_001F11A0(arg0->m_oid, arg0->m_rot.f[1], f, arg0->m_rotSpeed);
    }
    return 0;
}


extern "C" int func_001EAB54(TskMoveTypeGen *arg0)
{
    GamStatOut out;
    float *temp_s1;

    temp_s1 = arg0->m_pos.f;
    if ((arg0->m_flg & 1) != 0) {
        if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    if (func_001D544C(&D_007812C0, arg0->m_oid, &out, 0) != 0) {
        vu0CopyVector(temp_s1, (const float *)&arg0->m_lastPos);
        scePrintf(D_002FDBF0, out.m_oid);
        return 0;
    }
    sceVu0AddVector((float *)temp_s1, (float *)temp_s1, (const float *)&arg0->m_vel);
    if (func_001D8ADC(arg0->m_obj, (float *)temp_s1) != 0) {
        arg0->m_cnt--;
        vu0CopyVector((float *)&arg0->m_lastPos, temp_s1);
        return 0;
    }
    return func_001EAF00(arg0);
}

extern "C" int func_001EAC38(TskMoveTypeGen *arg0)
{
    TskVec4 *pos = &arg0->m_pos;

    if ((arg0->m_flg & 1) != 0) {
        if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&arg0->m_vel);
    func_001D8B9C(arg0->m_obj, pos->f);
    arg0->m_cnt = arg0->m_cnt - 1;
    return 0;
}

extern "C" int func_001EACB8(TskMoveTypeGen *arg0)
{
    float dist;
    float ang;
    int cnt;

    if (arg0->m_flg & 1) {
        if (arg0->m_flg & 2) {
            if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) == 0) {
                int a = arg0->m_unk84;
                arg0->m_flg &= ~2;
                ((TskMtnMove *)a)->m_flags &= ~1;
            }
        } else if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            int b = arg0->m_unk84;
            arg0->m_flg |= 2;
            ((TskMtnMove *)b)->m_flags |= 1;
        }
    }
    if (arg0->m_cnt < arg0->m_halfCnt) {
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p30 = arg0->m_pos.f;
            p30[0] = d->m_pos.m_x;
            p30[1] = d->m_pos.m_y;
            p30[2] = d->m_pos.m_z;
        }
        ang = func_002180E4(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        arg0->m_cnt = func_001EE7F0(
            arg0->m_oid,
            (unsigned short)arg0->m_chrID,
            ang,
            dist,
            &arg0->m_unk84,
            arg0->m_mtn,
            arg0->m_mtnSpeed);
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p40 = arg0->m_rot.f;
            p40[0] = d->m_rot.m_x;
            p40[1] = d->m_rot.m_y;
            p40[2] = d->m_rot.m_z;
        }
        func_001F11A0(arg0->m_oid, arg0->m_rot.f[1], ang, 1.0f);
        cnt = arg0->m_cnt;
        if (cnt >= 6) {
            arg0->m_halfCnt = cnt / 2;
        } else {
            arg0->m_halfCnt = 0;
        }
    }
    arg0->m_cnt--;
    return 0;
}

int TskMoveTypeGen::exec(int, int, void *)
{
    TskMoveTypeGen *arg0 = this;
    if (arg0->m_cnt > 0) {
        (arg0->*(arg0->m_func))();
    } else {
        return func_001EAF00((TskMoveTypeGen *)arg0);
    }
}

extern "C" int func_001EAF00(TskMoveTypeGen *arg0)
{
    int temp_v0;
    int temp_v1;

    temp_v1 = arg0->m_type;
    if (temp_v1 < 3) {
        goto fail;
    }
    if (temp_v1 >= 5) {
        if (temp_v1 >= 0xD) {
            goto fail;
        }
        if (temp_v1 < 0xB) {
            goto fail;
        }
    }
    if ((unsigned int)arg0->m_chrID >= 0x201U) {
        arg0->m_chrID = arg0->m_obj->getChrID();
    }
    func_001EAFB0(arg0, func_001EA5EC(arg0));
    temp_v0 = arg0->m_fixedCnt;
    if (temp_v0 > 0) {
        arg0->m_cnt = temp_v0;
    }
    if (arg0->m_cnt == 0) {
        arg0->m_vel.f[0] = 0.0f;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = 0.0f;
    }
    return 0;

fail:
    func_001F61EC(arg0->m_oid);
    return 1;
}

// Angle kept in -pi..pi.
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

// The actor theNo's position or rotation, copied through pointers.
#define GET_ACTOR_VEC(theVec, theNo, theField) \
    { \
        DogActor *a = D_006FBD80.getActor(theNo); \
        float *d = (theVec).f; \
        d[0] = a->theField.m_x; \
        d[1] = a->theField.m_y; \
        d[2] = a->theField.m_z; \
    }


// Turns the object to theAngle. When it has turn motions and theAngle is less
// than theRange away from straight behind it, it plays one of them (then
// theFunc runs once the turn ends); otherwise it turns while it walks.
#define TURN_TO(theSelf, theWalk, theAngle, theRange, theFunc) \
    if (theWalk) { \
        TURN_BY_MOTION(theSelf, theAngle, theRange, theFunc, 32769.0f, 1, 0) \
        func_001F0F9C(theSelf->m_oid, theAngle, theSelf->m_rotSpeed); \
    } else { \
        TURN_BY_MOTION(theSelf, theAngle, theRange, theFunc, yaw, 0, 1) \
        func_001F11A0(theSelf->m_oid, yaw, theAngle, theSelf->m_rotSpeed); \
    }
#define TURN_BY_MOTION(theSelf, theAngle, theRange, theFunc, theFrom, theArg4, theArg5) \
        if (theSelf->m_turnMtnNeg != -1 || theSelf->m_turnMtnPos != -1) { \
            float back = wrapPi(yaw + 3.14159265358979323846); \
            if (ABS_F(wrapPi(theAngle - back)) < theRange) { \
                if (theAngle - yaw < 0.0f) func_001F1670(theSelf->m_oid, theAngle, theSelf->m_turnMtnNeg, theSelf->m_rotSpeed, theFrom, theArg4, theArg5); \
                else func_001F1670(theSelf->m_oid, theAngle, theSelf->m_turnMtnPos, theSelf->m_rotSpeed, theFrom, theArg4, theArg5); \
                theSelf->m_cnt = 1; \
                *(m2c_block8 *)&theSelf->m_func = *(m2c_block8 *)&theFunc; \
                return; \
            } \
        }

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDBF0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDC10);
extern const int D_002FDC10[2];

extern "C" void func_001EAFB0(TskMoveTypeGen *arg0, float angle)
{
    float yaw = arg0->m_rot.f[1];
    TURN_TO(arg0, arg0->m_type < 8, angle, arg0->m_unkB4, D_002FDC10)
}

extern const int D_002FDCB8[2];
extern const int D_002FDCC0[2];
extern const int D_002FDCC8[2];
// func_001EB63C: theTarget is an object id (modes 0, 2) or a point (1, 3)
TskMoveTypeRound::TskMoveTypeRound(int theOid, int theMode, int theTarget, int theMtn, float theRadius, float theSpeed, float theMtnSpeed)
{
    m_oid = theOid;
    m_obj = D_007812C0.getACHRstat(theOid);
    m_chrID = m_obj->m_chrID;
    m_radius = theRadius;
    m_speed = theSpeed;
    m_dir = 1.0f;
    m_mode = theMode;
    GET_ACTOR_VEC(m_pos, m_chrID, m_pos);
    GET_ACTOR_VEC(m_rot, m_chrID, m_rot);
    switch (theMode) {
    case 0:
        m_targetOid = theTarget;
        m_targetChrID = func_001CBE38(&D_007812C0, theTarget);
        GET_ACTOR_VEC(m_targetPos, m_targetChrID, m_pos);
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDCB8;
        func_001F6308(m_chrID, theMtn, 0, 0x100, theOid, theMtnSpeed, 0);
        break;
    case 1:
        m_targetPos.f[0] = ((TskVec4 *)theTarget)->f[0];
        m_targetPos.f[1] = ((TskVec4 *)theTarget)->f[1];
        m_targetPos.f[2] = ((TskVec4 *)theTarget)->f[2];
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDCC0;
        func_001F6308(m_chrID, theMtn, 0, 0x100, theOid, theMtnSpeed, 0);
        break;
    case 2:
        m_targetOid = theTarget;
        m_targetChrID = func_001CBE38(&D_007812C0, theTarget);
        GET_ACTOR_VEC(m_targetPos, m_targetChrID, m_pos);
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDCC8;
        m_mtnTask = (TskMtnMove *)func_001F59B4(theOid, theMtn, -1, 0x100, 0, theMtnSpeed, 32769.0f);
        break;
    case 3:
        m_targetPos.f[0] = ((TskVec4 *)theTarget)->f[0];
        m_targetPos.f[1] = ((TskVec4 *)theTarget)->f[1];
        m_targetPos.f[2] = ((TskVec4 *)theTarget)->f[2];
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDCC0;
        m_mtnTask = (TskMtnMove *)func_001F59B4(theOid, theMtn, -1, 0x100, 0, theMtnSpeed, 32769.0f);
        break;
    }
}

TskMoveTypeRound::~TskMoveTypeRound()
{
}

void TskMoveTypeRound::term()
{
}

extern "C" void func_001D8A8C(ObjStat *, float *);
extern "C" int TskMoveTypeRound__vfunc_04(TskMoveTypeRound *arg0)
{
    GamStatOut out;

    (arg0->*(arg0->m_func))();
    if ((func_001D544C(&D_007812C0, arg0->m_oid, &out, 0) != 0 && arg0->m_obj->checkFlg(0x40)) ||
        func_001D8ADC(arg0->m_obj, arg0->m_pos.f) == 0) {
        scePrintf(D_002FDBF0, out.m_oid);
        if (!(arg0->m_flg & 1)) {
            arg0->m_obj->setFlg(0x1000);
        }
        arg0->m_flg |= 1;
        vu0CopyVector(arg0->m_pos.f, arg0->m_prevPos.f);
        if (!(arg0->m_flg & 2)) {
            arg0->m_flg |= 2;
            arg0->m_dir = -arg0->m_dir;
            arg0->m_obj->unsetFlg(0x1000);
        } else if (D_007812C0.getVCount() % 60 == 0) {
            arg0->m_flg &= ~2;
        }
    } else {
        vu0CopyVector(arg0->m_prevPos.f, arg0->m_pos.f);
        arg0->m_obj->unsetFlg(0x1000);
        if (arg0->m_flg & 1) {
            arg0->m_obj->unsetFlg(0x1000);
        }
        arg0->m_flg &= ~1;
    }
    func_001D8A8C(arg0->m_obj, arg0->m_rot.f);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDCB8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDCC0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDCC8);

extern "C" void func_001EBB80(TskMoveTypeRound *arg0) {
    float dist;
    float angle = func_002180E4(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
    float x, z;
    if (dist < arg0->m_radius - 10.0f) {
        x = sinf(angle) * arg0->m_speed;
        z = cosf(angle) * arg0->m_speed;
    } else if (arg0->m_radius + 10.0f < dist) {
        x = -sinf(angle) * arg0->m_speed;
        z = -cosf(angle) * arg0->m_speed;
    } else {
        x = z = 0.0f;
    }
    angle = arg0->m_dir < 0.0f ? angle + 1.57079632679489661923 : angle - 1.57079632679489661923;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    arg0->m_rot.f[1] = angle;
    if (arg0->m_mode == 3) {
        float *pos = arg0->m_pos.f;
        arg0->m_mtnTask->m_unk6C = angle;
        DogActor *actor = &D_006FE6A0[arg0->m_chrID];
        pos[0] = actor->m_pos.m_x;
        pos[1] = actor->m_pos.m_y;
        pos[2] = actor->m_pos.m_z;
        arg0->m_pos.f[0] -= x;
        arg0->m_pos.f[2] -= z;
        return;
    }
    arg0->m_pos.f[0] += sinf(angle) * arg0->m_speed;
    arg0->m_pos.f[2] += cosf(angle) * arg0->m_speed;
    arg0->m_pos.f[0] += x;
    arg0->m_pos.f[2] += z;
}

extern unsigned int D_007A3220;
extern "C" void func_001EBDE8(TskMoveTypeRound *arg0) {
    volatile float predicted[4];
    float dist;
    float *pos = &arg0->m_targetPos.f[0];
    DogActor *target = getDogActor(&D_006FBD80, arg0->m_targetChrID);
    pos[0] = target->m_pos.m_x;
    pos[1] = target->m_pos.m_y;
    pos[2] = target->m_pos.m_z;
    float angle = func_002180E4(&dist, pos[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
    float x, z;
    float c;
    if (dist < arg0->m_radius - 10.0f) {
        x = -sinf(angle) * arg0->m_speed;
        z = -cosf(angle) * arg0->m_speed;
    } else if (arg0->m_radius + 10.0f < dist) {
        x = sinf(angle) * arg0->m_speed;
        z = cosf(angle) * arg0->m_speed;
    } else {
        x = z = 0.0f;
    }
    if (arg0->m_dir < 0.0f) {
        angle += 1.57079632679489661923;
    } else {
        angle -= 1.57079632679489661923;
    }
    DogActor *other = getDogActor(&D_006FBD80, arg0->m_chrID);
    float pz = other->m_pos.m_z + z;
    float px = other->m_pos.m_x + x;
    predicted[1] = other->m_pos.m_y;
    predicted[2] = pz;
    predicted[0] = px;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    if((x != 0.0f || z != 0.0f) && !(arg0->m_flg & 4)) {
        angle = func_00217F10(arg0->m_targetPos.f[0] - px, arg0->m_targetPos.f[2] - pz);
        arg0->m_flg |= 4;
    } else {
        if ((D_007A3220 % 180) == 0) arg0->m_flg &= ~4;
    }
    arg0->m_rot.f[1] = angle;
    arg0->m_mtnTask->m_unk6C = angle;
    float *out = &arg0->m_pos.f[0];
    other = getDogActor(&D_006FBD80, arg0->m_chrID);
    out[0] = other->m_pos.m_x;
    out[1] = other->m_pos.m_y;
    out[2] = other->m_pos.m_z;
}

extern "C" void func_001EC0E4(TskMoveTypeRound *arg0) {
    float dist;
    float *pos = arg0->m_targetPos.f;
    DogActor *actor = &D_006FE6A0[arg0->m_targetChrID];
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    float angle = func_002180E4(&dist, pos[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
    float x, z;
    if (dist < arg0->m_radius - 10.0f) {
        x = -sinf(angle) * arg0->m_speed;
        z = -cosf(angle) * arg0->m_speed;
    } else if (arg0->m_radius + 10.0f < dist) {
        x = sinf(angle) * arg0->m_speed;
        z = cosf(angle) * arg0->m_speed;
    } else {
        x = z = 0.0f;
    }
    angle = arg0->m_dir < 0.0f ? angle + 1.57079632679489661923 : angle - 1.57079632679489661923;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    arg0->m_rot.f[1] = angle;
    arg0->m_pos.f[0] += sinf(angle) * arg0->m_speed + x;
    arg0->m_pos.f[2] += cosf(angle) * arg0->m_speed + z;
    if(x != 0.0f && z != 0.0f) arg0->m_rot.f[1] = func_00217F10(arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDD60);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDD68);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDD70);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDD78);

// NON_MATCHING: 3/150 differ, 2 edits
struct PathFnCopy { int w[2]; };
extern const PathFnCopy D_002FDD60, D_002FDD68, D_002FDD70, D_002FDD78;
// func_001EC344
TskMovePointPath::TskMovePointPath(int theOid, unsigned int theType, int theNum, int thePath, float theSpeed, int theMtn, float theMtnSpeed)
{
    m_oid = theOid;
    m_obj = D_007812C0.getACHRstat(theOid);
    float *pos = m_pos.f;
    float *rot = m_rot.f;
    m_chrID = m_obj->getChrID();
    m_type = theType;
    m_pathTop = thePath;
    m_pointNum = theNum;
    m_speed = theSpeed;
    m_mtn = theMtn;
    m_mtnSpeed = theMtnSpeed;
    m_pointIdx = 0;
    m_unk78 = 0;
    DogActor *actor = D_006FBD80.getActor(m_chrID);
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    actor = D_006FBD80.getActor(m_chrID);
    rot[0] = actor->m_rot.m_x;
    rot[1] = actor->m_rot.m_y;
    rot[2] = actor->m_rot.m_z;
    switch (m_type) {
    case 0:
    case 4:
        m_points = (float *)m_pathTop;
        *(PathFnCopy *)&m_func = D_002FDD60;
        break;
    case 1:
    case 5:
        m_points = (float *)m_pathTop;
        *(PathFnCopy *)&m_func = D_002FDD68;
        break;
    case 2:
    case 6:
        m_points = (float *)(m_pathTop + (rand() % m_pointNum) * 8);
        *(PathFnCopy *)&m_func = D_002FDD70;
        break;
    case 3:
    case 7:
        m_points = (float *)(m_pathTop + (rand() % m_pointNum) * 8);
        *(PathFnCopy *)&m_func = D_002FDD78;
        break;
    }
    if (m_type < 4) {
        func_001F6308(m_chrID, m_mtn, 0, 0x100, theOid, m_mtnSpeed, 0);
    }
    func_001EC834(this);
}

TskMovePointPath::~TskMovePointPath()
{
}

void TskMovePointPath::term()
{
}

int TskMovePointPath::exec(int, int, void *)
{
    TskMovePointPath *arg0 = this;
    if (arg0->m_cnt > 0) {
        if (arg0->m_type < 4) {
            sceVu0AddVector((float *)arg0->m_pos.f, (float *)arg0->m_pos.f, (const float *)arg0->m_vel.f);
        } else {
            func_001D890C((ObjStat *)arg0->m_obj, (float *)arg0->m_pos.f);
        }
        if (func_001D8ADC((ObjStat *)arg0->m_obj, (float *)arg0->m_pos.f) != 0) {
            arg0->m_cnt--;
        }
        return 0;
    }
    if ((arg0->*(arg0->m_func))() != 0) {
        func_001F59B4(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_mtnSpeed, 32769.0f);
        return 1;
    }
    func_001EC834((TskMovePointPath *)arg0);
    return 0;
}

int TskMovePointPath::nextPointOnce()
{
    int limit = m_pointNum - 1;
    if (m_pointIdx++ < limit) {
        m_points += 2;
        return 0;
    }
    return 1;
}

int TskMovePointPath::nextPointLoop()
{
    int limit = m_pointNum - 1;
    if (m_pointIdx++ < limit) {
        m_points += 2;
    } else {
        m_pointIdx = 0;
        m_points = (float *)m_pathTop;
    }
    return 0;
}

int TskMovePointPath::nextPointRandomN()
{
    int old = m_pointIdx++;

    if (old < m_pointNum) {
        m_points = (float *)(m_pathTop + ((rand() % m_pointNum) * 8));
        return 0;
    }
    return 1;
}

int TskMovePointPath::nextPointRandom()
{
    m_points = (float *)(m_pathTop + ((rand() % m_pointNum) * 8));
    return 0;
}


extern "C" void func_001EC834(TskMovePointPath *arg0)
{
    float dist;
    float angle;
    float *p;
    TskVec4 *pos = &arg0->m_pos;

    func_001D05F4(&D_007812C0, arg0->m_oid, (float *)pos);
    p = arg0->m_points;
    angle = func_002180E4(&dist, p[0] - pos->f[0], p[1] - arg0->m_pos.f[2]);
    if (arg0->m_type < 4) {
        float s = sinf(angle);
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[0] = s * arg0->m_speed;
        float c = cosf(angle) * arg0->m_speed;
        int steps = (int)(dist / arg0->m_speed);
        arg0->m_rot.f[1] = angle;
        arg0->m_vel.f[2] = c;
        arg0->m_cnt = steps;
        func_001CFE78(&D_007812C0, arg0->m_oid, arg0->m_rot.f);
    } else {
        arg0->m_cnt = func_001EE7F0(
            arg0->m_oid,
            (unsigned short)arg0->m_chrID,
            angle,
            dist,
            &arg0->m_unk78,
            arg0->m_mtn,
            arg0->m_mtnSpeed);
    }
}

extern "C" int func_001F6878(unsigned int);
extern "C" int func_001D7B08(GamMan *, unsigned int, int);
extern "C" int func_001D81F0(GamMan *, int, int, int, SctCellPath *);
extern int D_002FDDA0;
extern int D_002FDDA8;
extern int D_002FDDB0;
TskMoveSectaFindPath::TskMoveSectaFindPath(unsigned int theOid, int theSecta, int *theFlg, int theMtn, int theTurn, int theE, float theSpeed, float theMtnSpeed)
{
    float temp_f1;
    int temp_a0;
    int temp_v0_2;
    ACHRstat *obj;

    m_oid = theOid;
    obj = D_007812C0.getACHRstat(theOid);
    m_obj = obj;
    m_chrID = obj->m_chrID;
    func_001DA228(obj, 0x1100, (void *)&m_mtn);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1103, (void *)&m_mtnSpeed);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1101, (void *)&m_turnMtnPos);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1102, (void *)&m_turnMtnNeg);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1105, (void *)&m_unk2B4);
    func_001DA228(static_cast<ACHRstat *>(m_obj), 0x1104, (void *)&m_rotSpeed);
    temp_v0_2 = func_001F6878(m_oid);
    if (temp_v0_2 != 0) {
        m_unk224 = func_001D7B08(&D_007812C0, m_oid, temp_v0_2);
    } else {
        m_unk224 = m_obj->getSectaID();
    }
    m_unk228 = theSecta;
    temp_f1 = m_mtnSpeed * (1.0f / 60.0f);
    m_unk230.f[0] = theSpeed;
    m_unk290 = theFlg;
    m_waypointIdx = 0;
    m_cnt = 0;
    m_unk298 = theTurn;
    m_unk294 = 0;
    m_mtnSpeed = temp_f1;
    if ((theTurn > 0) && (!(temp_f1 > 0.0001f) || !(temp_f1 < 1.0f))) {
        m_mtnSpeed = (1.0f / 60.0f);
    }
    func_001D81F0(&D_007812C0, func_001F6878(theOid), m_unk224, m_unk228, (SctCellPath *)m_waypoints);
    if (m_waypointNum > 0) {
        func_001ED1D0(this);
    } else {
        if (m_unk290 != 0) *m_unk290 = 4;
    }
    if (m_unk298 > 0) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDDA0;
        return;
    }
    if (m_obj->checkFlg(0x40) && !m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDDA8;
    } else {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDDB0;
    }
}

TskMoveSectaFindPath::~TskMoveSectaFindPath()
{
}

void TskMoveSectaFindPath::term()
{
}

extern "C" int func_001ECBE0(TskMoveSectaFindPath *arg0)
{
    float dist, angle;
    if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0 || (unsigned int)arg0->m_cnt == 1) {
        func_001D8964(arg0->m_obj, arg0->m_rot.f);
        arg0->m_cnt = 2;
    } else {
        arg0->m_unk294 = 0;
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *pos = arg0->m_pos.f;
        pos[0] = d->m_pos.m_x; pos[1] = d->m_pos.m_y; pos[2] = d->m_pos.m_z;
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[1] = (getDogActor(&D_006FBD80, arg0->m_chrID))->func_0010A650();
        arg0->m_rot.f[2] = 0.0f;
        TskPathWaypoint **list = arg0->m_waypoints;
        TskPathWaypoint *target = list[arg0->m_waypointIdx];
        angle = func_002180E4(&dist, target->m_x - pos[0], target->m_z - arg0->m_pos.f[2]);
        if (arg0->m_unk298 <= 0) {
            float speed0 = arg0->m_unk230.f[0];
            float zero = 0.0f;
            if (speed0 == zero) arg0->m_unk230.f[0] = 1.0f;
            float sn = sinf(angle) * arg0->m_unk230.f[0];
            arg0->m_vel.f[1] = zero;
            arg0->m_vel.f[0] = sn;
            float cs = cosf(angle) * arg0->m_unk230.f[0];
            float frames = dist / arg0->m_unk230.f[0];
            arg0->m_vel.f[2] = cs;
            arg0->m_cnt = (int)frames;
            func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        } else {
            arg0->m_cnt = func_001EE7F0(arg0->m_oid, (unsigned short)arg0->m_chrID, angle, dist, &arg0->m_unk294, arg0->m_mtn, arg0->m_mtnSpeed);
        }
        int actor = arg0->m_oid;
        float speed = arg0->m_rotSpeed;
        if (arg0->m_unk298 <= 0) { func_001F0F9C(actor, angle, speed); return 0; }
        else func_001F11A0(actor, arg0->m_rot.f[1], angle, speed);
    }
    return 0;
}

extern "C" int func_001ECDD4(TskMoveSectaFindPath *arg0)
{

    GamStatOut out;
    TskVec4 *pos = &arg0->m_pos;

    if ((arg0->m_unk2A8 & 1) != 0) {
        if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    if (func_001D544C(&D_007812C0, arg0->m_oid, &out, 0) != 0) {
        vu0CopyVector(pos->f, (const float *)&arg0->m_prevPos);
        scePrintf(D_002FDBF0, out.m_oid);
        return 0;
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&arg0->m_vel);
    if (func_001D8ADC((ObjStat *)arg0->m_obj, (float *)pos) != 0) {
        arg0->m_cnt--;
        vu0CopyVector((float *)&arg0->m_prevPos, pos->f);
        return 0;
    }
    func_001ED1D0((TskMoveSectaFindPath *)arg0);
    return 0;
}

extern "C" int func_001ECEBC(TskMoveSectaFindPath *arg0)
{
    TskVec4 *pos = &arg0->m_pos;

    if ((arg0->m_unk2A8 & 1) != 0) {
        if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&arg0->m_vel);
    func_001D8B9C(arg0->m_obj, pos->f);
    arg0->m_cnt = arg0->m_cnt - 1;
    return 0;
}

extern "C" int func_001ECF3C(TskMoveSectaFindPath *arg0)
{
    float dist;
    float ang;
    int cnt;

    if (arg0->m_unk2A8 & 1) {
        if (arg0->m_unk2A8 & 2) {
            if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) == 0) {
                int a = arg0->m_unk294;
                arg0->m_unk2A8 &= ~2;
                ((TskMtnMove *)a)->m_flags &= ~1;
            }
        } else if (func_001E7D7C(&D_007A3D80, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            int b = arg0->m_unk294;
            arg0->m_unk2A8 |= 2;
            ((TskMtnMove *)b)->m_flags |= 1;
        }
    }
    if (arg0->m_cnt < arg0->m_halfCnt) {
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p = arg0->m_pos.f;
            p[0] = d->m_pos.m_x;
            p[1] = d->m_pos.m_y;
            p[2] = d->m_pos.m_z;
        }
        ang = func_002180E4(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        arg0->m_cnt = func_001EE7F0(
            arg0->m_oid,
            (unsigned short)arg0->m_chrID,
            ang,
            dist,
            &arg0->m_unk294,
            arg0->m_mtn,
            arg0->m_mtnSpeed);
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p = arg0->m_rot.f;
            p[0] = d->m_rot.m_x;
            p[1] = d->m_rot.m_y;
            p[2] = d->m_rot.m_z;
        }
        func_001F11A0(arg0->m_oid, arg0->m_rot.f[1], ang, 1.0f);
        cnt = arg0->m_cnt;
        if (cnt >= 6) {
            arg0->m_halfCnt = cnt / 2;
        } else {
            arg0->m_halfCnt = 0;
        }
    }
    arg0->m_cnt--;
    return 0;
}

int TskMoveSectaFindPath::exec(int, int, void *)
{
    TskMoveSectaFindPath *arg0 = this;
    if (arg0->m_cnt > 0) {
        return (arg0->*(arg0->m_func))();
    }
    if (arg0->m_waypointIdx++ >= arg0->m_waypointNum - 1) {
        if (arg0->m_unk290 != 0) {
            *arg0->m_unk290 |= 2;
        }
        return 1;
    }
    func_001ED1D0((TskMoveSectaFindPath *)arg0);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDDA0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDDA8);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDDB0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDDB8);

extern const int D_002FDDB8[2];

extern "C" void func_001ED1D0(TskMoveSectaFindPath *arg0)
{
    float dist, angle;
    GET_ACTOR_VEC(arg0->m_pos, arg0->m_chrID, m_pos);
    arg0->m_rot.f[0] = 0.0f;
    arg0->m_rot.f[1] = D_006FBD80.getActor(arg0->m_chrID)->func_0010A650();
    arg0->m_rot.f[2] = 0.0f;
    TskPathWaypoint **list = arg0->m_waypoints;
    TskPathWaypoint *target = list[arg0->m_waypointIdx];
    angle = func_002180E4(&dist, target->m_x - arg0->m_pos.f[0], target->m_z - arg0->m_pos.f[2]);
    if (arg0->m_unk298 <= 0) {
        if (arg0->m_unk230.f[0] == 0.0f) arg0->m_unk230.f[0] = 1.0f;
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_unk230.f[0];
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_unk230.f[0];
        arg0->m_cnt = (int)(dist / arg0->m_unk230.f[0]);
        func_001F6308(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
    } else {
        arg0->m_cnt = func_001EE7F0(arg0->m_oid, (unsigned short)arg0->m_chrID, angle, dist, &arg0->m_unk294, arg0->m_mtn, arg0->m_mtnSpeed);
    }
    float yaw = arg0->m_rot.f[1];
    TURN_TO(arg0, arg0->m_unk298 <= 0, angle, arg0->m_unk2B4, D_002FDDB8)
}

TskMoveSecta::TskMoveSecta(int theOid, int theType, int theNum, int theTarget, float theSpeed, int theMtn, float theMtnSpeed)
{
    int isMove = theType < 6;
    int isTurn = !isMove;
    m_oid = theOid;
    ACHRstat *obj = D_007812C0.getACHRstat(theOid);
    m_obj = obj;
    m_chrID = obj->getChrID();
    m_type = theType;
    m_unk38 = theNum;
    m_unk3C = theNum;
    m_unk0C = 0;
    m_unk2C = theSpeed;
    m_unk18 = theTarget;
    m_unk40 = theMtn;
    m_unk44 = theMtnSpeed;
    m_taskSlot = &obj->m_actionTaskID;
    switch (theType) {
    case 0:
    case 1:
    case 6:
    case 7: {
        m_unk1C = m_unk18;
        TskMoveSectaFindPath *task = new TskMoveSectaFindPath(m_oid, *(int *)m_unk18, &m_unk0C, m_unk40, isTurn, 0x20, m_unk2C, m_unk44);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
        break;
    }
    case 2:
    case 3:
    case 8:
    case 9: {
        m_unk1C = m_unk18;
        TskMoveSectaFindPath *task = new TskMoveSectaFindPath(m_oid, ((int *)m_unk18)[rand() % m_unk38], &m_unk0C, m_unk40, isTurn, 0x20, m_unk2C, m_unk44);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
        break;
    }
    case 4:
    case 5:
    case 10:
    case 11: {
        int secta = func_001D7B08(&D_007812C0, m_unk18, func_001F6878(m_oid));
        if (secta == -1) {
            m_unk0C |= 4;
        } else if (func_001D7B08(&D_007812C0, m_oid, func_001F6878(m_oid)) == secta) {
            if (isMove) {
                TskMoveTypeGen *task = new TskMoveTypeGen(m_oid, 3, m_unk18, 0, 1.0f, 1.0f / 60.0f);
                func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
            } else {
                TskMoveTypeGen *task = new TskMoveTypeGen(m_oid, 11, m_unk18, 0, 1.0f, 1.0f / 60.0f);
                func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
            }
        } else {
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(m_oid, secta, &m_unk0C, m_unk40, isTurn, 0x20, m_unk2C, m_unk44);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
        }
        if (theType == 5 || theType == 11) {
            if (m_unk38 < 10) {
                m_unk38 = 10;
            }
            m_unk0C |= 8;
        }
        break;
    }
    }
}

TskMoveSecta::~TskMoveSecta()
{
}

void TskMoveSecta::term()
{
    TskMoveSecta *arg0 = this;
    if (func_001E7D7C(&D_007A3D80, *arg0->m_taskSlot) != 0) {
        func_001E7724(&D_007A3D80, *arg0->m_taskSlot);
    }
}


extern "C" int TskMoveSecta__vfunc_04(TskMoveSecta *arg0)
{
    int isMove = arg0->m_type < 6;
    int isTurn = !isMove;
    if (arg0->m_unk0C != 0) {
    if (arg0->m_unk0C & 8) {
        if (arg0->m_unk3C-- <= 0) {
            if (func_001E7D7C(&D_007A3D80, *arg0->m_taskSlot)) func_001E7724(&D_007A3D80, *arg0->m_taskSlot);
        arg0->m_unk3C = arg0->m_unk38;
        arg0->m_unk0C = (arg0->m_unk0C & ~8) | 2;
        }
    } else if (arg0->m_unk0C & 2) {
        arg0->m_unk0C = (arg0->m_unk0C & ~2) | 1;
        return 0;
    } else switch (arg0->m_type) {
    case 0:
    case 6:
        if (--arg0->m_unk3C > 0) {
            arg0->m_unk0C = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, *(int *)(arg0->m_unk1C += 4), &arg0->m_unk0C, arg0->m_unk40, isTurn, 0x20, arg0->m_unk2C, arg0->m_unk44);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        } else {
            func_001F59B4(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_unk44 * (1.0f / 60.0f), 32769.0f);
            return 1;
        }
        break;
    case 1:
    case 7: {
        if (--arg0->m_unk3C > 0) {
            arg0->m_unk1C += 4;
        } else {
            arg0->m_unk3C = arg0->m_unk38;
            arg0->m_unk1C = arg0->m_unk18;
        }
        arg0->m_unk0C = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, *(int *)arg0->m_unk1C, &arg0->m_unk0C, arg0->m_unk40, isTurn, 0x20, arg0->m_unk2C, arg0->m_unk44);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        break;
    }
    case 2:
    case 8:
        if (--arg0->m_unk3C > 0) {
            arg0->m_unk0C = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, ((int *)arg0->m_unk18)[rand() % arg0->m_unk38], &arg0->m_unk0C, arg0->m_unk40, isTurn, 0x20, arg0->m_unk2C, arg0->m_unk44);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        } else {
            func_001F59B4(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_unk44 * (1.0f / 60.0f), 32769.0f);
            return 1;
        }
        break;
    case 3:
    case 9: {
        if (--arg0->m_unk3C <= 0) arg0->m_unk3C = arg0->m_unk38;
        arg0->m_unk0C = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, ((int *)arg0->m_unk18)[rand() % arg0->m_unk38], &arg0->m_unk0C, arg0->m_unk40, isTurn, 0x20, arg0->m_unk2C, arg0->m_unk44);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        break;
    }
    case 4:
    case 5:
    case 10:
    case 11:
        if (arg0->m_unk0C & 4) {
            func_001F59B4(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_unk44 * (1.0f / 60.0f), 32769.0f);
            arg0->m_unk0C = (arg0->m_unk0C & ~4) | 8;
            arg0->m_unk3C = arg0->m_unk38 = 60;
        } else {
            int isMove = arg0->m_type < 6;
            int isTurn = !isMove;
            int secta = func_001D7B08(&D_007812C0, arg0->m_unk18, func_001F6878(arg0->m_oid));
            if (secta == -1) {
            func_001F59B4(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_unk44 * (1.0f / 60.0f), 32769.0f);
            arg0->m_unk0C = (arg0->m_unk0C & ~4) | 8;
            arg0->m_unk3C = arg0->m_unk38 = 60;
            } else {
            GamTaskMan *man = &D_007A3D80;
            if (func_001E7D7C(man, *arg0->m_taskSlot)) func_001E7724(man, *arg0->m_taskSlot);
            if (func_001D7B08(&D_007812C0, arg0->m_oid, func_001F6878(arg0->m_oid)) == secta) {
                if (func_001D7B08(&D_007812C0, arg0->m_oid, func_001F6878(arg0->m_oid)) == secta) {
                    if (arg0->m_type < 6) {
                    TskMoveTypeGen *task = new TskMoveTypeGen(arg0->m_oid, 3, arg0->m_unk18, arg0->m_unk40, 1.0f, arg0->m_unk44);
                    func_001E71FC(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
                    } else {
                    TskMoveTypeGen *task = new TskMoveTypeGen(arg0->m_oid, 11, arg0->m_unk18, arg0->m_unk40, 1.0f, arg0->m_unk44);
                    func_001E71FC(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
                    }
                } else {
                    TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, secta, &arg0->m_unk0C, arg0->m_unk40, isTurn, 0x20, arg0->m_unk2C, arg0->m_unk44);
                    func_001E71FC(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
                }
            } else {
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, secta, &arg0->m_unk0C, arg0->m_unk40, isTurn, 0x20, arg0->m_unk2C, arg0->m_unk44);
            func_001E71FC(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
            }
            arg0->m_unk0C = 0;
            }
        }
        if (arg0->m_type == 5 || arg0->m_type == 11) arg0->m_unk0C |= 8;
        break;
    }
    }
    return 0;
}

extern "C" u_long128 *func_001EE2FC(TskMoveAdj *arg0, int arg1, int arg2, int arg3, u_long128 *arg4, int arg5, float fparg0)
{
    register u_long128 *p PS2_REG("$2");
    register void *vt PS2_REG("$2") = (void *)&_vt$10TskMoveAdj;

    arg0->m_chrID = arg1;
    *(void **)arg0 = vt;
    arg0->m_cnt = arg3;
    arg0->m_unk28 = (float *)(arg2 + 0x10);
    arg0->m_unk24 = fparg0;
    arg0->m_unk34 = arg5;
    p = (u_long128 *)&arg0->m_pos;
    register u_long128 tmp PS2_REG("$6") = *arg4;
    *p = tmp;
    return p;
}

TskMoveAdj::~TskMoveAdj()
{
}

void TskMoveAdj::term()
{
}


int TskMoveAdj::exec(int, int, void *)
{
    TskMoveAdj *arg0 = this;
    float sp[4];
    float *p10 = arg0->m_pos.f;
    int steps = arg0->m_cnt;
    if (steps >= 0) {
        sp[0] = 0.0f;
        int val = getDogActor(&D_006FBD80, arg0->m_chrID)->m_interpolation;
        arg0->m_interpolation = val;
        float h = arg0->m_unk28[2];
        sp[2] = 0.0f;
        sp[1] = h * ((float)steps / (float)val) - 7.5f;
        sceVu0AddVector((float *)sp, (float *)sp, (const float *)p10);
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        d->m_pos.m_x = sp[0];
        d->m_pos.m_y = sp[1];
        d->m_pos.m_z = sp[2];
        d->m_dirty = 1;
        arg0->m_cnt--;
        return 0;
    }
    sceVu0AddVector((float *)sp, (float *)sp, (const float *)p10);
    int idx = arg0->m_chrID;
    DogActor *d = getDogActor(&D_006FBD80, idx);
    d->m_pos.m_x = p10[0];
    d->m_pos.m_y = p10[1];
    d->m_pos.m_z = p10[2];
    d->m_dirty = 1;
    return 1;
}

extern "C" void func_001EE4A8(TskRotAdj *arg0, int arg1, int arg2, float fparg0)
{
    float var_f20;
    float var_f20_2;
    double temp_v0;
    double temp_v0_3;
    double temp_v0_4;
    double temp_s4;
    double temp_s5;
    float *rot;
    int temp_v0_2;

    var_f20 = fparg0;
    *(void **)arg0 = (void *)&_vt$9TskRotAdj;
    temp_s5 = -3.14159265358979323846;
    arg0->m_chrID = arg1;
    if ((double)fparg0 < temp_s5) {
        var_f20 = (float)((double)fparg0 + 6.28318530717958647692);
    }
    temp_s4 = 3.14159265358979323846;
    temp_v0 = (double)var_f20;
    if (temp_v0 > temp_s4) {
        var_f20 = (float)(temp_v0 - 6.28318530717958647692);
    }
    arg0->m_turn = var_f20;
    rot = arg0->m_rot.f;
    DogActor *actor = &D_006FE6A0[arg1];
    rot[0] = actor->m_rot.m_x;
    rot[1] = actor->m_rot.m_y;
    rot[2] = actor->m_rot.m_z;
    if (arg2 <= 0) {
        arg0->m_rot.f[1] += fparg0;
        var_f20_2 = arg0->m_rot.f[1];
        temp_v0_3 = (double)var_f20_2;
        if (temp_v0_3 < temp_s5) {
            var_f20_2 = (float)(temp_v0_3 + 6.28318530717958647692);
        }
        temp_v0_4 = (double)var_f20_2;
        if (temp_v0_4 > temp_s4) {
            var_f20_2 = (float)(temp_v0_4 - 6.28318530717958647692);
        }
        arg0->m_rot.f[1] = var_f20_2;
        D_006E9840.setActorRot(arg0->m_chrID, rot);
        arg0->m_turnStep = 0.0f;
        arg0->m_frameLeft = 0;
        arg0->m_frameNum = 0;
        return;
    }
    arg0->m_frameNum = arg2;
    arg0->m_frameLeft = arg2;
    arg0->m_turnStep = (float)(fparg0 / (float)arg2);
}

TskRotAdj::~TskRotAdj()
{
}

void TskRotAdj::term()
{
}

int TskRotAdj::exec(int, int, void *)
{
    TskRotAdj *arg0 = this;
    float var_f20;

    if (arg0->m_frameLeft-- >= 0) {
        arg0->m_rot.f[1] += arg0->m_turnStep;
        var_f20 = arg0->m_rot.f[1];
        if (var_f20 < -3.14159265358979323846) {
            var_f20 += 2.0 * 3.14159265358979323846;
        }
        if (var_f20 > 3.14159265358979323846) {
            var_f20 -= 2.0 * 3.14159265358979323846;
        }
        arg0->m_rot.f[1] = var_f20;
        D_006E9840.setActorRot(arg0->m_chrID, arg0->m_rot.f);
        return 0;
    }
    return 1;
}

extern "C" int func_001EE7F0(unsigned int arg0, unsigned short arg1, float f0, float f1, int *arg2, int arg3, float f2)
{
    TskVec4 vec;
    float time;
    float dist;
    float speed;
    float ratio;
    MagSystem *sys;

    if (*arg2 == 0) {
        *arg2 = (int)func_001F59B4(arg0, arg3, -1, 0x100, 0, f2, f0);
    }
    sys = &D_006E9840;
    time = func_001333E4(&sys->m_scene, arg1, arg3);
    sys->func_00118E6C(arg1, 0.0f, time * 50.0f, *(DogVector *)&vec, &f0, 0);
    dist = sqrtf(vec.f[0] * vec.f[0] + vec.f[2] * vec.f[2]);
    speed = dist * (f2 / 0.016666666f);
    if (speed <= 0.0f) {
        ratio = 0.0f;
    } else {
        ratio = f1 / speed;
    }
    return (int)(ratio * time * 25.0f);
}

extern "C" void func_001EE954(unsigned int arg0, unsigned short arg1, int *arg2, int arg3, int arg4, float f0, float f1)
{
    float vec[4];
    MagSystem *sys = &D_006E9840;
    MagScene *scene = &sys->m_scene;
    float time;
    float dist;
    float ratio;

    time = func_001333E4(scene, arg1, arg3);
    func_001331F4(scene, arg1, arg3, 0, 0x100, 0, 0.016666694f);
    sys->func_00118E6C(arg1, 0.0f, time * 50.0f, *(DogVector *)vec, &f0, 0);
    dist = sqrtf(vec[0] * vec[0] + vec[2] * vec[2]);
    if (dist <= 0.0f || arg4 == 0) {
        dist = 0.0f;
    } else {
        dist = func_001F6C14(arg4, f1 / dist);
    }
    if (*arg2 == 0) {
        *arg2 = (int)func_001F59B4(arg0, arg3, -1, 0x100, 0, dist, 32769.0f);
    }
}

extern "C" void func_001EEAEC(TskMovePhysic *arg0, unsigned int arg1)
{
    int kind = (arg1 >> 28) & 3;
    *(void **)arg0 = (void *)&_vt$13TskMovePhysic;
    arg0->m_oid = arg1;
    arg0->m_unk58 = 0;
    switch (kind) {
    case 1:
        break;
    case 2:
        arg0->m_obj = (ObjStat *)D_007812C0.getObjStat(arg1);
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FDFB0;
        arg0->m_chrID = arg0->m_obj->getChrID();
        break;
    }
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p20 = arg0->m_pos.f;
        p20[0] = d->m_pos.m_x;
        p20[1] = d->m_pos.m_y;
        p20[2] = d->m_pos.m_z;
    }
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p30 = arg0->m_vel.f;
        p30[0] = d->m_rot.m_x;
        p30[1] = d->m_rot.m_y;
        p30[2] = d->m_rot.m_z;
    }
    float s = sinf(arg0->m_vel.f[1]);
    arg0->m_acc.f[1] = 1.0f;
    arg0->m_acc.f[0] = s;
    arg0->m_acc.f[2] = cosf(arg0->m_vel.f[1]);
    arg0->m_flg |= 1;
}

TskMovePhysic::~TskMovePhysic()
{
}

void TskMovePhysic::term()
{
}

extern "C" int func_001EEC44()
{
    return 0;
}



extern "C" int func_001F5350(unsigned int, unsigned int, float);
extern "C" void func_001FAC60(unsigned int, unsigned int, int, void *, int, unsigned int, int);
extern "C" SctCell *func_001D7F48(GamMan *, float *, int);
extern "C" float func_001EF0D8(TskMovePhysic *, float);
extern "C" float func_001EF100(TskMovePhysic *, float);
extern "C" void func_001DB7CC(ObjStat *, float *);
extern "C" int func_001EEC4C(TskMovePhysic *arg0)
{
    TskVec4 step;
    TskVec4 next;
    DogModelHit hit;
    arg0->m_frame++;
    func_001D05F4(&D_007812C0, arg0->m_oid, arg0->m_pos.f);
    float time = (float)arg0->m_frame / 30.0f;
    float up, len;
    if (time > 0.5f) up = func_001EF0D8(arg0, time) - func_001EF0D8(arg0, time - 0.5f);
    else up = func_001EF0D8(arg0, time);
    if (time > 0.5f) len = func_001EF100(arg0, time) - func_001EF100(arg0, time - 0.5f);
    else len = func_001EF100(arg0, time);
    if (len < 16.0f) len = arg0->m_lastStep;
    arg0->m_lastStep = len;
    step.f[0] = arg0->m_acc.f[0] * len;
    step.f[1] = arg0->m_acc.f[1] * -up;
    step.f[2] = arg0->m_acc.f[2] * len;
    sceVu0AddVector(next.f, arg0->m_pos.f, step.f);
    float r = hitMap(&hit, next.f, step.f);
    if (!(r >= 0.0f && r <= 1.0f)) {
        vu0CopyVector(arg0->m_pos.f, next.f);
    } else {
        step.f[0] *= r;
        step.f[2] *= r;
        sceVu0AddVector(next.f, arg0->m_pos.f, step.f);
        vu0CopyVector(arg0->m_pos.f, next.f);
        arg0->m_acc.f[0] = -(arg0->m_acc.f[0] * 0.25f);
        arg0->m_acc.f[2] = -(arg0->m_acc.f[2] * 0.25f);
        step.f[0] = arg0->m_acc.f[0] * len;
        step.f[1] = arg0->m_acc.f[1] * -up;
        step.f[2] = arg0->m_acc.f[2] * len;
        sceVu0AddVector(next.f, next.f, step.f);
        r = hitMap(&hit, next.f, step.f);
        if (r >= 0.0f && r <= 1.0f) {
            arg0->m_acc.f[2] = arg0->m_acc.f[0] = 0.0f;
        }
    }
    func_001DB7CC(arg0->m_obj, arg0->m_pos.f);
    if (arg0->m_flg & 1) {
        if (func_001F5350(arg0->m_oid, getPCOid(&D_007812C0), 100.0f)) {
            func_001FAC60(4, arg0->m_oid, 0, 0, 0x15, 0, 0);
            arg0->m_flg &= ~1;
        } else if (func_001F5350(arg0->m_oid, getDogOid(&D_007812C0), 100.0f)) {
            func_001FAC60(3, arg0->m_oid, 0, 0, 0x15, 0, 0);
            arg0->m_flg &= ~1;
        }
    }
    SctCell *cell = func_001D7F48(&D_007812C0, arg0->m_pos.f, 0);
    if (cell && arg0->m_pos.f[1] > cell->m_center[1]) return 1;
    return 0;
}

extern "C" float func_001EF0D8(TskMovePhysic *, float fparg0)
{
    return (fparg0 * 16.0f) - (fparg0 * 29.3999981880188f * fparg0);
}

extern "C" float func_001EF100(TskMovePhysic *, float fparg0)
{
    return 24.0f - (fparg0 * 16.0f);
}

int TskMovePhysic::exec(int, int, void *)
{
    TskMovePhysic *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

static inline int oidKind(const unsigned int *o) { return (*o >> 23) & 0x1F; }
extern "C" void func_001EFAB8(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3);
extern "C" void func_001EFEB8(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3);
extern "C" void func_001F0288(TskAvoidMove *arg0, int arg1, float *arg2, float *arg3, int arg4);
extern const char D_002FDFE0[];           // "Spine"
// The states m_func points to (pointers to members).
extern const int D_002FDFD8[2];
extern const int D_002FDFF0[2];
extern const int D_002FDFF8[2];
extern const int D_002FE000[2];


// func_001EF184
TskAvoidMove::TskAvoidMove(unsigned int theOid, GamStatOut *theHit, int theSteps, int theTime, float *theDir, int theAvoid)
{
    m_setupSteps = theSteps;
    m_timeLimit = theTime;
    m_oid = theOid;
    m_unk58 = 0;
    m_time = 0;
    if (theOid == getPCOid(&D_007812C0)) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDFD8;
        return;
    }
    if (((theOid >> 28) & 3) == 1) {
        m_obj = D_007812C0.getACHRstat(theOid);
        m_chrID = m_obj->m_chrID;
    }
    float *pos = m_pos.f;
    if (D_007812C0.m_sysFlg2 & 0x3000) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDFD8;
        return;
    }
    if (!func_001F5558(m_oid, pos, D_002FDFE0)) func_001D890C(m_obj, pos);
    if (theHit) {
        int kind = oidKind(&theHit->m_oid);
        if (theAvoid && (kind == 1 || kind == 2)) {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDFD8;
            return;
        }
        if (((theHit->m_oid >> 28) & 3) == 1 && func_001D1720(&D_007812C0, theHit->m_oid, 0x4000)) {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDFD8;
            return;
        }
        if (theAvoid) {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDFF0;
            func_001EFEB8(this, theHit->m_oid, pos, m_setupSteps);
        } else {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FDFF8;
            func_001EFAB8(this, theHit->m_oid, pos, m_setupSteps);
        }
    } else if (theDir) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FE000;
        func_001F0288(this, m_oid, pos, theDir, m_setupSteps);
    }
    m_obj->setFlg(0x4000);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDF10);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDF28);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDF40);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDF58);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDF70);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDF80);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDF90);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDFB0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDFB8);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDFD8);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDFE0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDFF0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FDFF8);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE000);

TskAvoidMove::~TskAvoidMove()
{
}

void TskAvoidMove::term()
{
    TskAvoidMove *arg0 = this;
    ObjStat *obj;

    if (func_001D046C(&D_007812C0, arg0->m_oid) != 0) {
        obj = arg0->m_obj;
        if (obj != 0) {
            obj->unsetFlg(0x4000);
        }
    }
}

extern "C" int func_001EF498(TskAvoidMove *arg0) {
    float next[4] ALIGNED(16);
    float probe[4] ALIGNED(16);
    GamStatOut hit;
    hit.m_oid = 0;
    func_001D890C(arg0->m_obj, arg0->m_pos.f);
    sceVu0AddVector(next, arg0->m_pos.f, arg0->m_vel.f);
    sceVu0AddVector(probe, arg0->m_pos.f, arg0->m_probe.f);
    if (!func_001D8B5C(arg0->m_obj, probe)) {
        int i = 0;
        float angle = arg0->m_yaw + 3.14159265358979323846 / 4;
        for (;;) {
            if (i < 16) {
                if (func_001D8B5C(arg0->m_obj, probe)) goto done;
            } else break;
            i++;
            arg0->m_probe.f[0] = sinf(angle) * arg0->m_speed * 1.25f;
            arg0->m_probe.f[1] = 0.0f;
            arg0->m_probe.f[2] = cosf(angle) * arg0->m_speed * 1.25f;
            sceVu0AddVector(probe, arg0->m_pos.f, arg0->m_probe.f);
            angle = wrapPi(angle + 3.14159265358979323846 / 4);
        }
        arg0->m_speed = func_001D4A3C(&D_007812C0, arg0->m_oid, 0);
        i = 0;
        while (i < 16) {
            if (func_001D8B5C(arg0->m_obj, probe)) break;
            i++;
            arg0->m_probe.f[0] = sinf(angle) * arg0->m_speed * 1.25f;
            arg0->m_probe.f[1] = 0.0f;
            arg0->m_probe.f[2] = cosf(angle) * arg0->m_speed * 1.25f;
            sceVu0AddVector(probe, arg0->m_pos.f, arg0->m_probe.f);
            angle = wrapPi(angle + 3.14159265358979323846 / 4);
        }
        arg0->m_step = arg0->m_stepNum + 1;
done:
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        if (i >= 16) return 1;
        arg0->m_yaw = angle;
    } else {
        func_001D89C4(arg0->m_obj, next);
        if (arg0->m_step++ > arg0->m_stepNum) {
            if (!func_001D5A0C(&D_007812C0, next, arg0->m_oid, 0, 0, &hit)) return 1;
        }
    }
    return arg0->m_time++ > arg0->m_timeLimit;
}

// NON_MATCHING: 78/82 differ, 8 relocs differ (size 0x148, game 0x144), 44 edits
#ifdef NON_MATCHING
extern "C" int Xiiiiii_func_001D5A0C(void *, void *, unsigned int, int, int, void *) asm("func_001D5A0C");
extern "C" int func_001EF888(TskAvoidMove *arg0)
{
    u_long128 sp0;
    u_long128 sp10;
    struct {
        int a[4];
        int sp30;
    } sp20;
    float *temp_s3;
    u_long128 *p10;

    temp_s3 = arg0->m_pos.f;
    sp20.sp30 = 0;
    func_001D890C(arg0->m_obj, (float *)temp_s3);
    p10 = &sp10;
    if (func_001F5558(arg0->m_oid, (float *)p10, D_002FDFE0) == 0) {
        *p10 = *(u_long128 *)arg0->m_pos.f;
    }
    sceVu0AddVector((float *)&sp0, (float *)p10, (const float *)(void *)&arg0->m_vel);
    if (Xiiiiii_func_001D5A0C(&D_007812C0, &sp0, arg0->m_oid, 0, 0, &sp20) == 0) {
        return 1;
    }
    sceVu0AddVector((float *)&sp0, (float *)temp_s3, (const float *)(void *)&arg0->m_vel);
    func_001D89C4(arg0->m_obj, (float *)&sp0);
    arg0->m_moveCnt = 0;
    if (arg0->m_step++ > arg0->m_stepNum) {
        if (Xiiiiii_func_001D5A0C(&D_007812C0, &sp0, arg0->m_oid, 0, 0, &sp20) == 0) {
            return 1;
        }
    }
    return arg0->m_time++ > arg0->m_timeLimit;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskMsgMan", func_001EF888);
#endif

extern "C" int func_001EF9CC(TskAvoidMove *arg0)
{
    TskVec4 pos;
    GamHitInfo info;
    TskVec4 *p20;

    p20 = &arg0->m_pos;
    func_001D890C(arg0->m_obj, (float *)p20);
    sceVu0AddVector((float *)&pos, (float *)p20, (const float *)&arg0->m_vel);
    if (func_001D8B5C(arg0->m_obj, (float *)&pos) != 0) {
        func_001D89C4(arg0->m_obj, (float *)&pos);
        if (arg0->m_moveCnt++ >= 9) {
            return 1;
        }
    } else {
        arg0->m_moveCnt = 0;
    }
    if (arg0->m_time++ > arg0->m_timeLimit) {
        arg0->m_vel.f[0] *= 1.25f;
        arg0->m_vel.f[2] *= 1.25f;
        arg0->m_time = 0;
    }
    return 0;
}

extern "C" int func_001EFAA8()
{
    return 1;
}


extern "C" int func_001EFAB0()
{
    return 1;
}


extern "C" void func_001EFAB8(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3) {
    float dist;
    float point[4] ALIGNED(16);
    int i;
    arg0->m_avoidOid = arg1;
    func_001D4A3C(&D_007812C0, arg1, 0);
    func_001D4A3C(&D_007812C0, arg0->m_oid, 0);
    if (!func_001F5558(arg1, point, D_002FDFE0)) func_001D05F4(&D_007812C0, arg1, point);
    float angle = func_002180E4(&dist, arg2[0] - point[0], arg2[2] - point[2]);
    float length = dist;
    arg0->m_yaw = angle;
    arg0->m_speed = length / (float)arg3 * 0.5f;
    point[0] = arg2[0] + sinf(angle) * length;
    point[1] = arg2[1];
    point[2] = arg2[2] + cosf(angle) * length;
    if (!func_001D8B5C(arg0->m_obj, point)) {
        i = 0;
        angle += 3.14159265358979323846 / 4;
        for (;;) {
            bool more = i < 16;
            i++;
            if (more) {
                if (func_001D8B5C(arg0->m_obj, point)) goto done;
            } else break;
            point[0] = arg2[0] + sinf(angle) * length;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * length;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
        arg0->m_speed = func_001D4A3C(&D_007812C0, arg0->m_oid, 0);
        i = 0;
        while (i < 16) {
            i++;
            if (func_001D8B5C(arg0->m_obj, point)) break;
            point[0] = arg2[0] + sinf(angle) * arg0->m_speed;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * arg0->m_speed;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
    }
done:
    arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
    arg0->m_stepNum = arg3;
    arg0->m_probe.f[0] = arg0->m_vel.f[0] * 1.25f;
    arg0->m_probe.f[1] = 0.0f;
    arg0->m_step = 0;
    arg0->m_probe.f[2] = arg0->m_vel.f[2] * 1.25f;
}

extern "C" void func_001EFEB8(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3) {
    float dist;
    float point[4] ALIGNED(16);
    int i;
    arg0->m_avoidOid = arg1;
    func_001D4A3C(&D_007812C0, arg1, 0);
    func_001D4A3C(&D_007812C0, arg0->m_oid, 0);
    if (!func_001F5558(arg1, point, D_002FDFE0)) func_001D05F4(&D_007812C0, arg1, point);
    float angle = func_002180E4(&dist, arg2[0] - point[0], arg2[2] - point[2]);
    float len = dist;
    float r = func_001D4A3C(&D_007812C0, arg1, 0);
    point[0] = arg2[0] + sinf(angle) * r;
    point[1] = arg2[1];
    point[2] = arg2[2] + cosf(angle) * r;
    if (!func_001D8B5C(arg0->m_obj, point)) {
        i = 0;
        angle += 3.14159265358979323846 / 4;
        for (;;) {
            bool more = i < 16;
            i++;
            if (more) {
                if (func_001D8B5C(arg0->m_obj, point)) goto done;
            } else break;
            len = dist;
            point[0] = arg2[0] + sinf(angle) * len;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * len;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
        len = r;
        i = 0;
        for (;;) {
            bool more = i < 16;
            i++;
            if (!more || func_001D8B5C(arg0->m_obj, point)) break;
            point[0] = arg2[0] + sinf(angle) * r;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * r;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
    }
done:
    arg0->m_yaw = angle;
    arg0->m_speed = len / (float)arg3;
    arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
    arg0->m_stepNum = arg3;
    arg0->m_step = 0;
}

extern "C" void func_001F0288(TskAvoidMove *arg0, int arg1, float *arg2, float *arg3, int arg4)
{
    float dist;
    float ang;
    float spd;

    arg0->m_moveCnt = 0;
    ang = func_002180E4(&dist, arg3[0] - arg2[0], arg3[2] - arg2[2]);
    spd = (dist * 1.5f) / (float) arg4;
    if (spd > (1.0f / 30.0f)) {
        spd = 1.0f / 30.0f;
    }
    float s = sinf(ang);
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[0] = s * spd;
    float c = cosf(ang);
    arg0->m_step = 0;
    arg0->m_stepNum = arg4;
    arg0->m_vel.f[2] = c * spd;
}

extern "C" void func_001F0358(TskAvoidMove *arg0, int arg1, float *arg2, int arg3)
{
    float temp_f1;

    temp_f1 = (float) arg3;
    arg0->m_vel.f[0] = -arg2[0] / temp_f1;
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[2] = -arg2[2] / temp_f1;
}

int TskAvoidMove::exec(int, int, void *)
{
    TskAvoidMove *arg0 = this;
    if (func_001D046C(&D_007812C0, arg0->m_oid) == 0) {
        return 1;
    }
    return (arg0->*(arg0->m_func))();
}

// NON_MATCHING: 6/269 differ, 6 edits (order of the m_unk34 / m_unk30 stores before func_001F5BDC)
#ifdef NON_MATCHING
extern const int D_002FE130[2];
extern const int D_002FE140[2];
extern "C" void func_001F0434(void *theTask, unsigned int arg1, int arg2, int arg3, float f0, float f1, float f2, int arg4, int unused) {
    TskChrRot *arg0 = (TskChrRot *)theTask;
    *(void **)arg0 = (void *)&_vt$9TskChrRot;
    arg0->m_oid = arg1;
    arg0->m_chrID = func_001CBE38(&D_007812C0, arg1);
    arg0->m_unk30 = wrapPi(f0);
    arg0->m_unk40 = arg4;
    ACHRstat *obj = D_007812C0.getACHRstat(arg0->m_oid);
    arg0->m_achr = obj;
    arg0->m_actor = D_006FBD80.getActor(arg0->m_chrID);
    arg0->m_mtn = arg3;
    arg0->m_mtnTask = 0;
    bool special = obj->checkFlg(0x80000);
    if (arg0->m_unk30 < -3.14159265358979323846 || arg0->m_unk30 > 3.14159265358979323846) {
        arg0->m_unk30 = 0.0f;
        arg2 = 0;
    }
    if (f1 >= 32769.0f) {
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[1] = arg0->m_actor->func_0010A650();
        arg0->m_rot.f[2] = 0.0f;
        arg0->m_rot.f[3] = 0.0f;
    } else {
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[1] = f1;
        arg0->m_rot.f[2] = 0.0f;
        arg0->m_rot.f[3] = 0.0f;
    }
    if (special) {
        if (f0 < 0.0f) func_001DA228(arg0->m_achr, 0x1102, (void *)&arg0->m_mtn);
        else func_001DA228(arg0->m_achr, 0x1101, (void *)&arg0->m_mtn);
    }
    if (arg0->m_mtn != -1) {
        arg0->m_mtnSpeed = f2 * (1.0f / 60.0f);
        float angle = wrapPi(arg0->m_rot.f[1] + arg0->m_unk30);
        arg0->m_unk34 = 0.0f;
        arg0->m_unk30 = angle;
        arg0->m_mtnTask = (TskMtnMove *)func_001F5BDC(arg1, arg0->m_mtn, 0, 0x100, 0, arg0->m_mtnSpeed, arg0->m_rot.f[1]);
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE130;
    } else {
        if (arg2 <= 0) {
            arg0->m_rot.f[1] = wrapPi(arg0->m_rot.f[1] + arg0->m_unk30);
            D_006E9840.setActorRot(arg0->m_chrID, &arg0->m_rot.f[0]);
            arg0->m_unk34 = 0.0f;
            arg0->m_unk3C = arg0->m_unk38 = 0;
        } else {
            arg0->m_unk3C = arg0->m_unk38 = arg2 - 1;
            arg0->m_unk34 = arg0->m_unk30 / (float)arg2;
        }
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE140;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskMsgMan", func_001F0434);
#endif

TskChrRot::~TskChrRot()
{
}

void TskChrRot::term()
{
}

int TskChrRot::exec(int, int, void *)
{
    TskChrRot *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE110);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE130);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE140);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE148);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE150);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE158);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE160);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE168);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE170);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE178);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE180);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE188);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE190);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE198);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE1A0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE1A8);

extern "C" int func_001F090C(TskChrRot *arg0) {
    if (arg0->m_unk38-- >= 0) {
        float angle = arg0->m_rot.f[1] + arg0->m_unk34;
        if (angle < -3.14159265358979323846) angle += 6.28318530717958647692;
        if (angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
        arg0->m_rot.f[1] = angle;
        func_001CFE78(&D_007812C0, arg0->m_oid, arg0->m_rot.f);
        int *id = &arg0->m_achr->m_mtnTaskID;
        if (func_001E7D7C(&D_007A3D80, *id)) {
        arg0->m_mtnTask = (TskMtnMove *)func_001E79C0(&D_007A3D80, *id);
        if (arg0->m_rot.f[1] < -3.14159265358979323846 || arg0->m_rot.f[1] > 3.14159265358979323846) {
            float a = arg0->m_rot.f[1];
            if (a < -3.14159265358979323846) a += 6.28318530717958647692;
            if (a > 3.14159265358979323846) a -= 6.28318530717958647692;
            arg0->m_rot.f[1] = a;
            if (a < -3.14159265358979323846 || a > 3.14159265358979323846) arg0->m_rot.f[1] = 0.0f;
        }
        arg0->m_mtnTask->m_unk6C = arg0->m_rot.f[1];
        }
        return 0;
    }
    return 1;
}

static inline float wrap0B50(float a) { if(a < -3.14159265358979323846) a += 6.28318530717958647692; if(a > 3.14159265358979323846) a -= 6.28318530717958647692; return a; }
// Ends a turn once the player faces the target angle.
extern "C" int func_001F0B50(TskChrRot *arg0) {
    float yaw = arg0->m_actor->func_0010A650();
    if(ABS_F(wrap0B50(yaw - arg0->m_unk30)) <= 0.1f) {
        if(arg0->m_unk40) func_001F5BDC(arg0->m_oid, 1, 0, 0, 0, 1.0f / 60.0f, 32769.0f);
        int *slot = &arg0->m_achr->m_mtnTaskID;
        if(func_001E7D7C(&D_007A3D80, *slot)) {
            func_001E7724(&D_007A3D80, *slot);
            *slot = -1;
        }
        arg0->m_rot.f[1] = yaw;
        arg0->m_rot.f[3] = 1.0f;
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[2] = 0.0f;
        func_001CFE78(&D_007812C0, arg0->m_oid, &arg0->m_rot.f[0]);
        return 1;
    }
    return 0;
}

extern "C" int func_001F0E14(TskChrRot *arg0)
{
    float temp_f1;
    int var_v0;

    temp_f1 = arg0->m_actor->func_0010A650() - arg0->m_unk30;
    var_v0 = 0;
    if (temp_f1 < 0.0f) {
        if (!(temp_f1 >= -0.09999999590218067f)) {

        } else {
            goto block_4;
        }
    } else if (temp_f1 <= 0.09999999590218067f) {
block_4:
        var_v0 = 1;
    }
    return var_v0;
}

extern "C" void func_001F0E90(unsigned int arg0, float fparg0, int arg1)
{
    int *slot;
    void *task;

    slot = &D_007812C0.getACHRstat(arg0)->m_rotTaskID;
    if (func_001E7D7C(&D_007A3D80, *slot) != 0) {
        func_001E7724(&D_007A3D80, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        func_001F0434(task, arg0, arg1, -1, fparg0, 32769.0f, 1.0f, 1, 1);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void func_001F0F9C(unsigned int arg0, float fparg0, float fparg1)
{
    TskVec4 rot;
    float diff;

    func_001D06B8(&D_007812C0, arg0, (float *)&rot);
    if (rot.f[1] != fparg0) {
        diff = fparg0 - rot.f[1];
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        func_001F0E90(arg0, diff, func_001F6B8C(diff, fparg1));
    }
}

extern "C" void func_001F10A4(unsigned int arg0, float fparg0, int arg1)
{
    TskVec4 rot;
    float diff;

    func_001D06B8(&D_007812C0, arg0, (float *)&rot);
    if (rot.f[1] != fparg0) {
        diff = fparg0 - rot.f[1];
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        func_001F0E90(arg0, diff, arg1);
    }
}

extern "C" void func_001F11A0(int arg0, float fparg0, float fparg1, float fparg2)
{
    float diff;

    if (fparg0 != fparg1) {
        diff = fparg1 - fparg0;
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        func_001F1298(arg0, diff, func_001F6B8C(diff, fparg2), fparg0);
    }
}

extern "C" void func_001F1298(unsigned int arg0, float fparg0, int arg1, float fparg1)
{
    int *slot;
    void *task;

    slot = &D_007812C0.getACHRstat(arg0)->m_rotTaskID;
    if (func_001E7D7C(&D_007A3D80, *slot) != 0) {
        func_001E7724(&D_007A3D80, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        func_001F0434(task, arg0, arg1, -1, fparg0, fparg1, 1.0f, 1, 1);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void func_001F13A8(unsigned int arg0, int arg1, int arg2, int arg3, float fparg0, float fparg1, float fparg2)
{
    int *slot;
    void *task;

    slot = &D_007812C0.getACHRstat(arg0)->m_rotTaskID;
    if (func_001E7D7C(&D_007A3D80, *slot) != 0) {
        func_001E7724(&D_007A3D80, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        func_001F0434(task, arg0, 0, arg1, fparg0, fparg2, fparg1, arg2, 1);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void func_001F14CC(unsigned int arg0, int arg1, int arg2, float fparg0, float fparg1, float fparg2, int arg3)
{
    int *slot = &D_007812C0.getACHRstat(arg0)->m_rotTaskID;
    void *task;

    if (func_001E7D7C(&D_007A3D80, *slot) != 0) {
        func_001E7724(&D_007A3D80, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        if (fparg0 < 0.0f) {
            task = operator new(0x80);
            func_001F0434(task, arg0, 0, arg1, fparg0, fparg2, fparg1, arg3, 1);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
        } else {
            task = operator new(0x80);
            func_001F0434(task, arg0, 0, arg2, fparg0, fparg2, fparg1, arg3, 1);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
        }
    }
}

extern "C" void func_001F1670(unsigned int arg0, float fparg0, int arg1, float fparg1, float fparg2, int arg2, int unused)
{
    TskVec4 rot;
    int *slot;
    float diff;
    void *task;

    slot = &D_007812C0.getACHRstat(arg0)->m_rotTaskID;
    if (func_001E7D7C(&D_007A3D80, *slot) != 0) {
        func_001E7724(&D_007A3D80, *slot);
        *slot = -1;
    }
    if (fparg2 >= 32769.0f) {
        func_001D06B8(&D_007812C0, arg0, (float *)&rot);
        fparg2 = rot.f[1];
    }
    diff = fparg0 - fparg2;
    if (diff < -3.14159265358979323846) {
        diff += 2.0 * 3.14159265358979323846;
    }
    if (diff > 3.14159265358979323846) {
        diff -= 2.0 * 3.14159265358979323846;
    }
    if (diff != 0.0f) {
        task = operator new(0x80);
        func_001F0434(task, arg0, 0, arg1, diff, fparg2, fparg1, arg2, 1);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE2A0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE2C0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE2C8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE2D0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE2D8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE2E0);

// NON_MATCHING: 2 edits: the game loads the yaw of the door into $f0 and copies it to $f24; checked without the
// constants and jump table still in asm (they come from this code once it matches)
#ifdef NON_MATCHING
extern "C" int printf(const char *, ...);
extern "C" void func_0021838C(char *, const char *, int);
extern "C" int func_001A066C(MnuSub104 *);
extern "C" int func_001A06E8(MnuSub104 *);
extern "C" void func_001CB520(GamMan *, float *);
extern "C" void func_001C7210(GamMan *, unsigned int, unsigned short, int);

// The four parameters of type 8's menu, and of the door camera of type 7.
struct TskFrameDoor {
    int m_oid;
    float m_yaw;                        // the door's
    float m_dist;                       // the camera's distance
    float m_height;                     // and height
    float m_pitch;
};

static inline DogCamera *sceneCamera(MagScene *scene) { return &scene->m_camera; }
static inline bool isPcJnfc(GamMan *gm) { return gm->m_pcType == 2; }
static inline void setPcPosAMJ(GamMan *gm, float *pos) { vu0CopyVector(gm->m_pcPosAMJ, pos); }
static inline void setVec4(float *v, float x, float y, float z, float w) { v[0] = x; v[1] = y; v[2] = z; v[3] = w; }

static inline MagFogParam *sceneFog(MagScene *scene) { return &scene->m_fogBlock.m_cur; }
static inline void setStep(TskFrameFunc *t, int on) { if (on) t->m_step = 200; else t->m_step = 100; }
extern "C" void func_001F184C(TskFrameFunc *arg0, int theType, void *theParam, int theArg)
{
    *(void **)arg0 = (void *)&_vt$12TskFrameFunc;
    arg0->m_type = theType;
    arg0->m_step = 0;
    int *prm = (int *)theParam;
    switch (theType) {
    case 0:
        break;
    case 2:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType2;
        break;
    case 3:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType3;
        break;
    case 4:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType4;
        break;
    case 5:
        arg0->m_param.i[0] = prm[0];
        arg0->m_func = &TskFrameFunc::execType5;
        break;
    case 6:
        arg0->m_func = &TskFrameFunc::execType6;
        func_001C6A40(&D_007812C0, 0x100000);
        setStep(arg0, theParam != 0);
        D_007B205C->m_unk54 = 0;
        break;
    case 7: {
        TskVec4 pos;
        TskVec4 eye;
        TskVec4 rot;
        DogActor *actor = &D_006FE6A0[D_007812C0.getPcChrNo()];
        int mtnR, mtnO, mtnL, mtnT;
        if (isPcJnfc(&D_007812C0)) {
            mtnR = actor->func_0010AA9C("jnfc_doorr_open__x");
            mtnO = actor->func_0010AA9C("jnfc_dooro_open__y");
            mtnL = actor->func_0010AA9C("jnfc_doorl_open__x");
            mtnT = actor->func_0010AA9C("jnfc_doort_open__y");
        } else {
            mtnR = actor->func_0010AA9C("pc_doorr_open__x");
            mtnO = actor->func_0010AA9C("pc_dooro_open__y");
            mtnL = actor->func_0010AA9C("pc_doorl_open__x");
            mtnT = actor->func_0010AA9C("pc_doort_open__y");
        }
        TskFrameDoor *door = (TskFrameDoor *)theParam;
        int kind;
        int oid = door->m_oid;
        float pitch = door->m_pitch;
        float dist = door->m_dist;
        float height = door->m_height;
        float yaw = door->m_yaw;
        kind = func_001CBEDC(&D_007812C0, oid);
        func_001D05F4(&D_007812C0, oid, pos.f);
        float side = wrapPi(yaw - 3.14159265358979323846 / 2);
        float back = wrapPi(yaw - 3.14159265358979323846);
        func_001C7210(&D_007812C0, 1, 0, 0);
        eye.f[0] = pos.f[0] + sinf(yaw) * dist;
        eye.f[2] = pos.f[2] + cosf(yaw) * dist;
        eye.f[1] = pos.f[1] + height;
        eye.f[3] = 0.0f;
        DogCamera *cam = sceneCamera(&D_006FBD80);
        cam->setPos(eye.f);
        rot.f[0] = pitch;
        rot.f[1] = back;
        rot.f[2] = 0.0f;
        rot.f[3] = 0.0f;
        cam->setRot(rot.f);
        func_001D06B8(&D_007812C0, oid, rot.f);
        if (kind == 0x1201) {
            arg0->m_param.i[1] = ABS(back - rot.f[1]) - 0.1f > 3.14159265358979323846 ? mtnO : mtnT;
            vu0CopyVector(eye.f, pos.f);
            vecMoveByYaw(eye.f, yaw, -50.0f);
            setPcPosAMJ(&D_007812C0, eye.f);
            if (ABS(wrapPi(back - rot.f[1])) < 0.1f) {
                arg0->m_param.i[1] = mtnO;
                printf("<<1>>\n");
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f - sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f - cosf(side) * -25.0f;
            } else {
                arg0->m_param.i[1] = mtnT;
                printf("<<2>>\n");
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * -25.0f;
            }
        } else {
            eye.f[0] = pos.f[0];
            eye.f[2] = pos.f[2];
            eye.f[1] = pos.f[1];
            setPcPosAMJ(&D_007812C0, eye.f);
            if (ABS(wrapPi(back - rot.f[1])) < 0.1f) {
                arg0->m_param.i[1] = mtnR;
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * 25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * 25.0f;
            } else {
                arg0->m_param.i[1] = mtnL;
                eye.f[0] = pos.f[0] + sinf(yaw) * 50.0f + sinf(side) * -25.0f;
                eye.f[2] = pos.f[2] + cosf(yaw) * 50.0f + cosf(side) * -25.0f;
            }
        }
        rot.f[1] = back;
        rot.f[3] = rot.f[0] = rot.f[2] = 0.0f;
        arg0->m_param.i[0] = getPCOid(&D_007812C0);
        func_001CB57C(&D_007812C0, rot.f);
        func_001D10D0(&D_007812C0, getPCOid(&D_007812C0), 0x80);
        func_001F6308(func_001CBE38(&D_007812C0, oid), 2, oid, 0, 0, 1.0f / 60.0f, 0);
        func_001F5BDC(arg0->m_param.i[0], arg0->m_param.i[1], 0, 0, 0, 1.0f / 60.0f, rot.f[1]);
        eye.f[1] = pos.f[1];
        func_001CB520(&D_007812C0, eye.f);
        arg0->m_step = 100;
        arg0->m_cnt = 0;
        arg0->m_func = &TskFrameFunc::execType7;
        break;
    }
    case 8: {
        int text = prm[0];
        int flags = prm[1];
        int p2 = prm[2];
        int p3 = prm[3];
        int p4 = 0x8001;
        MnuSub104 *sub = (MnuSub104 *)operator new(sizeof(MnuSub104));
        func_001A066C(sub);
        arg0->m_mnuSub = sub;
        func_001A06E8(sub);
        MnuSub104 *menu = arg0->m_mnuSub;
        menu->m_unk54 = p2;
        menu->m_unk58 = p3;
        menu->m_unk5C = p4;
        func_001A09B8(menu, (const char *)text, flags);
        arg0->m_func = &TskFrameFunc::execType8;
        break;
    }
    case 9:
        arg0->m_func = &TskFrameFunc::execType9;
        break;
    case 17:
        arg0->m_func = &TskFrameFunc::execType17;
        break;
    case 21:
        arg0->m_func = &TskFrameFunc::execType21;
        break;
    case 22:
        arg0->m_func = &TskFrameFunc::execType22;
        break;
    case 10:
        arg0->m_func = &TskFrameFunc::execType10;
        break;
    case 11:
        arg0->m_param.i[0] = prm[0];
        arg0->m_param.i[1] = prm[1];
        arg0->m_param.i[2] = prm[2];
        arg0->m_param.i[3] = prm[3];
        arg0->m_func = &TskFrameFunc::execType11;
        break;
    case 12:
        arg0->m_param.fog[0] = *sceneFog(&D_006FBD80);
        memcpy(&arg0->m_param.fog[1], theParam, sizeof(MagFogParam));
        arg0->m_param.i[16] = theArg;
        arg0->m_cnt = 0;
        arg0->m_func = &TskFrameFunc::execType12;
        break;
    case 14:
        arg0->m_param.i[2] = (int)theParam;
        arg0->m_step = 100;
        arg0->m_func = &TskFrameFunc::execType14;
        break;
    case 15:
        arg0->m_step = 100;
        arg0->m_param.i[9] = theArg;
        arg0->m_param.i[8] = 0;
        func_0021838C((char *)arg0->m_param.i, (const char *)theParam, 0x100);
        arg0->m_func = &TskFrameFunc::execType15;
        break;
    case 16:
        arg0->m_step = 200;
        arg0->m_param.i[9] = theArg;
        arg0->m_func = &TskFrameFunc::execType15;
        break;
    case 18:
        arg0->m_step = 100;
        arg0->m_param.i[0] = theArg;
        arg0->m_func = &TskFrameFunc::execType18;
        break;
    case 19:
        arg0->m_param.i[0] = prm[0];
        arg0->m_param.i[1] = prm[1];
        arg0->m_param.i[3] = prm[2];
        if (arg0->m_param.i[0] == 0xA64) {
            arg0->m_step = 300;
            arg0->m_func = &TskFrameFunc::execType19;
        } else {
            if (func_001C89E4(&D_007812C0) == 12) {
                if (arg0->m_param.i[3]) arg0->m_step = 200;
                else arg0->m_step = 300;
            } else {
                if (arg0->m_param.i[3]) arg0->m_step = 100;
                else arg0->m_step = 150;
            }
            arg0->m_func = &TskFrameFunc::execType19;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskMsgMan", func_001F184C);
#endif

TskFrameFunc::~TskFrameFunc()
{
}

void TskFrameFunc::term()
{
    TskFrameFunc *arg0 = this;
    MnuSub104 *temp_v0;
    MnuSub104 *temp_v0_2;

    if (arg0->m_type == 8) {
        temp_v0 = arg0->m_mnuSub;
        if (temp_v0 != 0) {
            func_001A074C(temp_v0);
            temp_v0_2 = arg0->m_mnuSub;
            if (temp_v0_2 != 0) {
                func_001A0684(temp_v0_2, 3);
            }
            arg0->m_mnuSub = 0;
        }
    }
}


int TskFrameFunc::exec(int, int, void *)
{
    TskFrameFunc *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int func_001F27E0(TskFrameFunc *arg0)
{
    int arr[8];
    int state = arg0->m_step;
    switch (state) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 2;
        arg0->m_cnt = t;
        func_001311BC(D_006E9840.getScene(), t, 7, 0);
        arg0->m_step++;
        break;
    }
    case 1:
        if (--arg0->m_cnt != -1) {
            return 0;
        } else {
            MagScene *p = D_006E9840.getScene();
            func_00131184(p, 0, 7, 0);
            int t = arg0->m_param.i[0] / 2;
            arr[0] = 1;
            arr[2] = t;
            arr[1] = 2;
            arg0->m_cnt = t;
            func_001311F4(p, (int *)arr);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return --arg0->m_cnt == -1;
    }
    return 0;
}


extern "C" int func_001F2920(TskFrameFunc *arg0)
{
    int arr[8];
    switch (arg0->m_step) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 4;
        arr[2] = t;
        arr[0] = 1;
        arr[1] = 6;
        MagScene *p = D_006E9840.getScene();
        func_001311F4(p, (int *)arr);
        arg0->m_step++;
        arg0->m_cnt = arg0->m_param.i[0] / 2;
        break;
    }
    case 1:
        if (arg0->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *p = D_006E9840.getScene();
            arg0->m_cnt = arg0->m_param.i[0] / 2;
            arr[0] = 1;
            arr[1] = 0;
            arr[2] = 0;
            func_001311F4(p, (int *)arr);
            func_00131184(p, arg0->m_cnt, 7, 0);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return arg0->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int func_001F2A84(TskFrameFunc *arg0)
{
    int arr[8];
    switch (arg0->m_step) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 2;
        arg0->m_cnt = t;
        func_001311BC(D_006E9840.getScene(), t, 7, 0);
        arg0->m_step++;
        break;
    }
    case 1:
        if (arg0->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *p = D_006E9840.getScene();
            func_00131184(p, 0, 7, 0);
            int t = arg0->m_param.i[0] / 2;
            arr[0] = 2;
            arr[1] = 2;
            arg0->m_cnt = t;
            arr[2] = t;
            func_001311F4(p, (int *)arr);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return arg0->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int func_001F2BCC(TskFrameFunc *arg0)
{
    int arr[8];
    switch (arg0->m_step) {
    case 0:
    {
        int t = arg0->m_param.i[0] / 4;
        arr[0] = 2;
        arr[1] = 6;
        arr[2] = t;
        MagScene *scene = D_006E9840.getScene();
        func_001311F4(scene, arr);
        arg0->m_step++;
        arg0->m_cnt = arg0->m_param.i[0] / 2;
        break;
    }
    case 1:
        if (arg0->m_cnt-- > 0) {
            return 0;
        } else {
            MagScene *scene = D_006E9840.getScene();
            arg0->m_cnt = arg0->m_param.i[0] / 2;
            arr[0] = 2;
            arr[1] = 0;
            arr[2] = 0;
            func_001311F4(scene, arr);
            func_00131184(scene, arg0->m_cnt, 7, 0);
            arg0->m_step = 0x63;
        }
        break;
    case 0x63:
        return arg0->m_cnt-- <= 0;
    }
    return 0;
}

extern "C" int func_001CF9D4(GamMan *);
extern "C" int func_001F2D38(TskFrameFunc *arg0)
{
    switch (arg0->m_step) {
    case 100:
        func_00131184(D_006E9840.getScene(), 0xA, 7, 0);
        func_001CFA5C(&D_007812C0, 0xD, -1, -1, -1, -1);
        if (func_001CF9D4(&D_007812C0) == 0) return 0;
        ++arg0->m_step;
        break;
    case 101:
        if (func_001CF9D4(&D_007812C0)) return 0;
        ++arg0->m_step;
        break;
    case 102:
        func_001C65E8(&D_007812C0, 0x100000);
        func_001C6A40(&D_007812C0, 0x8000);
        return 1;
    case 200:
        func_00131184(D_006E9840.getScene(), 0xA, 7, 0);
        func_001CFA5C(&D_007812C0, 0xE, -1, -1, -1, -1);
        if (func_001CF9D4(&D_007812C0) == 0) return 0;
        ++arg0->m_step;
        break;
    case 201:
        if (func_001CF9D4(&D_007812C0)) return 0;
        ++arg0->m_step;
        break;
    case 202:
        func_001C65E8(&D_007812C0, 0x100000);
        return 1;
    }
    return 0;
}

extern "C" int func_001F2EC4(TskFrameFunc *arg0)
{
    if (arg0->m_step == 0x64) {
        return func_001D19A8(&D_007812C0, arg0->m_param.u[0]) != 0;
    }
    arg0->m_cnt = arg0->m_cnt + 1;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3B8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3C0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3C8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3D0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3D8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3E0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3E8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3F0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE3F8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE400);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE408);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE410);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE418);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", jtbl_002FE420);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE480);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE488);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE490);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE498);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4A0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4A8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4B0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4B8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4C0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4C8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4D0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4D8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4E0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4E8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4F0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE4F8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE500);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE508);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE510);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE518);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE520);

// NON_MATCHING: 1/366 differ, 1 edit: beqz against beql at the second test in the loop (case 101); the .rodata checks out once promoted
#ifdef NON_MATCHING
extern "C" void func_001E7544(GamTaskMan *, int);
extern "C" void func_0017762C(EffMan *);
extern "C" void func_001CB638(GamMan *);
extern "C" void func_00140B20(MagScene *, int);
extern "C" void func_001F438C(TskMovie *, const char *);
extern "C" int func_001F2F0C(TskFrameFunc *arg0)
{
    TskVec4 pos;
    TskVec4 probe;
    TskVec4 rot;
    char movie[64] = "DEATH_J.PSS";
    char movieB[64] = "DEATH_B.PSS";

    switch (arg0->m_step) {
    case 100:
        func_001C6A40(&D_007812C0, 0x100000);
        arg0->m_cnt = 1;
        func_001311BC(D_006E9840.getScene(), 0x78, 7, 0);
        arg0->m_step = 101;
        break;
    case 101: {
        arg0->m_cnt = 0x77;
        arg0->m_step = 102;
        ObjStat *pc = D_007812C0.getPCPtr();
        if (pc == 0 || arg0->m_param.i[2] == 0xB) break;
        vu0CopyVector(rot.f, D_007812C0.m_pcRot);
        vu0CopyVector(pos.f, D_007812C0.m_pcPos);
        func_001F5BDC(getPCOid(&D_007812C0), 0x2C, 0x1E, 0, 0, 1.0f / 60.0f, 32769.0f);
        float angle = rot.f[1];
        int i;
        probe.f[1] = pos.f[1];
        probe.f[0] = pos.f[0] + sinf(angle) * 50.0f;
        probe.f[2] = pos.f[2] + cosf(angle) * 50.0f;
        if (func_001D8B5C(pc, probe.f)) return 0;
        probe.f[0] = pos.f[0] + sinf(angle) * 140.0f;
        probe.f[2] = pos.f[2] + cosf(angle) * 140.0f;
        if (func_001D8B5C(pc, probe.f)) return 0;
        for (i = 0; i < 15; i++) {
            angle = wrapPi(angle + 3.14159265358979323846f / 8);
            probe.f[0] = pos.f[0] + sinf(angle) * 50.0f;
            probe.f[2] = pos.f[2] + cosf(angle) * 50.0f;
            if (func_001D8B5C(pc, probe.f)) {
                probe.f[0] = pos.f[0] + sinf(angle) * 140.0f;
                probe.f[2] = pos.f[2] + cosf(angle) * 140.0f;
                if (func_001D8B5C(pc, probe.f)) {
                    func_001F0F9C(getPCOid(&D_007812C0), angle, 1.0f);
                    return 0;
                }
            }
        }
        break;
    }
    case 102:
        if (arg0->m_cnt-- <= 0) {
            func_001E7544(&D_007A3D80, 1);
            func_0017762C(D_006FBD80.getEffMan());
            func_001CB638(&D_007812C0);
            arg0->m_cnt = 0;
            arg0->m_step = 103;
        }
        break;
    case 103:
        if (arg0->m_cnt-- <= 0) {
            arg0->m_cnt = 0x28;
            MagScene *scene = D_006E9840.getScene();
            func_00140B20(scene, 0);
            func_00131184(scene, arg0->m_cnt, 7, 0);
            TskMovie *task = (TskMovie *)operator new(sizeof(TskMovie));
            func_001F438C(task, movie);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, arg0->m_param.i, 0x11);
            arg0->m_step = 104;
        }
        break;
    case 104:
        if (func_001E7D7C(&D_007A3D80, arg0->m_param.i[0])) return 0;
        arg0->m_cnt = 0x3C;
        func_001311BC(D_006E9840.getScene(), 0x3C, 7, 0);
        arg0->m_step = 105;
        break;
    case 105:
        if (arg0->m_cnt-- <= 0) return 0;
        func_001CD044(&D_007812C0, 1, -1, -1, 0x63, 0xCCCCCCCC);
        arg0->m_step = 999;
        break;
    case 999:
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskMsgMan", func_001F2F0C);
#endif

extern "C" int func_001F34C8(TskFrameFunc *arg0)
{
    switch (arg0->m_step) {
    case 100:
        if (s2dBgStart(getS2dBg(&D_006FBD80)) == 1) {
            arg0->m_step = 101;
        }
        break;
    case 101:
        if (s2dBgIsState(getS2dBg(&D_006FBD80), 2)) {
            func_001913C4(getS2dBg(&D_006FBD80), 0, (const char *)arg0->m_param.i);
            arg0->m_step = 102;
        }
        break;
    case 102:
        if (s2dBgNext(getS2dBg(&D_006FBD80)) == 1) {
            arg0->m_step = 103;
        }
        break;
    case 103:
        if (isState5(D_0073E91C)) {
            arg0->m_step = 104;
        }
        break;
    case 104:
        s2dBgFinish(getS2dBg(&D_006FBD80));
        func_0019143C(getS2dBg(&D_006FBD80), 0, arg0->m_param.i[9]);
        return 1;
    case 105:
        break;
    case 200:
        func_00191478(getS2dBg(&D_006FBD80), 0, arg0->m_param.i[9]);
        arg0->m_cnt = arg0->m_param.i[9];
        arg0->m_step = 201;
        break;
    case 201:
        if (arg0->m_cnt-- <= 0) {
            s2dBgFinishWait(getS2dBg(&D_006FBD80));
            return 1;
        }
        break;
    case 202:
        break;
    }
    return 0;
}

extern "C" int func_001F370C(TskFrameFunc *arg0)
{
    if (func_001A06D4(arg0->m_mnuSub,
                          (int)MagSystem::m_current_system->m_pad) != 0) {
        D_007B205C->m_unkB4 = func_001A0BA0(arg0->m_mnuSub);
        return 1;
    }
    return 0;
}

extern "C" int func_001F3760()
{
    func_001C5D08(&D_007812C0, 1);
    return 1;
}

extern "C" int func_001F3788()
{
    D_007812C0.unsetSysFlg2(0x100);
    return 1;
}

extern "C" int func_001F37B8()
{
    if (D_007812C0.chkSysFlg(4)) {
        D_007812C0.unsetSysFlg2(0x800);
    }
    D_007812C0.unsetSysFlg2(0x400000);
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE548);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE550);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE558);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE560);

extern "C" int func_001C574C(GamMan *);
extern "C" int func_00191D20(S2dMes *, int, int);
extern "C" int func_00191D74(S2dMes *, int, int);
extern "C" int func_00191DC8(S2dMes *, int, int);
extern "C" int func_00191ED0(S2dMes *, int);
static inline S2dMes *s2dMesOf(MagScene *s) { return &s->m_s2dMes; }
extern "C" int func_001F3824(TskFrameFunc *arg0)
{
    switch (arg0->m_step) {
    case 0:
        if (D_007812C0.chkSysFlg2(0x80000)) {
            if ((unsigned int)(D_006E9840.func_00118FEC() - 5) >= 3) {
                D_007812C0.unsetSysFlg2(0x80000);
            D_007812C0.unsetSysFlg2(0x40000);
                return 1;
            }
            arg0->m_step = 1;
            break;
        }
        return 1;
    case 1:
        if (!func_001C574C(&D_007812C0)) {
        if ((unsigned int)(D_006E9840.func_00118FEC() - 5) >= 3) {
            D_007812C0.unsetSysFlg2(0x80000);
            D_007812C0.unsetSysFlg2(0x40000);
            return 1;
        }
            func_001C6A40(&D_007812C0, 0x100000);
            func_001F5BDC(getPCOid(&D_007812C0), 1, 0x1E, 0, 0, 1.0f / 60.0f, 32769.0f);
            int prm[16];
            memset(prm, 0, sizeof(prm));
            if (D_007812C0.chkSysFlg2(0x40000)) arg0->m_param.i[2] = D_006E9840.getScene()->func_0013F280(0x16, prm, 1);
            else arg0->m_param.i[2] = D_006E9840.getScene()->func_0013F280(0xB, prm, 1);
            D_007812C0.unsetSysFlg2(0x80000);
            D_007812C0.unsetSysFlg2(0x40000);
            arg0->m_cnt = 1;
            arg0->m_step = 3;
        }
        break;
    case 2:
        if (D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2])) arg0->m_step = 3;
        break;
    case 3:
        if (arg0->m_cnt-- > 0) {
            S2dMes *mes = s2dMesOf(&D_006FBD80);
            func_00191F98(mes, 2);
            func_00191ED0(mes, 2);
            func_00191D20(mes, 2, 1);
            func_00191D74(mes, 2, 1);
            func_00191DC8(mes, 2, 2);
        }
        if (!D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2])) arg0->m_step = 4;
        break;
    case 4:
        if (!D_007812C0.chkSysFlg2(8)) {
            func_001CF95C(&D_007812C0);
            func_001C65E8(&D_007812C0, 0x100000);
            return 1;
        }
        break;
    }
    return 0;
}

extern "C" int func_001F3B3C()
{
    float rotation[4];
    memset(rotation, 0, sizeof(rotation));
    func_001CB57C(&D_007812C0, rotation);
    return 1;
}

extern "C" int func_001F3B74(TskFrameFunc *arg0)
{
    int temp_v1;

    temp_v1 = arg0->m_step;
    switch (temp_v1) {                              
    case 0:
        func_00211BE4(&D_007A4440, arg0->m_param.u[0], arg0->m_param.i[1], 0, 0);
        arg0->m_step = arg0->m_step + 1;
block_6:
        return 0;
    case 1:
        if (func_00213D00(&D_007A4440, arg0->m_param.u[0], 0) == 0) {
            func_001CD044(&D_007812C0, 2, arg0->m_param.i[2], 0, -1, arg0->m_param.i[3]);
            D_007812C0.m_jumpAreaAct[1] = 0;
            D_007812C0.m_jumpAreaAct[0] = 0;
            return 1;
        }
        goto block_6;
    default:
        return 0;
    }
}

extern "C" int func_001F3C44(TskFrameFunc *arg0)
{
    float stack[8];
    int temp_v1;
    int temp_a0;
    float temp_f0;
    float temp_f1;

    temp_v1 = arg0->m_cnt;
    temp_a0 = arg0->m_param.i[16];
    if (temp_v1 < temp_a0) {
        temp_f0 = (float)temp_v1 / (float)temp_a0;
        temp_f1 = 1.0f - temp_f0;
        float f0 = arg0->m_param.f[8] * temp_f0 + arg0->m_param.f[0] * temp_f1;
        float f1 = arg0->m_param.f[9] * temp_f0 + arg0->m_param.f[1] * temp_f1;
        float f2 = arg0->m_param.f[10] * temp_f0 + arg0->m_param.f[2] * temp_f1;
        float f3 = arg0->m_param.f[11] * temp_f0 + arg0->m_param.f[3] * temp_f1;
        float f4 = arg0->m_param.f[12] * temp_f0 + arg0->m_param.f[4] * temp_f1;
        float f5 = arg0->m_param.f[13] * temp_f0 + arg0->m_param.f[5] * temp_f1;
        float f6 = arg0->m_param.f[14] * temp_f0 + arg0->m_param.f[6] * temp_f1;
        float f7 = arg0->m_param.f[15] * temp_f0 + arg0->m_param.f[7] * temp_f1;
        stack[0] = f0;
        stack[1] = f1;
        stack[2] = f2;
        stack[3] = f3;
        stack[4] = f4;
        stack[5] = f5;
        stack[6] = f6;
        stack[7] = f7;
        func_00143D7C(D_006E9840.getScene(), (MagFogParam *)stack, 0);
        arg0->m_cnt++;
        return 0;
    }
    return 1;
}

extern "C" int func_001F3D90()
{
    return 1;
}


// NON_MATCHING: 2/188 differ, 2 edits (lhu a1 / lui a0 order in case 150)
#ifdef NON_MATCHING
extern "C" void func_001357B0(MagScene *, int, int);
extern "C" int func_00190E98(S2dCineSco *, int);
extern "C" int func_001F3D98(TskFrameFunc *arg0)
{
    int data[16];
    switch (arg0->m_step) {
    case 100:
        memset(data, 0, sizeof(data));
        func_001E4EBC(D_007812C0.getGamSnd(), 17, 0, 0, 0);
        data[0] = arg0->m_param.us[0];
        data[1] = 1;
        arg0->m_param.i[2] = D_006E9840.getScene()->func_0013F280(17, data, 1);
        arg0->m_step = 101;
        break;
    case 101:
        if (D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2]) != 0) {
            break;
        }
    case 150:
        func_001C7E40(&D_007812C0, arg0->m_param.us[0], 0);
    case 300:
        return 1;
    case 200:
        memset(data, 0, sizeof(data));
        func_001E4EBC(D_007812C0.getGamSnd(), 17, 0, 0, 0);
        data[0] = arg0->m_param.us[0];
        arg0->m_param.i[2] = D_006E9840.getScene()->func_0013F280(19, data, 1);
        arg0->m_step = 201;
        break;
    case 201:
        if (D_006E9840.getScene()->isWindowOpen(arg0->m_param.i[2]) == 0) {
            func_00190E98(&D_006E9840.getScene()->m_cineSco, 0);
            reinterpret_cast<ScrVarBufB *>(D_007A4440.m_varBufB)->setFlag(0x3C);
            func_001357B0(D_006E9840.getScene(), 0x10000, 0);
            D_007A4440.m_flags |= 1;
            arg0->m_step = 202;
        }
        break;
    case 202:
        if (D_007812C0.func_001D1A48() == 0) {
            return 0;
        }
        arg0->m_step = 203;
        break;
    case 203:
        if (D_007812C0.func_001D1A48() == 0) {
            D_007A4440.m_flags &= ~1;
            func_001C7E40(&D_007812C0, arg0->m_param.us[0], 0);
            return 1;
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/TskMsgMan", func_001F3D98);
#endif

TskGenFrameFunc::TskGenFrameFunc(int theMode, void *theParam, int theUnused)
{
    m_param = (int)theParam;
    if (theMode == 1) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&D_002FE588;
    }
}

TskGenFrameFunc::~TskGenFrameFunc()
{
}

int TskGenFrameFunc::exec(int, int, void *)
{
    TskGenFrameFunc *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int func_001F415C(TskGenFrameFunc *arg0)
{
    func_0017F8FC(&D_007B2580, arg0->m_param);
    return 1;
}


extern "C" void func_001F4184(TskSysFunc *arg0, int arg1, int arg2, int arg3)
{
    *(void **)arg0 = (void *)&_vt$10TskSysFunc;
    arg0->m_step = 0;
    arg0->m_type = arg1;
    if (arg1 >= 2) {
        return;
    }
    if (arg1 < 0) {
        return;
    }
    arg0->m_mesParam = arg3;
    arg0->m_step = 0x64;
    arg0->m_startLevel = 0x1E;
    arg0->m_endLevel = 0xF;
    arg0->m_waitCnt = 0x1B;
    *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE590;
}

TskSysFunc::~TskSysFunc()
{
}

void TskSysFunc::term()
{
    TskSysFunc *arg0 = this;
    int temp_a0 = arg0->m_type;

    if (temp_a0 == 1) {
        MagScene *base = &D_006FBD80;
        S2dMes *p = &base->m_s2dMes;

        if (p->m_unk944 == temp_a0) {
            p->m_unk94C = 0;
            p->m_unk944 = 0;
        }
    }
}

int TskSysFunc::exec(int, int, void *)
{
    TskSysFunc *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int func_001F42C4(TskSysFunc *arg0)
{
    int level;
    switch (arg0->m_step) {
    case 0x64: {
        volatile S2dMes *mes = D_006FBD80.getS2dMes();
        mes->m_unk93C = arg0->m_mesParam;
        level = arg0->m_startLevel;
        if (mes->m_unk944 == 0) {
            mes->m_unk94C = level;
            mes->m_unk944 = 1;
        }
        arg0->m_step = 0x65;
        arg0->m_cnt = arg0->m_waitCnt;
        break;
    }
    case 0x65:
        if (arg0->m_cnt-- <= 0) {
            unsigned int val = arg0->m_endLevel;
            volatile S2dMes *mes = D_006FBD80.getS2dMes();
            if (mes->m_unk944 == 1) {
                mes->m_unk94C = val;
                mes->m_unk944 = 0;
            }
            return 1;
        }
        break;
    }
    level = 0;
    return level;
}

extern "C" void func_001F438C(TskMovie *arg0, const char *arg1)
{
    int off = offsetof(GamMan, m_snd);
    int v = 1;
    *(void **)arg0 = (void *)&_vt$8TskMovie;
    func_001E6734((GamSndMan *)((int)&D_007812C0 + off), 0x1D, 1, 0x40, 0, -1);
    func_0017F5E8(&D_007B2580, 8);
    arg0->m_unk04 = 0;
    char *s = arg0->m_fileName;
    strncpy(s, arg1, 0x40);
    MagScene *scene = &D_006FBD80;
    func_00191E58(&scene->m_s2dMes, 3, 0x1E);
    arg0->m_step = 0x64;
    int *p = &D_007B2060->m_flags;
    *p |= 0x08000000;
    scene->getS2dMan()->playMovie((const char *)s);
    MagSystem::m_v_rate = v;
}

TskMovie::~TskMovie()
{
    TskMovie::term();
}

void TskMovie::term()
{
    int *p = &D_007B2060->m_flags;

    *p &= 0xF7FFFFFF;
    func_001CF95C(&D_007812C0);
    D_006FBD80.getS2dMan()->closeMovie();
    int v = 2;
    MagSystem::m_v_rate = v;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE588);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE590);

extern int D_0079A0C0;
extern "C" int TskMovie__vfunc_04(TskMovie *arg0) {
    // The game keeps these member offsets in registers; offsetof keeps that.
    int movieOff = offsetof(MagScene, m_s2d_man);
    int sceneOff = offsetof(MagSystem, m_scene);
    int actorOff = offsetof(GamMan, m_snd);
    int padOff = offsetof(MagSystem, m_pad_ref);
    switch(arg0->m_step) {
    case 100:
        if(func_001928B8((S2dMan *)((int)&D_006FBD80 + movieOff)) == 1) arg0->m_step = 101;
        break;
    case 101:
        if(((S2dMan *)((int)&D_006FBD80 + movieOff))->startMovie() >= 0) {
            arg0->m_cnt = 2;
            arg0->m_step = 102;
        }
        break;
    case 102:
        if(arg0->m_cnt-- <= 0) {
            func_00131184((MagScene *)((int)&D_006E9840 + sceneOff), 10, 7, 0);
            arg0->m_step = 103;
        }
        break;
    case 103: {
        int one = 1;
        BedPad **pad = (BedPad **)((char *)&D_006E9840 + padOff);
        if(!(~(*pad)->m_press & 8)) {
            func_001311BC((MagScene *)((int)&D_006E9840 + sceneOff), 0, 7, 0);
            arg0->m_step = 104;
        } else if(func_00181780(&D_007B40C0) == one) {
            arg0->m_step = 104;
        }
        break;
    }
    case 104: {
        GamSndMan *p = (GamSndMan *)&D_0079A0C0;
        arg0->m_savedVolL = p->m_masterLeft;
        arg0->m_savedVolR = p->m_masterRight;
        func_001E6734(p, 13, 0, 0, 20, -1);
        arg0->m_cnt = 0;
        arg0->m_step = 105;
        break;
    }
    case 105:
        if(arg0->m_cnt++ >= 31) {
            int *flags = &D_007B2060->m_flags;
            // __builtin_expect: the game branches with bltz here, not bltzl.
            if(__builtin_expect(*flags >= 0, 0)) func_00131184((MagScene *)((int)&D_006E9840 + sceneOff), 30, 7, 0);
            else *flags &= 0x7FFFFFFF;
            ((S2dMan *)((int)&D_006FBD80 + movieOff))->closeMovie();
            int rate = 2;
            MagSystem::m_v_rate = rate;
            arg0->m_step = 106;
            GamSndMan *actor = (GamSndMan *)((int)&D_007812C0 + actorOff);
            func_001E6734(actor, 13, arg0->m_savedVolL, arg0->m_savedVolR, 10, -1);
            func_001E6734(actor, 30, 1, 64, 0, -1);
        }
        break;
    case 106:
        return 1;
    default:
        return 1;
    }
    return 0;
}

extern "C" void func_001F47F0(TskSeqEvent *arg0, int arg1, int arg2, const TskSeqEvent::Params *params)
{
    *(void **)arg0 = (void *)&_vt$11TskSeqEvent;
    arg0->m_type = arg2;
    if (arg2 == 0) {
        arg0->m_frameCnt = 0;
        arg0->m_frameMax = params->m_frameMax;
        arg0->m_colScaleDist = params->m_colScaleDist;
        arg0->m_obj = D_007812C0.getACHRstat((unsigned int)arg1);
        if (!(arg0->m_colScaleDist <= 1.0f)) {
            *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE5E8;
            return;
        }
    }
    *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&D_002FE5E0;
}

void TskSeqEvent::term()
{
}

int TskSeqEvent::exec(int, int, void *)
{
    TskSeqEvent *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int func_001F4910()
{
    return 1;
}


extern "C" int func_001F4918(TskSeqEvent *arg0)
{
    int prev = arg0->m_frameCnt++;
    if (prev < arg0->m_frameMax) {
        if (func_001D046C(&D_007812C0, arg0->m_obj->getOID()) != 0) {
            float ratio = (float)arg0->m_frameCnt / (float)arg0->m_frameMax;
            arg0->m_unk4C = ratio;
            tagColParam::Quad col;
            col.m_type = 2;
            col.m_count = 4;
            col.m_size = arg0->m_colScaleDist * ratio;
            arg0->m_obj->setColPrmImdy(*(tagColParam *)&col);
            return 0;
        }
    }
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE5E0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMsgMan", D_002FE5E8);

typedef MsgWin MnuMsgWin;
extern "C" void func_0018330C(MnuMsgWin *);
extern "C" int func_001F4A24(TskMsgMan *arg0, const char *arg1, int arg2, GamMsgRect *arg3, int arg4, int arg5, int arg6)
{
    int temp_a1;
    MsgWin *cur;
    int temp_v0_2;
    register int var_s1 PS2_REG("$17");
    char *text;
    register MagScene *scene PS2_REG("$16");

    var_s1 = 1;
    cur = arg0->m_sub;
    *(void **)arg0 = (void *)&_vt$9TskMsgMan;
    do {
        func_0018330C((MnuMsgWin *)cur++);
        var_s1 -= 1;
    } while (var_s1 != -1);
    text = arg0->m_text;
    strcpy(arg0->m_text, "#C");
    strncpy(arg0->m_text + strlen(text), arg1, 0x200);
    arg0->m_rect = *arg3;
    arg0->m_msgPtr = text;
    scene = D_006E9840.getScene();
    arg0->m_mode = arg5;
    arg0->m_cnt = 0;
    temp_v0_2 = func_00134730(scene, arg3->m_h, arg3->m_unk10, arg3->m_unk18, -1);
    arg0->m_time = arg6;
    arg0->m_window_no = temp_v0_2;
    arg0->m_cnt = 0;
    arg3->m_w = 0x8001;
    D_006E9840.func_00118980(arg0->m_window_no, arg3->m_x, arg3->m_y, 0x8001, arg3->m_h, arg3->m_unk10);
    func_00134CD0(scene, arg0->m_window_no, 0, 0, arg3->m_h, arg3->m_unk10);
    temp_a1 = arg0->m_window_no;
    if (arg4 != 0) {
        func_00135494(scene, temp_a1, 1);
        func_00135418(scene, arg0->m_window_no, 0);
    } else {
        func_00135494(scene, temp_a1, 0);
        func_00135418(scene, arg0->m_window_no, 1);
    }
    func_00135594(D_006E9840.getScene(), arg0->m_window_no);
    func_0018741C(arg0->m_sub);
    func_001874F4(arg0->m_sub, arg0->m_window_no, arg0->m_msgPtr, arg3->m_unk14);
    scePrintf("TskMsgMan::TskMsgMan \n");
    scePrintf("m_window_no : %d %s \n", arg0->m_window_no, (int)arg0->m_msgPtr);
    return scePrintf("======= ======= ======= ======= ======= ======= ======= ======= ======= \n");
}

// Written out as a function: as a real destructor GCC 2.96 destroys m_sub
// itself, testing this + 0x224 against 0 in another order than the game.

extern "C" void dtor_9TskMsgMan(TskMsgMan *arg0, int arg1) asm("_$_9TskMsgMan");
extern "C" void dtor_9TskMsgMan(TskMsgMan *arg0, int arg1)
{
    MsgWin *end;
    MsgWin *begin;

    *(void **)arg0 = (void *)&_vt$9TskMsgMan;
    arg0->TskMsgMan::term();
    begin = arg0->m_sub;
    if (begin != 0) {
        end = begin + 2;
        while (begin != end) {
            end--;
            func_00183B24((MsgWin *)end, 2);
        }
    }
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

void TskMsgMan::term()
{
    TskMsgMan *arg0 = this;
    MagSystem *sys = &D_006E9840;

    func_00187464(arg0->m_sub);
    MagScene *scene = &sys->m_scene;
    func_001351B0(scene, (unsigned int)arg0->m_window_no, 1);
    func_00135594(scene, (unsigned int)arg0->m_window_no);
    func_001348B0(scene, (unsigned int)arg0->m_window_no);
    arg0->m_mode = 0;
}

void TskMsgMan::pause(bool arg1)
{
    TskMsgMan *arg0 = this;
    unsigned int no = (unsigned int)arg0->m_window_no;
    if (arg1 != 0) {
        pause_v2(no, &D_006E9840);
        return;
    }
    resume_v2(no, &D_006E9840);
}

static inline unsigned int padTrigU_04(int p) { return ((const BedPad *)p)->m_trigger; }
int TskMsgMan::exec(int, int, void *)
{
    TskMsgMan *arg0 = this;
    int var_s1 = 0;
    int off = offsetof(MagSystem, m_pad_ref);
    int *pad = (int *)((char *)&D_006E9840 + off);
    switch ((unsigned int)arg0->m_mode) {
    case 0:
        break;
    case 1:
    {
        int tmp = arg0->m_cnt;
        arg0->m_cnt = tmp + 1;
        var_s1 = arg0->m_time < tmp;
        break;
    }
    case 2:
        if (func_001875C0(arg0->m_sub, arg0->m_window_no) == 0) {
            var_s1 = (((padTrigU_04(*pad) >> 0xE) & 1) && (arg0->m_cnt >= 0xB));
        }
        arg0->m_cnt++;
        break;
    case 3:
        if (func_001875C0(arg0->m_sub, arg0->m_window_no) == 0) {
            var_s1 = ((arg0->m_cnt >= 0xB) && ((padTrigU_04(*pad) >> 0xE) & 1));
        }
        if (var_s1 == 0) {
            var_s1 = arg0->m_cnt > arg0->m_time;
        }
        arg0->m_cnt++;
        break;
    case 4:
        var_s1 = func_001875C0(arg0->m_sub, arg0->m_window_no) == 0;
        arg0->m_cnt++;
        break;
    }
    if (var_s1 != 0) {
        func_0018761C(arg0->m_sub, arg0->m_window_no);
        return 1;
    }
    func_001874AC(arg0->m_sub);
    return 0;
}

extern "C" void func_001F50B8(TskMsgMan *arg0, const char *arg1, int arg2, int arg3, int arg4)
{
    MsgWin *sub = arg0->m_sub;
    MagScene *scene;
    unsigned int no;

    strncpy(arg0->m_text, arg1, 0x200);
    arg0->m_msgPtr = arg1;
    arg0->m_unk208 = arg2;
    func_00187464(sub);
    scene = D_006E9840.getScene();
    func_001351B0(scene, (unsigned int)arg0->m_window_no, 1);
    func_00135594(scene, (unsigned int)arg0->m_window_no);
    func_001348B0(scene, (unsigned int)arg0->m_window_no);
    arg0->m_rect.m_w = 0x8001;
    no = func_00134730(scene, arg0->m_rect.m_h, arg0->m_rect.m_unk10, arg0->m_rect.m_unk18, -1);
    arg0->m_window_no = no;
    D_006E9840.func_00118980(no, arg0->m_rect.m_x, arg0->m_rect.m_y, arg0->m_rect.m_w, arg0->m_rect.m_h, arg0->m_rect.m_unk10);
    func_00134CD0(scene, (unsigned int)arg0->m_window_no, 0, 0, arg0->m_rect.m_h, arg0->m_rect.m_unk10);
    if (arg4 != 0) {
        func_00135494(scene, (unsigned int)arg0->m_window_no, 1);
        func_00135418(scene, (unsigned int)arg0->m_window_no, 0);
    } else {
        func_00135494(scene, (unsigned int)arg0->m_window_no, 0);
        func_00135418(scene, (unsigned int)arg0->m_window_no, 1);
    }
    func_00135594(D_006E9840.getScene(), (unsigned int)arg0->m_window_no);
    func_0018741C(sub);
    func_001874F4((MsgWin *)sub, 0, arg0->m_msgPtr, arg0->m_rect.m_unk14);
}

struct TskAttachCtor {
    void *vt;
    unsigned int m_oid;
    int m_chrID;
    const char *m_nodeName;
    int m_attachID;
    TskAttachCtor(unsigned int arg1, int *arg2, const char *arg3) asm("func_001F5244");
};

TskAttachCtor::TskAttachCtor(unsigned int arg1, int *arg2, const char *arg3)
    : m_oid(arg1)
{
    vt = (void *)&_vt$9TskAttach;
    m_chrID = func_001CBE38(&D_007812C0, arg1);
    m_nodeName = arg3;
    m_attachID = *arg2;
}

TskAttach::~TskAttach()
{
}

void TskAttach::term()
{
}

int TskAttach::exec(int, int, void *)
{
    TskAttach *arg0 = this;
    struct { char pad0[48]; int sp30; } stack;

    D_006E9840.getActorNodeMatrix(arg0->m_chrID, (tag_I3dMatrixF4x4_s *)&stack, arg0->m_nodeName);
    D_006E9840.m_scene.func_0013F980(2, arg0->m_attachID, 0, (float *)&stack.sp30, 0);
    return 0;
}

extern "C" int func_001F5350(unsigned int arg0, unsigned int arg1, float fparg0)
{
    UtlHitLine hit;
    TskVec4 pos1;
    TskVec4 pos0;
    TskVec4 rot0;

    func_001D05F4(&D_007812C0, arg1, (float *)&pos1);
    func_001D06B8(&D_007812C0, arg0, (float *)&rot0);
    func_001D05F4(&D_007812C0, arg0, (float *)&pos0);
    pos1.f[3] = func_001D4A3C(&D_007812C0, arg1, 0);
    pos0.f[3] = fparg0;
    hit.m_origin_pos = pos0.f;
    hit.m_dir = 0;
    hit.m_angle = fparg0;
    hit.m_target_pos = pos1.f;
    return func_0010456C((UtlHitLine *)&hit) != 0;
}

extern "C" int func_001F5410(unsigned int arg0, unsigned int arg1, int arg2, float fparg0)
{
    TskVec4 pos0;
    TskVec4 pos1;
    UtlHitLine hit;
    DogActor *actor = &D_006FE6A0[func_001CBE38(&D_007812C0, arg0)];

    int idx = actor->getNodeIndexByName((const char *)arg2);
    pos0.f[0] = pos0.f[1] = pos0.f[2] = 0.0f;
    pos0.f[3] = 1.0f;
    actor->vfunc18(*(DogVector *)&pos0, idx);
    func_001D05F4(&D_007812C0, arg1, (float *)&pos1);
    pos1.f[3] = 50.0f;
    pos0.f[3] = fparg0;
    hit.m_origin_pos = pos0.f;
    hit.m_dir = 0;
    hit.m_angle = 0.0f;
    hit.m_target_pos = pos1.f;
    hit.m_scale = 0.0f;
    return func_0010456C((UtlHitLine *)&hit) != 0;
}

extern "C" int func_001F5558(unsigned int arg0, float *arg1, const char *arg2)
{
    DogActor *actor = (DogActor *)func_001CBDB8(&D_007812C0, arg0);
    if (actor == 0) {
        return 0;
    }
    if (D_007812C0.m_sysFlg2 & 0x3000) {
        return 0;
    }
    int idx = actor->getNodeIndexByName(arg2);
    if (idx < 0) {
        return 0;
    }
    float vec[4];
    vec[0] = vec[1] = vec[2] = 0.0f;
    vec[3] = 1.0f;
    actor->vfunc18(*(DogVector *)vec, idx);
    arg1[0] = vec[0];
    arg1[1] = vec[1];
    arg1[2] = vec[2];
    arg1[3] = vec[3];
    return 1;
}

extern "C" int func_001F5680(int arg0, unsigned int arg1) {
    ACHRstat *obj = D_007812C0.getACHRstat(arg0);
    int id = obj->m_chrID;
    int node = -1;
    switch (arg1) {
    case 0:
        if (!obj->hasDamageFlag(1)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 Neck");
        obj->m_damageFlg[0] &= ~1;
        break;
    case 1:
        if (!obj->hasDamageFlag(2)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 R UpperArm");
        obj->m_damageFlg[0] &= ~2;
        break;
    case 2:
        if (!obj->hasDamageFlag(4)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 L UpperArm");
        obj->m_damageFlg[0] &= ~4;
        break;
    case 3:
        if (!obj->hasDamageFlag(8)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 R Thigh");
        obj->m_damageFlg[0] &= ~8;
        break;
    case 4:
        if (!obj->hasDamageFlag(16)) return 0;
        node = D_006FBD80.getActor(id)->getNodeIndexByName("Bip01 L Thigh");
        obj->m_damageFlg[0] &= ~16;
        break;
    }
    D_006FBD80.getActor(id)->func_0010EBA0(node, 1.0f);
    return 1;
}
