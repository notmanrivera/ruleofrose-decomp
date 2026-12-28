#ifndef MAG_MAGSCENECAMERA_H
#define MAG_MAGSCENECAMERA_H

#include "mag/magscene.h"
#include "dog/dogcamera.h"

struct MagCamPathData {
    unsigned char m_pos_num;        // +0x00
    signed char m_unk01;            // +0x01
    signed char m_unk02;            // +0x02
    signed char m_unk03;            // +0x03
    float m_fov;                    // +0x04
    unsigned char m_unk08[0x8];     // +0x08..+0x0F
    float m_rot[3];                 // +0x10: sceneAimCamera turns the camera from it
    signed char m_unk1C;            // +0x1C
    signed char m_unk1D;            // +0x1D
    signed char m_unk1E;            // +0x1E
    signed char m_unk1F;            // +0x1F
    int m_unk20;                    // +0x20
    int m_unk24;                    // +0x24
    float m_unk28;                  // +0x28
    float m_unk2C;                  // +0x2C
    // Floats, not DogVectors: the game reads the first bytes as a word, so the
    // struct is only 4-byte aligned.
    float m_points[1][4];           // +0x30

    DogVector *getPos() { return (DogVector *)m_points; }
};
STATIC_ASSERT(sizeof(MagCamPathData) == 0x40, MagCamPathData_size);

struct MagCamWork {
    DogVector m_pos;                // +0x00
    DogVector m_dir;                // +0x10
    float m_distance;               // +0x20
    unsigned char m_pad24[0x0C];    // +0x24..+0x2F
};
STATIC_ASSERT(sizeof(MagCamWork) == 0x30, MagCamWork_size);

void vecLerp(float *theOut, const float *a, const float *b, float t);
float vecDot(float *a, float *b);
float vecLength(float *v);

extern "C" {

float sceneCollideSegment(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
void camPathGetWork(MagScene *, MagCamWork &, MagCamPathData *);
void func_0013C928(MagScene *);   // does nothing
void sceneSaveCamera(MagScene *);
void sceneRestoreCamera(MagScene *);
void setCameraMode__8MagSceneiiPi(MagScene *, int, int, int *);
void camPathSettle(MagScene *, float);
float sceneGetCameraPathPos(MagScene *);
void sceneSetCameraPathPos(MagScene *, float);
int getCameraMode__8MagScenePi(MagScene *, int *);
void camPathSwitch(MagScene *);
float sceneUpdateCameraPath(MagScene *, MagCamPathData *, const DogVector *, int);
int sceneFindCameraPathPoint(MagScene *, MagCamPathData *, const DogVector *, float);
void sceneInterpolateCameraPath(MagScene *, const DogVector *, int, float, int);

}

#endif // MAG_MAGSCENECAMERA_H
