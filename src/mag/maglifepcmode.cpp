#include "include_asm.h"
#include "mag/maglifepc.h"
#include "mag/magscene.h"
#include "mag/magsystem.h"
#include "dog/dogactor.h"
#include "utl/utlgame.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
float vecYaw(const float *);
float vecDistYaw(const float *, float *, const float *);
static inline void normAngle(float *a)
{
    if (*a < -DOG_PI) {
        *a += DOG_PI2;
    } else if (*a >= DOG_PI) {
        *a -= DOG_PI2;
    }
}
static inline void clampAbs(float *v, float max)
{
    float x = *v;
    if (x < -max) {
        *v = -max;
    } else if (x > max) {
        *v = max;
    }
}
extern "C" int pcGetAttackHeight(MagLifePC *arg0);
extern const int s_pcAtkWaitStates[];
extern "C" int pcListItemsAhead(MagLifePC *, MagPCItemData *, int, float);
extern "C" int pcCanTakeItem(MagLifePC *, int);
extern "C" int pcTakeItem(MagLifePC *, int);
extern "C" int func_0013F210(MagScene *, int, const int *, int);
extern "C" int utlRandRange(int theMin, int theMax);
extern "C" int utlGetMapNo();
extern "C" float pcGetMotionSpeed(MagLifePC *);
void vecTurnY(float *, float);
extern "C" int pcIsBlending(MagLifePC *);
extern const int s_pcWalkBlendMotions[];
extern const int s_pcWalkDirectMotions[];
extern const int s_pcWalkTurnMotions[];
extern "C" int pcGetWeaponChrNo(MagLifePC *);
extern "C" int pcCanTurnTo(MagLifePC *, float, float);

extern "C" void changeMotionState(MagLifePC *, int, short);
extern "C" void pcCallDog(MagLifePC *, int, int);
extern "C" float pcGetStickYaw(MagLifePC *);
extern "C" void pcTickStamina(MagLifePC *);
extern "C" void pcRecoverStamina(MagLifePC *);
extern "C" void pcStartReload(MagLifePC *);
extern "C" void pcPlayArmMotion(MagLifePC *);
extern "C" void pcStopArmMotion(MagLifePC *);
extern "C" void pcMoveBy(MagLifePC *, DogVector *, float, float);   // mag/maglifepcmove.cpp
extern "C" int pcStartAttack(MagLifePC *, unsigned int);
extern "C" void ror_assert(const char *, int, const char *);
extern const char D_002EAD28[];
extern const char D_002EAD60[];

extern "C" void pcModeMoveBy(MagLifePCMode *arg0, MagLifePC *arg1, DogVector *arg2, float arg3, float arg4)
{
    pcMoveBy(arg1, arg2, arg3, arg4);
}

extern "C" void pcModeMoveByMotion(MagLifePCMode *arg0, MagLifePC *arg1)
{
    DogActor *actor = arg1->m_actor;
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    if (actor->getBlendStep() < 0) {
        float t = actor->getMotionFrame();
        if (t >= 0.0f) {
            DogVector abs;
            float dt = pcGetMotionSpeed(arg1);
            actor->getAuxMove(t * 2.0f, (t + dt) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
    }
    move.m_w = 1.0f;
    vecTurnY(&move.m_x, actor->m_rot.m_y);
    pcModeMoveBy(arg0, arg1, &move, rot, turn);
}

extern "C" void live__13MagLifePCModeR9MagLifePC(MagLifePCMode *arg0, MagLifePC *arg1)
{
    pcModeMoveByMotion(arg0, arg1);
    if (arg1->isMotionEnded() != 0) {
        pcSetMode(arg1, 0, 0, 0);
    }
}

extern "C" void init__17MagLifePCModeNullR9MagLifePC(MagLifePCModeNull *arg0, MagLifePC *arg1)
{
    if (arg1->m_actor == 0) {
        return;
    }
    {
        int var_a1 = arg1->m_attack_stat;
        unsigned int var_a2;
        if (arg1->m_ctrlMode == 1 || arg1->m_ctrlMode == 3) {
            var_a1 = 7;
            var_a2 = 0;
            goto set_mode;
        }
        var_a2 = 0;
        if (arg1->m_mode_hold.m_count != 0) {
            var_a1 = 8;
            goto set_mode;
        }
        var_a2 = 3;
        if (arg1->m_mode_ride.m_active != 0) {
            var_a1 = 9;
            goto set_mode;
        }
        if (var_a1 != 0) {
            var_a1 = 5;
            var_a2 = 0;
            goto set_mode;
        }
        if (arg1->m_last0 == 0xE) {
            var_a1 = 0xE;
            var_a2 = 0x11;
        set_mode:
            pcSetMode(arg1, var_a1, var_a2, 0);
        } else {
            pcSetMode(arg1, 1, 0, 0);
        }
    }
}

extern "C" void live__17MagLifePCModeNullR9MagLifePC(MagLifePCModeNull *arg0, MagLifePC *arg1)
{
    if (arg1->m_actor != 0) {
        pcSetMode(arg1, 1, 0, 0);
    }
}

// NON_MATCHING: 17/30 differ, 4 relocs differ (size 0x78, game 0x74), 3 edits
// Defined before their use so the assembler knows them (no relaxed load, and it
// may fill the branch's delay slot).
INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWaitRunStopMotions);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWaitMotions);

