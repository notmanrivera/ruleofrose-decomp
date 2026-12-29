#include "ror.h"
#include "dog/dogmodel.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "sdk/string.h"
#include "include_asm.h"

extern BedMemory g_bedMemory;     // the global heap

// unk/00106658.
struct I3dOwner;
int i3dCallLocked(void *a, void *b, void *c, void *d, void *e);
int i3dSetUserAll(I3dOwner *theOwner, int theValue);
void vecNormalize(float *v);
float vecDot(float *a, float *b);
void vecDirToRot(float *theDir, float *theRot);

// DogModelTimer, the timer at DogModel::m_timer, is in dog/dogmodel.h; the
// blank lines keep this file's asserts on their lines.








// The user values from m_user on, copied as one block (setUser).
struct DogModelUser {
    float m_value[12];
} __attribute__((aligned(8)));

// i3d's axes to the game's: (x, y, z) -> (-x, -z, -y), w = 1 (name ours).
static inline void fromI3d(float *theOut, const float *theIn)
{
    theOut[0] = -theIn[0];
    theOut[1] = -theIn[2];
    theOut[2] = -theIn[1];
    theOut[3] = 1.0f;
}

// (x, y, z, 1) (name ours).
static inline void setVec(float *theOut, float x, float y, float z)
{
    theOut[0] = x;
    theOut[1] = y;
    theOut[2] = z;
    theOut[3] = 1.0f;
}

// theOut = a - b, w = 1 (name ours).
static inline void subVec(float *theOut, const float *a, const float *b)
{
    theOut[0] = a[0] - b[0];
    theOut[1] = a[1] - b[1];
    theOut[2] = a[2] - b[2];
    theOut[3] = 1.0f;
}

// 0x00114034: collision callback: keeps the nearest hit in the query's
// DogModelHit, in the game's axes.
static int segmentContactCallback(I3cQuery *theQuery, void *, unsigned short *theTri, float (*theVert)[4],
                         float *theNormal, float *theHit)
{
    DogModelHit *hit = (DogModelHit *)theQuery->m_user;
    hit->m_node = theQuery->m_group;
    if (hit->m_pos.m_w >= 0.0f && hit->m_pos.m_w < theHit[3]) {
        return 1;
    }
    fromI3d(&hit->m_pos.m_x, theHit);
    hit->m_pos.m_w = theHit[3];
    fromI3d(&hit->m_normal.m_x, theNormal);
    vecNormalize(&hit->m_normal.m_x);
    for (int i = 0; i < 3; i++) {
        fromI3d(&hit->m_tri[i].m_x, theVert[theTri[i]]);
    }
    const char *name = 0;
    if (theQuery->m_group >= 0) {
        name = i3cRootGetColliGroupName(theQuery->m_root, theQuery->m_group);
    }
    if (name) {
        for (int i = 0; i < 0x1C; i++) {
            hit->m_name[i] = name[i];
            if (name[i] == 0) {
                break;
            }
        }
    }
    return 1;
}

// 0x001141C8: the same for walls: faces whose normal is within 60 degrees
// of horizontal.
static int wallContactCallback(I3cQuery *theQuery, void *, unsigned short *theTri, float (*theVert)[4],
                         float *theNormal, float *theHit)
{
    DogModelHit *hit = (DogModelHit *)theQuery->m_user;
    float n[4];
    fromI3d(n, theNormal);
    vecNormalize(n);
    float up[4];
    setVec(up, 0.0f, 1.0f, 0.0f);
    float d = vecDot(n, up);
    if (d >= -0.5f && d <= 0.5f) {
        if (hit->m_pos.m_w >= 0.0f && hit->m_pos.m_w < theHit[3]) {
            return 1;
        }
        hit->m_node = theQuery->m_group;
        fromI3d(&hit->m_pos.m_x, theHit);
        hit->m_pos.m_w = theHit[3];
        fromI3d(&hit->m_normal.m_x, theNormal);
        vecNormalize(&hit->m_normal.m_x);
        for (int i = 0; i < 3; i++) {
            fromI3d(&hit->m_tri[i].m_x, theVert[theTri[i]]);
        }
        const char *name = 0;
        if (theQuery->m_group >= 0) {
            name = i3cRootGetColliGroupName(theQuery->m_root, theQuery->m_group);
        }
        if (name) {
            for (int i = 0; i < 0x1C; i++) {
                hit->m_name[i] = name[i];
                if (name[i] == 0) {
                    break;
                }
            }
        }
    }
    return 1;
}






























































































































