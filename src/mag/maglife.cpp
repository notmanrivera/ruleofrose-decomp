#include "ror.h"
#include "include_asm.h"
#include "mag/maglife.h"
#include "mag/magscene.h"
#include "sdk/string.h"
#include "unk/WrdSrv.h"
#include "utl/utlgame.h"
#include "vtable.h"

#undef ASSERT_FILE
#define ASSERT_FILE D_002E9598

extern const char D_002E9598[];     // "mag/maglife.cpp"
extern const char D_002E95E8[];     // "m_actor"
extern const char D_002E95F0[];     // "theState >= 0"

extern "C" float sceneCollideSegment(MagScene *, DogModelHit *, DogVector *,
                               DogVector *, int);
void vecDirToRot(float *, float *);
void vecNormalize(float *);
extern "C" void sceVu0SubVector(DogVector *, DogVector *, DogVector *);









// keep ASSERT line numbers aligned with original mag/maglife.cpp

void vecTurnY(float *, float);
static inline void scaleXYZ(DogVector *p, float d) { p->m_x *= d; p->m_y *= d; p->m_z *= d; p->m_w = 1.0f; }

static inline void initRot(DogVector *p, float theRot)
{
    p->m_x = 0.0f;
    p->m_y = 0.0f;
    p->m_z = theRot;
    p->m_w = 1.0f;
}

extern "C" void clearSector(MagLifeControlChara *self)
{
    self->m_sctFlag = -1;
    memset(self->m_sctPos, 0, 0x10);
}

extern "C" int checkStepAhead(MagLifeControlChara *self, DogVector *theOut,
                             float theRot)
{
    DogVector *out = theOut;
    if (!self->m_actor)
        return -1;

    DogVector v = self->m_actor->m_pos;
    if (theRot != 0.0f) {
        DogVector rot(0.0f, 0.0f, theRot, 1.0f);
        DogVector *rp = &rot;
        vecTurnY((float *)rp, self->m_actor->m_rot.m_y);
        v.m_x += rp->m_x;
        v.m_y += rp->m_y;
        v.m_z += rp->m_z;
        v.m_w = 1.0f;
        if (out)
            *out = v;
    }

    int sct[4];
    memset(sct, 0, sizeof(sct));
    sct[0] = self->m_sctPos[0];
    sctMapFindCells(&self->m_scene->m_sctMap, (float *)&v, (SctCell **)sct,
                  sct[0] != 0, 180.0f, 0.0f);

    if (sct[0]) {
        SctCell *sector = (SctCell *)sct[0];
        if (sector->m_flags & 0x20000) {
            float h = sctLayerGetHeight(0.0f,
                                    &self->m_scene->m_sctMap.m_layers[0],
                                    sector->m_id, (const float *)&v);
            float diff = h - v.m_y;
            if (diff > 10.0f)
                return 3;
            if (diff < -10.0f)
                return 2;
            return 0;
        } else {
            return 0;
        }
    } else {
        return -1;
    }
}

extern "C" int checkSectorAhead(MagLifeControlChara *self, float theRot,
                             DogVector *theOut)
{
    DogVector *out = theOut;
    if (!self->m_actor)
        return -1;

    DogVector v = self->m_actor->m_pos;
    if (theRot != 0.0f) {
        DogVector rot(0.0f, 0.0f, theRot, 1.0f);
        DogVector *rp = &rot;
        vecTurnY((float *)rp, self->m_actor->m_rot.m_y);
        v.m_x += rp->m_x;
        v.m_y += rp->m_y;
        v.m_z += rp->m_z;
        v.m_w = 1.0f;
        if (out)
            *out = v;
    }

    int sct[4];
    memset(sct, 0, sizeof(sct));
    sct[0] = self->m_sctPos[0];
    sctMapFindCells(&self->m_scene->m_sctMap, (float *)&v, (SctCell **)sct,
                  sct[0] != 0, 40.0f, 0.0f);

    int ret = -1;
    if (sct[0]) {
        SctCell *sector = (SctCell *)sct[0];
        ret = 2;
        if (!(sector->m_flags & 0x20000))
            ret = 0;
    }
    return ret;
}