extern "C" void pcPlayHandMotion(MagLifePC *, int);
extern const int s_pcWaitRunStopMotions[];
extern const int s_pcWaitMotions[];
extern "C" void init__17MagLifePCModeWaitR9MagLifePC(MagLifePCModeWait *arg0, MagLifePC *arg1)
{
    int var_a1;
    int a1 = arg1->m_prev_move_input;
    int v1 = arg1->m_health_stat;
    if (a1 == 2) {
        if (v1 < 3) {
            a1 = v1;
        }
        var_a1 = s_pcWaitRunStopMotions[a1];
    } else {
        var_a1 = s_pcWaitMotions[v1];
    }
    changeMotionState(arg1, var_a1, -1);
    pcPlayHandMotion(arg1, 0);
}

extern "C" void pcWaitPickMotion(MagLifePCModeWait *arg0, MagLifePC *arg1)
{
    int cur = arg1->m_health_stat;
    int prev = arg1->m_prev_health_stat;
    if (prev != cur) {
        if (prev == 1 && cur == 0) {
            changeMotionState(arg1, 8, -1);
        } else {
            changeMotionState(arg1, 0, -1);
        }
    }
    if (cur == 0 && (arg1->m_frames + 1) % 5400 == 0) {
        unsigned int r = utlRandRange(0, 7);
        if (r < 5U) {
            if (r != 4) {
                changeMotionState(arg1, r + 0x9F, -1);
                return;
            }
            DogVector pos;
            arg1->getPosOfActor(&pos);
            if (utlGetMapNo() == 0x35 && pos.m_x >= 1000.0f) {
                changeMotionState(arg1, 0xA3, -1);
                return;
            }
            changeMotionState(arg1, utlRandRange(0, 3) + 0x9F, -1);
        }
    }
}

extern "C" void live__17MagLifePCModeWaitR9MagLifePC(MagLifePCModeWait *arg0, MagLifePC *arg1)
{
    pcRecoverStamina(arg1);
    pcModeMoveByMotion(arg0, arg1);
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD28);

extern "C" void pcTryPickUp(MagLifePC *);
extern const int D_002973CC[][5];
extern "C" int pad__17MagLifePCModeWaitR9MagLifePCRC6BedPad(MagLifePCModeWait *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    unsigned int trigger = arg2->m_trigger;
    if ((trigger >> BEDPAD_BIT_CROSS) & 1) {
        pcTryPickUp(arg1);
        return 1;
    }

    int turn = pcCanTurnTo(arg1, arg1->m_actor->m_rot.m_y, pcGetStickYaw(arg1));
    if (arg1->m_attack_stat != 0) {
        pcSetMode(arg1, 5, 0U, 0);
        return 2;
    }

    int health = arg1->m_health_stat;
    int healthsw;
    switch (health) {
    case 3:
        healthsw = 1;
        break;
    case 4:
        healthsw = 2;
        break;
    default:
        healthsw = 0;
        break;
    }

    float mag = arg1->m_stick_mag;
    if (healthsw != 0) {
        int dir = 0;
        if (mag > 0.0f) {
            if (arg1->m_stickX > 0.3f) {
                dir = 2;
            } else if (arg1->m_stickX < -0.3f) {
                dir = 1;
            } else if (arg1->m_stickY > 0.3f) {
                dir = 4;
            } else if (arg1->m_stickY < -0.3f) {
                dir = 3;
            }
        }
        if ((unsigned int)(healthsw - 1) >= 2U) {
            ror_assert(D_002EAD28, 0x1D7, "1 <= healthsw && healthsw <= 2");
        }
        changeMotionState(arg1, D_002973CC[healthsw][dir], -1);
        return 0;
    }

    if (mag > 0.0f) {
        if (!(turn != 0 || health >= 2)) {
            pcSetMode(arg1, 4, 0U, 0);
        } else {
            if (arg1->m_move_input == 1) {
                pcSetMode(arg1, 2, 0U, 0);
            } else if (arg1->m_move_input == 2) {
                pcSetMode(arg1, 3, 0U, 0);
            } else {
                ror_assert(D_002EAD28, 0x1F4, D_002EAD60);
            }
        }
        return 2;
    }
    pcWaitPickMotion(arg0, arg1);
    return 0;
}

extern "C" void pcModeTurnToStick(MagLifePCMode *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    DogActor *actor = arg1->m_actor;
    float diff = pcGetStickYaw(arg1) - actor->m_rot.m_y;
    normAngle(&diff);
    float max = 0.2f;
    if (arg1->m_health_stat == 2) {
        max = 0.14f;
    }
    clampAbs(&diff, max);
    actor->addRotY(diff);
    actor->addBaseRotY(diff);
    pcModeMoveByMotion(arg0, arg1);
}

extern "C" void init__19MagLifePCModeWalk2DR9MagLifePC(MagLifePCModeWalk2D *arg0, MagLifePC *arg1)
{
    int e4 = arg1->m_health_stat;
    int ec = arg1->m_prev_move_input;
    if (e4 >= 3) {
        e4 = 2;
    }
    int r = pcIsBlending(arg1);
    int *last = &arg1->m_last0;
    if (r != 0 || ec == 2 || *last == 4) {
        return changeMotionState(arg1, s_pcWalkBlendMotions[e4], -1);
    }
    if (ec == 0) {
        return changeMotionState(arg1, s_pcWalkDirectMotions[e4], -1);
    }
    changeMotionState(arg1, s_pcWalkTurnMotions[e4], -1);
}

extern "C" void pcWalkTurn(MagLifePCModeWalk2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    pcModeTurnToStick(arg0, arg1, arg2);
}

extern "C" void live__19MagLifePCModeWalk2DR9MagLifePC(void) {
}