// 0x0011440C: the nearest hit of the segment theFrom-theTo; its distance,
// or -1.
float DogModel::collide(DogModelHit *theHit, const float *theFrom, const float *theTo)
{
    I3cQuery query;
    float seg[8];
    float mat[64][4][4];
    seg[0] = theFrom[0];
    seg[1] = theFrom[1];
    seg[2] = theFrom[2];
    seg[3] = 0.0f;
    seg[4] = theTo[0];
    seg[5] = theTo[1];
    seg[6] = theTo[2];
    seg[7] = 0.0f;
    ASSERT(m_i3c_root);
    query.m_root = m_i3c_root;
    int nNode = i3cRootGetColliNodeCount(m_i3c_root);
    ASSERT(nNode >= 0);

    ASSERT(m_mat_model);
    query.m_mat = m_mat_model;

    ASSERT(m_colli_tbl);
    query.m_colli_tbl = m_colli_tbl;
    query.m_func = segmentContactCallback;
    query.m_allGroups = 1;
    theHit->m_node = -1;
    theHit->m_pos.m_w = -1.0f;
    query.m_nodeFunc = 0;
    query.m_user = theHit;
#ifndef TARGET_PS2
    query.m_group = -1;        // never set: a negative one loses the hit
#endif




    ASSERT(nNode <= 64);
    for (int i = 0; i < nNode; i++) {
        i3dVuIdentityMatrix(mat[i]);
    }
    i3cQueryQuerySegmentShape(&query, seg, mat);
    if (theHit->m_node < -1) {
        return -1.0f;
    }
    return theHit->m_pos.m_w;
}














































// 0x001145C0: the same for a sphere.
float DogModel::collideSphere(DogModelHit *theHit, const float *thePos, float theRadius)
{
    I3cQuery query;
    float sphere[8];                // as big as a segment
    float mat[64][4][4];
    sphere[0] = thePos[0];
    sphere[1] = thePos[1];
    sphere[2] = thePos[2];
    sphere[3] = theRadius;
    ASSERT(m_i3c_root);
    query.m_root = m_i3c_root;
    int nNode = i3cRootGetColliNodeCount(m_i3c_root);
    ASSERT(nNode >= 0);

    ASSERT(m_mat_model);
    query.m_mat = m_mat_model;

    ASSERT(m_colli_tbl);
    query.m_colli_tbl = m_colli_tbl;
    query.m_func = segmentContactCallback;
    query.m_allGroups = 1;
    theHit->m_node = -1;
    theHit->m_pos.m_w = -1.0f;
    query.m_nodeFunc = 0;
    query.m_user = theHit;
#ifndef TARGET_PS2
    query.m_group = -1;        // never set: a negative one loses the hit
#endif

    ASSERT(nNode <= 64);
    for (int i = 0; i < nNode; i++) {
        i3dVuIdentityMatrix(mat[i]);
    }
    i3cQueryQuerySphereShape(&query, sphere, mat);
    if (theHit->m_node < -1) {
        return -1.0f;
    }
    return theHit->m_pos.m_w;
}







































