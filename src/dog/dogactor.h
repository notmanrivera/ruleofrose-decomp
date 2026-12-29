// dog/dogactor.h: DogActor, an animated i3d model (the characters, the
// dog...): its motions and blending, and its node matrices.
//
// DogActor, the inline methods' names and the fields named in assert
// strings are original; the rest is ours. The inline methods that assert
// must stay on their lines (233-383): the blank lines keep them there.
#ifndef DOG_DOGACTOR_H
#define DOG_DOGACTOR_H

#include "ror.h"
#include "dog/dogmodel.h"
#include "dog/dogmotionblend.h"
#include "mw/i3d.h"

// The longest motion command list, and the most motion packs (assert
// strings).
#define DOG_MAX_MOTION_CMD 8
#define DOG_MAX_PACK_MOTION (4)

// DogActor::m_flag_motion_data: how the motions were loaded (EACH is
// original, from an assert string).
enum {
    FLAG_MOTION_PACK = 0,   // from packs (m_pack_motion)
    FLAG_MOTION_EACH = 1    // one allocation per motion
};

class DogActor : public DogModel {
public:
    int m_id;                       // +0x1A0
    void *m_pack_top;                 // +0x1A4
    int m_flag_motion_data;         // +0x1A8: FLAG_MOTION_*, -1 = none
    void *m_pack_motion[DOG_MAX_PACK_MOTION]; // +0x1AC: the motion packs
    int m_unk1BC;                   // +0x1BC
    int m_max_motion;               // +0x1C0
    DogMotionData *m_motion_data;   // +0x1C4
    int m_node_num;                   // +0x1C8: nodes of the main motion
    I3mPosture *m_posture;          // +0x1CC
    I3mPosture *m_posture_old;           // +0x1D0: m_posture + nodes
    short *m_assign_tbl;            // +0x1D4: model node of each motion node
    int m_interpolation;            // +0x1D8
    float m_motion_speed0;          // +0x1DC: setMotionSpeed0 (< 0: from the end)
    float m_motion_time0;           // +0x1E0: setMotionTime0
    DogMotionBlend m_motion_now;    // +0x1E4
    DogMotionBlend m_motion_old;    // +0x2C4
    unsigned char m_unk3A4[0xC];    // +0x3A4
    DogVector m_aux_pos;             // +0x3B0
    DogVector m_base_rot;           // +0x3C0
    float m_rot_y_aar;              // +0x3D0
    int m_control_node;             // +0x3D4
    int m_control_node_flg;         // +0x3D8
    unsigned char m_unk3DC[0x4];    // +0x3DC
    DogVector m_control_rot;             // +0x3E0
    int m_motion_flag[2];           // +0x3F0
    int m_scale_node_no[5];         // +0x3F8: nodes scaled by m_scale_node_val (-1: free)
    float m_scale_node_val[5];      // +0x40C
    float m_trans_ofs_y_save;       // +0x420
    float m_rot_ofs_y;              // +0x424
    int m_motion_loop_trig;         // +0x428
    int m_motion_cmd[DOG_MAX_MOTION_CMD]; // +0x42C: motion commands
    int m_motion_cmd_idx;           // +0x44C: next command
    int m_cmd_wait;                   // +0x450
    int m_unk454;                   // +0x454
    float m_unk458;                 // +0x458
    int m_poseInterval;             // +0x45C
    int m_poseCount;                // +0x460
    unsigned char m_unk464[0xC];    // +0x464
    float m_eye_rect[4];              // +0x470: eye texture rectangle
    int m_eye_tex;                   // +0x480: eye texture
    void *m_eye_mat;                 // +0x484: eye material
    int m_eye_state;                   // +0x488: eye flags
    int m_eye_frame;                   // +0x48C: eye frame
    int m_blink_timer;                   // +0x490
    int m_blink_wait;                   // +0x494
    unsigned char m_unk498[0x8];    // +0x498
    float m_attn_add[4];              // +0x4A0: (0, 0, 0, 0) after init
    float m_attn_mul[4];              // +0x4B0: (1, 1, 1, 1) after init
    float m_unk4C0;                 // +0x4C0
    unsigned char m_unk4C4;         // +0x4C4
    unsigned char m_unk4C5;         // +0x4C5
    unsigned char m_unk4C6[0xA];    // +0x4C6