extern "C" int pad__19MagLifePCModeWalk2DR9MagLifePCRC6BedPad(MagLifePCModeWalk2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_attack_stat != 0) {
        pcSetMode(arg1, 5, 0U, 0);
        return 2;
    }
    if (arg1->m_stick_mag > 0.0f) {
        int r = pcCanTurnTo(arg1, arg1->m_actor->m_rot.m_y, pcGetStickYaw(arg1));
        int e4 = arg1->m_health_stat;
        if (r == 0 && e4 < 2) {
            pcSetMode(arg1, 4, 0U, 0);
            return 2;
        }
        if (arg1->m_move_input == 2) {
            pcSetMode(arg1, 3, 0U, 0);
            return 2;
        }
        pcWalkTurn(arg0, arg1, arg2);
        return 1;
    }
    pcSetMode(arg1, 1, 0U, 0);
    return 0;
}

extern "C" void init__18MagLifePCModeRun2DR9MagLifePC(MagLifePCModeRun2D *arg0, MagLifePC *arg1)
{
    if (arg1->m_prev_move_input == 0) {
        return changeMotionState(arg1, 0x2F, -1);
    }
    changeMotionState(arg1, 0x31, -1);
}

extern "C" void pcRunTurn(MagLifePCModeRun2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    pcModeTurnToStick(arg0, arg1, arg2);
}

extern "C" void live__18MagLifePCModeRun2DR9MagLifePC(MagLifePCModeRun2D *arg0, MagLifePC *arg1)
{
    pcTickStamina(arg1);
}

extern "C" int pad__18MagLifePCModeRun2DR9MagLifePCRC6BedPad(MagLifePCModeRun2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_attack_stat != 0) {
        pcSetMode(arg1, 5, 0U, 0);
        return 2;
    }
    if (arg1->m_stick_mag > 0.0f) {
        if (pcCanTurnTo(arg1, arg1->m_actor->m_rot.m_y, pcGetStickYaw(arg1)) != 0) {
            if (arg1->m_move_input == 1) {
                pcSetMode(arg1, 2, 0U, 0);
                return 2;
            }
        } else {
            pcSetMode(arg1, 4, 0U, 0);
            return 2;
        }
        pcRunTurn(arg0, arg1, arg2);
        return 1;
    }
    pcSetMode(arg1, 1, 0U, 0);
    return 0;
}

extern "C" void init__17MagLifePCModeTurnR9MagLifePC(MagLifePCModeTurn *arg0, MagLifePC *arg1)
{
    if (arg1->m_prev_move_input == 0) {
        changeMotionState(arg1, 0x32, -1);
    } else if (arg1->m_prev_move_input == 1) {
        changeMotionState(arg1, 0x34, -1);
    } else if (arg1->m_prev_move_input == 2) {
        changeMotionState(arg1, 0x36, -1);
    }
    arg0->m_startYaw = pcGetStickYaw(arg1);
}

extern "C" void pcTurnMove(MagLifePCModeTurn *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    pcModeMoveByMotion(arg0, arg1);
}

extern "C" void live__17MagLifePCModeTurnR9MagLifePC(void) {
}

extern "C" int pad__17MagLifePCModeTurnR9MagLifePCRC6BedPad(MagLifePCModeTurn *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    float diff = pcGetStickYaw(arg1) - arg0->m_startYaw;
    if (diff < -DOG_PI) {
        diff += DOG_PI2;
    } else if (diff >= DOG_PI) {
        diff -= DOG_PI2;
    }
    float limit = DOG_PI * 0.1f;
    int ok = 0;
    if (-limit <= diff && diff < limit) {
        ok = 1;
    }
    if (arg1->isMotionEnded() != 0 || !ok) {
        int e0 = arg1->m_move_input;
        if (e0 == 1) {
            pcSetMode(arg1, 2, 0U, 0);
            return 2;
        }
        if (e0 == 2) {
            pcSetMode(arg1, 3, 0U, 0);
            return 2;
        }
        pcSetMode(arg1, 1, 0U, 0);
        return 0;
    }
    pcTurnMove(arg0, arg1, arg2);
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWalkBlendMotions);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWalkDirectMotions);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWalkTurnMotions);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcAtkWaitStates);

extern "C" void init__22MagLifePCModeAtkWait2DR9MagLifePC(MagLifePCModeAtkWait2D *arg0, MagLifePC *arg1)
{
    int *last = &arg1->m_last0;
    int hhh = pcGetAttackHeight(arg1);
    if (hhh < 0) {
        arg1->m_target_id = 0;
        hhh = 0;
    }
    if (!(0 <= hhh && hhh < 5)) {
        ror_assert(D_002EAD28, 0x34C, "0 <= hhh && hhh < 5");
    }
    int wc = arg1->m_weapon;
    if (!(0 <= wc && wc < 4)) {
        ror_assert(D_002EAD28, 0x34E, "0 <= wc && wc < 4");
    }
    if (arg1->m_health_stat == 2) {
        wc += 4;
    }
    if (*last == 0xA || *last == 0xF || *last == 0x10 || *last == 0x11 || *last == 6) {
        arg1->startNextMotionState(s_pcAtkWaitStates[wc * 5 + hhh], -1);
    } else {
        changeMotionState(arg1, s_pcAtkWaitStates[wc * 5 + hhh], -1);
    }
    pcStopArmMotion(arg1);
    arg1->m_data = 0;
}

extern "C" float pcAtkTurnStep(MagLifePCModeAtkWait2D *arg0, float fparg0)
{
    if ((fparg0 <= -1.5707963f) || (fparg0 > 1.5707963f)) {
        return 0.0f;
    }
    if ((fparg0 <= 0.05f) && (fparg0 >= -0.05f)) {
        return 0.0f;
    }
    if (fparg0 < 0.0f) {
        return -0.1f;
    }
    return 0.1f;
}