// 0x00114758: the height where theFrom-theTo first meets the model, group
// by group; theFrom's when it does not.
float DogModel::getGroundY(const float *theFrom, const float *theTo)
{
    I3cQuery query;
    float seg[8];
    DogModelHit hit;
    float mat[64][4][4];
    seg[0] = theFrom[0];
    seg[1] = theFrom[1];
    seg[2] = theFrom[2];
    seg[3] = 0.0f;
    seg[4] = theTo[0];
    seg[5] = theTo[1];
    seg[6] = theTo[2];
    seg[7] = 0.0f;
    ASSERT(m_i3c_root);
    query.m_root = m_i3c_root;
    int nNode = i3cRootGetColliNodeCount(m_i3c_root);
    ASSERT(nNode >= 0);

    ASSERT(m_mat_model);
    query.m_mat = m_mat_model;

    ASSERT(m_colli_tbl);
    query.m_colli_tbl = m_colli_tbl;
    query.m_func = segmentContactCallback;
    query.m_user = &hit;
    query.m_nodeFunc = 0;
    int ng = get_nGroup();


    ASSERT(ng >= 0);
    hit.m_node = -1;
    hit.m_pos.m_w = -1.0f;
#ifndef TARGET_PS2
    query.m_allGroups = 0;     // never set: only the group asked for
#endif
    ASSERT(nNode <= 64);
    for (int i = 0; i < nNode; i++) {
        i3dVuIdentityMatrix(mat[i]);
    }
    for (int g = -1; g < ng; g++) {
        query.m_group = g;
        i3cQueryQuerySegmentShape(&query, seg, mat);
    }
    if (hit.m_node >= -1) {
        return hit.m_pos.m_y;
    }
    return theFrom[1];
}




































// 0x001149D4: walls along theFrom-theTo with theRadius; the nearest
// hit's distance, or -1.
float DogModel::collideWall(const float *theFrom, const float *theTo, float theRadius, DogModelHit *theHit)
{
    if (!m_i3c_root) {
        return -1.0f;
    }
    I3cQuery query;
    float seg[8];
    DogModelHit hit;
    float mat[64][4][4];
    seg[0] = theFrom[0];
    seg[1] = theFrom[1];
    seg[2] = theFrom[2];
    seg[3] = theRadius;
    seg[4] = theTo[0];
    seg[5] = theTo[1];
    seg[6] = theTo[2];
    seg[7] = 0.0f;
    ASSERT(m_i3c_root);
    query.m_root = m_i3c_root;
    int nNode = i3cRootGetColliNodeCount(m_i3c_root);
    ASSERT(nNode >= 0);

    ASSERT(m_mat_model);
    query.m_mat = m_mat_model;

    ASSERT(m_colli_tbl);
    if (!theHit) {
        theHit = &hit;
    }
    query.m_colli_tbl = m_colli_tbl;
    query.m_group = -1;
    query.m_func = wallContactCallback;
    query.m_allGroups = 1;
    query.m_nodeFunc = 0;
    query.m_user = theHit;
    int ng = get_nGroup();

    ASSERT(ng >= 0);
    theHit->m_node = -100;
    theHit->m_pos.m_w = -1.0f;



    ASSERT(nNode <= 64);
    for (int i = 0; i < nNode; i++) {
        i3dVuIdentityMatrix(mat[i]);
    }
    i3cQueryCollideCapsule(&query, seg, mat);
    if (theHit->m_node < -1) {
        return -1.0f;
    }
    return theHit->m_pos.m_w;
}

// 0x00114C54
void DogModel::init()
{
    getSubMode()->m_step = -1;
    getSubMode()->m_mode = -1;
    m_clip_radius = -1.0f;
    m_flag = 0;
    m_load_flag = LOAD_NONE;
    m_ref_count = 0;
    m_tex_info = 0;
    m_pack_file = 0;
    m_original = 0;
    m_i3r_root = 0;
    m_draw_root = 0;
    m_i3c_root = 0;
    m_colli_tbl = 0;
    m_hide = 0;
    m_attach_node = -1;
    m_attention = -1;
    m_mat_model = 0;
    m_mat_local = 0;
    m_mat_flag = 0;
    m_light_id = 0;
    m_shadow_light = -1;
    m_shadow_count = 0;
    m_timer = 0;
    m_shadow_light_old = -1;
    m_user_scale[0] = m_user_scale[1] = m_user_scale[2] = m_user_scale[3] = 1.0f;
    m_user190 = m_user[0] = m_user[1] = m_user[2] = m_user[3] = 0.0f;
    m_user194 = 1;
    m_user195 = 1;







}



























































