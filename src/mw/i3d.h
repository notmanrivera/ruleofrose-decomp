// mw/i3d.h: the i3d middleware (C), reduced to what decompiled code calls.
// Its function names are lost; these are placeholders by address.
#ifndef MW_I3D_H
#define MW_I3D_H

#include "ror.h"   // PS2_REG

struct tag_I3mPosture_s;
struct tag_I3rRoot_s;
struct tag_I3dTexInfo_s;
struct tag_I3rStqMapEntity_s;

// i3d's result codes (I3D_OK from DogModel's asserts).
enum {
    I3D_OK
};

// A collision query (names ours): the callback gets every triangle hit.
struct I3cQuery {
    void *m_root;                   // +0x00: i3c root
    float (*m_mat)[4][4];           // +0x04: node matrices
    short *m_colli_tbl;             // +0x08: i3c node -> matrix
    int m_group;                    // +0x0C: -1: all
    int (*m_func)(I3cQuery *theQuery, void *, unsigned short *theTri, float (*theVert)[4],
                  float *theNormal, float *theHit);   // +0x10
    int m_nodeFunc;                    // +0x14
    void *m_user;                   // +0x18
    int m_nodeEntry;                    // +0x1C
    int m_allGroups;                    // +0x20
    int m_unk24;                    // +0x24
    int m_unk28;                    // +0x28
    int m_unk2C;                    // +0x2C
};

// The interpolation mode passed with motion lookups (name from the
// mangled DogActor::getMotion; values unknown).
enum I3M_INTER {
    I3M_INTER_DEFAULT
};

struct tag_I3dMatrixF4x4_s {
    float m[4][4];
};

// Keep the drawing context opaque for the legacy C++ matching build.
// The middleware and host build share the typed layout.
#ifdef TARGET_PS2
struct I3dDraw {
    unsigned char m_unk[0x12168];
};
#else
#include "mw/i3ddraw.h"
#endif

#include "mw/i3dtexinfo.h"