extern "C" float pcGetTargetPos(MagLifePC *self, DogVector *theOut, int theId, int theFlag);
extern "C" float pcGetAngleTo(MagLifePC *arg0, float *theYaw, float *thePitch, const DogVector *thePos);
extern "C" void live__22MagLifePCModeAtkWait2DR9MagLifePC(MagLifePCModeAtkWait2D *arg0, MagLifePC *arg1)
{
    if (arg1->m_data == 0) {
        int target = arg1->m_target_id;
        if (target == 0) {
            arg1->m_data = 1;
        } else {
            DogVector pos;
            float yaw;
            float pitch;
            pcGetTargetPos(arg1, &pos, target, 0);
            float turn = pcAtkTurnStep(arg0, pcGetAngleTo(arg1, &yaw, &pitch, &pos));
            if (turn == 0.0f) {
                arg1->m_data = 1;
            } else {
            arg1->m_actor->addRotY(turn);
            arg1->m_actor->addBaseRotY(turn);
            }
        }
    }
}

extern "C" int pad__22MagLifePCModeAtkWait2DR9MagLifePCRC6BedPad(MagLifePCModeAtkWait2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_actor->getMotionTime() < 0.0f) {
        pcModeMoveByMotion(arg0, arg1);
        return 0;
    }
    if (arg1->m_attack_stat == 0) {
        pcSetMode(arg1, 0, 0, 0);
        return 2;
    }
    if (arg1->m_stick_mag > 0.0f) {
        pcSetMode(arg1, 6, 0, 0);
        return 2;
    }
    pcModeMoveByMotion(arg0, arg1);
    return 0;
}

extern "C" void init__22MagLifePCModeAtkMove2DR9MagLifePC(MagLifePCModeAtkMove2D *arg0, MagLifePC *arg1)
{
    pcPlayArmMotion(arg1);
    arg1->m_forced_motion_no = -1;
}

extern "C" void func_00121888(void) {
}

extern "C" void live__22MagLifePCModeAtkMove2DR9MagLifePC(void) {
}

extern "C" int pad__22MagLifePCModeAtkMove2DR9MagLifePCRC6BedPad(MagLifePCModeAtkMove2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_attack_stat == 0) {
        pcSetMode(arg1, 1, 0, 0);
        return 2;
    }
    if (!(arg1->m_stick_mag > 0.0f)) {
        pcSetMode(arg1, 5, 0, 0);
        return 2;
    }
    pcAimMove(arg1, arg2);
    return 0;
}

extern "C" void init__22MagLifePCModeAttackingR9MagLifePC(MagLifePCModeAttacking *arg0, MagLifePC *arg1)
{
    arg0->m_combo = 0;
    arg0->m_next = 0;
    arg0->m_atkKind = pcStartAttack(arg1, 0);
}

#include "utl/utlenemy.h"
extern "C" void pcGetAttackFrames(MagLifePC *, float *, float *);
extern "C" float pcGetHitPos(MagLifePC *, DogVector *, int, unsigned int);
extern "C" int utlIsEnemyInDamage(int);
extern "C" void mimuPrintVec(float *);
float vecDist(const float *, const float *);
extern "C" void pcHitObject(MagLifePC *, int, int, int);
extern "C" int pcGetAttackSound(MagLifePC *, int, int, int);
extern "C" void live__22MagLifePCModeAttackingR9MagLifePC(MagLifePCModeAttacking *arg0, MagLifePC *arg1)
{
    if (arg1->m_actor->isMotionRunning() == 0) {
        if (arg0->m_next != 0) {
            arg0->m_next = 0;
            if (arg0->m_combo < 2) {
                do {
                    arg0->m_combo++;
                } while (0);
                arg0->m_atkKind = pcStartAttack(arg1, arg0->m_combo);
                if ((arg0->m_atkKind & 0xFFFF) == 4) {
                    arg0->m_next = 0;
                    arg0->m_combo = 1;
                }
                return;
            }
        } else {
            arg0->m_next = 0;
        }
        register MagLifePC *pc PS2_REG("$4") = arg1;
        arg0->m_combo = 0;
        do {
        } while (0);
        pcSetMode(pc, 5, 2, 0);
        return;
    }

    pcModeMoveByMotion(arg0, arg1);
    if ((short)(arg0->m_atkKind >> 16) == 1) {
        return;
    }
    float minT;
    float maxT;
    pcGetAttackFrames(arg1, &minT, &maxT);
    float t = arg1->m_actor->getMotionFrame();
    if (t < minT || maxT < t) {
        return;
    }
    DogVector pos[8];
    float rad[8];
    for (int i = 0; i < 8; i++) {
        rad[i] = pcGetHitPos(arg1, &pos[i], arg0->m_atkKind, i);
#ifdef ROR_ENHANCE
        rad[i] *= g_enhance.reach;
#endif
    }
    UtlEnemyList eib;
    int num = utlListEnemies(&eib, 0);
    if (num > 0) {
        for (int i = 0; i < num; i++) {
            if (eib.m_info[i].m_obj_id == 0) {
                ror_assert(D_002EAD28, 0x489, "eib.m_info[i].m_obj_id != 0");
            }
            if (utlIsEnemyInDamage(eib.m_info[i].m_obj_id) != 0) {
                continue;
            }
            mimuPrintVec(&eib.m_info[i].m_pos.m_x);
            for (int j = 0; j < 8; j++) {
                if (rad[j] <= 0.0f) {
                    break;
                }
                if (vecDist(&eib.m_info[i].m_pos.m_x, &pos[j].m_x) < eib.m_info[i].m_radius + rad[j]) {
                    pcHitObject(arg1, eib.m_info[i].m_obj_id, arg0->m_combo, 0);
                    int snd = pcGetAttackSound(arg1, (unsigned short)arg0->m_atkKind, arg0->m_combo, 1);
                    if (snd > 0) {
                        utlPlaySound(snd, 0, 0);
                    }
                    break;
                }
            }
        }
    }
}