// 0x00114D04: takes theRoot (nothing loaded yet).
void DogModel::vfunc05(tag_I3rRoot_s *theRoot)
{
    getSubMode()->m_step = -1;
    getSubMode()->m_mode = -1;
    tag_I3rRoot_s *p = theRoot;
    ASSERT(I3D_OK == I3rRoot__CheckIdString( p ));
    m_i3r_root = p;
    m_hide = 0;
    m_i3c_root = 0;
    m_mat_model = 0;
    m_mat_local = 0;
    m_mat_flag = 0;
    if (p) {
        unpack();
    }
}

// 0x00114D8C: the model's position: on its parent's attach node, its
// parent's, or its own.
void DogModel::getAttachedPos(u_long128 *thePos)
{
    DogEntityEx *parent = m_parent;
    if (parent) {
        if (m_attach_node >= 0) {
            float (*mat)[4][4] = ((DogModel *)parent)->getModelMatrix();
            float m[4][4];
            parent->transform();
            i3dVuMultiplyMatrix(m, parent->m_mat, mat[m_attach_node]);
            *thePos = *(u_long128 *)m[3];
        } else {
            parent->transform();
            *thePos = *(u_long128 *)parent->m_mat[3];
        }
    } else {
        *thePos = *(u_long128 *)&m_pos;
    }
}


























// 0x00114E38: a billboard's matrix, facing thePos or along theDir.
// The game computes &p and &r before ASSERT(thePos), in $s1 and $s5, and
// three of the four paths share the rotY + translate tail. The fourth tail
// is kept separate with aliases; the local register variables put a0/a1/f12
// in each predecessor, leaving the shared call's delay slot empty. The pPtr
// local and the split y assignment match the original's allocation.

int DogModel::vfunc11(DogVector *theDir, DogVector *thePos)
{
    int mode = m_flag >> 1;
    if (mode & 1) {
        int tilt = mode & 2;
        if (mode & 4) {
            ASSERT(thePos);
            DogVector d(*thePos);
            DogVector p;
            DogVector r;
            DogVector *pPtr = &p;
            pPtr->m_x = m_pos.m_x;
            pPtr->m_y = m_pos.m_y;
            pPtr->m_z = m_pos.m_z;
            subVec(&d.m_x, &d.m_x, &pPtr->m_x);



            vecDirToRot(&d.m_x, &r.m_x);
            if (tilt) {
                i3dVuIdentityMatrix(m_mat);
                i3dVuRotateX(m_mat, m_mat, r.m_x);
                FUNC_00237830_T12(m_mat, r.m_y);
                i3dVuTranslateMatrix(m_mat, m_mat, &m_pos.m_x);
                i3dVuTranslateMatrix(m_mat, m_mat, &m_offsetPos.m_x);
                return 1;
            } else {
                i3dVuIdentityMatrix(m_mat);
                FUNC_00237830_T12(m_mat, r.m_y);
                i3dVuTranslateMatrix(m_mat, m_mat, &m_pos.m_x);
                i3dVuTranslateMatrix(m_mat, m_mat, &m_offsetPos.m_x);
                return 1;
            }
        }



        ASSERT(theDir);
        float y = theDir->m_y;
        y += DOG_PI;
        if (y >= DOG_PI) {
            y -= DOG_PI2;
        }
        if (y < -DOG_PI) {
            y += DOG_PI2;
        }
        if (tilt) {
            i3dVuIdentityMatrix(m_mat);
            i3dVuRotateX(m_mat, m_mat, theDir->m_x);
            FUNC_00237830_T3(m_mat, y);
            i3dVuTranslateMatrix(m_mat, m_mat, &m_pos.m_x);
            i3dVuTranslateMatrix(m_mat, m_mat, &m_offsetPos.m_x);
            return 1;
        } else {
            i3dVuIdentityMatrix(m_mat);
            FUNC_00237830_T4(m_mat, y);
            func_00237640_t4(m_mat, m_mat, &m_pos.m_x);
            func_00237640_t4(m_mat, m_mat, &m_offsetPos.m_x);
            return 1;
        }
    }
    return 0;
}
// The C body above is the matching implementation; the old INCLUDE_ASM
// fallback is gone. These three lines are comments so the assert __LINE__
// constants after this function stay aligned with the game.