extern "C" float adjustGroundHeight(MagLifeControlChara *self)
{
    DogVector v = self->m_actor->m_pos;
    v.m_y -= 60.0f;
    DogVector a(0.0f, 120.0f, 0.0f, 1.0f);
    DogModelHit hit;
    hit.m_node = -1;

    float r = sceneCollideSegment(self->m_scene, &hit, &v, &a, -1);
    float ret = 0.0f;
    if (0.0f <= r && r <= 1.0f)
        ret = (r - 0.5f) * 60.0f;
    if (ret < -7.0f)
        ret = -7.0f;
    else if (ret > 7.0f)
        ret = 7.0f;
    if (ret != 0.0f) {
        DogActor *actor = self->m_actor;
        actor->m_dirty = 1;
        actor->m_pos.m_y += ret;
    }
    return ret;
}

extern "C" void getPosOfActor(MagLifeControlChara *self, DogVector *theOut)
{
    if (self->m_actor)
        *theOut = self->m_actor->m_pos;
}

extern "C" DogVector *getActorPosPtr(MagLifeControlChara *self)
{
    return &self->m_actor->m_pos;
}

extern "C" float getActorRotY(MagLifeControlChara *self)
{
    if (self->m_actor)
        return self->m_actor->getCurRotY();
    return 0.0f;
}

void MagLifeControlChara::vfunc09(int theA, int theB)
{
    if (m_no) {
        *(long long *)&m_last0 = *(long long *)&m_no;
        *(long long *)&m_last2 = *(long long *)&m_data;
    }
    m_data = theB;
    m_no = theA;
    m_frame = -1;
}

extern "C" void resetMotionState(MagLifeControlChara *self, int theState)
{
    int *state = &self->m_state;

    state[0] = theState;
    state[1] = 0;
    self->m_unk4C = 0;
    self->m_mode = 0;
}

extern "C" int getMotionState(MagLifeControlChara *self)
{
    return self->m_state;
}

extern "C" void setMotionStarted(MagLifeControlChara *self)
{
    self->m_mode = 1;
}

extern "C" void setMotionEnded(MagLifeControlChara *self)
{
    self->m_mode = 2;
}

extern "C" int isMotionStarted(MagLifeControlChara *self)
{
    return self->m_mode > 0;
}