static inline int attackingCross_121C64(unsigned int buttons)
{
    return (buttons >> BEDPAD_BIT_CROSS) & 1;
}
extern "C" int pad__22MagLifePCModeAttackingR9MagLifePCRC6BedPad(MagLifePCModeAttacking *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (attackingCross_121C64(arg2->m_trigger)) {
        if ((unsigned short)((arg2->m_press >> BEDPAD_BIT_R1) & 1)) {
            if (arg1->m_actor->getMotionTimeRatio() >= 0.7f) {
                arg0->m_next = 1;
            }
        }
    }
#ifdef ROR_ENHANCE
    if (g_enhance.cancel != 0.0f && !((arg2->m_press >> BEDPAD_BIT_R1) & 1) && (short)(arg0->m_atkKind >> 16) != 1) {
        float minT;
        float maxT;
        pcGetAttackFrames(arg1, &minT, &maxT);
        if (arg1->m_actor->getMotionFrame() < minT) {
            arg0->m_next = 0;
            arg0->m_combo = 0;
            pcSetMode(arg1, 5, 2, 0);
        }
    }
#endif
    return 1;
}

extern "C" void init__19MagLifePCModeDamageR9MagLifePC(MagLifePCModeDamage *arg0, MagLifePC *arg1)
{
    int type = arg1->m_data;
    if (type != 0x11) {
        arg0->m_type = type;
    }
    int valid = (unsigned int)(type - 1) < 0x11U;
    if (!valid) {
        ror_assert(D_002EAD28, 0x4EB, "MAG_DAMAGE_NONE < type && type < MAG_MAX_DAMAGE");
    }
    pcStopArmMotion(arg1);
    if (valid) {
        switch (type) {
        case 1:
            utlPlaySound(0x1E, 0, 0);
            changeMotionState(arg1, 0x1C, -1);
            arg0->m_motion = 0x1C;
            break;
        case 2:
            utlPlaySound(0x1F, 0, 0);
            if (arg1->m_health_stat == 2) {
                changeMotionState(arg1, 0x1E, -1);
                arg0->m_motion = 0x1E;
            } else {
                changeMotionState(arg1, 0x1D, -1);
                arg0->m_motion = 0x1D;
            }
            break;
        case 3:
            utlPlaySound(0x22, 0, 0);
            arg0->m_motion = -1;
            break;
        case 4:
            utlPlaySound(0x20, 0, 0);
            utlPlaySound(1, 0, 0);
            changeMotionState(arg1, 0x20, -1);
            arg0->m_motion = 0x20;
            break;
        case 5:
            utlPlaySound(0x20, 0, 0);
            utlPlaySound(1, 0, 0);
            changeMotionState(arg1, 0x23, -1);
            arg0->m_motion = 0x23;
            break;
        case 7:
            changeMotionState(arg1, 0xB, -1);
            arg0->m_motion = 0xB;
            break;
        case 9:
            changeMotionState(arg1, 0x8B, -1);
            arg0->m_motion = 0x8B;
            break;
        case 10:
            changeMotionState(arg1, 0x8C, -1);
            arg0->m_motion = 0x8C;
            break;
        case 11:
            changeMotionState(arg1, 0x92, -1);
            arg0->m_motion = 0x92;
            break;
        case 12:
            changeMotionState(arg1, 0x8D, -1);
            arg0->m_motion = 0x8D;
            break;
        case 13:
            changeMotionState(arg1, 0x97, -1);
            arg0->m_motion = 0x97;
            break;
        case 14:
            changeMotionState(arg1, 0x9B, -1);
            arg0->m_motion = 0x9B;
            break;
        case 15:
            changeMotionState(arg1, 0x95, -1);
            arg0->m_motion = 0x95;
            break;
        case 16:
            changeMotionState(arg1, 0x96, -1);
            arg0->m_motion = 0x96;
            break;
        case 17:
        {
            int mot = arg0->m_motion;
            if (mot >= 0) {
                arg1->startNextMotionState(mot, -1);
            }
            break;
        }
        default:
            goto bad;
        }
    } else {
    bad:
        arg0->m_motion = -1;
        ror_assert(D_002EAD28, 0x573, D_002EAD60);
    }
    g_magSystem.vibrate(6);
}

extern "C" void live__19MagLifePCModeDamageR9MagLifePC(MagLifePCModeDamage *arg0, MagLifePC *arg1)
{
    pcModeMoveByMotion(arg0, arg1);
    if (arg1->isMotionEnded() != 0) {
        int dc = arg1->m_attack_stat;
        if (arg1->m_ctrlMode == 1 || arg1->m_ctrlMode == 3) {
            pcSetMode(arg1, 7, 0U, 0);
            return;
        }
        if (arg1->m_mode_hold.m_count != 0) {
            pcSetMode(arg1, 8, 0U, 0);
            return;
        }
        if (arg1->m_mode_ride.m_active != 0) {
            pcSetMode(arg1, 9, 3U, 0);
            return;
        }
        if (dc != 0) {
            pcSetMode(arg1, 5, 0U, 0);
            return;
        }
        pcSetMode(arg1, 1, 0U, 0);
        return;
    } else if (arg1->m_actor != 0 && arg1->m_actor->getMotionNo() < 2) {
        pcSetMode(arg1, 1, 0U, 0);
    }
}

