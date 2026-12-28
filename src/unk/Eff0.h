// unk/Eff0.h: shared base class Eff0 (size 0x24, vtable at +0x20) and common
// effect vector/matrix/render-param types for the 42 Eff* subclasses.
//
// Evidence:
// - Vtable _vt$4Eff0 (0x002E3250, 12 slots at +0x20): dtor, init (vfunc_02),
//   term (vfunc_03), exec (vfunc_04), liveExec (vfunc_05, pure), render,
//   renderPreMain, renderMain (pure), createPacketEntry, setVisible (vfunc_10),
//   liveActivateExec, updateZDepth.
// - Layout recovered from unk/Eff0.cpp (__4Eff0 = the ctor, _$_4Eff0,
//   vfunc_02..10, render, renderPreMain, createPacketEntry), unk/EffLight2.h, and layouts.py.
// - Kept without C++ virtuals here so subclasses can inherit Eff0 safely while
//   their vtables live in asm/data/vtbl/.
#ifndef UNK_EFF0_H
#define UNK_EFF0_H

struct tag_I3dRenderStage_s;
typedef struct tag_I3dRenderStage_s I3dRenderStage;

class MagScene;
// The scene effects run in: EffMan sets it when it starts (and clears it
// when it stops); effects read the camera, lights and EffMan through it.
extern MagScene *g_effScene;

struct EffVec2 {
    float x, y;
};

struct EffVec3 {
    float x, y, z;
};

struct EffVec4 {
    float x, y, z, w;
};

struct EffGenericI3rRoot {
    char m_idString[8];                 // +0x00
    unsigned int m_version;             // +0x08
    int m_unk0C;                        // +0x0C
    unsigned char m_itemData[1];        // +0x10
};

struct EffVec4A8 {
    float x, y, z, w;
} __attribute__((aligned(8)));
// The same four floats without the 8-byte alignment (copied word by word).
static inline EffVec4 &asVec4(EffVec4A8 &v) { return *(EffVec4 *)&v; }
extern const EffVec4A8 g_breathTexUv;
extern const EffVec4A8 g_breathBaseScale;

struct EffMat4 {
    float m[4][4];
} __attribute__((aligned(8)));

struct EffRenderParam {
    I3dRenderStage *m_mainStage;            // +0x00
    I3dRenderStage *m_lightStage;            // +0x04
    I3dRenderStage *m_curStage;            // +0x08 the stage the effect renders into
};

struct Eff0Arg {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_delay;                        // +0x08
    void *m_parent;                     // +0x0C
};

struct Eff0 {
#ifndef TARGET_PS2
    void *m_vtbl;                       // where a PC compiler reads it
#endif
    unsigned short m_flags;             // PS2: +0x00
    unsigned short m_pad02;             // PS2: +0x02
    int m_timer;                        // PS2: +0x04
    int m_step;                        // PS2: +0x08
    int m_nextStep;                        // PS2: +0x0C
    float m_zDepth;                     // PS2: +0x10
    void *m_parent;                     // PS2: +0x14
    int m_kind;                         // PS2: +0x18
    int m_delay;                        // PS2: +0x1C
#ifdef TARGET_PS2
    void *m_vtbl;                       // +0x20
#endif
    ~Eff0();                            // _$_4Eff0 (unk/Eff0.cpp)
}; // size 0x24

struct I3dRenderNode;
struct Eff0Arg;
// Eff0 as seen by a virtual call. Eff0 keeps its vptr as the plain field
// m_vtbl (see above), so callers cast an effect to this class to call
// through _vt$4Eff0's slots (named in this file's header comment).
struct Eff0VCall {
    unsigned short m_flags;             // +0x00
    unsigned short m_pad02;             // +0x02
    int m_timer;                        // +0x04
    int m_step;                        // +0x08
    int m_nextStep;                        // +0x0C
    float m_zDepth;                     // +0x10
    void *m_parent;                     // +0x14
    int m_kind;                         // +0x18
    int m_delay;                        // +0x1C
                                        // +0x20: vptr
#ifdef TARGET_PC
    virtual int destroyBase();          // the PC's complete destructor
#endif
    virtual int destroy(int theFlags);  // +0x08: the destructor
    virtual int init(Eff0Arg *theArg);  // +0x10
    virtual void term();                // +0x18
    virtual int exec();                 // +0x20
    virtual int liveExec();             // +0x28
    virtual void render(EffRenderParam *theParam);         // +0x30
    virtual void renderPreMain(EffRenderParam *theParam);  // +0x38
    virtual unsigned long long *renderMain(EffRenderParam *theParam, I3dRenderNode *theNode,
                                           unsigned long long *thePacket); // +0x40
    virtual I3dRenderNode *createPacketEntry(I3dRenderStage *theStage); // +0x48
    virtual void setVisible(int theOn); // +0x50
    virtual void liveActivateExec();    // +0x58
    virtual void updateZDepth();        // +0x60
};

