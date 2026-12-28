#include "include_asm.h"
#include "mag/maglifebwn.h"

extern "C" void bwnFollowPath(MagLifeBwn *);
extern "C" void bwnAimAtPath(MagLifeBwn *);
extern "C" int live__14MagLifeBwnModeR10MagLifeBwn(MagLifeBwnMode *, MagLifeBwn *);   // unk/MagLifeBwnModeSit.cpp
extern "C" void ror_assert(const char *, int, const char *);
extern const char D_002EBC70[];
extern "C" void bwnRotatePickMotion(MagLifeBwnModeRotate *, MagLifeBwn *);

extern "C" void init__18MagLifeBwnModePathR10MagLifeBwn(MagLifeBwnModePath *modeObj, MagLifeBwn *bwn)
{
    modeObj->m_state = 0;
    bwn->setMotionEnded();
    bwnAimAtPath(bwn);
    bwnUpdateLimp(bwn);
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnmode", D_002EBC70);

extern "C" int live__18MagLifeBwnModePathR10MagLifeBwn(MagLifeBwnModePath *modeObj, MagLifeBwn *bwn)
{
    int mode = modeObj->m_state;
    if (mode == 0) {
        int turnResult = bwnTurnToAim(bwn);
        if (turnResult > 0) {
            int type = bwn->m_data;
            int unk0C = bwn->m_param;
            if (bwn->m_hurtLevel >= 3) {
                type = 1;
            } else if (type == 4) {
                if (bwn->m_goalDist > 500.0f) {
                    type = 2;
                } else {
                    type = 0;
                }
            }
            if (!(0 <= type && type < 4)) {
                ror_assert(D_002EBC70, 0x179, "0 <= type && type < 4");
            }
            int table[4] = { 0x57, 0x4E, 0x60, 0x45 };
            int mot = table[type] + unk0C;
            modeObj->m_motion = mot;
            bwn->changeMotionState(mot, -1);
            bwnUpdateLimp(bwn);
            modeObj->m_stepState = 0;
            modeObj->m_state = 2;
        } else if (turnResult < 0) {
            bwn->changeMotionState(0x43, -1);
            modeObj->m_state = 1;
        }
    } else if (mode == 1) {
        int moveResult = bwnMoveByMotion(bwn);
        if (bwn->isMotionEnded() != 0 || moveResult <= 0) {
            bwnAimAtPath(bwn);
            modeObj->m_state = 0;
        }
    } else if (mode == 2) {
        bwnFollowPath(bwn);
        int sct75 = bwn->checkStepAhead(0, 75.0f);
        bwn->m_sctFlag = sct75;
        int sct37 = bwn->checkStepAhead(0, 37.5f);
        if (modeObj->m_stepState < 0x2000) {
            if (modeObj->m_stepState >= 0x1000) {
                if (sct75 == 0 && sct37 == 0) {
                    bwn->changeMotionState(modeObj->m_motion, -1);
                    modeObj->m_stepState = 0;
                }
            } else {
                if (sct75 == 3 && sct37 == sct75) {
                    bwn->changeMotionState(0x6B, -1);
                    modeObj->m_stepState = 0x1000;
                } else if (sct75 == 2) {
                    bwn->changeMotionState(0x69, -1);
                    modeObj->m_stepState = 0x1000;
                }
            }
        }
    } else {
        ror_assert(D_002EBC70, 0x1D4, "0");
    }
    return 1;
}

extern "C" int term__18MagLifeBwnModePathR10MagLifeBwni(MagLifeBwnModePath *modeObj, MagLifeBwn *bwn, int waitEnd)
{
    if (waitEnd == 0) {
        if (modeObj->m_stepState == 0x1000) {
            return 0;
        }
        int motState = bwn->getMotionState();
        if (motState >= 0x60 && motState < 0x68) {
            bwn->changeMotionState(0x68, -1);
            return 0;
        }
        return 1;
    }
    if (modeObj->m_stepState == 0x1000) {
        bwnFollowPath(bwn);
        int sct = bwn->checkStepAhead(0, 75.0f);
        bwn->m_sctFlag = sct;
        if (sct == 0) {
            modeObj->m_stepState = 0;
        }
        return 1;
    }
    bwnMoveByMotion(bwn);
    return bwn->isMotionEnded() != 0;
}

extern "C" void init__18MagLifeBwnModeTurnR10MagLifeBwn(MagLifeBwnModeTurn *modeObj, MagLifeBwn *bwn)
{
    bwn->changeMotionState(bwn->m_param + 0x2B, -1);
    bwnUpdateLimp(bwn);
}

extern "C" void init__17MagLifeBwnModeOneR10MagLifeBwn(MagLifeBwnModeOne *modeObj, MagLifeBwn *bwn)
{
    bwn->m_modeDone = 0;
    bwn->changeMotionState(0, -1);
    bwn->changeMotionState(bwn->m_data, -1);
    bwnStopLimp(bwn);
}

extern "C" int live__17MagLifeBwnModeOneR10MagLifeBwn(MagLifeBwnModeOne *modeObj, MagLifeBwn *bwn)
{
    if (bwn->m_param == 0) {
        return live__14MagLifeBwnModeR10MagLifeBwn(modeObj, bwn);
    }
    if (bwn->m_modeDone == 0) {
        bwnMoveByMotion(bwn);
        if (bwn->isMotionEnded() != 0) {
            bwn->m_modeDone = 1;
        }
    }
    return 0;
}

extern "C" void init__18MagLifeBwnModeWallR10MagLifeBwn(MagLifeBwnModeWall *modeObj, MagLifeBwn *bwn)
{
    int table[4] = { 0x1D, 0x1F, 0x21, 0x23 };
    bwn->changeMotionState(table[bwn->m_data % 4], -1);
    bwnStopLimp(bwn);
}

extern "C" void init__20MagLifeBwnModeRotateR10MagLifeBwn(MagLifeBwnModeRotate *modeObj, MagLifeBwn *bwn)
{
    modeObj->m_target_rot = *(float *)&bwn->m_data;
    bwnRotatePickMotion(modeObj, bwn);
}

extern "C" void bwnRotatePickMotion(MagLifeBwnModeRotate *modeObj, MagLifeBwn *bwn)
{
    float targetRot;
    float diffRot;
    int motState;

    targetRot = modeObj->m_target_rot;
    if (!(targetRot >= -3.141593039035797f) || !(targetRot < 3.141593039035797f)) {
        ror_assert(D_002EBC70, 0x278, "(m_target_rot >= -DOG_PI) && (m_target_rot < DOG_PI)");
    }
    bwn->m_modeDone = 0;
    diffRot = modeObj->m_target_rot - bwn->getActorRotY();
    if (diffRot < -3.141593039035797f) {
        diffRot += 6.283186078071594f;
    } else if (diffRot >= 3.141593039035797f) {
        diffRot -= 6.283186078071594f;
    }
    motState = 0x39;
    modeObj->m_diff_rot = diffRot;
    if (!(diffRot < -1.5707962810993195f)) {
        motState = 0x2C;
        if (!(diffRot < -0.7853981405496597f)) {
            motState = 0x2B;
            if (!(diffRot < -0.034906589426100254f)) {
                motState = 0x3A;
                if (!(diffRot > 1.5707962810993195f)) {
                    motState = 0x2F;
                    if (!(diffRot > 0.7853981405496597f)) {
                        if (diffRot > 0.034906589426100254f) {
                            motState = 0x2E;
                            goto block_16;
                        }
                        bwn->m_modeDone = 1;
                        bwn->m_data = 1;
                        return;
                    }
                }
            }
        }
    }
block_16:
    bwn->changeMotionState(motState, -1);
    bwnUpdateLimp(bwn);
}

extern "C" int live__20MagLifeBwnModeRotateR10MagLifeBwn(MagLifeBwnModeRotate *modeObj, MagLifeBwn *bwn)
{
    if (bwn->m_modeDone != 0) {
        return 0;
    }
    if (bwnMoveByMotion(bwn) == -1) {
        bwn->changeMotionState(2, -1);
        return 0;
    }
    float rawDiff = modeObj->m_target_rot - bwn->getActorRotY();
    float diff;
    if (rawDiff < -DOG_PI) {
        diff = rawDiff + DOG_PI2;
    } else {
        diff = rawDiff;
        if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
    }
    if ((diff > -0.034906589426100254f && diff < 0.034906589426100254f) || (diff * modeObj->m_diff_rot < 0.0f)) {
        bwn->m_modeDone = 1;
    }
    modeObj->m_diff_rot = diff;
    if (bwn->isMotionEnded() != 0) {
        bwnRotatePickMotion(modeObj, bwn);
    }
    return 0;
}