extern "C" {

int I3rRoot__CheckIdString(tag_I3rRoot_s *theRoot);     // I3D_OK if theRoot is one
int i3rRootUnpackRoot(tag_I3rRoot_s *theRoot);               // unpacks it
int i3rRootPackRoot(tag_I3rRoot_s *theRoot);               // same, i3rRootSetPackedState with 0 instead of 1
int i3rRootGetRootNodeCount(tag_I3rRoot_s *theRoot);               // number of nodes
const char *i3rRootGetRootNodeNameById(tag_I3rRoot_s *theRoot, int theNode);   // node name
void i3rRootCopyLocalMatrices(tag_I3rRoot_s *theRoot, void *theLocal);  // local matrices
void i3rRootGetClipSphere(tag_I3rRoot_s *theRoot, float *theCenter, float *theRadius);  // clip sphere
int i3rRootAssignTextures(tag_I3rRoot_s *theRoot, const tag_I3dTexInfo_s *theTex, int theNum);  // assigns textures
int i3rRootBindStqMapEntity(tag_I3rRoot_s *theRoot, tag_I3rStqMapEntity_s *theEntity);  // its shadow texture (matrix and layer)
int i3rRootGetRootTexCount(tag_I3rRoot_s *theRoot);               // number of textures
const char *i3rRootGetRootTexName(tag_I3rRoot_s *theRoot, int theTex);   // texture name
int i3dLoadPicture(void *thePicture, void *theTM2, int, int);  // loads a TM2 picture
void i3dPictureInitFromDesc(void *thePicture, void *theSrc);      // copies theSrc
int i3dPictureReleaseResource(void *thePicture);     // i3dTextureResourceEvictResource on its resource
int i3dClutLoadTm2(void *theClut, void *theTM2, int, int);   // loads a TM2 palette
void i3dPictureSetTexAlpha(void *thePicture, int theTcc);
void i3dPictureSetTexFunc(void *thePicture, int);
int i3dPictureZeroFields(void *thePicture);                     // I3D_OK: cleared
void i3dPictureFreeResource(void *thePicture);                    // releases it
int i3dClutZeroFields(void *theClut);                        // I3D_OK: cleared
void i3dClutFreeResource(void *theClut);                       // releases it
int i3dDrawSetTexTable(I3dDraw *theDraw, tag_I3dTexInfo_s *theInfo, int theNum);
int i3cRootUnpack(void *theColli);                       // 0 if theColli is a collision root
int i3cRootGetColliNodeCount(void *theColli);                       // number of nodes
const char *i3cRootGetColliNodeName(void *theColli, unsigned short theNode);  // node name
int i3cRootGetColliGroupCount(void *theColli);                       // number of groups
const char *i3cRootGetColliGroupName(void *theColli, unsigned short theGroup);  // group name
void i3cRootSetColliEnabled(void *theColli, int);
int i3cQueryQuerySphereShape(I3cQuery *theQuery, float *theSphere, float (*theMat)[4][4]);
void i3cQueryQuerySegmentShape(I3cQuery *theQuery, float *theSegment, float (*theMat)[4][4]);
int i3dIsInitialized();                                     // 0 if not set up yet
int i3dGetStructSize(int theType);                          // sizeof of an i3d type
void i3dDrawInitDraw(I3dDraw *theDraw, void *theBuf, int theSize, int theN);
int i3dDrawSetVramPartition(I3dDraw *theDraw, int theX, unsigned int theY);
void i3dDrawResetTextureCaches(I3dDraw *theDraw);
int i3dDrawBeginFrame(I3dDraw *theDraw);
int i3dDrawGetRemainingBytes(I3dDraw *theDraw);                     // packet bytes used
int i3dDrawGetOverrunBytes(I3dDraw *theDraw);                     // trash overrun
int i3dDrawFinishFrame(I3dDraw *theDraw);
void *i3dDrawGetDmaHead(I3dDraw *theDraw);                   // DMA tag of the packet
int i3dPrintf(const char *theFormat, ...);           // printf
int i3cQueryCollideCapsule(I3cQuery *theQuery, float *theCapsule, float (*theMat)[4][4]);

int i3mRootUnpackMotion(void *theRoot);                        // unpack a motion; 0 = ok
int i3mRootGetMotionNodeCount(void *theRoot);                        // number of nodes
const char *i3mRootGetMotionNodeName(void *theRoot, unsigned short theNode);   // node name
int i3mRootFindMotionNodeByName(void *theRoot, const char *theName);   // node index by name
int i3rRootGetNodeIndexByName(void *theRoot, const char *theName);   // model node index by name
int i3rItemGetRootMaterialCount(void *theList);                        // number of materials
void *i3rItemGetRootMaterialAt(void *theList, int theN);            // material
const char *i3dGetMaterialName(void *theList, int theN);      // material name
int i3rItemGetMaterialTexCount(void *theMaterial);                    // its number of textures
int i3rItemGetMaterialTexEntry(void *theMaterial, int theN);          // its texture
int i3rItemGetModelNodeCount(void *theModel);                       // number of nodes of a model
void *i3rItemGetModelNodeAt(void *theModel, int theNo);          // its node theNo
int *i3rItemGetNodeUserData(void *theNode);                       // the node's user word
void i3rItemSetTextureRect(int theTex, float *theRect);          // sets a texture's rectangle
void i3rRootComposeModelMatrices(void *theRoot, const void *theModel, const void *theLocal);   // model matrices from local ones
void func_0022F7A0(tag_I3mPosture_s *thePosture, void *theLocal, short *theAssign);  // local matrices from a pose
void i3dEulerToQuat(float *theQuat, const float *theRot);  // quaternion from angles
void i3dMultiplyQuat(float *theOut, const float *a, const float *b);  // quaternion product
void func_00230660(float *theOut, const float *theIn);   // normalized quaternion
void func_00237390(float *theOut, const float *theIn, float theScale);  // scaled vector
// 4-float vectors (mw/i3d.cpp calls them with I3dVector).
void i3dVuScaleVector(float *theOut, const float *theIn, float theScale);
void i3dVuAddVector(float *theOut, const float *a, const float *b);         // sum
void i3dVuSubtractVector(float *theOut, const float *a, const float *b);         // difference a - b
void i3dVuCrossVector(float *theOut, const float *a, const float *b);
float i3dVecDot(const float *a, const float *b);
void i3dVuNormalizeVector(float *theOut, const float *theIn);                     // normalized
// 4x4 float matrices (rows: x, y, z axes and the position).
void i3dCopyMatrixRowsCopy(float (*theOut)[4], float (*theIn)[4]);                 // copy
void i3dVuIdentityMatrix(float (*theMat)[4]);                                     // unit matrix
void i3dVuTranslateMatrix(float (*theOut)[4], float (*theIn)[4], const float *theVec);  // translated
void i3dVuInvertAffineMatrix(float (*theOut)[4], float (*theIn)[4]);                 // DogCamera's view matrix from its matrix
void i3dVuMultiplyMatrix(float (*theOut)[4], float (*a)[4], float (*b)[4]);      // product
void i3dVuRotateX(float (*theOut)[4], float (*theIn)[4], float theRot);   // rotated around X
void i3dVuRotateY(float (*theOut)[4], float (*theIn)[4], float theRot);   // rotated around Y
// Matching aliases for DogModel::vfunc11's fourth tail: same assembler
// names, different C++ types so the compiler cannot merge the tails.
void func_00237640_t4(void *theOut, void *theIn, const float *theVec) asm("i3dVuTranslateMatrix");
// The game sets a0/a1/f12 in each predecessor and leaves nop in the shared
// call's delay slot. Local register variables let the scheduler place the
// moves normally; the calls then need no argument setup.
void func_00237830_r(void *theOut, void *theIn, float theRot) asm("i3dVuRotateY");
void func_00237830_t4_r(void *theOut, void *theIn, float theRot) asm("i3dVuRotateY");
#define FUNC_00237830_T12(out, rot) \
    do { \
        register void *a0reg PS2_REG("$4") = (out); \
        register float f12reg PS2_REG("$f12") = (rot); \
        register void *a1reg PS2_REG("$5") = (out); \
        func_00237830_r(a0reg, a1reg, f12reg); \
    } while (0)
#define FUNC_00237830_T3(out, rot) \
    do { \
        register void *a0reg PS2_REG("$4") = (out); \
        register void *a1reg PS2_REG("$5") = (out); \
        register float f12reg PS2_REG("$f12") = (rot); \
        func_00237830_r(a0reg, a1reg, f12reg); \
    } while (0)
#define FUNC_00237830_T4(out, rot) \
    do { \
        register void *a0reg PS2_REG("$4") = (out); \
        register void *a1reg PS2_REG("$5") = (out); \
        register float f12reg PS2_REG("$f12") = (rot); \
        func_00237830_t4_r(a0reg, a1reg, f12reg); \
    } while (0)
void i3dVuRotateZ(float (*theOut)[4], float (*theIn)[4], float theRot);   // rotated around Z
void i3dVuScaleMatrixAll(float (*theOut)[4], float (*theIn)[4], const float *theScale);  // theIn scaled by theScale
void i3dVuScaleMatrixAxes(float (*theOut)[4], float (*theIn)[4], const float *theScale);  // scaled
void i3dVuRotateZxy(float (*theOut)[4], float (*theIn)[4], const float *theAngles);  // rotated by X, Y, Z angles
float i3mRootGetMotionFrameCount(void *theRoot);                      // length in frames
void i3mRootSamplePosture(void *theRoot, tag_I3mPosture_s *theOut, int theFlags, float theTime);
// Blends motion theA at theTimeA with theB at theTimeB by theRate into theOut.
void i3dBlendPostures(void *theA, tag_I3mPosture_s *theOut, void *theB, int theFlags, float theTimeA, float theTimeB, float theRate);
void func_0022F610(tag_I3mPosture_s *theOut, tag_I3mPosture_s *a, tag_I3mPosture_s *b, float theRatio);

}

// Preserve void-expression calls from C++. An inline overload crashes
// ee-gcc 2.96 when compiling task/tsk_scene.
#define i3dDrawSetTexTable(theTarget, theInfo, theNum) \
    static_cast<void>((i3dDrawSetTexTable)(static_cast<I3dDraw *>(theTarget), (theInfo), (theNum)))

#endif