// 0x001150C0
void DogModel::transform()
{
    int changed = makeMatrix(m_local);
    DogEntityEx *p = m_parent;
    if (p) {
        if (m_attach_node >= 0) {
            float m[4][4];
            memset(m, 0, sizeof(m));
            m[0][0] = -1.0f;
            m[1][2] = -1.0f;
            m[2][1] = -1.0f;
            m[3][3] = 1.0f;
            if (changed) {
                i3dVuMultiplyMatrix(m_local, m_local, m);
            }
            i3dVuMultiplyMatrix(m_mat, ((DogModel *)m_parent)->m_mat_model[m_attach_node], m_local);
            p = m_parent;
            p->transform();
            i3dVuMultiplyMatrix(m_mat, p->m_mat, m_mat);
            return;
        }
        p->transform();
        i3dVuMultiplyMatrix(m_mat, p->m_mat, m_local);
        return;
    }
    i3dCopyMatrixRowsCopy(m_mat, m_local);
}























































// 0x001151F4: draws the model.
void DogModel::vfunc12(void *theRenderStage, void *a, void *b)
{
    if (!vfunc11((DogVector *)a, (DogVector *)b)) {
        transform();
    }
    if (!m_hide) {
        ASSERT(I3D_OK == I3rRoot__CheckIdString( m_i3r_root ));
        i3dCallLocked(theRenderStage, m_i3r_root, m_mat_model, m_mat, 0);
    }
}
















// 0x001152A8: draws it with a unit matrix.
void DogModel::vfunc13(void *theRenderStage)
{
    float m[4][4];
    i3dVuIdentityMatrix(m);
    ASSERT(I3D_OK == I3rRoot__CheckIdString( m_i3r_root ));
    i3dCallLocked(theRenderStage, m_i3r_root, 0, m, 0);
}

// 0x0011531C
void DogModel::setBillboard(int theMode)
{
    m_flag = (m_flag & ~0xE) | ((theMode & 7) << 1);
}


















































































































// 0x0011533C: the node matrices and flags, from the model's own.
void DogModel::initMatrices()
{
    if (isAlive() && !m_mat_local) {
        int n = i3rRootGetRootNodeCount(m_i3r_root);
        m_mat_local = (float (*)[4][4])g_bedMemory.alloc(n * (sizeof(float[4][4]) * 2 + sizeof(int)), -1);
        ASSERT(__null != m_mat_local);
        m_mat_model = m_mat_local + n;
        m_mat_flag = (int *)(m_mat_local + n * 2);
        memset(m_mat_flag, 0, n * sizeof(int));
        copyLocalBasicTransform((tag_I3dMatrixF4x4_s *)m_mat_local);
        convertLocalToModel((tag_I3dMatrixF4x4_s *)m_mat_model, (tag_I3dMatrixF4x4_s *)m_mat_local);
    }
}

// 0x001154CC
void DogModel::freeMatrices()
{
    if (m_mat_local) {
        g_bedMemory.free(m_mat_local);
        m_mat_local = 0;
        m_mat_model = 0;
    }
}

















