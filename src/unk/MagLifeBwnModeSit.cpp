#include "include_asm.h"
#include "target.h"
#include "mag/maglifebwn.h"
#include "vtable.h"

#ifdef TARGET_PC
extern int _vt$10MagLifeBwn;
#endif
extern "C" char _vt$18MagLifeBwnModeNull[];
extern "C" char _vt$17MagLifeBwnModeOne[];
extern "C" char _vt$18MagLifeBwnModeWait[];
extern "C" char _vt$17MagLifeBwnModeSit[];
extern "C" char _vt$18MagLifeBwnModeFuse[];
extern "C" char _vt$18MagLifeBwnModeMove[];
extern "C" char _vt$18MagLifeBwnModePath[];
extern "C" char _vt$18MagLifeBwnModeTurn[];
extern "C" char _vt$18MagLifeBwnModeWall[];
extern "C" char _vt$20MagLifeBwnModeRotate[];
extern char s_bwnSitMotionStates[];


void MagLifeBwn::setSitMode(int sitMode)
{
    if (m_sitMode != sitMode) {
        m_sitMode = sitMode;
        m_isDirty = 1;
    }
}

void MagLifeBwn::setTargetPos(MagBwnVec4 *targetPos)
{
    if ((m_targetPos.x != targetPos->x) || (m_targetPos.y != targetPos->y) || (m_targetPos.z != targetPos->z)) {
        *(u_long128 *)&m_targetPos = *(u_long128 *)targetPos;
        m_isDirty = 1;
    }
}

extern "C" void bwnClearMode(MagLifeBwn *bwn)
{
    bwn->m_mode = 0;
    bwn->m_frame = -1;
    bwn->m_no = -1;
}

extern "C" void __10MagLifeBwn(MagLifeBwn *bwn)
{
    bwn->construct();
    SET_VTABLE(bwn, 0x14, &_vt$10MagLifeBwn);
#ifdef TARGET_PS2
    *(u_long128 *)&bwn->m_nextMode[0] = 0;
#else
    static const u_long128 zero128 = {{0, 0, 0, 0}};
    *(u_long128 *)&bwn->m_nextMode[0] = zero128;
#endif
    MagBwnVec4 *targetVec = &bwn->m_targetPos;
    targetVec->x = targetVec->y = targetVec->z = 0.0f;
    targetVec->w = 1.0f;
    MagBwnVec4 *arr = (MagBwnVec4 *)bwn->m_pathPoints;
    int i = 0x7E;
    do {
        i--;
        arr->x = arr->y = arr->z = 0.0f;
        arr->w = 1.0f;
        arr++;
    } while (i != -1);
    bwn->m_subMotionIdx = -1;
    bwn->m_subMotionRatio = 0.0f;
    bwn->m_modeNull.m_vtbl = _vt$18MagLifeBwnModeNull;
    bwn->m_modeOne.m_vtbl = _vt$17MagLifeBwnModeOne;
    bwn->m_modeWait.m_vtbl = _vt$18MagLifeBwnModeWait;
    bwn->m_modeSit.m_vtbl = _vt$17MagLifeBwnModeSit;
    bwn->m_modeFuse.m_vtbl = _vt$18MagLifeBwnModeFuse;
    bwn->m_modeMove.m_vtbl = _vt$18MagLifeBwnModeMove;
    bwn->m_modePath.m_vtbl = _vt$18MagLifeBwnModePath;
    bwn->m_modeTurn.m_vtbl = _vt$18MagLifeBwnModeTurn;
    bwn->m_modeWall.m_vtbl = _vt$18MagLifeBwnModeWall;
    bwn->m_modeRotate.m_vtbl = _vt$20MagLifeBwnModeRotate;
    bwn->m_hurtLevel = 0;
    bwn->m_prevHurtLevel = 0;
    bwn->m_recoverStep = 0;
    bwn->m_isDirty = 0;
    bwn->m_paused = 0;
    bwn->m_mode = 0;
    return bwn->setMotionStateTable((MagLifeMotionState *)s_bwnSitMotionStates);
}

extern "C" int live__14MagLifeBwnModeR10MagLifeBwn(MagLifeBwnMode *modeObj, MagLifeBwn *bwn)
{
    bwnMoveByMotion(bwn);
    if (bwn->isMotionEnded() != 0) {
        bwnSetMode(bwn, 0, 0, 0);
    }
    return 0;
}

extern "C" void init__18MagLifeBwnModeNullR10MagLifeBwn(void) {
}

