#include "ror.h"
#include "dog/dogactor.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "sdk/ctype.h"
#include "sdk/string.h"
#include "utl/filereader.h"

extern BedMemory g_bedMemory;     // the global heap
class MagSystem; extern MagSystem g_magSystem; // mag/magsystem.h (one line: the asserts below use __LINE__)

// utl/utlbtl: a random number from theMin to theMax.
extern "C" int utlRandRange(int theMin, int theMax);
// unk/001056E8 and unk/00106658.
struct I3dOwner;
int i3dCallLocked(void *a, void *b, void *c, void *d, void *e);
int i3dSetUser(I3dOwner *theOwner, int theValue, int theNo);
int i3dGetUser(I3dOwner *theOwner, int theNo);
int vu0FTOI15(float theValue);
void vecTurnY(float *theVec, float theAngle);


// The asserts below keep their line numbers in the game.
#line 47
#include "include_asm.h"

// Sets a 4-float vector (ours; DogVector::set stores in another order).
static inline void vecSet(float *theVec, float x, float y, float z, float w)
{
    theVec[0] = x;
    theVec[1] = y;
    theVec[2] = z;
    theVec[3] = w;
}

// 0x00108660
void DogActor::nextStep()
{
    getSubMode()->m_step++;
}















// 0x00108674: the pose buffers for motion theNo (two poses and a word per
// node); 0, or -1 without motions or memory.
int DogActor::allocPosture(int theNo)
{
    if (m_max_motion <= 0) {
        return -1;
    }
    if (!m_posture) {
        m_node_num = get_nNode(theNo);
        int size = m_node_num * sizeof(I3mPosture) * 2 + (m_node_num + 1) * 2;
        m_posture = (I3mPosture *)g_bedMemory.alloc(size, -1);
        if (!m_posture) {
            ASSERT(m_posture != __null);
            if (!m_posture) {
                return -1;
            }
        }
        memset(m_posture, 0, size);
        m_posture_old = m_posture + m_node_num;
        m_assign_tbl = (short *)(m_posture + m_node_num * 2);
        makeAssignTable(theNo);
        m_motion_now.setMainMotion(theNo);
    }
    return 0;
}

// 0x00108814
void DogActor::freePosture()
{
    if (m_posture) {
        g_bedMemory.free(m_posture);
        m_posture = 0;
    }
}
















// 0x00108850: when the last motion is missing, shrinks the table past the
// trailing missing ones.
void DogActor::allocLastMotion()
{
    ASSERT(m_max_motion > 0);
    if (m_motion_data[m_max_motion - 1].m_i3m_root == 0) {
        int i;
        for (i = m_max_motion - 2; i >= 0 && m_motion_data[i].m_i3m_root == 0; i--) {
        }
        if (i >= 0) {
            i++;
        }
        allocMotion(i);
    }
}

// 0x001088FC: the frame count of a tag record (an int, or a float's bits).
int DogActor::getTagNumFrame(const DogMotionTag *theTag)
{
    if (!theTag) {
        return 0;
    }
    int v = theTag->m_numframe;
    if (v & ~0x7FF) {
        return (int)*(float *)&v;
    }
    return v;
}

// 0x0010893C: its type, stored the same way.
int DogActor::getTagType(const DogMotionTag *theTag)
{
    if (!theTag) {
        return 0;
    }
    int v = theTag->m_type;
    if (v & ~0xFF) {
        return (int)*(float *)&v;
    }
    return v;
}
























// 0x0010897C: floats per frame for each type.
int DogActor::getTagSize(const DogMotionTag *theTag)
{
    if (!theTag) {
        return 0;
    }
    int size = 0;
    switch (getTagType(theTag)) {
    case 1:
        size = 6;
        break;
    case 2:
    case 18:
        size = 2;
        break;
    case 3:
    case 19:
        size = 3;
        break;
    case 0:
    case 4:
    case 20:
        size = 4;
        break;
    case 5:
    case 6:
    case 21:
        size = 1;
        break;
    default:
        ASSERT(0);
        break;
    }
    return size;
}







// 0x00108A14: frame theFrame of a tag record, as a vector.
void DogActor::getTagVector(const DogMotionTag *theTag, float *theOut, int theFrame)
{
    if (!theTag) {
        theOut[0] = theOut[1] = theOut[2] = 0.0f;
        theOut[3] = 1.0f;
        return;
    }
    const float *v = theTag->m_data + theFrame * getTagSize(theTag);
    switch (getTagType(theTag)) {
    case 0:
        ASSERT(0);
        break;
    case 1:
        vecSet(theOut, v[4], v[2], v[5], v[3]);
        break;
    case 2:
    case 18:
        vecSet(theOut, 0.0f, v[0], 0.0f, v[1]);
        break;
    case 3:
    case 19:
        vecSet(theOut, v[0], v[1], v[2], 0.0f);
        break;
    case 4:
    case 20:
        vecSet(theOut, v[0], v[1], v[2], v[3]);
        break;
    case 5:
    case 21:
        vecSet(theOut, 0.0f, v[0], 0.0f, 0.0f);
        break;
    case 6:
        vecSet(theOut, 0.0f, 0.0f, 0.0f, v[0]);
        break;
    default:
        ASSERT(0);
        break;
    }
}




// 0x00108BB0: frame theFrame of a tag record, as one float.
float DogActor::getTagFloat(const DogMotionTag *theTag, int theFrame)
{
    if (!theTag) {
        return 0.0f;
    }
    const float *v = theTag->m_data + theFrame * getTagSize(theTag);
    switch (getTagType(theTag)) {
    case 0:
        ASSERT(0);
        break;
    case 2:
    case 18:
        return v[1];
    case 1:
    case 4:
    case 20:
        return v[3];
    case 3:
    case 5:
    case 19:
    case 21:
        break;
    case 6:
        return v[0];
    default:



        ASSERT(0);
        break;
    }
    return 0.0f;
}




























// 0x00108C90: the main motion's aux track at frame theTime, interpolated
// between frames. Outside the track the time wraps around once and the
// track's displacement over a loop is added (loopflag -1 or 1). Returns 0
// without a track, 1, or 2 when it wrapped.
int DogActor::getAuxAt(DogVector &theResult, float theTime)
{
    const DogMotionTag *tag = getMotionAuxData(m_motion_now.getMainMotionNo());
    if (!tag) {
        theResult.set(0.0f, 0.0f, 0.0f, 0.0f);
        return 0;
    }
    int size = getTagSize(tag);
    int numframe = getTagNumFrame(tag);
    int type = getTagType(tag);
    float t = theTime;
    int loopflag = 0;
    if (t == 0.0f) {
        getTagVector(tag, (float *)&theResult, 0);
        return 1;
    }
    if (t < 0.0f) {
        loopflag = -1;
        t += numframe - 1;
    } else if (t >= numframe - 1) {
        t -= numframe - 1;
        loopflag = 1;
    }
    int fr = vu0FTOI15(t);
    int frno = fr >> 15;
    int frfr = fr & 0x7FFF;
    if (frno == numframe - 1) {
        ASSERT(frfr == 0);
        getTagVector(tag, (float *)&theResult, frno);
    } else {
        float r = frfr * (1.0f / 32768.0f);
        float r1 = 1.0f - r;
        const float *v = tag->m_data + frno * size;




        ASSERT(frno <= numframe-2);
        float work[6];
        for (int i = 0; i < size; i++) {
            work[i] = v[i] * r1 + v[i + size] * r;
        }
        const float *end = tag->m_data + (numframe - 1) * size;
        switch (type) {
        case 1:
            theResult.m_x = work[4];
            theResult.m_y = work[2];
            theResult.m_z = work[5];
            theResult.m_w = work[3];
            if (loopflag) {
                float f = loopflag;
                theResult.m_x = work[4] + (end[4] - tag->m_data[4]) * f;
                theResult.m_y = work[2] + (end[2] - tag->m_data[2]) * f;
                theResult.m_z = work[5] + (end[5] - tag->m_data[5]) * f;
                theResult.m_w = work[3] + (end[3] - tag->m_data[3]) * f;
            }
            break;
        case 2:
        case 18:
            theResult.m_x = 0.0f;
            theResult.m_y = work[0];
            theResult.m_z = 0.0f;
            theResult.m_w = work[1];
            if (loopflag) {
                float f = loopflag;
                theResult.m_y = work[0] + (end[0] - tag->m_data[0]) * f;
                theResult.m_w = work[1] + (end[1] - tag->m_data[1]) * f;
            }
            break;
        case 3:
        case 19:
            theResult.m_x = work[0];
            theResult.m_y = work[1];
            theResult.m_z = work[2];
            theResult.m_w = 0.0f;
            if (loopflag) {
                float f = loopflag;
                theResult.m_x = work[0] + (end[0] - tag->m_data[0]) * f;
                theResult.m_y = work[1] + (end[1] - tag->m_data[1]) * f;
                theResult.m_z = work[2] + (end[2] - tag->m_data[2]) * f;
            }
            break;
        case 4:
        case 20:
            theResult.m_x = work[0];
            theResult.m_y = work[1];
            theResult.m_z = work[2];
            theResult.m_w = work[3];
            if (loopflag) {

















                ASSERT(loopflag == 1);
                float dw = end[3] - tag->m_data[3];
                vecTurnY((float *)&theResult, dw);
                theResult.m_x += end[0] - tag->m_data[0];
                theResult.m_y += end[1] - tag->m_data[1];
                theResult.m_z += end[2] - tag->m_data[2];
                theResult.m_w += dw;
            }
            break;
        case 5:
        case 21:
            theResult.m_x = 0.0f;
            theResult.m_y = work[0];
            theResult.m_z = 0.0f;
            theResult.m_w = 0.0f;
            if (loopflag) {
                float f = loopflag;
                theResult.m_y = work[0] + (end[0] - tag->m_data[0]) * f;
            }
            break;
        case 6:
            theResult.m_x = 0.0f;
            theResult.m_y = 0.0f;
            theResult.m_z = 0.0f;
            theResult.m_w = work[0];
            if (loopflag) {
                float f = loopflag;
                theResult.m_w = work[0] + (end[0] - tag->m_data[0]) * f;
            }
            break;
        case 0:










            ASSERT(0);
            break;
        default:
            ASSERT(0);
            break;
        }
    }
    if (theResult.m_w < -DOG_PI) {
        theResult.m_w += DOG_PI2;
    }
    if (theResult.m_w >= DOG_PI) {
        theResult.m_w -= DOG_PI2;
    }









    ASSERT((theResult.m_w >= -DOG_PI) && (theResult.m_w < DOG_PI));
    return loopflag ? 2 : 1;
}

