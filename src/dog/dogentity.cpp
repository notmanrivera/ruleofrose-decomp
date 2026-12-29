#include "ror.h"
#include "dog/dogentity.h"
#include "mw/i3d.h"

// unk/00106658.
void vecDirToRot(float *theDir, float *theRot);
float vecYaw(const float *v);
float vecPitch(const float *v);

// 0x0010FC7C
void DogEntity::setRot(float x, float y, float z)
{
    m_rot.m_x = x;
    m_rot.m_y = y;
    m_rot.m_z = z;
    normalizeRot();
    m_dirty = 1;
}

// 0x0010FCB4: sets m_rot_offset's Y, kept in [-DOG_PI, DOG_PI).
void DogEntity::setRotOffsetY(float theRot)
{
    m_rot_offset.m_y = theRot;
    if (m_rot_offset.m_y < -DOG_PI) {
        m_rot_offset.m_y += DOG_PI2;
    }
    if (m_rot_offset.m_y >= DOG_PI) {
        m_rot_offset.m_y -= DOG_PI2;
    }
    m_dirty = 1;
}

// 0x0010FD18: theMat from the scale, rotation (Z, X, then Y) and position,
// if they changed; 1 if it was recomputed.
int DogEntity::makeMatrix(float (*theMat)[4])
{
    if (m_dirty) {
        i3dVuIdentityMatrix(theMat);
        i3dVuScaleMatrixAxes(theMat, theMat, &m_scale.m_x);
        float r = m_rot.m_z + m_rot_offset.m_z;
        while (r >= DOG_PI) {
            r -= DOG_PI2;
        }
        while (r < -DOG_PI) {
            r += DOG_PI2;
        }
        i3dVuRotateZ(theMat, theMat, r);
        r = m_rot.m_x + m_rot_offset.m_x;
        while (r >= DOG_PI) {
            r -= DOG_PI2;
        }
        while (r < -DOG_PI) {
            r += DOG_PI2;
        }
        i3dVuRotateX(theMat, theMat, r);
        r = m_rot.m_y + m_rot_offset.m_y;
        while (r >= DOG_PI) {
            r -= DOG_PI2;
        }
        while (r < -DOG_PI) {
            r += DOG_PI2;
        }
        i3dVuRotateY(theMat, theMat, r);
        i3dVuTranslateMatrix(theMat, theMat, &m_pos.m_x);
        i3dVuTranslateMatrix(theMat, theMat, &m_offsetPos.m_x);
        m_dirty = 0;
        return 1;
    }
    return 0;
}

// 0x0010FF74: keeps the rotation's angles in [-DOG_PI, DOG_PI).
void DogEntity::normalizeRot()
{
    while (m_rot.m_x >= DOG_PI) {
        m_rot.m_x -= DOG_PI2;
    }
    while (m_rot.m_x < -DOG_PI) {
        m_rot.m_x += DOG_PI2;
    }
    while (m_rot.m_y >= DOG_PI) {
        m_rot.m_y -= DOG_PI2;
    }
    while (m_rot.m_y < -DOG_PI) {
        m_rot.m_y += DOG_PI2;
    }
    while (m_rot.m_z >= DOG_PI) {
        m_rot.m_z -= DOG_PI2;
    }
    while (m_rot.m_z < -DOG_PI) {
        m_rot.m_z += DOG_PI2;
    }
}

// 0x00110114
DogVector *DogEntity::getAxisZ(DogVector *theOut)
{
    *theOut = *(DogVector *)m_mat[2];
    return theOut;
}

// 0x00110124
DogVector *DogEntity::getAxisX(DogVector *theOut)
{
    *theOut = *(DogVector *)m_mat[0];
    return theOut;
}

// 0x00110134
DogVector *DogEntity::getAxisY(DogVector *theOut)
{
    *theOut = *(DogVector *)m_mat[1];
    return theOut;
}

// 0x00110144: turns to look at thePos: fully (theMode 0), or only around
// Y (odd theMode) or X (even).
void DogEntity::lookAt(const DogVector &thePos, int theMode)
{
    DogVector d;
    d.m_x = thePos.m_x - m_pos.m_x;
    d.m_y = thePos.m_y - m_pos.m_y;
    d.m_z = thePos.m_z - m_pos.m_z;
    if (theMode == 0) {
        vecDirToRot(&d.m_x, &m_rot.m_x);
    } else if ((theMode & 1) == 0) {
        m_rot.m_x = vecPitch(&d.m_x);
    } else {
        m_rot.m_y = vecYaw(&d.m_x);
    }
    m_dirty = 1;
}

// 0x001101F0
void DogEntity::getPos(DogVector *theOut)
{
    *theOut = *(DogVector *)m_mat[3];
}

// 0x001101FC: the rotation that looks along the Z axis.
void DogEntity::getDirRot(DogVector *theRot)
{
    DogVector v;
    v = *(DogVector *)m_mat[2];
    vecDirToRot(&v.m_x, &theRot->m_x);
}

// 0x0011023C
void DogEntityEx::reset()
{
    DogEntity::reset();
    i3dVuIdentityMatrix(m_local);
    m_parent = 0;
}












































































































































// 0x001102B4: theParent must not have this entity's parent among its own
// parents.
void DogEntityEx::setParent(DogEntityEx *theParent)
{
    m_parent = theParent;
    if (theParent) {
        for (DogEntityEx *p = theParent->m_parent; p; p = p->m_parent) {
            ASSERT(p != m_parent);
        }
    }
    m_offsetPos.set(0.0f, 0.0f, 0.0f, 1.0f);
    m_offsetPos.m_w = 1.0f;
    m_dirty = 1;
}

// 0x0011034C
void DogEntityEx::transform()
{
    makeMatrix(m_local);
    DogEntityEx *p = m_parent;
    if (p) {
        p->transform();
        return i3dVuMultiplyMatrix(m_mat, p->m_mat, m_local);
    }
    i3dCopyMatrixRowsCopy(m_mat, m_local);
}