extern "C" void init__18MagLifeBwnModeWaitR10MagLifeBwn(MagLifeBwnModeWait *modeObj, MagLifeBwn *bwn)
{
    int sctFlag;
    int motState;

    sctFlag = bwn->checkStepAhead(0, 0.0f);
    bwn->m_sctFlag = sctFlag;
    motState = 0x25;
    if (bwn->m_last0 != 9) {
        motState = 0x6A;
        if (sctFlag != 2) {
            motState = (sctFlag == 3) ? 0x6C : 2;
        }
    }
    bwn->changeMotionState(motState, -1);
    modeObj->m_unk04 = 0;
    modeObj->m_unk08 = 0;
    bwnUpdateLimp(bwn);
}

extern "C" void init__17MagLifeBwnModeSitR10MagLifeBwn(MagLifeBwnModeSit *modeObj, MagLifeBwn *bwn)
{
    if ((unsigned int) (bwn->m_sctFlag - 2) < 2U) {
        bwnSetMode(bwn, 2, 0, 0);
        return;
    }
    bwn->setSitMode(0);
    bwnStopLimp(bwn);
    bwn->changeMotionState((bwn->m_last0 == 4) ? 0xF : 7, -1);
}

extern "C" int term__17MagLifeBwnModeSitR10MagLifeBwni(MagLifeBwnModeSit *modeObj, MagLifeBwn *bwn, int waitEnd)
{
    int ended;

    if (waitEnd == 0) {
        if (bwn->m_nextMode[0] == 4) {
            return 1;
        }
        if (bwn->getMotionState() == 8) {
            bwn->changeMotionState(9, -1);
            return 0;
        }
        return 1;
    }
    bwnMoveByMotion(bwn);
    ended = bwn->isMotionEnded() != 0;
    return ended;
}

extern "C" void init__18MagLifeBwnModeFuseR10MagLifeBwn(MagLifeBwnModeFuse *modeObj, MagLifeBwn *bwn)
{
    if ((unsigned int) (bwn->m_sctFlag - 2) < 2U) {
        bwnSetMode(bwn, 2, 0, 0);
        return;
    }
    bwn->setSitMode(0);
    bwnStopLimp(bwn);
    bwn->changeMotionState((bwn->m_last0 == 3) ? 0x10 : 0xC, -1);
}

extern "C" int term__18MagLifeBwnModeFuseR10MagLifeBwni(MagLifeBwnModeFuse *modeObj, MagLifeBwn *bwn, int waitEnd)
{
    int ended;

    if (waitEnd == 0) {
        if (bwn->m_nextMode[0] == 3) {
            return 1;
        }
        if (bwn->getMotionState() == 0xD) {
            bwn->changeMotionState(0xE, -1);
            return 0;
        }
        return 1;
    }
    bwnMoveByMotion(bwn);
    ended = bwn->isMotionEnded() != 0;
    return ended;
}

extern "C" void init__18MagLifeBwnModeMoveR10MagLifeBwn(MagLifeBwnModeMove *modeObj, MagLifeBwn *bwn)
{
    int idx = bwn->m_data;
    if (bwn->m_hurtLevel >= 3) {
        idx = 1;
    }
    int table[4] = { 0x57, 0x4E, 0x60, 0x45 };
    int motion = table[idx] + bwn->m_param;
    modeObj->m_motion = motion;
    bwn->changeMotionState(motion, -1);
    bwnUpdateLimp(bwn);
    modeObj->m_state = 0;
}

extern "C" int live__18MagLifeBwnModeMoveR10MagLifeBwn(MagLifeBwnModeMove *modeObj, MagLifeBwn *bwn)
{
    int sctFlag;
    int modeState;

    sctFlag = bwn->checkStepAhead(0, 75.0f);
    bwn->m_sctFlag = sctFlag;
    modeState = modeObj->m_state;
    if (modeState < 0x2000) {
        if (modeState >= 0x1000) {
            if (sctFlag == 0) {
                bwn->changeMotionState(modeObj->m_motion, -1);
                modeObj->m_state = 0;
            }
        } else {
            if (sctFlag == 3) {
                bwn->changeMotionState(0x6B, -1);
                modeObj->m_state = 0x1000;
            } else if (sctFlag == 2) {
                bwn->changeMotionState(0x69, -1);
                modeObj->m_state = 0x1000;
            }
        }
    }
    bwnMoveByMotion(bwn);
    return 1;
}