// 0x0011550C: nodes named "ba_..." face the camera (1), "by_..." turn
// around Y only (2).
void DogModel::setMatFlag()
{
    if (isAlive()) {
        ASSERT(m_mat_flag);
        int n = get_nNode();
        for (int i = 0; i < n; i++) {
            const char *name = getNodeName(i);
            if (name[0] == 'b' && name[2] == '_') {
                if (name[1] == 'a') {
                    m_mat_flag[i] = 1;
                } else if (name[1] == 'y') {
                    m_mat_flag[i] = 2;
                }
            }
        }
    }
}

















// 0x00115694: the model node of every collision node.
short *DogModel::makeColliTbl()
{
    if (!m_i3c_root) {
        m_colli_tbl = 0;
        return 0;
    }
    ASSERT(m_colli_tbl == __null);
    int n = i3cRootGetColliNodeCount(m_i3c_root);
    m_colli_tbl = (short *)g_bedMemory.alloc(n * sizeof(short), -1);





    ASSERT(m_colli_tbl);
    for (int i = 0; i < n; i++) {
        int node = i3rRootGetNodeIndexByName(m_i3r_root, i3cRootGetColliNodeName(m_i3c_root, i));
        // The entry's address is summed as an integer, index first.
        short *t = (short *)(i * sizeof(short) + (unsigned int)m_colli_tbl);
        if (node >= 0) {
            *t = node;
        } else {
            *t = -1;
        }
    }
    return m_colli_tbl;
}





















































































































































































// 0x00115790: a model from a root, its textures and collision already in
// memory.
int DogModel::vfunc15(void *theData, void *theA, void *theB)
{
    vfunc05((tag_I3rRoot_s *)theA);
    if (assignTex((DogTexInfo *)theData) != 0) {
        ASSERT(0);
    }
    m_i3c_root = theB;
    if (theB) {
        if (i3cRootUnpack(theB) != 0) {









            ASSERT(0);
            return -1;
        }
        makeColliTbl();
        i3cRootSetColliEnabled(m_i3c_root, 1);
    }
    if (!m_mat_model) {
        initMatrices();
    }
    initMatrices();
    m_load_flag = LOAD_DATA;
    m_ref_count = 1;
    m_tex_info = (DogTexInfo *)theData;
    m_original = 0;
    m_pack_file = 0;
    reset();
    return 0;
}
















// 0x001158EC: a model from a .RPK: textures, root, and an alternative root
// if there is a third file.
int DogModel::vfunc14(void *theTex, BedPfh *thePfh, int theA, int theB)
{
    ASSERT(m_pack_file == __null);
    ASSERT(m_load_flag == LOAD_NONE);
    ASSERT(m_ref_count == 0);
    m_pack_file = thePfh->m_top;
    if (!m_pack_file) {
        return -1;
    }
    ASSERT(m_pack_file);            // folded: its string stays
    BedPfh tex(thePfh->getFileTop(0));
    ((DogTexInfo *)theTex)->loadPack(&tex, 0, 0, theA);
    vfunc05((tag_I3rRoot_s *)thePfh->getFileTop(1));
    if (theA && theB) {
        m_user_scale[0] = m_user_scale[1] = m_user_scale[2] = 0.0f;
        m_user_scale[3] = 1.0f;
        m_user[0] = m_user[1] = m_user[2] = 1.0f;
        m_user[3] = 0.0f;
        i3dSetUserAll((I3dOwner *)m_i3r_root, (int)m_user);
    }
    if (assignTex((DogTexInfo *)theTex) != 0) {
        ((DogTexInfo *)theTex)->func_0011764C();



























        ASSERT(0);
    }
    if (thePfh->getNumFile() >= 3 && thePfh->getFileSize(2) > 0) {
        m_draw_root = thePfh->getFileTop(2);
        if (m_draw_root) {
            i3rRootUnpackRoot((tag_I3rRoot_s *)m_draw_root);
        }
    }
    initMatrices();
    m_load_flag = LOAD_DATA;
    m_ref_count = 1;
    m_tex_info = (DogTexInfo *)theTex;
    m_original = 0;
    reset();
    return 0;
}



































































