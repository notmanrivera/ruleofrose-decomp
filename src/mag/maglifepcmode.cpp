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
static inline void normAngle(float *angle)
{
    if (*angle < -DOG_PI) {
        *angle += DOG_PI2;
    } else if (*angle >= DOG_PI) {
        *angle -= DOG_PI2;
    }
}
static inline void clampAbs(float *valPtr, float max)
{
    float curVal = *valPtr;
    if (curVal < -max) {
        *valPtr = -max;
    } else if (curVal > max) {
        *valPtr = max;
    }
}
extern "C" int pcGetAttackHeight(MagLifePC *arg0);
extern const int s_pcAtkWaitStates[];
extern "C" int pcListItemsAhead(MagLifePC *, MagPCItemData *, int, float);
extern "C" int pcCanTakeItem(MagLifePC *, int);
extern "C" int pcTakeItem(MagLifePC *, int);
extern "C" int sceneRunPauseState(MagScene *, int, const int *, int);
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

extern "C" void pcModeMoveBy(MagLifePCMode *self, MagLifePC *pc, DogVector *deltaPos, float speed, float turnSpeed)
{
    pcMoveBy(pc, deltaPos, speed, turnSpeed);
}

extern "C" void pcModeMoveByMotion(MagLifePCMode *self, MagLifePC *pc)
{
    DogActor *actor = pc->m_actor;
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    if (actor->getBlendStep() < 0) {
        float frame = actor->getMotionFrame();
        if (frame >= 0.0f) {
            DogVector abs;
            float deltaTime = pcGetMotionSpeed(pc);
            actor->getAuxMove(frame * 2.0f, (frame + deltaTime) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
    }
    move.m_w = 1.0f;
    vecTurnY(&move.m_x, actor->m_rot.m_y);
    pcModeMoveBy(self, pc, &move, rot, turn);
}

extern "C" void live__13MagLifePCModeR9MagLifePC(MagLifePCMode *self, MagLifePC *pc)
{
    pcModeMoveByMotion(self, pc);
    if (pc->isMotionEnded() != 0) {
        pcSetMode(pc, 0, 0, 0);
    }
}

extern "C" void init__17MagLifePCModeNullR9MagLifePC(MagLifePCModeNull *self, MagLifePC *pc)
{
    if (pc->m_actor == 0) {
        return;
    }
    {
        int nextMode = pc->m_attack_stat;
        unsigned int modeData;
        if (pc->m_ctrlMode == 1 || pc->m_ctrlMode == 3) {
            nextMode = 7;
            modeData = 0;
            goto set_mode;
        }
        modeData = 0;
        if (pc->m_mode_hold.m_count != 0) {
            nextMode = 8;
            goto set_mode;
        }
        modeData = 3;
        if (pc->m_mode_ride.m_active != 0) {
            nextMode = 9;
            goto set_mode;
        }
        if (nextMode != 0) {
            nextMode = 5;
            modeData = 0;
            goto set_mode;
        }
        if (pc->m_last0 == 0xE) {
            nextMode = 0xE;
            modeData = 0x11;
        set_mode:
            pcSetMode(pc, nextMode, modeData, 0);
        } else {
            pcSetMode(pc, 1, 0, 0);
        }
    }
}

extern "C" void live__17MagLifePCModeNullR9MagLifePC(MagLifePCModeNull *self, MagLifePC *pc)
{
    if (pc->m_actor != 0) {
        pcSetMode(pc, 1, 0, 0);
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
extern "C" void init__17MagLifePCModeWaitR9MagLifePC(MagLifePCModeWait *self, MagLifePC *pc)
{
    int motion;
    int moveIn = pc->m_prev_move_input;
    int health = pc->m_health_stat;
    if (moveIn == 2) {
        if (health < 3) {
            moveIn = health;
        }
        motion = s_pcWaitRunStopMotions[moveIn];
    } else {
        motion = s_pcWaitMotions[health];
    }
    changeMotionState(pc, motion, -1);
    pcPlayHandMotion(pc, 0);
}

extern "C" void pcWaitPickMotion(MagLifePCModeWait *self, MagLifePC *pc)
{
    int cur = pc->m_health_stat;
    int prev = pc->m_prev_health_stat;
    if (prev != cur) {
        if (prev == 1 && cur == 0) {
            changeMotionState(pc, 8, -1);
        } else {
            changeMotionState(pc, 0, -1);
        }
    }
    if (cur == 0 && (pc->m_frames + 1) % 5400 == 0) {
        unsigned int randIdle = utlRandRange(0, 7);
        if (randIdle < 5U) {
            if (randIdle != 4) {
                changeMotionState(pc, randIdle + 0x9F, -1);
                return;
            }
            DogVector pos;
            pc->getPosOfActor(&pos);
            if (utlGetMapNo() == 0x35 && pos.m_x >= 1000.0f) {
                changeMotionState(pc, 0xA3, -1);
                return;
            }
            changeMotionState(pc, utlRandRange(0, 3) + 0x9F, -1);
        }
    }
}

extern "C" void live__17MagLifePCModeWaitR9MagLifePC(MagLifePCModeWait *self, MagLifePC *pc)
{
    pcRecoverStamina(pc);
    pcModeMoveByMotion(self, pc);
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD28);

extern "C" void pcTryPickUp(MagLifePC *);
extern const int D_002973CC[][5];
extern "C" int pad__17MagLifePCModeWaitR9MagLifePCRC6BedPad(MagLifePCModeWait *self, MagLifePC *pc, const BedPad *pad)
{
    unsigned int trigger = pad->m_trigger;
    if ((trigger >> BEDPAD_BIT_CROSS) & 1) {
        pcTryPickUp(pc);
        return 1;
    }

    int turn = pcCanTurnTo(pc, pc->m_actor->m_rot.m_y, pcGetStickYaw(pc));
    if (pc->m_attack_stat != 0) {
        pcSetMode(pc, 5, 0U, 0);
        return 2;
    }

    int health = pc->m_health_stat;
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

    float mag = pc->m_stick_mag;
    if (healthsw != 0) {
        int dir = 0;
        if (mag > 0.0f) {
            if (pc->m_stickX > 0.3f) {
                dir = 2;
            } else if (pc->m_stickX < -0.3f) {
                dir = 1;
            } else if (pc->m_stickY > 0.3f) {
                dir = 4;
            } else if (pc->m_stickY < -0.3f) {
                dir = 3;
            }
        }
        if ((unsigned int)(healthsw - 1) >= 2U) {
            ror_assert(D_002EAD28, 0x1D7, "1 <= healthsw && healthsw <= 2");
        }
        changeMotionState(pc, D_002973CC[healthsw][dir], -1);
        return 0;
    }

    if (mag > 0.0f) {
        if (!(turn != 0 || health >= 2)) {
            pcSetMode(pc, 4, 0U, 0);
        } else {
            if (pc->m_move_input == 1) {
                pcSetMode(pc, 2, 0U, 0);
            } else if (pc->m_move_input == 2) {
                pcSetMode(pc, 3, 0U, 0);
            } else {
                ror_assert(D_002EAD28, 0x1F4, D_002EAD60);
            }
        }
        return 2;
    }
    pcWaitPickMotion(self, pc);
    return 0;
}

extern "C" void pcModeTurnToStick(MagLifePCMode *self, MagLifePC *pc, const BedPad *pad)
{
    DogActor *actor = pc->m_actor;
    float diff = pcGetStickYaw(pc) - actor->m_rot.m_y;
    normAngle(&diff);
    float max = 0.2f;
    if (pc->m_health_stat == 2) {
        max = 0.14f;
    }
    clampAbs(&diff, max);
    actor->addRotY(diff);
    actor->addBaseRotY(diff);
    pcModeMoveByMotion(self, pc);
}

extern "C" void init__19MagLifePCModeWalk2DR9MagLifePC(MagLifePCModeWalk2D *self, MagLifePC *pc)
{
    int health = pc->m_health_stat;
    int prevMove = pc->m_prev_move_input;
    if (health >= 3) {
        health = 2;
    }
    int blending = pcIsBlending(pc);
    int *last = &pc->m_last0;
    if (blending != 0 || prevMove == 2 || *last == 4) {
        return changeMotionState(pc, s_pcWalkBlendMotions[health], -1);
    }
    if (prevMove == 0) {
        return changeMotionState(pc, s_pcWalkDirectMotions[health], -1);
    }
    changeMotionState(pc, s_pcWalkTurnMotions[health], -1);
}

extern "C" void pcWalkTurn(MagLifePCModeWalk2D *self, MagLifePC *pc, const BedPad *pad)
{
    pcModeTurnToStick(self, pc, pad);
}

extern "C" void live__19MagLifePCModeWalk2DR9MagLifePC(void) {
}

extern "C" int pad__19MagLifePCModeWalk2DR9MagLifePCRC6BedPad(MagLifePCModeWalk2D *self, MagLifePC *pc, const BedPad *pad)
{
    if (pc->m_attack_stat != 0) {
        pcSetMode(pc, 5, 0U, 0);
        return 2;
    }
    if (pc->m_stick_mag > 0.0f) {
        int needTurn = pcCanTurnTo(pc, pc->m_actor->m_rot.m_y, pcGetStickYaw(pc));
        int health = pc->m_health_stat;
        if (needTurn == 0 && health < 2) {
            pcSetMode(pc, 4, 0U, 0);
            return 2;
        }
        if (pc->m_move_input == 2) {
            pcSetMode(pc, 3, 0U, 0);
            return 2;
        }
        pcWalkTurn(self, pc, pad);
        return 1;
    }
    pcSetMode(pc, 1, 0U, 0);
    return 0;
}

extern "C" void init__18MagLifePCModeRun2DR9MagLifePC(MagLifePCModeRun2D *self, MagLifePC *pc)
{
    if (pc->m_prev_move_input == 0) {
        return changeMotionState(pc, 0x2F, -1);
    }
    changeMotionState(pc, 0x31, -1);
}

extern "C" void pcRunTurn(MagLifePCModeRun2D *self, MagLifePC *pc, const BedPad *pad)
{
    pcModeTurnToStick(self, pc, pad);
}

extern "C" void live__18MagLifePCModeRun2DR9MagLifePC(MagLifePCModeRun2D *self, MagLifePC *pc)
{
    pcTickStamina(pc);
}

extern "C" int pad__18MagLifePCModeRun2DR9MagLifePCRC6BedPad(MagLifePCModeRun2D *self, MagLifePC *pc, const BedPad *pad)
{
    if (pc->m_attack_stat != 0) {
        pcSetMode(pc, 5, 0U, 0);
        return 2;
    }
    if (pc->m_stick_mag > 0.0f) {
        if (pcCanTurnTo(pc, pc->m_actor->m_rot.m_y, pcGetStickYaw(pc)) != 0) {
            if (pc->m_move_input == 1) {
                pcSetMode(pc, 2, 0U, 0);
                return 2;
            }
        } else {
            pcSetMode(pc, 4, 0U, 0);
            return 2;
        }
        pcRunTurn(self, pc, pad);
        return 1;
    }
    pcSetMode(pc, 1, 0U, 0);
    return 0;
}

extern "C" void init__17MagLifePCModeTurnR9MagLifePC(MagLifePCModeTurn *self, MagLifePC *pc)
{
    if (pc->m_prev_move_input == 0) {
        changeMotionState(pc, 0x32, -1);
    } else if (pc->m_prev_move_input == 1) {
        changeMotionState(pc, 0x34, -1);
    } else if (pc->m_prev_move_input == 2) {
        changeMotionState(pc, 0x36, -1);
    }
    self->m_startYaw = pcGetStickYaw(pc);
}

extern "C" void pcTurnMove(MagLifePCModeTurn *self, MagLifePC *pc, const BedPad *pad)
{
    pcModeMoveByMotion(self, pc);
}

extern "C" void live__17MagLifePCModeTurnR9MagLifePC(void) {
}

extern "C" int pad__17MagLifePCModeTurnR9MagLifePCRC6BedPad(MagLifePCModeTurn *self, MagLifePC *pc, const BedPad *pad)
{
    float diff = pcGetStickYaw(pc) - self->m_startYaw;
    if (diff < -DOG_PI) {
        diff += DOG_PI2;
    } else if (diff >= DOG_PI) {
        diff -= DOG_PI2;
    }
    float limit = DOG_PI * 0.1f;
    int inRange = 0;
    if (-limit <= diff && diff < limit) {
        inRange = 1;
    }
    if (pc->isMotionEnded() != 0 || !inRange) {
        int moveIn = pc->m_move_input;
        if (moveIn == 1) {
            pcSetMode(pc, 2, 0U, 0);
            return 2;
        }
        if (moveIn == 2) {
            pcSetMode(pc, 3, 0U, 0);
            return 2;
        }
        pcSetMode(pc, 1, 0U, 0);
        return 0;
    }
    pcTurnMove(self, pc, pad);
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWalkBlendMotions);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWalkDirectMotions);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcWalkTurnMotions);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", s_pcAtkWaitStates);

extern "C" void init__22MagLifePCModeAtkWait2DR9MagLifePC(MagLifePCModeAtkWait2D *self, MagLifePC *pc)
{
    int *last = &pc->m_last0;
    int hhh = pcGetAttackHeight(pc);
    if (hhh < 0) {
        pc->m_target_id = 0;
        hhh = 0;
    }
    if (!(0 <= hhh && hhh < 5)) {
        ror_assert(D_002EAD28, 0x34C, "0 <= hhh && hhh < 5");
    }
    int weaponIdx = pc->m_weapon;
    if (!(0 <= weaponIdx && weaponIdx < 4)) {
        ror_assert(D_002EAD28, 0x34E, "0 <= wc && wc < 4");
    }
    if (pc->m_health_stat == 2) {
        weaponIdx += 4;
    }
    if (*last == 0xA || *last == 0xF || *last == 0x10 || *last == 0x11 || *last == 6) {
        pc->startNextMotionState(s_pcAtkWaitStates[weaponIdx * 5 + hhh], -1);
    } else {
        changeMotionState(pc, s_pcAtkWaitStates[weaponIdx * 5 + hhh], -1);
    }
    pcStopArmMotion(pc);
    pc->m_data = 0;
}

extern "C" float pcAtkTurnStep(MagLifePCModeAtkWait2D *self, float fparg0)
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
extern "C" void live__22MagLifePCModeAtkWait2DR9MagLifePC(MagLifePCModeAtkWait2D *self, MagLifePC *pc)
{
    if (pc->m_data == 0) {
        int target = pc->m_target_id;
        if (target == 0) {
            pc->m_data = 1;
        } else {
            DogVector pos;
            float yaw;
            float pitch;
            pcGetTargetPos(pc, &pos, target, 0);
            float turn = pcAtkTurnStep(self, pcGetAngleTo(pc, &yaw, &pitch, &pos));
            if (turn == 0.0f) {
                pc->m_data = 1;
            } else {
            pc->m_actor->addRotY(turn);
            pc->m_actor->addBaseRotY(turn);
            }
        }
    }
}

extern "C" int pad__22MagLifePCModeAtkWait2DR9MagLifePCRC6BedPad(MagLifePCModeAtkWait2D *self, MagLifePC *pc, const BedPad *pad)
{
    if (pc->m_actor->getMotionTime() < 0.0f) {
        pcModeMoveByMotion(self, pc);
        return 0;
    }
    if (pc->m_attack_stat == 0) {
        pcSetMode(pc, 0, 0, 0);
        return 2;
    }
    if (pc->m_stick_mag > 0.0f) {
        pcSetMode(pc, 6, 0, 0);
        return 2;
    }
    pcModeMoveByMotion(self, pc);
    return 0;
}

extern "C" void init__22MagLifePCModeAtkMove2DR9MagLifePC(MagLifePCModeAtkMove2D *self, MagLifePC *pc)
{
    pcPlayArmMotion(pc);
    pc->m_forced_motion_no = -1;
}

extern "C" void func_00121888(void) {
}

extern "C" void live__22MagLifePCModeAtkMove2DR9MagLifePC(void) {
}

extern "C" int pad__22MagLifePCModeAtkMove2DR9MagLifePCRC6BedPad(MagLifePCModeAtkMove2D *self, MagLifePC *pc, const BedPad *pad)
{
    if (pc->m_attack_stat == 0) {
        pcSetMode(pc, 1, 0, 0);
        return 2;
    }
    if (!(pc->m_stick_mag > 0.0f)) {
        pcSetMode(pc, 5, 0, 0);
        return 2;
    }
    pcAimMove(pc, pad);
    return 0;
}

extern "C" void init__22MagLifePCModeAttackingR9MagLifePC(MagLifePCModeAttacking *self, MagLifePC *pc)
{
    self->m_combo = 0;
    self->m_next = 0;
    self->m_atkKind = pcStartAttack(pc, 0);
}

#include "utl/utlenemy.h"
extern "C" void pcGetAttackFrames(MagLifePC *, float *, float *);
extern "C" float pcGetHitPos(MagLifePC *, DogVector *, int, unsigned int);
extern "C" int utlIsEnemyInDamage(int);
extern "C" void mimuPrintVec(float *);
float vecDist(const float *, const float *);
extern "C" void pcHitObject(MagLifePC *, int, int, int);
extern "C" int pcGetAttackSound(MagLifePC *, int, int, int);
extern "C" void live__22MagLifePCModeAttackingR9MagLifePC(MagLifePCModeAttacking *self, MagLifePC *pc)
{
    if (pc->m_actor->isMotionRunning() == 0) {
        if (self->m_next != 0) {
            self->m_next = 0;
            if (self->m_combo < 2) {
                do {
                    self->m_combo++;
                } while (0);
                self->m_atkKind = pcStartAttack(pc, self->m_combo);
                if ((self->m_atkKind & 0xFFFF) == 4) {
                    self->m_next = 0;
                    self->m_combo = 1;
                }
                return;
            }
        } else {
            self->m_next = 0;
        }
        register MagLifePC *targetPc PS2_REG("$4") = pc;
        self->m_combo = 0;
        do {
        } while (0);
        pcSetMode(targetPc, 5, 2, 0);
        return;
    }

    pcModeMoveByMotion(self, pc);
    if ((short)(self->m_atkKind >> 16) == 1) {
        return;
    }
    float minT;
    float maxT;
    pcGetAttackFrames(pc, &minT, &maxT);
    float frame = pc->m_actor->getMotionFrame();
    if (frame < minT || maxT < frame) {
        return;
    }
    DogVector pos[8];
    float rad[8];
    for (int i = 0; i < 8; i++) {
        rad[i] = pcGetHitPos(pc, &pos[i], self->m_atkKind, i);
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
                    pcHitObject(pc, eib.m_info[i].m_obj_id, self->m_combo, 0);
                    int snd = pcGetAttackSound(pc, (unsigned short)self->m_atkKind, self->m_combo, 1);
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
extern "C" int pad__22MagLifePCModeAttackingR9MagLifePCRC6BedPad(MagLifePCModeAttacking *self, MagLifePC *pc, const BedPad *pad)
{
    if (attackingCross_121C64(pad->m_trigger)) {
        if ((unsigned short)((pad->m_press >> BEDPAD_BIT_R1) & 1)) {
            if (pc->m_actor->getMotionTimeRatio() >= 0.7f) {
                self->m_next = 1;
            }
        }
    }
#ifdef ROR_ENHANCE
    if (g_enhance.cancel != 0.0f && !((pad->m_press >> BEDPAD_BIT_R1) & 1) && (short)(self->m_atkKind >> 16) != 1) {
        float minT;
        float maxT;
        pcGetAttackFrames(pc, &minT, &maxT);
        if (pc->m_actor->getMotionFrame() < minT) {
            self->m_next = 0;
            self->m_combo = 0;
            pcSetMode(pc, 5, 2, 0);
        }
    }
#endif
    return 1;
}

extern "C" void init__19MagLifePCModeDamageR9MagLifePC(MagLifePCModeDamage *self, MagLifePC *pc)
{
    int type = pc->m_data;
    if (type != 0x11) {
        self->m_type = type;
    }
    int isValid = (unsigned int)(type - 1) < 0x11U;
    if (!isValid) {
        ror_assert(D_002EAD28, 0x4EB, "MAG_DAMAGE_NONE < type && type < MAG_MAX_DAMAGE");
    }
    pcStopArmMotion(pc);
    if (isValid) {
        switch (type) {
        case 1:
            utlPlaySound(0x1E, 0, 0);
            changeMotionState(pc, 0x1C, -1);
            self->m_motion = 0x1C;
            break;
        case 2:
            utlPlaySound(0x1F, 0, 0);
            if (pc->m_health_stat == 2) {
                changeMotionState(pc, 0x1E, -1);
                self->m_motion = 0x1E;
            } else {
                changeMotionState(pc, 0x1D, -1);
                self->m_motion = 0x1D;
            }
            break;
        case 3:
            utlPlaySound(0x22, 0, 0);
            self->m_motion = -1;
            break;
        case 4:
            utlPlaySound(0x20, 0, 0);
            utlPlaySound(1, 0, 0);
            changeMotionState(pc, 0x20, -1);
            self->m_motion = 0x20;
            break;
        case 5:
            utlPlaySound(0x20, 0, 0);
            utlPlaySound(1, 0, 0);
            changeMotionState(pc, 0x23, -1);
            self->m_motion = 0x23;
            break;
        case 7:
            changeMotionState(pc, 0xB, -1);
            self->m_motion = 0xB;
            break;
        case 9:
            changeMotionState(pc, 0x8B, -1);
            self->m_motion = 0x8B;
            break;
        case 10:
            changeMotionState(pc, 0x8C, -1);
            self->m_motion = 0x8C;
            break;
        case 11:
            changeMotionState(pc, 0x92, -1);
            self->m_motion = 0x92;
            break;
        case 12:
            changeMotionState(pc, 0x8D, -1);
            self->m_motion = 0x8D;
            break;
        case 13:
            changeMotionState(pc, 0x97, -1);
            self->m_motion = 0x97;
            break;
        case 14:
            changeMotionState(pc, 0x9B, -1);
            self->m_motion = 0x9B;
            break;
        case 15:
            changeMotionState(pc, 0x95, -1);
            self->m_motion = 0x95;
            break;
        case 16:
            changeMotionState(pc, 0x96, -1);
            self->m_motion = 0x96;
            break;
        case 17:
        {
            int mot = self->m_motion;
            if (mot >= 0) {
                pc->startNextMotionState(mot, -1);
            }
            break;
        }
        default:
            goto bad;
        }
    } else {
    bad:
        self->m_motion = -1;
        ror_assert(D_002EAD28, 0x573, D_002EAD60);
    }
    g_magSystem.vibrate(6);
}

extern "C" void live__19MagLifePCModeDamageR9MagLifePC(MagLifePCModeDamage *self, MagLifePC *pc)
{
    pcModeMoveByMotion(self, pc);
    if (pc->isMotionEnded() != 0) {
        int atkStat = pc->m_attack_stat;
        if (pc->m_ctrlMode == 1 || pc->m_ctrlMode == 3) {
            pcSetMode(pc, 7, 0U, 0);
            return;
        }
        if (pc->m_mode_hold.m_count != 0) {
            pcSetMode(pc, 8, 0U, 0);
            return;
        }
        if (pc->m_mode_ride.m_active != 0) {
            pcSetMode(pc, 9, 3U, 0);
            return;
        }
        if (atkStat != 0) {
            pcSetMode(pc, 5, 0U, 0);
            return;
        }
        pcSetMode(pc, 1, 0U, 0);
        return;
    } else if (pc->m_actor != 0 && pc->m_actor->getMotionNo() < 2) {
        pcSetMode(pc, 1, 0U, 0);
    }
}

extern "C" void init__17MagLifePCModeItemR9MagLifePC(MagLifePCModeItem *self, MagLifePC *pc)
{
    int oid = pc->m_data;
    if (oid == 0) {
        ror_assert(D_002EAD28, 0x5CE, "oid != 0");
    }
    DogVector pos;
    utlGetPos(&pos, oid);
    DogActor *actor = pc->m_actor;
    if (actor == 0) {
        ror_assert(D_002EAD28, 0x5D4, "actor != __null");
    }
    DogVector actor_pos = actor->m_pos;
    float deltaY = -(pos.m_y - actor_pos.m_y);
    int mot;
    if (deltaY < 50.0f) {
        mot = 0x81;
    } else if (deltaY < 100.0f) {
        mot = 0x83;
    } else if (deltaY < 160.0f) {
        mot = 0x85;
    } else {
        mot = 0x87;
    }
    pc->m_param = mot;
    changeMotionState(pc, mot, -1);
}

extern "C" void live__17MagLifePCModeItemR9MagLifePC(MagLifePCModeItem *self, MagLifePC *pc)
{
    int end = pc->isMotionEnded();
    int &mot = pc->m_param;
    MagScene *scene = pc->m_scene;
    if (((mot - 0x81) & 1) == 0) {
        if (end != 0) {
            mot = mot + 1;
            changeMotionState(pc, mot, -1);
            MagPCItemData itemdata[10];
            if (pcListItemsAhead(pc, itemdata, 10, 50.0f) > 0) {
                if (pcCanTakeItem(pc, itemdata[0].m_obj_id) != 0) {
                    utlPlaySound(3, 0, 0);
                    pcTakeItem(pc, itemdata[0].m_obj_id);
                    int param[16];
                    param[0] = itemdata[0].m_unk14[0];
                    if (param[0] == 0xA64) {
                        sceneRunPauseState(scene, 0x11, param, 1);
                        return;
                    }
                    scene->openSystemMessage(0x11, param, 1);
                    return;
                }
                scene->openSystemMessage(0x12, 0, 1);
            }
        }
    } else if (end != 0) {
        pcSetMode(pc, 1, 0U, 0);
    }
}

extern "C" void init__18MagLifePCModeDogGoR9MagLifePC(MagLifePCModeDogGo *self, MagLifePC *pc)
{
    int inStance = pcIsAttackStance(pc);
    int mot = 0xF;
    if (pc->m_ctrlMode == 3) {
        mot = 0x7E;
    } else if (inStance != 0) {
        mot = 0x12;
    } else if (pc->m_health_stat == 2) {
        mot = 0x15;
    }
    changeMotionState(pc, mot, -1);
    pcCallDog(pc, 0xF, 1);
    pc->m_data = 1;
}

extern "C" void live__18MagLifePCModeDogGoR9MagLifePC(MagLifePCModeDogGo *self, MagLifePC *pc)
{
    int step = pc->m_data;
    int ended = pc->isMotionEnded();
    if (step == 1) {
        if (ended != 0) {
            pcCallDog(pc, 0xF, 2);
            pcSetMode(pc, 0, 0, 0);
        }
    } else if (step == 2) {
        if (ended != 0) {
            pcSetMode(pc, 0, 0, 0);
        }
    }
}

extern "C" void init__20MagLifePCModeDogComeR9MagLifePC(MagLifePCModeDogCome *self, MagLifePC *pc)
{
    pc->m_prev_move_input = 0;
    pc->m_move_input = 0;
    if (pc->m_weapon != 3) {
        MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)&pc->m_scene->m_bwn_ctrl;
        DogVector bwnPos;
        bwnCtrlGetBwnPos(ctrl, &bwnPos);
        DogVector pcPos;
        pc->getPosOfActor(&pcPos);
        float yaw;
        float dist = vecDistYaw(&pcPos.m_x, &yaw, &bwnPos.m_x);
        float diff = pc->getActorRotY() - yaw;
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (diff >= -DOG_PI * 0.25f && diff < DOG_PI * 0.25f && dist >= 100.0f && dist < 130.0f && bwnCtrlCanHug(ctrl, 0) > 0) {
            pcSetMode(pc, 0x12, 0U, 0);
            return;
        }
    }
    int inStance = pcIsAttackStance(pc);
    int mot = 0x10;
    if (pc->m_ctrlMode == 3) {
        mot = 0x7F;
    } else if (inStance != 0) {
        mot = 0x13;
    } else if (pc->m_health_stat == 2) {
        mot = 0x16;
    }
    changeMotionState(pc, mot, -1);
    pcCallDog(pc, 0x10, 1);
    pc->m_data = 1;
}

extern "C" void live__20MagLifePCModeDogComeR9MagLifePC(MagLifePCModeDogCome *self, MagLifePC *pc)
{
    if (((unsigned int) (pc->m_data - 1) < 2U) && (pc->isMotionEnded() != 0)) {
        pcCallDog(pc, 0x10, 2);
        pcSetMode(pc, 0, 0, 0);
    }
}

extern "C" void init__20MagLifePCModeDogStayR9MagLifePC(MagLifePCModeDogStay *self, MagLifePC *pc)
{
    pcCallDog(pc, 0x11, 3);
    int inStance = pcIsAttackStance(pc);
    int mot = 0x11;
    if (pc->m_ctrlMode == 3) {
        mot = 0x80;
    } else if (inStance != 0) {
        mot = 0x14;
    } else if (pc->m_health_stat == 2) {
        mot = 0x17;
    }
    changeMotionState(pc, mot, -1);
    pc->m_data = 1;
}

extern "C" void live__20MagLifePCModeDogStayR9MagLifePC(MagLifePCModeDogStay *self, MagLifePC *pc)
{
    int step = pc->m_data;
    int ended = pc->isMotionEnded();
    if (step == 1) {
        if (ended != 0) {
            pcSetMode(pc, 0, 0, 0);
        }
    } else if (step == 2) {
        if (ended != 0) {
            pcSetMode(pc, 0, 0, 0);
        }
    }
}

extern "C" void init__17MagLifePCModeHoldR9MagLifePC(MagLifePCModeHold *self, MagLifePC *pc)
{
    pc->m_prev_move_input = 0;
    pc->m_move_input = 0;
    pcStopArmMotion(pc);
    changeMotionState(pc, 0xA, -1);
    pc->m_data = 0;
}

extern "C" int pad__17MagLifePCModeHoldR9MagLifePCRC6BedPad(MagLifePCModeHold *self, MagLifePC *pc, const BedPad *pad)
{
    int step;
    int ended;

    step = pc->m_data;
    ended = pc->isMotionEnded();
    if (pad->m_dirCount >= 0x10) {
        pcSetMode(pc, 0xC, 0U, 0);
        return 2;
    }
    if (step == 0) {
        if (!(pc->m_stick_mag > 0.0f)) {
            changeMotionState(pc, 0xA, -1);
            goto block_8;
        }
        changeMotionState(pc, 0xC, -1);
        pc->m_data = 1;
        return 1;
    }
    if (ended != 0) {
        changeMotionState(pc, 0xA, -1);
        pc->m_data = 0;
    }
block_8:
    return 1;
}

extern "C" void init__23MagLifePCModeHoldAttackR9MagLifePC(MagLifePCModeHoldAttack *self, MagLifePC *pc)
{
    changeMotionState(pc, 0xD, -1);
    utlPlaySound(0x2E, 0, 0);
}

extern "C" void init__19MagLifePCModeUnholdR9MagLifePC(MagLifePCModeUnhold *self, MagLifePC *pc)
{
    changeMotionState(pc, 0xE, -1);
}

extern "C" void init__17MagLifePCModeRideR9MagLifePC(MagLifePCModeRide *self, MagLifePC *pc)
{
    switch (pc->m_data) {
    case 2:
        changeMotionState(pc, 0x89, -1);
        self->m_type = 1;
        break;
    case 7:
        changeMotionState(pc, 0x90, -1);
        self->m_type = 2;
        break;
    case 10:
        changeMotionState(pc, 0x98, -1);
        self->m_type = 3;
        break;
    case 12:
        changeMotionState(pc, 0x9C, -1);
        self->m_type = 4;
        break;
    case 3:
        switch (self->m_type) {
        case 1:
            changeMotionState(pc, 0x8A, -1);
            break;
        case 2:
            changeMotionState(pc, 0x91, -1);
            break;
        case 3:
            changeMotionState(pc, 0x98, -1);
            break;
        case 4:
            changeMotionState(pc, 0x9C, -1);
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
    self->m_active = 1;
    pc->m_param = 0;
}

extern "C" void live__17MagLifePCModeRideR9MagLifePC(MagLifePCModeRide *self, MagLifePC *pc)
{
    pcModeMoveByMotion(self, pc);
    int &flag = pc->m_param;
    if (flag >= 2) {
        if (pc->isMotionEnded() != 0) {
            pcSetMode(pc, 0, 0U, 0);
        }
    } else if (flag > 0 && pc->isMotionEnded() != 0) {
        if (self->m_type == 1) {
            changeMotionState(pc, 0x8A, -1);
        } else if (self->m_type == 2) {
            changeMotionState(pc, 0x91, -1);
        } else if (self->m_type == 3) {
            changeMotionState(pc, 0x98, -1);
        } else if (self->m_type == 4) {
            changeMotionState(pc, 0x9C, -1);
        }
        flag = 0;
    }
}

extern "C" int pad__17MagLifePCModeRideR9MagLifePCRC6BedPad(MagLifePCModeRide *self, MagLifePC *pc, const BedPad *pad)
{
    int &flag = pc->m_param;
    if (flag <= 0 && pc->m_stick_mag > 0.0f) {
        int mot = pc->getMotionState();
        if ((unsigned int)(mot - 0x8A) < 4U) {
            changeMotionState(pc, 0x8E, -1);
            flag |= 1;
        } else if ((unsigned int)(mot - 0x91) < 2U) {
            changeMotionState(pc, 0x93, -1);
            flag |= 1;
        } else if (mot == 0x98) {
            changeMotionState(pc, 0x99, -1);
            flag |= 1;
        } else if (mot == 0x9C) {
            changeMotionState(pc, 0x9D, -1);
            flag |= 1;
        }
    }
    return 1;
}

extern "C" void pcRideThrowOff(MagLifePCModeRide *self, MagLifePC *pc, int rideMode)
{
    int &step = pc->m_data;
    int &flag = pc->m_param;
    if (flag < 2) {
        step = rideMode;
        switch (rideMode) {
        case 6:
            changeMotionState(pc, 0x8F, -1);
            flag = 2;
            self->m_active = 0;
            return;
        case 9:
            changeMotionState(pc, 0x94, -1);
            flag = 2;
            self->m_active = 0;
            return;
        case 11:
            changeMotionState(pc, 0x9A, -1);
            flag = 2;
            self->m_active = 0;
            return;
        case 13:
            changeMotionState(pc, 0x9E, -1);
            flag = 2;
            self->m_active = 0;
            return;
        default:
            ror_assert(D_002EAD28, 0x8B1, D_002EAD60);
            break;
        }
    }
}

extern "C" void init__18MagLifePCModeRopedR9MagLifePC(MagLifePCModeRoped *self, MagLifePC *pc)
{
    int mot = 0;
    switch (pc->m_ctrlMode) {
    case 1:
        mot = 0x74;
        break;
    case 3:
        mot = 0x79;
        break;
    default:
        ror_assert(D_002EAD28, 0x8C9, D_002EAD60);
        break;
    }
    changeMotionState(pc, mot, -1);
}

extern "C" void live__18MagLifePCModeRopedR9MagLifePC(MagLifePCModeRoped *self, MagLifePC *pc)
{
    pcRecoverStamina(pc);
    pcModeMoveByMotion(self, pc);
}

extern "C" int pad__18MagLifePCModeRopedR9MagLifePCRC6BedPad(MagLifePCModeRoped *self, MagLifePC *pc, const BedPad *pad)
{
    if (pc->m_attack_stat != 0) {
        pcSetMode(pc, 5, 0U, 0);
        return 2;
    }
    int flag = pc->m_ctrlMode;
    int mot;
    if (flag == 1) {
        mot = 0x74;
    } else {
        if (flag != 3) {
            ror_assert(D_002EAD28, 0x8F7, "flag == MAG_CTRL_PC_ROPED5");
        }
        mot = 0x79;
    }
    if (pc->isMotionEnded() != 0 || pc->getMotionState() == mot) {
        int dir = 0;
        if (pc->m_stick_mag > 0.0f) {
            if (pc->m_stickX > 0.3f) {
                dir = 2;
            } else if (pc->m_stickX < -0.3f) {
                dir = 1;
            } else if (pc->m_stickY > 0.3f) {
                dir = 4;
            } else if (pc->m_stickY < -0.3f) {
                dir = 3;
            }
        }
        changeMotionState(pc, mot + dir, -1);
        if (dir != 0) {
            int randVal = utlRandRange(0, 0x63);
            int snd;
            if (randVal < 0xF) {
                snd = 0x3F;
            } else if (randVal < 0x23) {
                snd = 0x32;
            } else if (randVal < 0x37) {
                snd = 0x33;
            } else if (randVal < 0x46) {
                snd = 0x2E;
            } else if (randVal < 0x55) {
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

extern "C" void init__19MagLifePCModeReloadR9MagLifePC(MagLifePCModeReload *self, MagLifePC *pc)
{
    pcStopArmMotion(pc);
    changeMotionState(pc, 4, -1);
    pcStartReload(pc);
}

extern "C" void live__19MagLifePCModeReloadR9MagLifePC(MagLifePCModeReload *self, MagLifePC *pc)
{
    if (pc->isMotionEnded() != 0) {
        int weaponChr = pcGetWeaponChrNo(pc);
        if ((unsigned int)weaponChr < MAG_MAX_ACTOR) {
            DogActor *actor = pc->m_scene->getActor(weaponChr);
            actor->changeMotion(actor->getMotionIDByName("wait2"), 1, 0.016666694f, -1, -1);
        }
        pcSetMode(pc, 0, 0, 0);
    }
}

extern "C" void init__16MagLifePCModeHugR9MagLifePC(MagLifePCModeHug *self, MagLifePC *pc)
{
    pc->m_data = 0;
    changeMotionState(pc, 5, -1);
    pc->m_prev_move_input = 0;
    pc->m_move_input = 0;
    bwnCtrlHug((MagLifeBwnCtrl *)&pc->m_scene->m_bwn_ctrl, 0);
}

extern "C" void live__16MagLifePCModeHugR9MagLifePC(MagLifePCModeHug *self, MagLifePC *pc)
{
    int &step = pc->m_data;
    MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)&pc->m_scene->m_bwn_ctrl;
    if (step == 0) {
        DogVector bwnPos;
        bwnCtrlGetBwnPos(ctrl, &bwnPos);
        DogVector pcPos;
        DogVector *ppc = &pcPos;
        pc->getPosOfActor(ppc);
        bwnPos.set(bwnPos.m_x - ppc->m_x, bwnPos.m_y - ppc->m_y, bwnPos.m_z - ppc->m_z);
        float rawDiff = vecYaw(&bwnPos.m_x) - pc->getActorRotY();
        float wrappedDiff;
        if (rawDiff < -DOG_PI) {
            wrappedDiff = rawDiff + DOG_PI2;
        } else {
            wrappedDiff = rawDiff;
            if (wrappedDiff >= DOG_PI) {
                wrappedDiff -= DOG_PI2;
            }
        }
        float diff = wrappedDiff;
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
        pc->getActor()->addRotY(diff);
        pc->getActor()->addBaseRotY(diff);
    } else if (step == 1 || step == 2) {
        if (bwnCtrlCanHug(ctrl, step) > 0) {
            changeMotionState(pc, step + 0x18, -1);
            bwnCtrlHug(ctrl, step);
            step = 3;
        }
    } else if (pc->isMotionEnded() != 0) {
        pcSetMode(pc, 0, 0U, 0);
    }
}