extern "C" void init__17MagLifePCModeItemR9MagLifePC(MagLifePCModeItem *arg0, MagLifePC *arg1)
{
    int oid = arg1->m_data;
    if (oid == 0) {
        ror_assert(D_002EAD28, 0x5CE, "oid != 0");
    }
    DogVector pos;
    utlGetPos(&pos, oid);
    DogActor *actor = arg1->m_actor;
    if (actor == 0) {
        ror_assert(D_002EAD28, 0x5D4, "actor != __null");
    }
    DogVector actor_pos = actor->m_pos;
    float dy = -(pos.m_y - actor_pos.m_y);
    int mot;
    if (dy < 50.0f) {
        mot = 0x81;
    } else if (dy < 100.0f) {
        mot = 0x83;
    } else if (dy < 160.0f) {
        mot = 0x85;
    } else {
        mot = 0x87;
    }
    arg1->m_param = mot;
    changeMotionState(arg1, mot, -1);
}

extern "C" void live__17MagLifePCModeItemR9MagLifePC(MagLifePCModeItem *arg0, MagLifePC *arg1)
{
    int end = arg1->isMotionEnded();
    int &mot = arg1->m_param;
    MagScene *scene = arg1->m_scene;
    if (((mot - 0x81) & 1) == 0) {
        if (end != 0) {
            mot = mot + 1;
            changeMotionState(arg1, mot, -1);
            MagPCItemData itemdata[10];
            if (pcListItemsAhead(arg1, itemdata, 10, 50.0f) > 0) {
                if (pcCanTakeItem(arg1, itemdata[0].m_obj_id) != 0) {
                    utlPlaySound(3, 0, 0);
                    pcTakeItem(arg1, itemdata[0].m_obj_id);
                    int param[16];
                    param[0] = itemdata[0].m_unk14[0];
                    if (param[0] == 0xA64) {
                        func_0013F210(scene, 0x11, param, 1);
                        return;
                    }
                    scene->openSystemMessage(0x11, param, 1);
                    return;
                }
                scene->openSystemMessage(0x12, 0, 1);
            }
        }
    } else if (end != 0) {
        pcSetMode(arg1, 1, 0U, 0);
    }
}

extern "C" void init__18MagLifePCModeDogGoR9MagLifePC(MagLifePCModeDogGo *arg0, MagLifePC *arg1)
{
    int v = pcIsAttackStance(arg1);
    int mot = 0xF;
    if (arg1->m_ctrlMode == 3) {
        mot = 0x7E;
    } else if (v != 0) {
        mot = 0x12;
    } else if (arg1->m_health_stat == 2) {
        mot = 0x15;
    }
    changeMotionState(arg1, mot, -1);
    pcCallDog(arg1, 0xF, 1);
    arg1->m_data = 1;
}

extern "C" void live__18MagLifePCModeDogGoR9MagLifePC(MagLifePCModeDogGo *arg0, MagLifePC *arg1)
{
    int s1 = arg1->m_data;
    int v1 = arg1->isMotionEnded();
    if (s1 == 1) {
        if (v1 != 0) {
            pcCallDog(arg1, 0xF, 2);
            pcSetMode(arg1, 0, 0, 0);
        }
    } else if (s1 == 2) {
        if (v1 != 0) {
            pcSetMode(arg1, 0, 0, 0);
        }
    }
}

extern "C" void init__20MagLifePCModeDogComeR9MagLifePC(MagLifePCModeDogCome *arg0, MagLifePC *arg1)
{
    arg1->m_prev_move_input = 0;
    arg1->m_move_input = 0;
    if (arg1->m_weapon != 3) {
        MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)&arg1->m_scene->m_bwn_ctrl;
        DogVector bwnPos;
        bwnCtrlGetBwnPos(ctrl, &bwnPos);
        DogVector pcPos;
        arg1->getPosOfActor(&pcPos);
        float yaw;
        float dist = vecDistYaw(&pcPos.m_x, &yaw, &bwnPos.m_x);
        float diff = arg1->getActorRotY() - yaw;
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (diff >= -DOG_PI * 0.25f && diff < DOG_PI * 0.25f && dist >= 100.0f && dist < 130.0f && bwnCtrlCanHug(ctrl, 0) > 0) {
            pcSetMode(arg1, 0x12, 0U, 0);
            return;
        }
    }
    int v = pcIsAttackStance(arg1);
    int mot = 0x10;
    if (arg1->m_ctrlMode == 3) {
        mot = 0x7F;
    } else if (v != 0) {
        mot = 0x13;
    } else if (arg1->m_health_stat == 2) {
        mot = 0x16;
    }
    changeMotionState(arg1, mot, -1);
    pcCallDog(arg1, 0x10, 1);
    arg1->m_data = 1;
}

extern "C" void live__20MagLifePCModeDogComeR9MagLifePC(MagLifePCModeDogCome *arg0, MagLifePC *arg1)
{
    if (((unsigned int) (arg1->m_data - 1) < 2U) && (arg1->isMotionEnded() != 0)) {
        pcCallDog(arg1, 0x10, 2);
        pcSetMode(arg1, 0, 0, 0);
    }
}

extern "C" void init__20MagLifePCModeDogStayR9MagLifePC(MagLifePCModeDogStay *arg0, MagLifePC *arg1)
{
    pcCallDog(arg1, 0x11, 3);
    int v = pcIsAttackStance(arg1);
    int mot = 0x11;
    if (arg1->m_ctrlMode == 3) {
        mot = 0x80;
    } else if (v != 0) {
        mot = 0x14;
    } else if (arg1->m_health_stat == 2) {
        mot = 0x17;
    }
    changeMotionState(arg1, mot, -1);
    arg1->m_data = 1;
}