class DogEntityEx;
// Helpers every effect calls (defined in unk/Eff0.cpp and
// unk/EffBreath2Prim.cpp).
extern "C" {
void __4Eff0(Eff0 *self);                                // Eff0's constructor
int init__4Eff0P7Eff0Arg(Eff0 *self, Eff0Arg *theArg);    // Eff0::init
void render__4Eff0PQ24Eff011RENDERPARAM(Eff0 *self, EffRenderParam *theParam);   // Eff0::render
void effApplyFog(EffVec3 *theColor, float theDepth);      // the scene's fog applied to theColor at theDepth
void effMatRotateZ(float (*theMat)[4], float theRot);       // theMat rotated around Z
float effGetCameraDepth(DogEntityEx *theCamera, const void *thePos);   // depth of thePos along theCamera's view
void effMoveToward(float *theOut, const float *theFrom, const float *theTo, float theDist);  // theFrom moved theDist towards theTo
short *effMakeNodeTable(void *theRoot, void *theMotion);
void *effFindMaterial(void *theList, const char *theName, int *theIndex);  // first material whose name contains theName
}

struct EffBloodSpray1Particle {
    EffVec3 m_pos;                      // +0x00
    float m_posW;                      // +0x0C
    EffVec3 m_vel;                      // +0x10
    float m_velW;                      // +0x1C
    short m_alpha;                      // +0x20
    short m_fade;                       // +0x22
    unsigned short m_fadeAcc;           // +0x24
    unsigned short m_pad26;             // +0x26
    float m_speed;                      // +0x28
    float m_grav;                       // +0x2C
    float m_rot;                        // +0x30
    float m_drot;                       // +0x34
    unsigned char m_pad38[0x08];        // +0x38
}; // size 0x40

struct EffBloodSpray1 : public Eff0 {
    EffBloodSpray1();
    int m_timer24;                      // +0x24
    unsigned char m_pad28[0x08];        // +0x28
    EffVec3 m_origin;                   // +0x30
    unsigned char m_pad3C[0x04];        // +0x3C
    EffBloodSpray1Particle m_particles[9]; // +0x40
} __attribute__((aligned(16))); // size 0x280

struct EffBloodSpray2Particle {
    EffVec3 m_pos;                      // +0x00
    float m_posW;                      // +0x0C
    EffVec3 m_vel;                      // +0x10
    float m_velW;                      // +0x1C
    float m_speed;                      // +0x20
    float m_grav;                       // +0x24
    float m_rot;                        // +0x28
    float m_drot;                       // +0x2C
    unsigned short m_texHalf;             // +0x30
    short m_age;                        // +0x32
    short m_alpha;                      // +0x34
    short m_fade;                       // +0x36
    unsigned short m_fadeAcc;           // +0x38
    unsigned char m_pad3A[0x16];        // +0x3A
}; // size 0x50

struct EffBloodSpray2 : public Eff0 {
    unsigned int m_frame;               // +0x24
    unsigned int m_duration;               // +0x28
    int m_emitCount;                        // +0x2C
    float *m_pos;                       // +0x30: EffBloodSpray2Arg::m_pos
    float *m_dir;                       // +0x34: EffBloodSpray2Arg::m_dir
    float m_scale;                      // +0x38
    unsigned char m_pad3C[0x04];        // +0x3C
    EffBloodSpray2Particle m_particles[17]; // +0x40
} __attribute__((aligned(16))); // size 0x590

struct EffBloodSpray2Arg : public Eff0Arg {
    float *m_pos;                       // +0x10: where the spray starts
    float *m_dir;                       // +0x14: its direction
    float m_scale;                      // +0x18
    unsigned int m_duration;               // +0x1C
};

struct EffBloodStay1Arg : public Eff0Arg {
    EffVec3 m_origin;                   // +0x10
    EffVec3 m_normal;                   // +0x1C
    float m_radius;                     // +0x28
    int m_holdFrames;                        // +0x2C
};

struct EffBloodStay1 : public Eff0 {
    struct {
        float m_pos[2];                 // +0x00
        float m_rot;                    // +0x08
        float m_pad;                    // +0x0C
    } m_points[4];                      // +0x24
    int m_count;                        // +0x64
    unsigned char m_pad68[0x08];        // +0x68
    float m_matrix[3][4];               // +0x70
    EffVec4 m_origin;                   // +0xA0
    float m_radius;                     // +0xB0
    int m_age;                          // +0xB4
    float m_alpha;                      // +0xB8
    int m_holdFrames;                        // +0xBC
} __attribute__((aligned(16))); // size 0xC0