extern "C" int isMotionEnded(MagLifeControlChara *self)
{
    return self->m_mode >= 2;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglife", D_002E9598);











































































































int MagLifeControlChara::isMotionChainLoop()
{
    register MagLifeControlChara *p PS2_REG("$19") = this;
    register int cnt PS2_REG("$18") = 0;
    int st = getMotionState();
    for (;;) {
        if (p->m_tbl_motion_state[st].m_count < 0)
            return 1;
        ASSERT_S(p->m_tbl_motion_state[st].m_next_state != st, "m_tbl_motion_state[st].m_next_state != st");
        st = p->m_tbl_motion_state[st].m_next_state;
        if (st < 0)
            return 0;
        cnt++;


        ASSERT(cnt < 10);
    }
}

extern "C" void clearMotionState(MagLifeControlChara *self)
{
    int *state = &self->m_state;

    state[1] = -1;
    state[0] = -1;
}

extern "C" void setMotionStateTable(MagLifeControlChara *self, MagLifeMotionState *theTable)
{
    self->m_tbl_motion_state = theTable;
}
// The compiled C entry point for isMotionEnded exposes its nothrow status
// to delay-slot scheduling, preserving the game's assert argument setup
// in the first branch's delay slot.

// Preserve assertion line numbers.
void MagLifeControlChara::stepMotionState()
{

        ASSERT_S(m_actor, D_002E95E8);

    if (::isMotionEnded(this) == 0 && isMotionStarted() != 0) {
        int theState = getMotionState();

        if (m_tbl_motion_state[theState].m_count > 0) {
            if (m_actor->isMotionRunning() == 0) {
                int *stateGroup = &m_state;
                stateGroup[1]++;
                if (stateGroup[1] >= m_tbl_motion_state[theState].m_count) {
                    int next = m_tbl_motion_state[theState].m_next_state;
                    if (next >= 0)
                        changeMotionState(next, -1);
                    else
                        setMotionEnded();
                }
            }
        } else if (m_actor->m_motion_loop_trig != 0) {
            if (m_tbl_motion_state[theState].m_sound > 0)
                playSoundAtActor(m_tbl_motion_state[theState].m_sound);
            int *stateGroup = &m_state;
            stateGroup[1]++;
        }
    }
}


// Preserve subsequent assertion line numbers.






















extern "C" void startNextMotionState(MagLifeControlChara *self, int theState, int theArg)
{
    ASSERT_S(theState >= 0, D_002E95F0);

    int next = self->m_tbl_motion_state[theState].m_next_state;
    if (next >= 0)
        self->changeMotionState(next, theArg);
    else
        self->changeMotionState(theState, theArg);
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglife", D_002E95E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglife", D_002E95F0);

// Use the already compiled C state getter so its nothrow status is known.

void MagLifeControlChara::changeMotionState(int theState, int theArg)
{
    ASSERT_S(theState >= 0, D_002E95F0);
    if (isMotionEnded() == 0 && ::getMotionState(this) == theState)
        return;

    resetMotionState(theState);
    if (theState <= 0)
        return;
    ASSERT(m_tbl_motion_state[theState].m_state_id == theState);

    float speed = 0.016666694f;
    int flags = m_tbl_motion_state[theState].m_count < 1;
    if (m_tbl_motion_state[theState].m_flag & 1)
        flags |= 0x40;
    if (m_tbl_motion_state[theState].m_speed != 0)
        speed = (float)m_tbl_motion_state[theState].m_speed *
                0.016666694f / 100.0f;

    int next;
    if (theArg < 0) {
        next = m_tbl_motion_state[theState].m_blendFrames;











        ASSERT_S(m_actor, D_002E95E8);
        if (next == 0) {
            if (m_actor->isBlending() != 0)
                next = 5;
        }
    } else {
        next = theArg;
    }

    playMotionByName(m_tbl_motion_state[theState].m_motion, flags, speed, 0,
                  next);
    if (m_tbl_motion_state[theState].m_sound > 0)
        playSoundAtActor(m_tbl_motion_state[theState].m_sound);
    setMotionStarted();
}


// Preserve subsequent assertion line numbers.

int MagLifeControlChara::playMotionByName(const char *theMotion, int theFlag,
                                        float theSpeed, int theInterp,
                                        int theNext)
{














    ASSERT(theMotion);
    ASSERT_S(m_actor, D_002E95E8);
    if (!m_actor)
        return -1;
    if (!theMotion)
        return -1;

    int motion = m_actor->getMotionIDByName(theMotion);
    if (motion < 0)
        motion = m_actor->getMotionIDByFullName(theMotion);
    if (motion < 0)
        return motion;

    int next = -1;
    if (theInterp) {
        next = m_actor->getMotionIDByName((const char *)theInterp);
        if (next < 0)
            next = m_actor->getMotionIDByFullName((const char *)theInterp);
    }

    int next2 = theNext;
    if (m_zeroLink) {
        m_zeroLink = 0;
        next2 = 0;
    }

    return m_actor->changeMotion(motion, theFlag, theSpeed, next, next2);
}
































extern "C" int *getSector(MagLifeControlChara *self)
{
    if (self->m_sctPos[0] == 0) {
        DogVector v = self->m_actor->m_pos;
        sctMapFindCells(&self->m_scene->m_sctMap,
                      (float *)&v, (SctCell **)self->m_sctPos, 0, 40.0f, 0.0f);
    }
    return self->m_sctPos;
}

extern "C" void updateSector(MagLifeControlChara *self)
{
    DogVector v = self->m_actor->m_pos;
    sctMapFindCells(&self->m_scene->m_sctMap,
                  (float *)&v, (SctCell **)self->m_sctPos, self->m_sctPos[0] != 0, 40.0f, 0.0f);
}

extern "C" void playSoundAtActor(MagLifeControlChara *self, int theSound)
{
    if (self->m_actor) {
        DogVector v = self->m_actor->m_pos;
        utlPlaySound(theSound, 0, (EffVec4 *)&v);
    }
}

void MagLifeControlChara::playFootstep(int *theSounds)
{
    if (!m_actor)
        return;

    float f = m_actor->getMotionFrame();
    if (!(f >= 0.0f))
        return;
    if ((m_actor->getMotionEvents(-1, f, f + 1.0f) & 1) == 0)
        return;

    int sndid = -1;
    int *p = getSector();
    if (p && *p) {
        register int idx PS2_REG("$4") = ((SctCell *)*p)->m_groupId;
        SctLayer *sct = &m_scene->m_sctMap.m_layers[0];
        SctGroup *q = 0;
        if (sct->m_layer && sct->m_groups) {
            register int off PS2_REG("$2") = idx << 7;
            q = (SctGroup *)((char *)sct->m_groups + off);
        }
        if (q)
            sndid = q->m_soundId;
    }
    if (sndid < 0) {
        sndid = m_scene->m_defaultSndId;
        if (sndid < 0)
            return;
    }
    ASSERT(sndid < 12);
    int sound = theSounds[sndid] + ((m_frame / 13) & 1);
    if (sound < 0)
        return;
    playSoundAtActor(sound);
}

#ifdef TARGET_PC
extern int _vt$19MagLifeControlChara;
#endif
#line 626
void MagLifeControlChara::construct()
{
#ifdef TARGET_PS2
    volatile u_long128 *state = (volatile u_long128 *)&m_state;
#endif
    m_mask = 1;
#ifdef TARGET_PS2
    *(u_long128 *)&m_no = 0;
#else
    m_no = m_frame = m_data = m_param = 0;
#endif
    SET_VTABLE(this, 0x14, &_vt$19MagLifeControlChara);
#ifdef TARGET_PS2
    *(u_long128 *)&m_last0 = 0;
#else
    m_last0 = m_last1 = m_last2 = m_last3 = 0;
#endif
    m_frame = -1; m_no = 0;
    m_hide = 0; m_scene = 0;
#ifdef TARGET_PS2
    *state = 0;
#else
    m_state = m_count = m_mode = m_unk4C = 0;
#endif
    m_sctPos[0] = 0; m_ctrlMode = 0; m_actor = 0; m_unk74 = 0; m_zeroLink = 0; m_unk50 = -1;
    return clearMotionState();
}

void MagLifeBillboard::live()
{
    m_frame++;
    ASSERT(m_scene);

    MagScene *scene = m_scene;
    DogVector axis;
    scene->m_camera.getAxisZ(&axis);

    DogVector rot;
    vecDirToRot(&axis.m_x, &rot.m_x);
    rot.m_x = -rot.m_x;
    if (rot.m_x >= DOG_PI)
        rot.m_x -= DOG_PI2;
    if (rot.m_x < -DOG_PI)
        rot.m_x += DOG_PI2;
    rot.m_y += DOG_PI;
    if (rot.m_y >= DOG_PI)
        rot.m_y -= DOG_PI2;
    if (rot.m_y < -DOG_PI)
        rot.m_y += DOG_PI2;

    DogActor *actor = m_actor;
    actor->m_rot = rot;
    actor->normalizeRot();
    actor->m_dirty = 1;

    DogVector a;
    m_actor->getAttachedPos((u_long128 *)&a);
    DogVector b;
    b = scene->m_camera.m_pos;
    DogVector c;
    sceVu0SubVector(&c, &b, &a);
    vecNormalize(&c.m_x);
    scaleXYZ(&c, m_distance);
    DogActor *q = m_actor;
    q->m_pos = c;
    q->m_dirty = 1;
}