extern "C" void live__20MagLifePCModeDogStayR9MagLifePC(MagLifePCModeDogStay *arg0, MagLifePC *arg1)
{
    int s1 = arg1->m_data;
    int v1 = arg1->isMotionEnded();
    if (s1 == 1) {
        if (v1 != 0) {
            pcSetMode(arg1, 0, 0, 0);
        }
    } else if (s1 == 2) {
        if (v1 != 0) {
            pcSetMode(arg1, 0, 0, 0);
        }
    }
}

extern "C" void init__17MagLifePCModeHoldR9MagLifePC(MagLifePCModeHold *arg0, MagLifePC *arg1)
{
    arg1->m_prev_move_input = 0;
    arg1->m_move_input = 0;
    pcStopArmMotion(arg1);
    changeMotionState(arg1, 0xA, -1);
    arg1->m_data = 0;
}

extern "C" int pad__17MagLifePCModeHoldR9MagLifePCRC6BedPad(MagLifePCModeHold *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    int temp_s2;
    int temp_v1;

    temp_s2 = arg1->m_data;
    temp_v1 = arg1->isMotionEnded();
    if (arg2->m_dirCount >= 0x10) {
        pcSetMode(arg1, 0xC, 0U, 0);
        return 2;
    }
    if (temp_s2 == 0) {
        if (!(arg1->m_stick_mag > 0.0f)) {
            changeMotionState(arg1, 0xA, -1);
            goto block_8;
        }
        changeMotionState(arg1, 0xC, -1);
        arg1->m_data = 1;
        return 1;
    }
    if (temp_v1 != 0) {
        changeMotionState(arg1, 0xA, -1);
        arg1->m_data = 0;
    }
block_8:
    return 1;
}

extern "C" void init__23MagLifePCModeHoldAttackR9MagLifePC(MagLifePCModeHoldAttack *arg0, MagLifePC *arg1)
{
    changeMotionState(arg1, 0xD, -1);
    utlPlaySound(0x2E, 0, 0);
}

extern "C" void init__19MagLifePCModeUnholdR9MagLifePC(MagLifePCModeUnhold *arg0, MagLifePC *arg1)
{
    changeMotionState(arg1, 0xE, -1);
}

extern "C" void init__17MagLifePCModeRideR9MagLifePC(MagLifePCModeRide *arg0, MagLifePC *arg1)
{
    switch (arg1->m_data) {
    case 2:
        changeMotionState(arg1, 0x89, -1);
        arg0->m_type = 1;
        break;
    case 7:
        changeMotionState(arg1, 0x90, -1);
        arg0->m_type = 2;
        break;
    case 10:
        changeMotionState(arg1, 0x98, -1);
        arg0->m_type = 3;
        break;
    case 12:
        changeMotionState(arg1, 0x9C, -1);
        arg0->m_type = 4;
        break;
    case 3:
        switch (arg0->m_type) {
        case 1:
            changeMotionState(arg1, 0x8A, -1);
            break;
        case 2:
            changeMotionState(arg1, 0x91, -1);
            break;
        case 3:
            changeMotionState(arg1, 0x98, -1);
            break;
        case 4:
            changeMotionState(arg1, 0x9C, -1);
            break;
        default:
            ror_assert(D_002EAD28, 0x81D, D_002EAD60);
            break;
        }
        break;
    default:
        ror_assert(D_002EAD28, 0x822, D_002EAD60);
        break;
    }
    arg0->m_active = 1;
    arg1->m_param = 0;
}

extern "C" void live__17MagLifePCModeRideR9MagLifePC(MagLifePCModeRide *arg0, MagLifePC *arg1)
{
    pcModeMoveByMotion(arg0, arg1);
    int &flag = arg1->m_param;
    if (flag >= 2) {
        if (arg1->isMotionEnded() != 0) {
            pcSetMode(arg1, 0, 0U, 0);
        }
    } else if (flag > 0 && arg1->isMotionEnded() != 0) {
        if (arg0->m_type == 1) {
            changeMotionState(arg1, 0x8A, -1);
        } else if (arg0->m_type == 2) {
            changeMotionState(arg1, 0x91, -1);
        } else if (arg0->m_type == 3) {
            changeMotionState(arg1, 0x98, -1);
        } else if (arg0->m_type == 4) {
            changeMotionState(arg1, 0x9C, -1);
        }
        flag = 0;
    }
}

extern "C" int pad__17MagLifePCModeRideR9MagLifePCRC6BedPad(MagLifePCModeRide *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    int &flag = arg1->m_param;
    if (flag <= 0 && arg1->m_stick_mag > 0.0f) {
        int mot = arg1->getMotionState();
        if ((unsigned int)(mot - 0x8A) < 4U) {
            changeMotionState(arg1, 0x8E, -1);
            flag |= 1;
        } else if ((unsigned int)(mot - 0x91) < 2U) {
            changeMotionState(arg1, 0x93, -1);
            flag |= 1;
        } else if (mot == 0x98) {
            changeMotionState(arg1, 0x99, -1);
            flag |= 1;
        } else if (mot == 0x9C) {
            changeMotionState(arg1, 0x9D, -1);
            flag |= 1;
        }
    }
    return 1;
}

extern "C" void pcRideThrowOff(MagLifePCModeRide *arg0, MagLifePC *arg1, int arg2)
{
    int &step = arg1->m_data;
    int &flag = arg1->m_param;
    if (flag < 2) {
        step = arg2;
        switch (arg2) {
        case 6:
            changeMotionState(arg1, 0x8F, -1);
            flag = 2;
            arg0->m_active = 0;
            return;
        case 9:
            changeMotionState(arg1, 0x94, -1);
            flag = 2;
            arg0->m_active = 0;
            return;
        case 11:
            changeMotionState(arg1, 0x9A, -1);
            flag = 2;
            arg0->m_active = 0;
            return;
        case 13:
            changeMotionState(arg1, 0x9E, -1);
            flag = 2;
            arg0->m_active = 0;
            return;
        default:
            ror_assert(D_002EAD28, 0x8B1, D_002EAD60);
            break;
        }
    }
}