struct EffBloodStay3PrimArg : public Eff0Arg {
    int m_texIdx;                        // +0x10
    int m_mirror;                        // +0x14
    const EffVec3 *m_pos;               // +0x18
    float m_rot;                      // +0x1C
    float m_alpha;                      // +0x20
};

struct EffBloodStay3Prim : public Eff0 {
    int m_texIdx;                        // +0x24
    int m_mirror;                        // +0x28
    unsigned char m_pad2C[4];          // +0x2C
    EffVec4 m_pos;                      // +0x30
    float m_rot;                      // +0x40
    float m_alpha;                      // +0x44
    int m_age;                          // +0x48
} __attribute__((aligned(16))); // size 0x50

struct EffResource {
    unsigned char m_pad00[0x2C];        // +0x00
    int m_refCount;                     // +0x2C
    int m_packetWords[8];               // +0x30
    int m_binCount;                        // +0x50
    int m_modelCount;                        // +0x54
    int m_texCount;                        // +0x58
};

struct EffBloodStay3 : public Eff0 {
    int m_spots[2];                     // +0x24
    ~EffBloodStay3();
};

struct EffStay2Pair {
    EffVec4 a;
    EffVec4 b;
};

struct EffBloodStay2Arg : public Eff0Arg {
    float *m_10;                        // +0x10
    const float *m_14;                  // +0x14: the direction it falls in
    float m_18;                         // +0x18
    float m_1C;                         // +0x1C
};

struct EffBloodStay2 : public Eff0 {
    unsigned char m_pad24[0x0C];        // +0x24
    EffStay2Pair m_30[32];              // +0x30
    float m_430[32];                    // +0x430
    float *m_4B0;                       // +0x4B0
    const float *m_4B4;                 // +0x4B4
    float m_4B8;                        // +0x4B8
    float m_4BC;                        // +0x4BC
    float m_4C0;                        // +0x4C0
    float m_4C4;                        // +0x4C4
    int m_4C8;                          // +0x4C8
    int m_4CC;                          // +0x4CC
    float m_4D0[4];                     // +0x4D0
    float m_4E0[4];                     // +0x4E0
} __attribute__((aligned(16))); // size 0x4F0

struct EffBreath1Point {
    EffVec4 m_pos;                    // +0x00
    EffVec4 m_delta;                    // +0x10
}; // size 0x20

struct EffBreath1 : public Eff0 {
    EffVec3 m_boxMin;                    // +0x24
    EffVec3 m_boxMax;                    // +0x30
    float m_scale;                      // +0x3C
    EffVec4A8 m_color;                  // +0x40
    void *m_model;                      // +0x50
    int m_node;                         // +0x54
    unsigned char m_pad58[0x08];        // +0x58
    float m_mouthOfsX;                      // +0x60
    float m_mouthOfsY;                      // +0x64
    float m_mouthOfsZ;                      // +0x68
    float m_mouthOfsW;                      // +0x6C
    int m_cycleTick;                        // +0x70
    unsigned char m_pad74[0x0C];        // +0x74
    EffBreath1Point m_points[8];        // +0x80
    int m_headIdx;                       // +0x180
    float m_alpha;                     // +0x184
    float m_dAlpha;                     // +0x188
    float m_puffSize;                     // +0x18C
    float m_puffGrow;                     // +0x190
} __attribute__((aligned(16))); // size 0x1A0

struct EffBreath1Arg : public Eff0Arg {
    EffVec3 m_boxMin;                    // +0x10
    EffVec3 m_boxMax;                    // +0x1C
    float m_scale;                      // +0x28
    EffVec4 m_color;                    // +0x2C
    void *m_model;                      // +0x3C
};

struct EffBreath1SpaceArg : public Eff0Arg {
    float m_p0[3];                      // +0x10
    float m_p1[3];                      // +0x1C
    float m_scale;                      // +0x28
    EffVec4 m_color;                    // +0x2C
};

struct EffBreath1Space : public Eff0 {
    float m_min[3];                     // +0x24
    float m_max[3];                     // +0x30
    float m_scale;                      // +0x3C
    EffVec4 m_color;                    // +0x40
    int m_breathIds[0x80];                  // +0x50
    int m_scanBatch;                       // +0x250
};

typedef char Eff0_size_check[sizeof(Eff0) == 0x24 ? 1 : -1];

// A 4x4 matrix whose z row is *theDir and whose x and y rows are built
// from it by cross products (unk/EffBreath2Prim.cpp); w is (0, 0, 0, 1).
struct Mat4_fda0;
extern "C" void effMatFromDir(Mat4_fda0 *theOut, const EffVec4A8 *theDir);

#endif