// 0x00115C60: a copy of theOriginal (which keeps the data).
int DogModel::vfunc16(DogModel *theOriginal)
{
    ASSERT(theOriginal);
    theOriginal->incRefCount();
    m_load_flag = LOAD_COPY;
    m_ref_count = 1;
    m_original = 0;
    m_tex_info = 0;
    reset();
    return 0;
}























// 0x00115CEC: drops a reference (all of them if theForce) and frees what
// the model loaded when none is left.
void DogModel::vfunc06(int theForce)
{
    if (theForce) {
        m_ref_count = 0;
    } else if (decRefCount() > 0) {
        return;
    }
    ASSERT(m_ref_count <= 0);




    ASSERT(m_load_flag != LOAD_NONE);
    switch (m_load_flag) {
    case LOAD_NONE:
        break;
    case LOAD_PACK: {
        if (m_colli_tbl) {
            g_bedMemory.free(m_colli_tbl);
            m_colli_tbl = 0;
        }












        ASSERT(m_pack_file);
        // The file offsets follow the header; the textures are file 0.
        int *offset = (int *)((BedPfhHeader *)m_pack_file + 1);
        ASSERT(m_tex_info);
        m_tex_info->releasePack((char *)m_pack_file + offset[0]);
        g_bedMemory.free(m_pack_file);
        m_pack_file = 0;
        break;
    }
    case LOAD_FILE:
        if (m_colli_tbl) {
            g_bedMemory.free(m_colli_tbl);
            m_colli_tbl = 0;
        }
        if (m_i3c_root) {
            g_bedMemory.free(m_i3c_root);
            m_i3c_root = 0;
        }











        ASSERT(m_tex_info);
        m_tex_info->releaseModel(this);



        ASSERT(m_i3r_root);
        g_bedMemory.free(m_i3r_root);
        break;
    case LOAD_COPY:



        ASSERT(m_original);
        m_original->vfunc06(0);
        break;
    case LOAD_DATA:
        if (m_colli_tbl) {
            g_bedMemory.free(m_colli_tbl);
            m_colli_tbl = 0;
        }
        if (m_pack_file) {











            ASSERT(m_tex_info);
            BedPfh pfh(m_pack_file);
            m_tex_info->releasePack(pfh.getFileTop(0));
            m_pack_file = 0;
        }
        break;
    default:





        ASSERT(0);
        break;
    }
    if (m_mat_local) {
        g_bedMemory.free(m_mat_local);
    }
    if (m_timer) {
        g_bedMemory.free(m_timer);
    }
    init();
}

// 0x00116038: the clip sphere's radius, read once.
float DogModel::getClipRadius()
{
    if (m_clip_radius < 0.0f) {
        float c[4];
        copyClipSphere(c, &m_clip_radius);
    }
    return m_clip_radius;
}

// 0x001160A8
void DogModel::createTimer()
{
    if (!m_timer) {
        m_timer = (DogModelTimer *)g_bedMemory.alloc(sizeof(DogModelTimer), -1);
        m_timer->m_unk00 = 0;
        m_timer->m_loop = 1;
        m_timer->m_end = 5.0f;
        m_timer->m_start = 0.0f;
        m_timer->m_time = 0.0f;
        m_timer->m_step = 0.01f;
    }
}

// 0x00116130
void DogModel::stepTimer()
{
    if (m_timer) {
        m_timer->m_time += m_timer->m_step;
        DogModelTimer *t = m_timer;
        if (t->m_time > t->m_end) {
            if (!t->m_loop) {
                t->m_time = t->m_end;
            } else {
                t->m_time = t->m_time - (t->m_end - t->m_start);
            }
        }
    }
}

// 0x0011618C
void DogModel::setUser(const float *theUser)
{
    *(DogModelUser *)m_user = *(const DogModelUser *)theUser;
    i3dSetUserAll((I3dOwner *)m_i3r_root, (int)m_user);
}
