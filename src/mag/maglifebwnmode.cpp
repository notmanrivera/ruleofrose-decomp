#include "include_asm.h"
#include "mag/maglifebwn.h"

extern "C" void bwnFollowPath(MagLifeBwn *);
extern "C" void bwnAimAtPath(MagLifeBwn *);
extern "C" int live__14MagLifeBwnModeR10MagLifeBwn(MagLifeBwnMode *, MagLifeBwn *);   // unk/MagLifeBwnModeSit.cpp
extern "C" void ror_assert(const char *, int, const char *);
extern const char D_002EBC70[];
extern "C" void bwnRotatePickMotion(MagLifeBwnModeRotate *, MagLifeBwn *);

extern "C" void init__18MagLifeBwnModePathR10MagLifeBwn(MagLifeBwnModePath *arg0, MagLifeBwn *arg1)
{
    arg0->m_state = 0;
    arg1->setMotionEnded();
    bwnAimAtPath(arg1);
    bwnUpdateLimp(arg1);
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnmode", D_002EBC70);

extern "C" int live__18MagLifeBwnModePathR10MagLifeBwn(MagLifeBwnModePath *arg0, MagLifeBwn *arg1)
{
    int mode = arg0->m_state;
    if (mode == 0) {
        int res = bwnTurnToAim(arg1);
        if (res > 0) {
            int type = arg1->m_data;
            int unk0C = arg1->m_param;
            if (arg1->m_hurtLevel >= 3) {
                type = 1;
            } else if (type == 4) {
                if (arg1->m_goalDist > 500.0f) {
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
            arg0->m_motion = mot;
            arg1->changeMotionState(mot, -1);
            bwnUpdateLimp(arg1);
            arg0->m_stepState = 0;
            arg0->m_state = 2;
        } else if (res < 0) {
            arg1->changeMotionState(0x43, -1);
            arg0->m_state = 1;
        }
    } else if (mode == 1) {
        int st = bwnMoveByMotion(arg1);
        if (arg1->isMotionEnded() != 0 || st <= 0) {
            bwnAimAtPath(arg1);
            arg0->m_state = 0;
        }
    } else if (mode == 2) {
        bwnFollowPath(arg1);
        int sct75 = arg1->checkStepAhead(0, 75.0f);
        arg1->m_sctFlag = sct75;
        int sct37 = arg1->checkStepAhead(0, 37.5f);
        if (arg0->m_stepState < 0x2000) {
            if (arg0->m_stepState >= 0x1000) {
                if (sct75 == 0 && sct37 == 0) {
                    arg1->changeMotionState(arg0->m_motion, -1);
                    arg0->m_stepState = 0;
                }
            } else {
                if (sct75 == 3 && sct37 == sct75) {
                    arg1->changeMotionState(0x6B, -1);
                    arg0->m_stepState = 0x1000;
                } else if (sct75 == 2) {
                    arg1->changeMotionState(0x69, -1);
                    arg0->m_stepState = 0x1000;
                }
            }
        }
    } else {
        ror_assert(D_002EBC70, 0x1D4, "0");
    }
    return 1;
}

extern "C" int term__18MagLifeBwnModePathR10MagLifeBwni(MagLifeBwnModePath *arg0, MagLifeBwn *arg1, int arg2)
{
    if (arg2 == 0) {
        if (arg0->m_stepState == 0x1000) {
            return 0;
        }
        int st = arg1->getMotionState();
        if (st >= 0x60 && st < 0x68) {
            arg1->changeMotionState(0x68, -1);
            return 0;
        }
        return 1;
    }
    if (arg0->m_stepState == 0x1000) {
        bwnFollowPath(arg1);
        int sct = arg1->checkStepAhead(0, 75.0f);
        arg1->m_sctFlag = sct;
        if (sct == 0) {
            arg0->m_stepState = 0;
        }
        return 1;
    }
    bwnMoveByMotion(arg1);
    return arg1->isMotionEnded() != 0;
}

extern "C" void init__18MagLifeBwnModeTurnR10MagLifeBwn(MagLifeBwnModeTurn *arg0, MagLifeBwn *arg1)
{
    arg1->changeMotionState(arg1->m_param + 0x2B, -1);
    bwnUpdateLimp(arg1);
}

extern "C" void init__17MagLifeBwnModeOneR10MagLifeBwn(MagLifeBwnModeOne *arg0, MagLifeBwn *arg1)
{
    arg1->m_modeDone = 0;
    arg1->changeMotionState(0, -1);
    arg1->changeMotionState(arg1->m_data, -1);
    bwnStopLimp(arg1);
}

extern "C" int live__17MagLifeBwnModeOneR10MagLifeBwn(MagLifeBwnModeOne *arg0, MagLifeBwn *arg1)
{
    if (arg1->m_param == 0) {
        return live__14MagLifeBwnModeR10MagLifeBwn(arg0, arg1);
    }
    if (arg1->m_modeDone == 0) {
        bwnMoveByMotion(arg1);
        if (arg1->isMotionEnded() != 0) {
            arg1->m_modeDone = 1;
        }
    }
    return 0;
}

extern "C" void init__18MagLifeBwnModeWallR10MagLifeBwn(MagLifeBwnModeWall *arg0, MagLifeBwn *arg1)
{
    int table[4] = { 0x1D, 0x1F, 0x21, 0x23 };
    arg1->changeMotionState(table[arg1->m_data % 4], -1);
    bwnStopLimp(arg1);
}

extern "C" void init__20MagLifeBwnModeRotateR10MagLifeBwn(MagLifeBwnModeRotate *arg0, MagLifeBwn *arg1)
{
    arg0->m_target_rot = *(float *)&arg1->m_data;
    bwnRotatePickMotion(arg0, arg1);
}

extern "C" void bwnRotatePickMotion(MagLifeBwnModeRotate *arg0, MagLifeBwn *arg1)
{
    float temp_f1;
    float var_f1;
    int var_a1;

    temp_f1 = arg0->m_target_rot;
    if (!(temp_f1 >= -3.141593039035797f) || !(temp_f1 < 3.141593039035797f)) {
        ror_assert(D_002EBC70, 0x278, "(m_target_rot >= -DOG_PI) && (m_target_rot < DOG_PI)");
    }
    arg1->m_modeDone = 0;
    var_f1 = arg0->m_target_rot - arg1->getActorRotY();
    if (var_f1 < -3.141593039035797f) {
        var_f1 += 6.283186078071594f;
    } else if (var_f1 >= 3.141593039035797f) {
        var_f1 -= 6.283186078071594f;
    }
    var_a1 = 0x39;
    arg0->m_diff_rot = var_f1;
    if (!(var_f1 < -1.5707962810993195f)) {
        var_a1 = 0x2C;
        if (!(var_f1 < -0.7853981405496597f)) {
            var_a1 = 0x2B;
            if (!(var_f1 < -0.034906589426100254f)) {
                var_a1 = 0x3A;
                if (!(var_f1 > 1.5707962810993195f)) {
                    var_a1 = 0x2F;
                    if (!(var_f1 > 0.7853981405496597f)) {
                        if (var_f1 > 0.034906589426100254f) {
                            var_a1 = 0x2E;
                            goto block_16;
                        }
                        arg1->m_modeDone = 1;
                        arg1->m_data = 1;
                        return;
                    }
                }
            }
        }
    }
block_16:
    arg1->changeMotionState(var_a1, -1);
    bwnUpdateLimp(arg1);
}

extern "C" int live__20MagLifeBwnModeRotateR10MagLifeBwn(MagLifeBwnModeRotate *arg0, MagLifeBwn *arg1)
{
    if (arg1->m_modeDone != 0) {
        return 0;
    }
    if (bwnMoveByMotion(arg1) == -1) {
        arg1->changeMotionState(2, -1);
        return 0;
    }
    float tmp = arg0->m_target_rot - arg1->getActorRotY();
    float diff;
    if (tmp < -DOG_PI) {
        diff = tmp + DOG_PI2;
    } else {
        diff = tmp;
        if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
    }
    if ((diff > -0.034906589426100254f && diff < 0.034906589426100254f) || (diff * arg0->m_diff_rot < 0.0f)) {
        arg1->m_modeDone = 1;
    }
    arg0->m_diff_rot = diff;
    if (arg1->isMotionEnded() != 0) {
        bwnRotatePickMotion(arg0, arg1);
    }
    return 0;
}