    DogActor();
    int getMode() const { return m_submode.m_mode; }
    int getMotionNo() const { return m_motion_now.getMainMotionNo(); }
    void saveTransOfsY() { m_trans_ofs_y_save = m_offsetPos.m_y; }
    void ready() { getSubMode()->m_step = -1; getSubMode()->m_mode = 0; }
    void clearRotYAAR() { m_rot_y_aar = 0.0f; }
    DogActor(int theN);
    virtual ~DogActor();
    virtual void vfunc12(void *theRenderStage, void *a, void *b);
    virtual int vfunc14(void *theTex, BedPfh *thePfh, int theA, int theB);
    virtual int vfunc15(void *theData, void *theA, void *theB);
    virtual void vfunc17(float (*theOut)[4], int theNode);
    virtual void vfunc18(DogVector &theOut, int theNode);
    virtual void vfunc19(void *theRenderStage, int theUseMatrix, DogEntity *theParent);
    virtual void vfunc20(void *theRenderStage);
    virtual int vfunc21(DogActor *theSrc);
    void init();
    void allocMotion(int theN);
    void release(int theAll);
    void nextStep();
    int allocPosture(int theNo);
    void freePosture();
    void allocLastMotion();
    int getTagNumFrame(const DogMotionTag *theTag);
    int getTagType(const DogMotionTag *theTag);
    int getTagSize(const DogMotionTag *theTag);
    void getTagVector(const DogMotionTag *theTag, float *theOut, int theFrame);
    float getTagFloat(const DogMotionTag *theTag, int theFrame);
    int getAuxAt(DogVector &theResult, float theTime);
    void getAuxLast(DogVector &theResult);
    int getAuxMove(float theFrom, float theTo, DogVector &theResult, float *theTurn, DogVector *theAbs);
    int getAuxLength(float *theLast);
    void freeMotionTable();
    void unloadMotions(int theId);
    void unloadLastMotions();
    void freeAll(int theAll);
    void releaseOriginal(int theAll);
    void moveBy(const DogVector &theMove, float theRot, float theAar);
    void moveByAndTurn(const DogVector &theMove, float theRot, float theAar);
    void moveToAndTurn(const DogVector &thePos, float theRot, float theAar);
    void getMotionPosRot(DogVector &thePos, DogVector &theRot);
    void getMotionRot(DogVector &theRot);
    float getAuxTurnNow();
    float getCurRotY();
    int isMotionRunning();
    void func_0010A840();
    int getMotionNoByID(int theId);
    int getMotionNoByName(const char *theName);
    int getMotionIDByName(const char *theName);
    int getMotionNoByFullName(const char *theName);
    int getMotionIDByFullName(const char *theName);
    void setMotionCmd(const int *theCmd, int theLength);
    void bakeMotionOffset();
    void setLinkFrames(int theN, int theFrame);
    void rewindMotion(int theID);
    void startMotionMode();
    void changeMainMotion(int theN, int theUnused);
    int playMotion(int theID, int theFlag, float theSpeed, int theLoop, int theInterp);
    int changeMotion(int theNo, int theFlag, float theSpeed, int theNext, int theInterp);
    int playSubMotionByID(int theSub, int theID, const char **theNodes);
    int playSubMotionByName(int theSub, const char *theName, const char **theNodes);
    void setSubMotionRatio(int n, float theRatio);
    void setSubMotionStop(int theS, float theR);
    void setSubMotionBlend(int theS, float theR, int theTime);
    float getSubMotionRatio(int n);
    int getMotionEvents(int theID, float theFrom, float theTo);
    int getMotionEventsNow();
    int stepMotionLoop(float theUnused);
    int stepMotionOnce(float theUnused);
    void setBaseRotY(float theRot);
    void startMotion(int theN);
    void saveAuxTurn();
    void addBaseRotY(float theRot);
    int getBlendOffset(float *theY, float *theRot);
    int setControlNode(const char *theName);
    DogVector *getControlRot();
    void setControlRot(const DogVector &theV);
    void saveBlendPosture();
    void setNodeScale(int theNode, float theScale);
    void checkNoNodeScale();
    void saveBlendMotion();
    void resetForMap();
    int isModelName(const char *theName);
    void initEyes();
    void stepBlink();
    void setEyeFrame(int theFrame);
    void startBlink();
    void blinkOnce();
    void stopBlink();
    void holdEyesClosed();
    void saveBlendOffset();
    float getMotionLength(int theID);
    int playCmdMotion(int theID, int theFlag);
    void updateMotion();
    int initPackage(BedPfh *thePfh, void *theTex, int theMode, int theFlag);
    int attachMotionPack(BedPfh *thePfh, int theIndex);
    int loadMotionPack(const char *theFileName, int theIndex, int theLevel);
    float getMotionTime();
    float getMotionTimeRatio();
    float getMotionFrame();
    float getMotionFrame120();
    const char *getMotionName(int theID);
    float getMotionFrameSpeed();
    int getBlendStep();
    float getBlendRatio();
    float getNodeBlendRatio(int theNode);
    int blendPosture(int theFlag) ASM_NOTHROW;
    int isBlending();
    void setInterpolation(int theFrame);
    int makeAssignTable(int theNo);
    void clearNodeScale();








































