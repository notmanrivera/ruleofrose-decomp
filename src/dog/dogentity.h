// dog/dogentity.h (a guess, from dog/dogentity.cpp): DogEntity and
// DogEntityEx, the bases of every dog/ object. The class names, the virtual
// methods and their order come from the vtables (_vt$9DogEntity,
// _vt$11DogEntityEx) and the linkonce copies of the inline methods; fields
// are ours unless an assert names them.
#ifndef DOG_DOGENTITY_H
#define DOG_DOGENTITY_H

#include "ror.h"

// DOG_PI is original (assert strings); DOG_PI2 is ours.
#define DOG_PI 3.141593f
#define DOG_PI2 6.283186f

// Brings theAngle into [-DOG_PI, DOG_PI) (once).
static inline void angleNormalize(float &theAngle)
{
    if (theAngle < -DOG_PI) {
        theAngle += DOG_PI2;
    } else if (theAngle >= DOG_PI) {
        theAngle -= DOG_PI2;
    }
}

// A 4-float vector. m_x..m_w are original (assert strings); the class name
// is ours.
class DogVector {
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;

    DogVector()
    {
        m_x = m_y = m_z = 0.0f;
        m_w = 1.0f;
    }
    // (0, 0, 0, 1), like the constructor. The name is ours.
    void clear()
    {
        m_x = m_y = m_z = 0.0f;
        m_w = 1.0f;
    }
    void set(float x, float y, float z, float w)
    {
        m_z = z;
        m_y = y;
        m_x = x;
        m_w = w;
    }
    // MagSystem builds them from float arrays.
    DogVector(float x, float y, float z, float w)
    {
        m_x = x;
        m_y = y;
        m_z = z;
        m_w = w;
    }
    DogVector(const float *p)
    {
        m_x = p[0];
        m_y = p[1];
        m_z = p[2];
        m_w = p[3];
    }
    // A point (MagSystem::setActorRot).
    void set(float x, float y, float z)
    {
        m_x = x;
        m_y = y;
        m_z = z;
        m_w = 1.0f;
    }
    // From 4 floats (MagSystem::setActorRot).
    void set(const float *p)
    {
        m_x = p[0];
        m_y = p[1];
        m_z = p[2];
        m_w = p[3];
    }
#ifdef TARGET_PS2
    // One lq/sq pair.
    DogVector(const DogVector &theV)
    {
        *(u_long128 *)this = *(const u_long128 *)&theV;
    }
    DogVector &operator=(const DogVector &theV)
    {
        *(u_long128 *)this = *(const u_long128 *)&theV;
        return *this;
    }
#else
    // Member by member: on a PC a DogEntityVec is only 4-aligned, and a
    // 16-byte copy through u_long128 may assume 16 (movaps).
    DogVector(const DogVector &theV)
    {
        m_x = theV.m_x;
        m_y = theV.m_y;
        m_z = theV.m_z;
        m_w = theV.m_w;
    }
    DogVector &operator=(const DogVector &theV)
    {
        m_x = theV.m_x;
        m_y = theV.m_y;
        m_z = theV.m_z;
        m_w = theV.m_w;
        return *this;
    }
#endif
} __attribute__((aligned(16)));

// The type of DogEntity's vectors. On a PC DogEntity's vptr comes first
// (target.h), so its members are 4 bytes further than on the PS2; a 16-aligned
// DogVector would be 16 further (0x50, not 0x44) and move every member of every
// dog/ class. So on a PC they are DogVectors aligned to 4, and on the PS2
// (a macro, so ee-gcc reads the same tokens) plain DogVectors.
#ifdef TARGET_PS2
#define DogEntityVec DogVector
#else
typedef DogVector DogEntityVec __attribute__((aligned(4)));
#endif

// The 16-byte state of DogModel and DogCamera (getSubMode; BedSubMode
// stacks them).
union DogSubMode {
    DogSubMode()
    {
#ifdef TARGET_PS2
        m_all = 0;
#else
        m_mode = m_step = m_unk08 = m_unk0C = 0;
#endif
    }
    u_long128 m_all;
    struct {
        int m_mode;
        int m_step;
        int m_unk08;
        int m_unk0C;
    };
};

class DogEntity {
public:
    float m_mat[4][4];          // +0x00: the matrix (transform)
    DogEntityVec m_pos;         // +0x40: position
    DogEntityVec m_rot;         // +0x50: rotation around X, Y, Z (radians)
    DogEntityVec m_scale;       // +0x60: scale, (1, 1, 1, 1) after reset
    DogEntityVec m_offsetPos;   // +0x70: added to the position
    DogEntityVec m_rot_offset;  // +0x80: added to the rotation
    int m_dirty;                // +0x90: the matrix is out of date
                                // +0x94: vtable (PS2; +0x00 on a PC)
    ROR_PC_TAIL(m_pcTail, 8)    // PC: DogEntityEx::m_local at +0xA0 (target.h)

    DogEntity() { init(); }
    void init()
    {
        m_rot = m_pos = m_offsetPos = m_rot_offset;
        m_scale.set(1.0f, 1.0f, 1.0f, 1.0f);
        m_dirty = 1;
    }
    virtual void reset()
    {
        m_rot_offset.clear();
        init();
    }
    void setRotOffset(float x, float y, float z)
    {
        m_rot_offset.set(x, y, z, 1.0f);
        m_dirty = 1;
    }
    // Turns by theRot around Y, keeping the angle in [-DOG_PI, DOG_PI).
    void addRotY(float theRot)
    {
        m_rot.m_y += theRot;
        if (m_rot.m_y < -DOG_PI) {
            m_rot.m_y += DOG_PI2;
        } else if (m_rot.m_y >= DOG_PI) {
            m_rot.m_y -= DOG_PI2;
        }
        m_dirty = 1;
    }
    void setRot(float x, float y, float z);
    void setPos(const float *p)
    {
        m_pos.m_x = p[0];
        m_pos.m_y = p[1];
        m_pos.m_z = p[2];
        m_dirty = 1;
    }
    void setRot(const float *p)
    {
        m_rot.m_x = p[0];
        m_rot.m_y = p[1];
        m_rot.m_z = p[2];
        normalizeRot();
        m_dirty = 1;
    }
    void setRotOffsetY(float theRot);
    int makeMatrix(float (*theMat)[4]);
    void normalizeRot();
    DogVector *getAxisZ(DogVector *theOut);
    DogVector *getAxisX(DogVector *theOut);
    DogVector *getAxisY(DogVector *theOut);
    void lookAt(const DogVector &thePos, int theMode);
    void getPos(DogVector *theOut);
    void getDirRot(DogVector *theRot);
    virtual void transform() { makeMatrix(m_mat); }
    virtual ~DogEntity() {}
} __attribute__((aligned(16)));  // 16 on the PS2 from its DogVectors; on a PC too
STATIC_ASSERT(sizeof(DogEntity) == 0xA0, DogEntity_size);

class DogEntityEx : public DogEntity {
public:
    float m_local[4][4];            // +0xA0: the matrix in m_parent's space
    DogEntityEx *m_parent;          // +0xE0
    unsigned char m_unkE4[0xC];     // +0xE4

    DogEntityEx() { m_parent = 0; }
    virtual void reset();
    virtual void transform();
    virtual ~DogEntityEx() {}
    virtual DogEntityEx *getParent() { return m_parent; }
    void setParent(DogEntityEx *theParent);
};
STATIC_ASSERT(sizeof(DogEntityEx) == 0xF0, DogEntityEx_size);

#endif