extern "C" void init__18MagLifePCModeRopedR9MagLifePC(MagLifePCModeRoped *arg0, MagLifePC *arg1)
{
    int var_s0 = 0;
    switch (arg1->m_ctrlMode) {
    case 1:
        var_s0 = 0x74;
        break;
    case 3:
        var_s0 = 0x79;
        break;
    default:
        ror_assert(D_002EAD28, 0x8C9, D_002EAD60);
        break;
    }
    changeMotionState(arg1, var_s0, -1);
}

extern "C" void live__18MagLifePCModeRopedR9MagLifePC(MagLifePCModeRoped *arg0, MagLifePC *arg1)
{
    pcRecoverStamina(arg1);
    pcModeMoveByMotion(arg0, arg1);
}

extern "C" int pad__18MagLifePCModeRopedR9MagLifePCRC6BedPad(MagLifePCModeRoped *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_attack_stat != 0) {
        pcSetMode(arg1, 5, 0U, 0);
        return 2;
    }
    int flag = arg1->m_ctrlMode;
    int mot;
    if (flag == 1) {
        mot = 0x74;
    } else {
        if (flag != 3) {
            ror_assert(D_002EAD28, 0x8F7, "flag == MAG_CTRL_PC_ROPED5");
        }
        mot = 0x79;
    }
    if (arg1->isMotionEnded() != 0 || arg1->getMotionState() == mot) {
        int dir = 0;
        if (arg1->m_stick_mag > 0.0f) {
            if (arg1->m_stickX > 0.3f) {
                dir = 2;
            } else if (arg1->m_stickX < -0.3f) {
                dir = 1;
            } else if (arg1->m_stickY > 0.3f) {
                dir = 4;
            } else if (arg1->m_stickY < -0.3f) {
                dir = 3;
            }
        }
        changeMotionState(arg1, mot + dir, -1);
        if (dir != 0) {
            int r = utlRandRange(0, 0x63);
            int snd;
            if (r < 0xF) {
                snd = 0x3F;
            } else if (r < 0x23) {
                snd = 0x32;
            } else if (r < 0x37) {
                snd = 0x33;
            } else if (r < 0x46) {
                snd = 0x2E;
            } else if (r < 0x55) {
                snd = 0x34;
            } else {
                snd = -1;
            }
            if (snd >= 0) {
                utlPlaySound(snd, 0xF, 0);
            }
        }
    }
    return 1;
}

extern "C" void init__19MagLifePCModeReloadR9MagLifePC(MagLifePCModeReload *arg0, MagLifePC *arg1)
{
    pcStopArmMotion(arg1);
    changeMotionState(arg1, 4, -1);
    pcStartReload(arg1);
}

extern "C" void live__19MagLifePCModeReloadR9MagLifePC(MagLifePCModeReload *arg0, MagLifePC *arg1)
{
    if (arg1->isMotionEnded() != 0) {
        int id = pcGetWeaponChrNo(arg1);
        if ((unsigned int)id < MAG_MAX_ACTOR) {
            DogActor *actor = arg1->m_scene->getActor(id);
            actor->changeMotion(actor->getMotionIDByName("wait2"), 1, 0.016666694f, -1, -1);
        }
        pcSetMode(arg1, 0, 0, 0);
    }
}

extern "C" void init__16MagLifePCModeHugR9MagLifePC(MagLifePCModeHug *arg0, MagLifePC *arg1)
{
    arg1->m_data = 0;
    changeMotionState(arg1, 5, -1);
    arg1->m_prev_move_input = 0;
    arg1->m_move_input = 0;
    bwnCtrlHug((MagLifeBwnCtrl *)&arg1->m_scene->m_bwn_ctrl, 0);
}

extern "C" void live__16MagLifePCModeHugR9MagLifePC(MagLifePCModeHug *arg0, MagLifePC *arg1)
{
    int &step = arg1->m_data;
    MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)&arg1->m_scene->m_bwn_ctrl;
    if (step == 0) {
        DogVector bwnPos;
        bwnCtrlGetBwnPos(ctrl, &bwnPos);
        DogVector pcPos;
        DogVector *ppc = &pcPos;
        arg1->getPosOfActor(ppc);
        bwnPos.set(bwnPos.m_x - ppc->m_x, bwnPos.m_y - ppc->m_y, bwnPos.m_z - ppc->m_z);
        float a = vecYaw(&bwnPos.m_x) - arg1->getActorRotY();
        float r;
        if (a < -DOG_PI) {
            r = a + DOG_PI2;
        } else {
            r = a;
            if (r >= DOG_PI) {
                r -= DOG_PI2;
            }
        }
        float diff = r;
        if (diff == 0.0f) {
            int work = utlRandRange(1, 2);
            step = work;
            if ((unsigned int)(work - 1) >= 2U) {
                ror_assert(D_002EAD28, 0x9DA, "work == 1 || work == 2");
            }
            return;
        }
        if (diff > 0.05f) {
            diff = 0.05f;
        }
        if (diff < -0.05f) {
            diff = -0.05f;
        }
        arg1->getActor()->addRotY(diff);
        arg1->getActor()->addBaseRotY(diff);
    } else if (step == 1 || step == 2) {
        if (bwnCtrlCanHug(ctrl, step) > 0) {
            changeMotionState(arg1, step + 0x18, -1);
            bwnCtrlHug(ctrl, step);
            step = 3;
        }
    } else if (arg1->isMotionEnded() != 0) {
        pcSetMode(arg1, 0, 0U, 0);
    }
}