// 0x00109284: the last frame of the main motion's aux track.
void DogActor::getAuxLast(DogVector &theResult)
{
    const DogMotionTag *tag = getMotionAuxData(m_motion_now.getMainMotionNo());
    if (!tag) {
        theResult.set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    getTagVector(tag, (float *)&theResult, getTagNumFrame(tag) - 1);
}

// 0x00109348: the change of the main motion's aux track from frame theFrom
// to theTo (the height only for tracks that have it); theAbs (optional)
// gets the value at theTo and *theTurn the turn added by a loop in between.
// Returns 0 without a track, 2 when the motion looped, else 1.
int DogActor::getAuxMove(float theFrom, float theTo, DogVector &theResult, float *theTurn, DogVector *theAbs)
{
    DogMotionBlend *blend = &m_motion_now;
    const DogMotionTag *tag = getMotionAuxData(blend->getMainMotionNo());
    if (tag) {
        int loop = m_motion_flag[0] & 7;
        if ((loop & 1) == 0) {
            float last = getTagNumFrame(tag) - 1;
            if (theFrom > last) {
                theFrom = last;
            }
            if (theTo > last) {
                theTo = last;
            }
        }
        DogVector from;
        getAuxAt(from, theFrom);
        getAuxAt(theResult, theTo);
        if (theAbs) {
            *theAbs = theResult;
        }
        theResult.m_x -= from.m_x;
        theResult.m_y -= from.m_y;
        theResult.m_z -= from.m_z;
        theResult.m_w -= from.m_w;
        if (!(getTagType(tag) & 0x10)) {
            theResult.m_y = 0.0f;
        } else {
            DogVector base;
            getAuxAt(base, 0.0f);
            if (theAbs) {
                theAbs->m_y = base.m_y;
            }
        }
        *theTurn = 0.0f;
        if (loop & 1) {
            float speed = blend->m_main.m_speed;
            int numframe = getTagNumFrame(tag);
            float turn = getTagFloat(tag, numframe - 1);
            if (speed > 0.0f) {
                float last = numframe - 1.0f;
                if ((theFrom < last && last <= theTo) || (theFrom >= 0.0f && theTo >= 0.0f && theTo < theFrom)) {
                    *theTurn = turn;
                    return 2;
                }
            } else if (speed < 0.0f) {
                if (theFrom >= 0.0f && theTo < 0.0f) {
                    *theTurn = -turn;
                    return 2;
                }
            }
        }
        return 1;
    }
    *theTurn = 0.0f;
    theResult.m_x = theResult.m_y = theResult.m_z = *theTurn;
    theResult.m_w = 1.0f;
    return 0;
}

// 0x00109634: the length of the main motion's aux track in frames (0
// without one); theLast (optional) gets its last frame.
int DogActor::getAuxLength(float *theLast)
{
    const DogMotionTag *tag = getMotionAuxData(m_motion_now.getMainMotionNo());
    if (!tag) {
        if (theLast) {
            theLast[0] = theLast[1] = theLast[2] = 0.0f;
            theLast[3] = 1.0f;
        }
        return 0;
    }
    int numframe = getTagNumFrame(tag);
    if (theLast) {
        getTagVector(tag, theLast, numframe - 1);
    }
    return numframe;
}

// 0x00109714
void DogActor::init()
{
    DogModel::init();
    getSubMode()->m_step = -1;
    getSubMode()->m_mode = -1;
    m_id = -1;
    m_pack_top = 0;
    m_packIdx = 0;
    m_max_motion = 0;
    m_motion_data = 0;
    m_flag_motion_data = -1;
    m_posture = 0;
    m_assign_tbl = 0;
    m_interpolation = 0;
    m_motion_now.setMotionTable(0, 0);
    m_motion_old.setMotionTable(0, 0);
    m_control_node = -1;
    m_control_node_flg = 0;
    clearNodeScale();
    m_trans_ofs_y_save = m_rot_ofs_y = 0.0f;
    m_motion_flag[1] = -1;
    int i;
    for (i = 0; i < 4; i++) {
        m_pack_motion[i] = 0;
    }
    m_motion_cmd_idx = -1;
    for (i = 0; i < 8; i++) {
        m_motion_cmd[i] = -1;
    }
    m_rot_y_aar = 0.0f;
    m_unk454 = 0;
    m_attn_mul[0] = m_attn_mul[1] = m_attn_mul[2] = m_attn_mul[3] = 1.0f;
    m_attn_add[0] = m_attn_add[1] = m_attn_add[2] = m_attn_add[3] = m_rot_y_aar;
    m_unk4C0 = 0.1f;
    m_unk4C4 = 1;
    m_unk4C5 = 1;
}













































































































// 0x00109860: resizes the motion table to theN entries (new ones empty).
void DogActor::allocMotion(int theN)
{
    int i;
    ASSERT(theN >= 0);
    if (m_max_motion < theN) {
        DogMotionData *p = (DogMotionData *)g_bedMemory.alloc(theN * sizeof(DogMotionData), -1);






        ASSERT(p);
        if (m_motion_data) {



            ASSERT(m_max_motion != 0);
            memcpy(p, m_motion_data, m_max_motion * sizeof(DogMotionData));
            g_bedMemory.free(m_motion_data);
            m_motion_data = 0;
        }
        for (i = m_max_motion; i < theN; i++) {
            p[i].m_i3m_root = 0;
            p[i].m_aux_data = 0;
            p[i].m_packId = -1;
            p[i].m_id = -1;
            p[i].m_name = 0;
        }
        m_motion_data = p;
        m_max_motion = theN;
    } else if (theN < m_max_motion) {











        ASSERT(m_motion_data);
        for (i = theN; i < m_max_motion; i++) {
            if (m_flag_motion_data == FLAG_MOTION_EACH && m_motion_data[i].m_i3m_root) {
                g_bedMemory.free(m_motion_data[i].m_i3m_root);
            }
            m_motion_data[i].m_i3m_root = 0;
            m_motion_data[i].m_aux_data = 0;
            m_motion_data[i].m_packId = -1;
            m_motion_data[i].m_id = -1;
            m_motion_data[i].m_name = 0;
        }
        if (theN > 0) {
            DogMotionData *p = (DogMotionData *)g_bedMemory.alloc(theN * sizeof(DogMotionData), -1);








            ASSERT(p);
            memcpy(p, m_motion_data, theN * sizeof(DogMotionData));
            g_bedMemory.free(m_motion_data);
            m_motion_data = p;
        } else {
            m_flag_motion_data = -1;
            g_bedMemory.free(m_motion_data);
            m_motion_data = 0;
        }
        m_max_motion = theN;
    } else {
        return;
    }
    m_motion_now.setMotionTable(m_motion_data, m_max_motion);
    m_motion_old.setMotionTable(m_motion_data, m_max_motion);











    ASSERT(m_max_motion > 0);
}

// 0x00109B48: frees the motion table.
void DogActor::freeMotionTable()
{
    if (m_motion_data) {
        g_bedMemory.free(m_motion_data);
        m_motion_data = 0;
    }
    m_max_motion = 0;
}


































// 0x00109B88: unloads the motions of group theId (1-3) and stops whatever
// played them.
void DogActor::unloadMotions(int theId)
{
    if (theId > 0) {
        ASSERT(theId >= 0 && theId < (4));
        if (m_flag_motion_data == FLAG_MOTION_EACH) {
            for (int i = m_max_motion - 1; i >= 0; i--) {
                DogMotionData *pm = &m_motion_data[i];
                if (pm->m_packId == theId) {





                    ASSERT(pm->m_i3m_root);
                    g_bedMemory.free(pm->m_i3m_root);
                    pm->m_i3m_root = 0;
                    pm->m_name = 0;
                    pm->m_id = -1;
                    pm->m_packId = -1;
                }
            }
        } else if (m_flag_motion_data == FLAG_MOTION_PACK && m_pack_motion[theId]) {
            for (int i = m_max_motion - 1; i >= 0; i--) {
                DogMotionData *pm = &m_motion_data[i];
                if (pm->m_packId == theId) {









                    ASSERT(pm->m_i3m_root);
                    pm->m_name = 0;
                    pm->m_i3m_root = 0;
                    pm->m_id = -1;
                    pm->m_packId = -1;
                }
            }
            g_bedMemory.free(m_pack_motion[theId]);
            m_pack_motion[theId] = 0;
            if (!m_motion_data[m_motion_now.getMainMotionNo()].m_i3m_root) {
                m_motion_now.setMainMotionNo(-1);
            }
            for (int n = 0; n < 4; n++) {
                int no = getMotionNoSub(n);
                if (no > 0 && !m_motion_data[no].m_i3m_root) {
                    m_motion_now.setSubMotionNo(n, -1);
                }
            }
        }
        if (m_max_motion > 0 && !m_motion_data[m_max_motion - 1].m_i3m_root) {
            allocLastMotion();
        }
    }
}

// 0x00109DEC: unloads the current motion group.
void DogActor::unloadLastMotions()
{
    if (m_packIdx > 0) {
        unloadMotions(m_packIdx);
        m_packIdx = -1;
    }
}

// 0x00109E28: frees all motions, buffers and the model's own data.
void DogActor::freeAll(int theAll)
{
    for (int i = 0; i < 4; i++) {
        unloadMotions(i);
    }
    if (m_motion_data) {
        g_bedMemory.free(m_motion_data);
        m_motion_data = 0;
    }
    if (m_posture) {
        g_bedMemory.free(m_posture);
        m_posture = 0;
    }
    DogModel::vfunc06(1);
    if (m_pack_top) {
        g_bedMemory.free(m_pack_top);
        m_pack_top = 0;
    }
}












































































































// 0x00109ED0: releases the model. A copy releases its own buffers and
// drops a reference to its original; an original is freed when the last
// reference goes (until then only marked).
void DogActor::release(int theAll)
{
    if (m_original) {
        for (int i = 1; i < 4; i++) {
            ASSERT(m_pack_motion[i] == __null);
        }
        ((DogActor *)m_original)->releaseOriginal(theAll);
        freeMotionTable();
        freePosture();
        freeMatrices();
    } else {
        if (decRefCount() > 0) {
            m_hide = 1;
            return;
        }
        freeAll(theAll);
    }
    init();
}
































// 0x00109FB4: drops a reference to this original; frees it with the last.
void DogActor::releaseOriginal(int theAll)
{
    ASSERT(m_original == __null);
    if (decRefCount() <= 0) {
        freeAll(theAll);
        init();
    }
}

// 0x0010A038: moves the model by theMove and sets its rotation.
void DogActor::moveBy(const DogVector &theMove, float theRot, float theAar)
{
    DogVector *pos = &m_pos;
    pos->m_x += theMove.m_x;
    pos->m_y += theMove.m_y;
    pos->m_z += theMove.m_z;
    pos->m_w = 1.0f;
    m_offsetPos.m_y = theRot;
    m_offsetPos.m_w = 1.0f;
    m_dirty = 1;
    m_rot_y_aar = theAar;
}











// 0x0010A090: moves the model by theMove and turns it to theAar, minus the
// aux track's turn at the current frame.
void DogActor::moveByAndTurn(const DogVector &theMove, float theRot, float theAar)
{
    DogVector *pos = &m_pos;
    pos->m_x += theMove.m_x;
    pos->m_y += theMove.m_y;
    pos->m_z += theMove.m_z;
    pos->m_w = 1.0f;
    m_offsetPos.m_y = theRot;
    m_offsetPos.m_w = 1.0f;
    m_dirty = 1;
    DogVector aux;
    getAuxAt(aux, getMotionFrame() * 2.0f);
    float rot = theAar - aux.m_w;
    angleNormalize(rot);
    m_rot.m_y = rot;
    normalizeRot();
    m_dirty = 1;
    m_base_rot.m_y = rot;
    setRotOffsetY(0.0f);
}

// 0x0010A1C8: moveByAndTurn with a position instead of a move.
void DogActor::moveToAndTurn(const DogVector &thePos, float theRot, float theAar)
{
    m_pos = thePos;
    m_offsetPos.m_y = theRot;
    m_offsetPos.m_w = 1.0f;
    m_dirty = 1;
    DogVector aux;
    getAuxAt(aux, getMotionFrame() * 2.0f);
    float rot = theAar - aux.m_w;
    angleNormalize(rot);
    m_rot.m_y = rot;
    normalizeRot();
    m_dirty = 1;
    m_base_rot.m_y = rot;
    setRotOffsetY(0.0f);
}

// 0x0010A2D0: the model's position and rotation with the main motion's aux
// track applied at the current frame.
void DogActor::getMotionPosRot(DogVector &thePos, DogVector &theRot)
{
    const DogMotionTag *tag = getMotionAuxData(m_motion_now.getMainMotionNo());
    if (tag) {
        float t = getMotionFrame() * 2.0f;
        if (t >= 0.0f) {
            getAuxAt(thePos, t);
            DogVector base = m_base_rot;
            theRot.set(0.0f + base.m_x, thePos.m_w + base.m_y, 0.0f + base.m_z, 1.0f);
            if (theRot.m_y <= -DOG_PI) {
                theRot.m_y += DOG_PI2;
            } else if (theRot.m_y > DOG_PI) {
                theRot.m_y -= DOG_PI2;
            }
            thePos = m_pos;
        } else {
            thePos = m_aux_pos;
            theRot = m_base_rot;
        }
    } else {
        thePos = m_pos;
        theRot = m_rot;
    }
}

// 0x0010A448: the model's rotation with the aux track's turn at the current
// frame.
void DogActor::getMotionRot(DogVector &theRot)
{
    const DogMotionTag *tag = getMotionAuxData(m_motion_now.getMainMotionNo());
    if (tag) {
        theRot = m_base_rot;
        float t = getMotionFrame() * 2.0f;
        if (t >= 0.0f) {
            DogVector aux;
            getAuxAt(aux, t);
            theRot.m_y += aux.m_w;
            if (theRot.m_y < -DOG_PI) {
                theRot.m_y += DOG_PI2;
            }
            if (theRot.m_y >= DOG_PI) {
                theRot.m_y -= DOG_PI2;
            }
        }
    } else {
        theRot = m_rot;
    }
}










































































































































// 0x0010A584: the turn of the main motion's aux track at the current frame.
float DogActor::getAuxTurnNow()
{
    if (isBlending()) {
        return -m_rot_offset.m_y;
    }
    float t = getMotionFrame() * 2.0f;
    if (t >= 0.0f) {
        DogVector v;
        getAuxAt(v, t);
        ASSERT((v.m_w >= -DOG_PI) && (v.m_w < DOG_PI));
        return v.m_w;
    }
    return 0.0f;
}










// 0x0010A650: the model's current rotation around y.
float DogActor::getCurRotY()
{
    if (isBlending()) {
        return m_rot.m_y;
    }
    float rot;
    const DogMotionTag *tag = getMotionAuxData(m_motion_now.getMainMotionNo());
    if (tag) {
        rot = m_base_rot.m_y + m_rot_offset.m_y;
        ASSERT((m_base_rot.m_y >= -DOG_PI) && (m_base_rot.m_y < DOG_PI));
        ASSERT((m_rot_offset.m_y >= -DOG_PI) && (m_rot_offset.m_y < DOG_PI));
        if (rot < -DOG_PI) {
            rot += DOG_PI2;
        } else if (rot >= DOG_PI) {
            rot -= DOG_PI2;
        }
        rot += getAuxTurnNow();
    } else {
        rot = m_rot.m_y;
    }
    if (rot < -DOG_PI) {
        rot += DOG_PI2;
    } else if (rot >= DOG_PI) {
        rot -= DOG_PI2;
    }
    return rot;
}

// 0x0010A834: is a sub mode set?
int DogActor::isMotionRunning()
{
    return getSubMode()->m_mode != 0;
}

// 0x0010A840: walks the motion table and does nothing (a debug dump, emptied).
void DogActor::func_0010A840()
{
    int n = m_max_motion;
    for (int i = 0; i < n; i++) {
    }
}

// 0x0010A874: the motion with id theId, or -1.
int DogActor::getMotionNoByID(int theId)
{
    for (int i = 0; i < m_max_motion; i++) {
        if (m_motion_data[i].m_id == theId) {
            return i;
        }
    }
    return -1;
}














































// 0x0010A8B8: the motion named theName (after the prefix up to '_', any
// case; the name may go on with '+', '*' or "__"), or -1.
int DogActor::getMotionNoByName(const char *theName)
{
    ASSERT(theName);
    for (int i = 0; i < m_max_motion; i++) {
        const char *p = m_motion_data[i].m_name;
        if (!p) {
            continue;
        }
        while (*p != '_') {
            if (*p == '\0') {
                goto notfound;
            }
            p++;
        }
        p++;
        const char *q = theName;
        while (toupper(*q) == toupper(*p)) {
            q++;
            p++;
            if (*q == '\0') {
                break;
            }
        }
        if (*q != '\0') {
            continue;
        }
        if (*p == '\0' || *p == '+' || *p == '*' || (*p == '_' && p[1] == '_')) {
            return i;
        }
    }
notfound:
    return -1;
}

// 0x0010AA5C: the id of the motion named theName (as getMotionNoByName), or -1.
int DogActor::getMotionIDByName(const char *theName)
{
    int no = getMotionNoByName(theName);
    if (no < 0) {
        return -1;
    }
    return m_motion_data[no].m_id;
}




























// 0x0010AA9C: the motion whose full name is theName, or -1.
int DogActor::getMotionNoByFullName(const char *theName)
{
    ASSERT(theName);
    for (int i = 0; i < m_max_motion; i++) {
        if (m_motion_data[i].m_name && strcmp(m_motion_data[i].m_name, theName) == 0) {
            return i;
        }
    }
    return -1;
}













// 0x0010AB40: the id of the motion whose full name is theName, or -1.
int DogActor::getMotionIDByFullName(const char *theName)
{
    ASSERT(theName);
    for (int i = 0; i < m_max_motion; i++) {
        if (m_motion_data[i].m_name && strcmp(m_motion_data[i].m_name, theName) == 0) {
            return m_motion_data[i].m_id;
        }
    }
    return -1;
}













// 0x0010ABF4: sets the motion command list.
void DogActor::setMotionCmd(const int *theCmd, int theLength)
{
    ASSERT(theCmd);
    ASSERT(theLength > 0 && theLength <= DOG_MAX_MOTION_CMD);
    for (int i = 0; i < theLength; i++) {
        m_motion_cmd[i] = theCmd[i];
    }
    m_motion_cmd_idx = 0;
}

// 0x0010AC98: takes the current motion's offsets into the model's base
// position and rotation.
void DogActor::bakeMotionOffset()
{
    saveBlendOffset();
    m_rot.m_y = getCurRotY();
    normalizeRot();
    m_dirty = 1;
    m_rot_offset.set(0.0f, 0.0f, 0.0f, 1.0f);
    m_dirty = 1;
    getMotionPosRot(m_aux_pos, m_base_rot);
}

















// 0x0010AD0C: sets the interpolation time for motion theN: theFrame, or
// the motion's link time when negative.
void DogActor::setLinkFrames(int theN, int theFrame)
{
    ASSERT(m_max_motion > 0);
    ASSERT(theN >= 0 && theN < m_max_motion);
    int frame;
    if (theFrame >= 0) {
        frame = theFrame;
    } else {
        int *link = m_motion_now.getLinkData(theN);
        frame = link ? *link : 0;
    }
    setInterpolation(frame);
}

// 0x0010AE10: puts the main motion at its start, or at its end (motion
// theID's length) when m_motion_speed0 is negative.
void DogActor::rewindMotion(int theID)
{
    if (m_motion_speed0 >= 0.0f) {
        m_motion_now.setMainTime(0.0f);
    } else {
        m_motion_now.setMainTime(getMotionLength(theID));
    }
}

// 0x0010AE58: restarts the sub mode for a new motion (bit 1: interpolated,
// bit 0: at once or with flag 0x40; bit 3 is kept).
void DogActor::startMotionMode()
{
    int mode = getSubMode()->m_mode & 8;
    if (m_interpolation > 0) {
        mode |= 2;
        if (m_motion_flag[0] & 0x40) {
            mode |= 1;
        }
    } else {
        mode |= 1;
    }
    mode |= 4;
    getSubMode()->m_step = 0;
    getSubMode()->m_mode = mode;
}





































// 0x0010AE90: makes motion theN the main one.
void DogActor::changeMainMotion(int theN, int theUnused)
{
    ASSERT(m_max_motion > 0);
    ASSERT(theN >= 0 && theN < m_max_motion);
    m_motion_now.m_main.m_no = theN;
    startMotionMode();
}

// 0x0010AF18: plays the motion with id theID as the main one, at theSpeed
// frames per tick (flag 0x80 or a negative speed: from its end). Unless
// the sub mode keeps it (bit 2), the old motion is saved for blending and
// the model takes the motion's start offset. theInterp < 0: the motion's
// own link time. Returns the motion's index, or -1.
int DogActor::playMotion(int theID, int theFlag, float theSpeed, int theLoop, int theInterp)
{
    ASSERT(m_max_motion > 0);
    int mode = getSubMode()->m_mode;
    int no = getMotionNoByID(theID);
    if (no >= 0 && no < m_max_motion) {
        if (m_motion_data[no].m_i3m_root) {
            int keep = mode & 4;
            if (!keep) {
                saveBlendMotion();
            }
            m_motion_now.setMain(no, theSpeed);
            if ((theFlag & 0x80) || theSpeed < 0.0f) {
                m_motion_now.setMainTime(getMotionLength(no));
            }
            if (theInterp >= 0) {
                setInterpolation(theInterp);
            } else {
                int *link = m_motion_now.getLinkData(no);
                if (link) {
                    setInterpolation(*link);
                }
            }
            if (!keep && m_interpolation <= 0) {
                DogVector aux;
                getAuxAt(aux, 0.0f);
                m_offsetPos.m_w = 1.0f;
                m_offsetPos.m_y = aux.m_y;
                m_dirty = 1;
            }
            int flag = theFlag;
            if (m_motion_now.getUnk10(no) && m_interpolation > 0) {
                flag |= 0x40;
            }
            m_motion_flag[0] = flag;
            m_motion_flag[1] = theLoop;
            startMotionMode();
            return no;
        }
    }
    return -1;
}





















































// 0x0010B1B0: plays motion theNo (an id, as playMotion) unless, with
// flag 4, it or theNext already plays: then only the speed changes and it
// returns -1. Otherwise the model first takes the old motion's offsets.
int DogActor::changeMotion(int theNo, int theFlag, float theSpeed, int theNext, int theInterp)
{
    ASSERT(theNo >= 0);
    if (theFlag & 4) {
        int no = getMotionNoByID(theNo);
        if (m_motion_now.getMainMotionNo() == no) {
            m_motion_now.setMainSpeed(theSpeed);
            return -1;
        }
        if (theNext >= 0) {
            no = getMotionNoByID(theNext);
            if (m_motion_now.getMainMotionNo() == no) {
                m_motion_now.setMainSpeed(theSpeed);
                return -1;
            }
        }
    }
    if (!(getSubMode()->m_mode & 4)) {
        saveBlendOffset();
        float rot = getCurRotY();
        m_rot.m_y = rot;
        normalizeRot();
        m_dirty = 1;
        setBaseRotY(rot);
        setRotOffset(0.0f, 0.0f, 0.0f);
    }
    playMotion(theNo, theFlag, theSpeed, -1, theInterp);
    m_motion_flag[1] = theNext;
    return theNo;
}




















































// 0x0010B328: plays the motion with id theID as sub motion theSub over the
// nodes named in theNodes (null-terminated); their pose is copied as the
// blend start. theID < 0 stops the sub motion. Returns the motion's index,
// -1 when stopped, -2 without such a motion, -3 when it is not loaded.
int DogActor::playSubMotionByID(int theSub, int theID, const char **theNodes)
{
    if (theID < 0) {
        m_motion_now.setSubMotion(theSub, -1);
        return -1;
    }
    int n = getMotionNoByID(theID);
    if (n < 0 || n >= m_max_motion) {
        return -2;
    }
    if (!m_motion_data[n].m_i3m_root) {
        return -3;
    }
    for (int i = 0; i < 4; i++) {
        m_motion_now.m_sub[theSub].m_mask[i] = 0;
    }
    for (const char **p = theNodes; *p; p++) {
        int i = i3mGetNodeIndexByName(n, *p);
        ASSERT(i >= 0);
        m_motion_now.m_sub[theSub].m_mask[i / 32] |= 1 << SHIFT_COUNT(i);
        m_posture_old[i] = m_posture[i];
    }
    m_motion_now.setSubMotion(theSub, n);
    return n;
}






























// 0x0010B620: playSubMotionByID with the motion named theName (as
// getMotionNoByName); a null name stops the sub motion.
int DogActor::playSubMotionByName(int theSub, const char *theName, const char **theNodes)
{
    if (!theName) {
        m_motion_now.setSubMotion(theSub, -1);
        return -1;
    }
    int n = getMotionNoByName(theName);
    if (n < 0 || n >= m_max_motion) {
        return -2;
    }
    if (!m_motion_data[n].m_i3m_root) {
        return -3;
    }
    for (int i = 0; i < 4; i++) {
        m_motion_now.m_sub[theSub].m_mask[i] = 0;
    }
    for (const char **p = theNodes; *p; p++) {
        int i = i3mGetNodeIndexByName(n, *p);
        ASSERT(i >= 0);
        m_motion_now.m_sub[theSub].m_mask[i / 32] |= 1 << SHIFT_COUNT(i);
        m_posture_old[i] = m_posture[i];
    }
    m_motion_now.setSubMotion(theSub, n);
    return n;
}

// 0x0010B918: puts sub motion n at theRatio of its length.
void DogActor::setSubMotionRatio(int n, float theRatio)
{
    float t = getMaxTime0(getMotionNoSub(n));
    m_motion_now.setSubRatio(n, theRatio, t * theRatio);
}
















// 0x0010BA20: where sub motion theS stops, as a ratio of its length.
void DogActor::setSubMotionStop(int theS, float theR)
{
    ASSERT(theS >= 0);
    ASSERT(theR >= 0.0f && theR <= 1.0f);
    m_motion_now.m_sub[theS].m_ratio = theR;
}



// 0x0010BAC4: DogMotionBlend::setSub for sub motion theS.
void DogActor::setSubMotionBlend(int theS, float theR, int theTime)
{
    ASSERT(theS >= 0);
    ASSERT(theR >= 0.0f && theR <= 1.0f);
    ASSERT(theTime >= 0.0f && theTime <= 1000);
    m_motion_now.setSub(theS, theR, theTime);
}

// 0x0010BBAC: how far sub motion n has played, as a ratio of its length.
float DogActor::getSubMotionRatio(int n)
{
    float len = getMaxTime0(getMotionNoSub(n));
    if (len <= 0.0f) {
        return 0.0f;
    }
    float t = m_motion_now.m_sub[n].m_time;
    if (t <= 0.0f) {
        return 0.0f;
    }
    return t / len;
}

// 0x0010BCC8: the event bits of motion theID (an index when above 0xFFFF,
// the main motion when negative) on the frames after theFrom up to theTo,
// wrapping around the end; 0 outside the motion.
int DogActor::getMotionEvents(int theID, float theFrom, float theTo)
{
    int no;
    if (theID < 0) {
        no = m_motion_now.getMainMotionNo();
    } else if (theID <= 0xFFFF) {
        no = getMotionNoByID(theID);
    } else {
        no = theID;
    }
    const DogMotionEvents *tag = getMotionTagData(no);
    if (!tag) {
        return 0;
    }
    int from = vu0FTOI15(theFrom) >> 15;
    int numframe = tag->m_numframe & 0x7FFFFFFF;
    if (from < 0 || from >= numframe) {
        return 0;
    }
    int to = vu0FTOI15(theTo) >> 15;
    if (to < 0 || to >= numframe) {
        return 0;
    }
    if (from == to) {
        return 0;
    }
    int bits = 0;
    int i = from;
    do {
        i++;
        if (i >= numframe) {
            i -= numframe;
        }
        bits |= tag->m_bits[i];
    } while (i != to);
    return bits;
}

// 0x0010BE1C: the main motion's event bits on the current frame.
int DogActor::getMotionEventsNow()
{
    float t = getMotionFrame();
    if (t >= 0.0f) {
        return getMotionEvents(-1, t, t + 1.0f);
    }
    return 0;
}

void func_0010BE78(void) {
}

// 0x0010BE80: advances the motions (DogMotionBlend::update) when a main
// motion plays; 0 otherwise.
int DogActor::stepMotionLoop(float theUnused)
{
    if (m_max_motion <= 0 || m_motion_now.getMainMotionNo() < 0) {
        return 0;
    }
    return m_motion_now.update();
}

// 0x0010BED0: DogMotionBlend::updateOnce when there are motions.
int DogActor::stepMotionOnce(float theUnused)
{
    if (m_max_motion <= 0) {
        return 0;
    }
    return m_motion_now.updateOnce();
}

// 0x0010BF00
void DogActor::setInterpolation(int theFrame)
{
    m_interpolation = theFrame;
}
































































// 0x0010BF08: fills m_assign_tbl for motion theNo: its node count, then the
// model node of each motion node (-1 if the model has none by that name).
// Returns the number of nodes not found.
int DogActor::makeAssignTable(int theNo)
{
    int num = get_nNode(theNo);
    ASSERT(m_assign_tbl);
    short *p = m_assign_tbl;
    int err = 0;
    *p++ = num;
    for (int i = 0; i < num; i++) {
        int node = getNodeIndexByName(getNodeName(theNo, i));
        if (node >= 0) {
            *p++ = node;
        } else {
            *p++ = -1;
            err++;
        }
    }
    return err;
}























// 0x0010C17C: reads file theIndex of the pack file theFileName and adds its
// motions (attachMotionPack) as pack theLevel (the first free one when
// negative); a copy has its original load them and copies the table.
// Returns the pack's index, or -1.
int DogActor::loadMotionPack(const char *theFileName, int theIndex, int theLevel)
{
    char work[0x800 + 0x40];
    DogActor *org = (DogActor *)m_original;
    if (org) {
        theLevel = org->loadMotionPack(theFileName, theIndex, theLevel);
        int n = org->m_max_motion;
        ASSERT(n>=0);
        allocMotion(n);
        if (org->m_motion_data && n > 0) {
            memcpy(m_motion_data, org->m_motion_data, n * sizeof(DogMotionData));
        }
        return theLevel;
    }








    ASSERT(theFileName);
    int lev;
    if (theLevel >= 0) {
        if (m_pack_motion[theLevel]) {
            unloadMotions(theLevel);





            ASSERT(m_pack_motion[theLevel] == __null);
        }
        lev = theLevel;
    } else {
        int i;
        for (i = 0; i < DOG_MAX_PACK_MOTION; i++) {
            if (!m_pack_motion[i]) {
                break;
            }
        }
        lev = i;
    }
    if (lev < 0 || lev >= DOG_MAX_PACK_MOTION) {
        return -1;
    }








    ASSERT(m_pack_motion[lev] == __null);
    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_unk08 = 1;
    req.m_name = theFileName;
    req.m_buf = (void *)(((ADDRESS_INT)work / 64 + 1) * 64);
    req.m_size = 0x800;
    reader.beginRead(&req, 0);
    BedPfh pfh1(req.m_buf);









    ASSERT(pfh1.getFileOffset(0) == (2048));

    ASSERT(theIndex >= 0 && theIndex < pfh1.getNumFile());
    int size = pfh1.getFileSize(theIndex);
    if (size <= 0) {



        ASSERT(0);
        return -1;
    }
    int bytes = (size + 2047) / 2048 * 2048;

    void *p = g_bedMemory.alloc(bytes, __FILE__, __LINE__, 0, 1);
    ASSERT(p != __null);
    ASSERT((((int)p)%64)==0);
    req.m_offset = pfh1.getFileOffset(theIndex);
    req.m_seekMode = 0;
    req.m_buf = p;
    req.m_size = bytes;
    req.m_closeOnEnd = 1;
    reader.beginRead(&req, 0);
    BedPfh pfh2(p);
    if (attachMotionPack(&pfh2, lev) < 0) {
        g_bedMemory.free(p);
        return -1;
    }
    return lev;
}

















// 0x0010C568: adds the motions of a motion pack (thePfh) after the current
// ones, as pack theIndex (the first free one when theIndex is out of
// range). Each file is a motion, or a pack of motion, link table, aux track
// and events. Returns the pack's index; -100 for a copy, -1 or -3 on
// failure.
int DogActor::attachMotionPack(BedPfh *thePfh, int theIndex)
{
    if (m_original) {
        return -100;
    }
    ASSERT(theIndex < (4));
    int i;
    int index;
    if (theIndex >= 0 && theIndex < DOG_MAX_PACK_MOTION) {
        index = theIndex;
    } else {
        for (i = 0; i < DOG_MAX_PACK_MOTION; i++) {
            if (!m_pack_motion[i]) {
                break;
            }
        }
        index = i;
    }
    if (index < 0 || index >= DOG_MAX_PACK_MOTION) {
        return -1;
    }















    ASSERT(m_pack_motion[index] == __null);
    int num = thePfh->getNumFile();
    if (num == 0) {
        return 0;
    }



    ASSERT(num > 0);
    int base = m_max_motion;
    allocMotion(base + num);




    ASSERT(m_flag_motion_data != FLAG_MOTION_EACH);
    m_flag_motion_data = FLAG_MOTION_PACK;
    m_pack_motion[0] = 0;
    m_pack_motion[index] = thePfh->m_top;
    if (thePfh->getFlags() & BEDPFH_USER_DATA) {
        for (i = 0; i < num; i++) {
            int id = thePfh->getUserData(i) & 0xFFF;
            m_motion_data[base + i].m_id = id;
            m_motion_data[base + i].m_linkBlend = id;
            m_motion_data[base + i].m_packId = index;
        }
    } else {
        for (i = 0; i < num; i++) {
            m_motion_data[base + i].m_id = base + i;
            m_motion_data[base + i].m_packId = index;
        }
    }
    char *name = thePfh->m_name;
    for (i = 0; i < num; i++) {
        int m = i + base;
        m_motion_data[m].m_aux_data = 0;
        m_motion_data[m].m_tag_data = 0;
        m_motion_data[m].m_linkFrames = 0;
        m_motion_data[m].m_linkBlend = 0;
        m_motion_data[m].m_name = name;
        if (name) {
            while (*name) {
                name++;
            }
            name++;
        }
        char *file = (char *)thePfh->getFileTop(i);
        if (*(int *)file == BEDPFH_ID) {
            BedPfh pfh(file);
            m_motion_data[m].m_i3m_root = pfh.getFileTop(0);
            int *link = (int *)pfh.getFileTop(1);
            m_motion_data[m].m_linkBlend = *link;
            m_motion_data[m].m_linkFrames = link + 1;
            if (pfh.getNumFile() >= 3) {
                if (pfh.getFileSize(2) > 0) {
                    m_motion_data[m].m_aux_data = (DogMotionTag *)pfh.getFileTop(2);
                }
                if (pfh.getNumFile() >= 4) {
                    if (pfh.getFileSize(3) > 0) {
                        m_motion_data[m].m_tag_data = (DogMotionEvents *)pfh.getFileTop(3);
                    }
                }
            }
        } else {
            m_motion_data[m].m_i3m_root = file;
            int *head = (int *)m_motion_data[m].m_i3m_root;
            if (head[3] != thePfh->getFileSize(i)) {
                char *aux = (char *)head + head[3];
                m_motion_data[m].m_aux_data = (DogMotionTag *)aux;
                int size = getTagNumFrame(m_motion_data[m].m_aux_data) * getTagSize(m_motion_data[m].m_aux_data) + 0x10;
                if (size + head[3] > thePfh->getFileSize(i)) {
                    m_motion_data[m].m_tag_data = (DogMotionEvents *)(aux + size);


























































                    ASSERT(m_motion_data[m].m_tag_data->m_numframe & 0x80000000);
                }
            }
        }
        if (unpack(m)) {
            return -1;
        }
        if (allocPosture(m) < 0) {
            return -3;
        }
    }
    return index;
}















































// 0x0010CD5C: sets the actor up from a pack (thePfh; a copy of it when
// theMode is 2, kept in m_pack_top when theMode > 0): its first file is the
// model (vfunc14), its second, if any, the motions (attachMotionPack).
int DogActor::initPackage(BedPfh *thePfh, void *theTex, int theMode, int theFlag)
{
    reset();
    void *top;
    if (theMode == 2) {
        top = g_bedMemory.alloc(thePfh->getSize(), __FILE__, __LINE__, 0, 1);
        memcpy(top, thePfh->m_top, thePfh->getSize());
    } else {
        top = thePfh->m_top;
    }
    BedPfh pfh;
    pfh.setTop(top);
    if (theMode > 0) {
        m_pack_top = top;
    }
    BedPfh model(pfh.getFileTop(0));
    pfh.getName(0);
    int rrr = vfunc14(theTex, &model, theFlag, 1);

















    ASSERT(rrr>=0);
    initMatrices();
    if (pfh.getNumFile() >= 2) {
        BedPfh motion(pfh.getFileTop(1));
        attachMotionPack(&motion, -1);
    }
    return 0;
}












































































// 0x0010CFFC: makes this actor a copy of theSrc, sharing its original's
// model and motions.
int DogActor::vfunc21(DogActor *theSrc)
{
    init();
    int n = theSrc->m_max_motion;
    ASSERT(n>=0);
    allocMotion(n);
    DogActor *orig = theSrc->m_original ? (DogActor *)theSrc->m_original : theSrc;
    m_load_flag = LOAD_COPY;
    m_original = orig;
    m_id = theSrc->m_id;
    m_i3r_root = orig->m_i3r_root;
    initMatrices();
    if (orig->m_motion_data && n > 0) {
        memcpy(m_motion_data, orig->m_motion_data, n * sizeof(DogMotionData));
        allocPosture(0);
    }
    orig->incRefCount();
    ready();
    return 0;
}














































// 0x0010D0E8: the length in frames of the motion with id theID.
float DogActor::getMotionLength(int theID)
{
    ASSERT(theID >= 0);
    ASSERT(m_motion_data);
    int n = getMotionNoByID(theID);


    ASSERT(n>=0 && n < m_max_motion);
    ASSERT(m_motion_data[n].m_i3m_root);
    return i3mRootGetMotionFrameCount(m_motion_data[n].m_i3m_root);
}

// 0x0010D1D0: plays the motion with id theID. Flag 1: not if it already
// plays (-1); flag 4: from the current frame (flag 8: scaled to the
// motion's length).
int DogActor::playCmdMotion(int theID, int theFlag)
{
    ASSERT(theID >= 0);
    int no = getMotionNoByID(theID);
    int same = (theFlag & 1) && m_motion_now.getMainMotionNo() == no;
    if (same) {
        return -1;
    }
    float t = 0.0f;
    if (theFlag & 4) {
        float now = getMotionTime();
        if (now < t) {
            now = t;
        }
        float len = getMaxTime0(no);
        float newlen = getMotionLength(theID);
        if (theFlag & 8) {
            t = now * newlen / len;
        } else {
            t = now;
            if (newlen < t) {
                t = newlen;
            }
        }
    }
    changeMotion(theID, 0, 0.016666694f, -1, -1);
    if (t != 0.0f) {
        m_motion_now.m_main.m_time = t;
    }
    m_cmd_wait = 1;
    return theID;
}






















// 0x0010D388: runs the motion commands (m_motion_cmd from m_motion_cmd_idx),
// or else the main motion's end (m_motion_flag); then the blend-in offsets
// and the eyes.
void DogActor::updateMotion()
{
    if (m_motion_cmd_idx >= 0) {
        ASSERT(m_motion_cmd_idx < DOG_MAX_MOTION_CMD);
        int loop = 1;
        while (loop) {
            int wait = 0;
            int cmd = m_motion_cmd[m_motion_cmd_idx];
            int op = (cmd >> 28) & 0xF;
            int flags = (cmd >> 22) & 0x3F;
            int p = (cmd >> 12) & 0x3FF;
            int op1 = cmd & 0x3FF;
            if (flags & 1) {
                if (getMotionNoByID(op1) == m_motion_now.getMainMotionNo()) {
                }
            }
            switch (op) {
            case 1:


















                ASSERT(op1 < DOG_MAX_MOTION_CMD);
                m_motion_cmd_idx = op1;
                m_cmd_wait = 0;
                break;
            case 2:
                if (!m_cmd_wait && playCmdMotion(op1, flags) < 0) {
                    goto next;
                }
                wait = 1;
                break;
            case 3:
                if (!m_cmd_wait && playCmdMotion(op1, flags) < 0) {
                    goto next;
                }
                wait = 2;
                break;
            case 4:
                if (!m_cmd_wait) {
                    if (utlRandRange(0, 1000) >= p || playCmdMotion(op1, flags) < 0) {
                        goto next;
                    }
                }
                if (m_cmd_wait == 1) {
                    wait = 1;
                }
                break;
            case 8:
            case 9:
                break;
            default:
                wait = 0;
                break;
            }
            if (wait == 1) {
                loop = 0;
                if ((m_motion_loop_trig = stepMotionOnce(0.0f)) != 0) {
                next:
                    if (flags & 0x20) {
                        ready();
                        m_motion_now.stop();
                    } else {
                        m_cmd_wait = 0;
                        m_motion_cmd_idx++;
















                        ASSERT(m_motion_cmd_idx < DOG_MAX_MOTION_CMD);
                        loop = 1;
                    }
                }
            } else if (wait == 2) {
                loop = 0;
                int r = m_motion_loop_trig = stepMotionLoop(0.0f);
                if (r == 1) {
                    DogVector aux;
                    getAuxLast(aux);
                    if (aux.m_w != 0.0f) {
                        addRotY(aux.m_w);
                        addBaseRotY(aux.m_w);
                        clearRotYAAR();
                    }
                } else if (r == 2) {
                    DogVector aux;
                    getAuxLast(aux);
                    if (aux.m_w != 0.0f) {
                        addRotY(-aux.m_w);
                        addBaseRotY(-aux.m_w);
                        clearRotYAAR();
                    }
                }
            }
        }
    } else {
        DogSubMode *sm = getSubMode();
        if (sm->m_mode & 4) {
            sm->m_step = 0;
            sm->m_mode &= ~4;
        } else if (sm->m_mode & 1) {
            int flag = m_motion_flag[0];
            int loop = flag & 7;
            if (flag & 1) {
                int r = m_motion_loop_trig = stepMotionLoop(0.0f);
                if (r == 1) {
                    DogVector aux;
                    getAuxLast(aux);
                    if (aux.m_w != 0.0f) {
                        addRotY(aux.m_w);
                        addBaseRotY(aux.m_w);
                        clearRotYAAR();
                    }
                } else if (r == 2) {
                    DogVector aux;
                    getAuxLast(aux);
                    if (aux.m_w != 0.0f) {
                        addRotY(-aux.m_w);
                        addBaseRotY(-aux.m_w);
                        clearRotYAAR();
                    }
                }
            } else if ((m_motion_loop_trig = stepMotionOnce(0.0f)) != 0) {
                if (loop == 0) {
                    ready();
                    m_motion_now.stop();
                } else if (flag & 2) {
                    changeMotion(m_motion_flag[1], 1, 0.016666694f, -1, -1);
                    sm->m_mode = 1;
                    sm->m_step = 0;
                    m_motion_flag[1] = -1;
                }
            }
        } else {
            m_motion_loop_trig = 0;
        }
    }
    float y;
    float rot;
    if (getBlendOffset(&y, &rot)) {
        m_offsetPos.m_y = y;
        m_offsetPos.m_w = 1.0f;
        m_dirty = 1;
        setRotOffsetY(rot);
    }
    stepBlink();
}

// 0x0010D9EC: the main motion's frame (sub mode 2: from its step).
float DogActor::getMotionTime()
{
    if (getMode() == 2) {
        return -m_submode.m_step - 1;
    }
    return m_motion_now.m_main.m_time;
}

// 0x0010DA18: the main motion's time ratio (0 in sub mode 2).
float DogActor::getMotionTimeRatio()
{
    if (getSubMode()->m_mode == 2) {
        return 0.0f;
    }
    return m_motion_now.getTimeRatio();
}

// 0x0010DA4C: the main motion's frame at 60 per second (sub mode 2: from
// its step).
float DogActor::getMotionFrame()
{
    if (getMode() == 2) {
        return -m_submode.m_step - 1;
    }
    return m_motion_now.m_main.m_time * 60.0f;
}

// 0x0010DA80: the main motion's frame at 120 per second.
float DogActor::getMotionFrame120()
{
    return m_motion_now.m_main.m_time * 60.0f * 2.0f;
}

// 0x0010DA98: the name of the motion with id theID, or null.
const char *DogActor::getMotionName(int theID)
{
    int n = getMotionNoByID(theID);
    if (n >= 0) {
        return m_motion_data[n].m_name;
    }
    return 0;
}

// 0x0010DAD8: the main motion's speed in frames per 1/60 s; 0 while a
// command list runs and its last command is not reached.
float DogActor::getMotionFrameSpeed()
{
    if (m_poseInterval > 0 && m_poseCount != m_poseInterval - 1) {
        return 0.0f;
    }
    return m_motion_now.m_main.m_speed / 0.016666694f;
}

// 0x0010DB18: the sub mode's step in mode 2, else -1.
int DogActor::getBlendStep()
{
    if (getMode() == 2) {
        return m_submode.m_step;
    }
    return -1;
}

// 0x0010DB38: is bit 1 of the sub mode set?
int DogActor::isBlending()
{
    return (getSubMode()->m_mode >> 1) & 1;
}









































































































// 0x0010DB48: how far the interpolation into the new motion has gone (0 to
// 1): from the motion's link table when its length is m_interpolation,
// else linear; 1 when not interpolating.
float DogActor::getBlendRatio()
{
    if (getMode() < 0) {
        return 1.0f;
    }
    if (!(getMode() & 2)) {
        return 1.0f;
    }
    ASSERT(m_interpolation > 0);
    int no = m_motion_now.getMainMotionNo();
    if (no >= 0) {
        int *link = m_motion_now.getLinkData(no);
        if (link && link[0] == m_interpolation && m_submode.m_step >= 0) {
            return link[1 + m_submode.m_step] / 100.0f;
        }
    }











    ASSERT(m_interpolation > 0);
    float r = (m_submode.m_step + 1) / (float)m_interpolation;
    if (r < 0.0f) { r = 0.0f; }
    else if (r > 1.0f) { r = 1.0f; }
    ASSERT(0.0f <= r && r <= 1.0f);
    return r;
}








// 0x0010DD30: getBlendRatio for node theNode, which a sub motion may
// already weigh down.
float DogActor::getNodeBlendRatio(int theNode)
{
    ASSERT(theNode >= 0 && theNode <= (int)(((int)(sizeof(int)*8))*4));
    float w = m_motion_now.getNodeWeight(theNode);
    if (w < 1.0f) {
        return w;
    }
    if (getMode() < 0) {
        return 1.0f;
    }
    if (!(getMode() & 2)) {
        return 1.0f;
    }

    ASSERT(m_interpolation > 0);
    int no = m_motion_now.getMainMotionNo();
    if (no >= 0) {
        int *link = m_motion_now.getLinkData(no);
        if (link && link[0] == m_interpolation && m_submode.m_step >= 0) {
            return link[1 + m_submode.m_step] / 100.0f;
        }
    }












    ASSERT(m_interpolation > 0);
    float r = (m_submode.m_step + 1) / (float)m_interpolation;
    if (r < 0.0f) { r = 0.0f; }
    else if (r > 1.0f) { r = 1.0f; }
    ASSERT(0.0f <= r && r <= 1.0f);
    return r;
}

// 0x0010DF54: the pose of the current frame: the motions, blended per node
// from the saved pose while interpolating, the control node's turn, then
// the node matrices (scaled nodes too). Returns 0 without a motion.
// The first loop keeps i++ at the bottom (i in $s2, the pose pointer in
// $s3). The call is declared with one argument so the compiler leaves $a1
// to the explicit node-index move and schedules $a0 = this in the delay
// slot; the strength-reduced offset keeps the preheader in the game's
// order. Tried: while/do loops, ++i, one i, continue, pointers, helpers.

int DogActor::blendPosture(int theStep)
{
    if (m_motion_now.getMainMotionNo() < 0 || m_max_motion <= 0) {
        return 0;
    }
    ASSERT((m_motion_now.getMainMotionNo() >= 0) && (m_motion_now.getMainMotionNo() < m_max_motion));
    ASSERT(__null != m_posture);
    m_motion_now.getPosture(m_posture);
    DogSubMode *sm = getSubMode();
    if (sm->m_mode & 8) {
        saveBlendPosture();
    }
    int i = 0;
    int offset;
    while (i < m_node_num) {
        offset = i * 0x30;
#ifdef TARGET_PC
        float rrr = getNodeBlendRatio(i);
#else
        asm volatile("daddu $5, %0, $0" : : "r"(i) : "$5");
        float rrr = getNodeBlendRatio_onearg(this);
#endif







        ASSERT(0.0f <= rrr && rrr <= 1.0f);
        if (rrr != 1.0f) {
            func_0022F610((I3mPosture *)((char *)m_posture + offset),
                          (I3mPosture *)((char *)m_posture + offset),
                          (I3mPosture *)((char *)m_posture_old + offset), rrr);
        }
        asm volatile("" ::: "memory");
        i++;
    }
    if (sm->m_mode & 2) {
        if (getBlendRatio() >= 1.0f) {
            sm->m_mode = (sm->m_mode & ~2) | 1;
        }
    }
    if (m_control_node >= 0) {
        float *rot = m_posture[m_control_node].m_elems + 4;
        DogVector q;
        if (m_control_node_flg == 0) {
            i3dEulerToQuat((float *)&q, (float *)&m_control_rot);
            i3dMultiplyQuat(rot, (float *)&q, rot);
            func_00230660(rot, rot);
        } else {
            i3dEulerToQuat(rot, (float *)&m_control_rot);
            func_00230660(rot, rot);
        }
    }













































































    ASSERT(__null != m_mat_local);
    func_0022F7A0(m_posture, m_mat_local, m_assign_tbl);
    for (int i = 0; i < 5; i++) {
        if (m_scale_node_no[i] > 0) {
            func_00237390(m_mat_local[m_scale_node_no[i]][0], m_mat_local[m_scale_node_no[i]][0], m_scale_node_val[i]);
            func_00237390(m_mat_local[m_scale_node_no[i]][1], m_mat_local[m_scale_node_no[i]][1], m_scale_node_val[i]);
            func_00237390(m_mat_local[m_scale_node_no[i]][2], m_mat_local[m_scale_node_no[i]][2], m_scale_node_val[i]);
            func_00237390(m_mat_local[m_scale_node_no[i]][3], m_mat_local[m_scale_node_no[i]][3], m_scale_node_val[i]);
        }
    }
    convertLocalToModel((tag_I3dMatrixF4x4_s *)m_mat_model, (tag_I3dMatrixF4x4_s *)m_mat_local);
    if (m_timer) {
        stepTimer();
    }
    if (theStep) {
        nextStep();
    }
    return 1;
}
// The C body above is the matching implementation; the old INCLUDE_ASM
// fallback is gone. These three lines are comments so the assert __LINE__
// constants after this function stay aligned with the game.

// 0x0010E328: plays motion theN from its start, without interpolation and
// with the rotation offsets cleared.
void DogActor::startMotion(int theN)
{
    m_rot_y_aar = 0.0f;
    float r = m_rot_y_aar;
    m_rot_offset.set(r, r, r, 1.0f);
    m_offsetPos.m_w = 1.0f;
    m_dirty = 1;
    m_offsetPos.m_y = r;
    setInterpolation(0);
    changeMainMotion(theN, 0);
    m_motion_now.m_main.m_time = r;
}

// The extra drawing parameters i3d takes (ours).
struct DogDrawParam {
    int m_flags;
    float m_value[5];
};

// 0x0010E3AC: draws the model (with node matrices when theUseMatrix); a
// light makes it pulse, and m_timer gives drawing parameters.
void DogActor::vfunc19(void *theRenderStage, int theUseMatrix, DogEntity *theParent)
{
    int user = 0;
    if (m_attention >= 0) {
        int f = *(int *)&g_magSystem & 0x1F;   // MagSystem::m_elems, the frame counter
        if (f >= 16) {
            f = 31 - f;
        }
        user = i3dGetUser((I3dOwner *)m_i3r_root, m_attention);
        m_attn_mul[0] = m_attn_mul[1] = m_attn_mul[2] = f * 0.25f + 1.0f;
        i3dSetUser((I3dOwner *)m_i3r_root, (int)m_attn_add, m_attention);
    }
    if (m_timer) {
        DogDrawParam param;
        DogDrawParam tmp;
        tmp.m_flags = 0x1F;
        tmp.m_value[0] = m_timer->m_time;
        tmp.m_value[1] = m_timer->m_time;
        tmp.m_value[2] = m_timer->m_time;
        tmp.m_value[3] = m_timer->m_time;
        tmp.m_value[4] = m_timer->m_time;
        param = tmp;
        i3dCallLocked(theRenderStage, m_i3r_root, 0, theParent ? theParent->m_mat : m_mat, &param);
    } else {
        i3dCallLocked(theRenderStage, m_i3r_root, theUseMatrix ? m_mat_model : 0, theParent ? theParent->m_mat : m_mat, 0);
    }
    if (m_attention >= 0) {
        i3dSetUser((I3dOwner *)m_i3r_root, user, m_attention);
    }
}
































































































































































































































































// 0x0010E534: draws the model.
void DogActor::vfunc20(void *theRenderStage)
{
    ASSERT(theRenderStage);
    ASSERT(m_i3r_root);
    i3dCallLocked(theRenderStage, m_draw_root ? m_draw_root : m_i3r_root, m_mat_model, m_mat, 0);
}


























// 0x0010E5C0: one frame: advances the motion (every m_poseInterval ticks), moves
// and draws the model, applies the pending turn.
void DogActor::vfunc12(void *theRenderStage, void *a, void *b)
{
    ASSERT(theRenderStage);
    ASSERT(m_i3r_root);
    int tick = 1;
    if (m_poseInterval > 0) {
        if (++m_poseCount >= m_poseInterval) {
            m_poseCount = 0;
        } else {
            tick = 0;
        }
    }
    int r;
    if (tick) {
        r = blendPosture(0);
    } else {
        r = 1;
    }
    if (!vfunc11((DogVector *)a, (DogVector *)b)) {
        transform();
    }
    if (!m_hide) {
        vfunc19(theRenderStage, r, 0);
    }
    if (m_rot_y_aar != 0.0f) {
        m_rot.m_y += m_rot_y_aar;
        if (m_rot.m_y < -DOG_PI) {
            m_rot.m_y += DOG_PI2;
        } else if (m_rot.m_y >= DOG_PI) {
            m_rot.m_y -= DOG_PI2;
        }
        m_dirty = 1;
        addBaseRotY(m_rot_y_aar);
        m_rot_y_aar = 0.0f;
    }
    if (tick) {
        nextStep();
    }
    getSubMode()->m_mode &= ~8;
}

// 0x0010E7B4: keeps the aux track's turn (getAuxTurnNow) in m_rot_ofs_y.
void DogActor::saveAuxTurn()
{
    m_rot_ofs_y = getAuxTurnNow();
}

// 0x0010E7DC: turns the base rotation by theRot.
void DogActor::addBaseRotY(float theRot)
{
    m_base_rot.m_y += theRot;
    if (m_base_rot.m_y < -DOG_PI) {
        m_base_rot.m_y += DOG_PI2;
    } else if (m_base_rot.m_y >= DOG_PI) {
        m_base_rot.m_y -= DOG_PI2;
    }
}

// 0x0010E848: while blending in from a saved offset (isBlending), the
// height and turn still to add, fading with getBlendRatio; returns 1 then,
// else 0 (and zeros).
int DogActor::getBlendOffset(float *theY, float *theRot)
{
    *theY = *theRot = 0.0f;
    if (isBlending()) {
        DogVector aux;
        float r = getBlendRatio();
        getAuxAt(aux, 0.0f);
        *theY = m_trans_ofs_y_save * (1.0f - r) + aux.m_y * r;
        float rot = m_rot_ofs_y;
        if (rot < -3.1415918f) {
            rot = DOG_PI;
        }
        *theRot = -rot * (1.0f - r);
        return 1;
    }
    return 0;
}

// 0x0010E930: saves the height offset (the aux track's start while
// blending, else m_unk70.m_y) and the aux turn.
void DogActor::saveBlendOffset()
{
    if (isBlending()) {
        DogVector aux;
        getAuxAt(aux, 0.0f);
        m_trans_ofs_y_save = aux.m_y;
        saveAuxTurn();
    } else {
        saveTransOfsY();
        saveAuxTurn();
    }
}

// 0x0010E9AC: m_control_node = the main motion's node named theName (-1
// without one); returns it.
int DogActor::setControlNode(const char *theName)
{
    int no;
    if (!theName || (no = getMotionNo()) < 0) {
        return m_control_node = -1;
    }
    return m_control_node = i3mGetNodeIndexByName(no, theName);
}

// 0x0010EAA4
DogVector *DogActor::getControlRot()
{
    return &m_control_rot;
}

// 0x0010EAAC
void DogActor::setControlRot(const DogVector &theV)
{
    m_control_rot = theV;
}












































































































// 0x0010EAB8: the world matrix of node theNode.
void DogActor::vfunc17(float (*theOut)[4], int theNode)
{
    ASSERT(m_mat_model);
    i3dVuMultiplyMatrix(theOut, m_mat, m_mat_model[theNode]);
}


















// 0x0010EB28: the world position of node theNode.
void DogActor::vfunc18(DogVector &theOut, int theNode)
{
    ASSERT(m_mat_model);
    float m[4][4];
    i3dVuMultiplyMatrix(m, m_mat, m_mat_model[theNode]);
    theOut = *(DogVector *)m[3];
}

// 0x0010EBA0: scales node theNode by theScale (1 removes it); up to 5.
void DogActor::setNodeScale(int theNode, float theScale)
{
    for (int i = 0; i < 5; i++) {
        if (m_scale_node_no[i] == theNode) {
            if (theScale == 1.0f) {
                m_scale_node_no[i] = -1;
            } else {
                m_scale_node_val[i] = theScale;
            }
            return;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (m_scale_node_no[i] < 0 || m_scale_node_val[i] == 1.0f) {
            m_scale_node_no[i] = theNode;
            m_scale_node_val[i] = theScale;
            return;
        }
    }
}

// 0x0010EC50
void DogActor::clearNodeScale()
{
    for (int i = 0; i < 5; i++) {
        m_scale_node_no[i] = -1;
        m_scale_node_val[i] = 1.0f;
    }
}






















// 0x0010EC8C: checks that no node is scaled.
void DogActor::checkNoNodeScale()
{
    for (int i = 0; i < 5; i++) {
        ASSERT(m_scale_node_no[i] == -1);
        ASSERT(m_scale_node_val[i] == 1.0f);
    }
}


// 0x0010ED2C: sets the base rotation around y.
void DogActor::setBaseRotY(float theRot)
{
    if (theRot < -DOG_PI) {
        theRot += DOG_PI2;
    }
    if (theRot >= DOG_PI) {
        theRot -= DOG_PI2;
    }
    m_base_rot.m_y = theRot;
    ASSERT((m_base_rot.m_y >= -DOG_PI) && (m_base_rot.m_y < DOG_PI));
}

// 0x0010EDBC: the current pose becomes the blend start.
void DogActor::saveBlendPosture()
{
    memcpy(m_posture_old, m_posture, m_node_num * sizeof(I3mPosture));
}

// 0x0010EDEC: saves the current pose and motion state for blending.
void DogActor::saveBlendMotion()
{
    saveBlendPosture();
    m_motion_old = m_motion_now;
}

// 0x0010EEBC
DogActor::DogActor()
{
    init();
}

// 0x0010F008
DogActor::DogActor(int theN)
{
    init();
    allocMotion(theN);
}

// 0x0010F16C. Matches, but defining DogActor's key method here makes g++
// emit its vtable and RTTI name: kept in asm until the file is complete.
DogActor::~DogActor()
{
    release(0);
}

// 0x0010F1F0
int DogActor::vfunc15(void *theData, void *theA, void *theB)
{
    int ret = DogModel::vfunc15(theData, theA, theB);
    memset(m_eye_rect, 0, 0x30);
    if (ret >= 0) {
        initEyes();
    }
    return ret;
}

// 0x0010F244
int DogActor::vfunc14(void *theTex, BedPfh *thePfh, int theA, int theB)
{
    int ret = DogModel::vfunc14(theTex, thePfh, theA, theB);
    memset(m_eye_rect, 0, 0x30);
    if (ret >= 0) {
        initEyes();
    }
    return ret;
}

// 0x0010F298
void DogActor::resetForMap()
{
    m_shadow_light_old = m_shadow_light;
    m_shadow_light = -1;
    m_shadow_count = -1;
    getSubMode()->m_mode |= 8;
    m_motion_now.setMainMotion(0);
}
































































































































































































































































































































































// 0x0010F2DC: is theName the name of the first file in m_pack_top's pack
// (up to its extension)?
int DogActor::isModelName(const char *theName)
{
    if (!theName) {
        ASSERT(theName);
        return 0;
    }
    if (!m_pack_top) {
        return 0;
    }
    BedPfh pfh(m_pack_top);
    const char *name = pfh.getName(0);
    if (!name) {
        return 0;
    }
    const char *p = theName;
    for (;;) {
        char c = *p++;
        if (c == '\0') {
            if (*name == '\0' || *name == '.') {
                return 1;
            }
            return 0;
        }
        if (*name == '\0' || *name == '.') {
            return 0;
        }
        if (*name != c) {
            return 0;
        }
        name++;
    }
}