    void setMotionSpeedSub(int n, float s) { ASSERT(n>=0 && n<=4); m_motion_now.m_sub[n].m_speed = s; }
    float getMotionSpeedSub(int n) const { ASSERT(n>=0 && n<=4); return m_motion_now.m_sub[n].m_speed; }






















    int getMotionNoSub(int n) { ASSERT(n>=0 && n<=4); return m_motion_now.m_sub[n].m_no; }
































































    virtual float (*getNodeMatrixPtr(int n))[4][4] { ASSERT(m_mat_model); return &m_mat_model[n]; }



















    void *GetI3mRootPtr(int n) { ASSERT(n>=0); ASSERT(m_motion_data); ASSERT(m_motion_data[n].m_i3m_root); return m_motion_data[n].m_i3m_root; }


    DogMotionTag *getMotionAuxData(int n) const { if (n < 0) return 0; ASSERT(n>=0); ASSERT(m_motion_data); return m_motion_data[n].m_aux_data; }
    DogMotionEvents *getMotionTagData(int n) const { if (n < 0) return 0; ASSERT(n>=0); ASSERT(m_motion_data); return m_motion_data[n].m_tag_data; }













    float getMaxTime0(int no) const { ASSERT(no>=0 && no < m_max_motion); ASSERT(m_motion_data[no].m_i3m_root); return i3mRootGetMotionFrameCount(m_motion_data[no].m_i3m_root); }







    int unpack(int n) { ASSERT(n>=0 & n<m_max_motion); ASSERT(m_motion_data); ASSERT(m_motion_data[n].m_i3m_root); return i3mRootUnpackMotion(m_motion_data[n].m_i3m_root); }
    int get_nNode(int n) { ASSERT(n>=0 & n<m_max_motion); ASSERT(m_motion_data); ASSERT(m_motion_data[n].m_i3m_root); return i3mRootGetMotionNodeCount(m_motion_data[n].m_i3m_root); }
    const char *getNodeName(int n, int i) { ASSERT(n>=0 & n<m_max_motion); ASSERT(m_motion_data); ASSERT(m_motion_data[n].m_i3m_root); ASSERT(0<=i); return i3mRootGetMotionNodeName(m_motion_data[n].m_i3m_root, i); }

    int i3mGetNodeIndexByName(int n, const char *p) { ASSERT(n>=0 & n<m_max_motion); ASSERT(m_motion_data); ASSERT(m_motion_data[n].m_i3m_root); ASSERT(p); return i3mRootFindMotionNodeByName(m_motion_data[n].m_i3m_root, p); }

    void getMotion(int n, I3mPosture *p, float t, I3M_INTER i) { ASSERT(n>=0 & n<m_max_motion); ASSERT(m_motion_data); ASSERT(m_motion_data[n].m_i3m_root); ASSERT(p); ASSERT(t>=0); i3mRootSamplePosture(m_motion_data[n].m_i3m_root, p, i, t); }

    void getBlendMotion(int m1, I3mPosture *p, float t1, int m2, float t2, float r, I3M_INTER i) {
        ASSERT(m_motion_data);
        ASSERT(m_motion_data[m1].m_i3m_root);
        ASSERT(m_motion_data[m2].m_i3m_root);
        ASSERT(p);
        ASSERT(t1>=0.0f);
        ASSERT(t2>=0.0f);
        ASSERT(r >= 0.0f && r <= 1.0f);
        i3dBlendPostures(m_motion_data[m1].m_i3m_root, p, m_motion_data[m2].m_i3m_root, i, t1, t2, r);
    }
};
STATIC_ASSERT(sizeof(DogActor) == 0x4D0, DogActor_size);

// Matching aid: call DogActor::getNodeBlendRatio with this in $a0 and the node
// index in $a1, letting the loop schedule the argument setup like the game.
extern "C" float getNodeBlendRatio_onearg(DogActor *) asm("getNodeBlendRatio__8DogActori");

#endif
