#include "include_asm.h"
#include "mag/maglifepc.h"
#include "mag/magscene.h"
#include "mag/magsystem.h"
#include "dog/dogactor.h"
float vecYaw(const float *);
extern "C" void func_0012BA2C(void *, DogVector *);
extern "C" int func_0012B870(void *, int);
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
extern "C" int func_0012CA28(MagLifePC *arg0);
extern const int D_002EAD98[];
extern "C" int func_0011C64C(MagLifePC *, MagPCItemData *, int, float);
extern "C" int func_0011CBF4(MagLifePC *, int);
extern "C" int func_0011CC14(MagLifePC *, int);
extern "C" int func_0013F210(MagScene *, int, const int *, int);
extern "C" int func_0010423C(int theMin, int theMax);
extern "C" int func_001034B8();
extern "C" float func_0011D720(MagLifePC *);
void vecTurnY(float *, float);
extern "C" void func_00102AB8(void *theOut, int theA);
extern "C" int func_0011BE30(MagLifePC *);
extern const int D_002EAD68[];
extern const int D_002EAD78[];
extern const int D_002EAD88[];
extern "C" int func_0011A028(MagLifePC *);
extern "C" int func_0011CE50(MagLifePC *);
extern "C" int func_0011AF04(MagLifePC *);
extern "C" int func_0011B204(MagLifePC *, float, float);

extern "C" void func_001026B0(int, int, int);
extern "C" int func_0011A054(MagLifePC *);
extern "C" void func_0011A320(MagLifePC *, int, short);
extern "C" void func_0011AF30(MagLifePC *, int, int);
extern "C" float func_0011B128(MagLifePC *);
extern "C" void func_0011BDC0(MagLifePC *);
extern "C" void func_0011BE00(MagLifePC *);
extern "C" int func_0011C1E8(MagLifePC *, int, unsigned int, int);
extern "C" void func_0011D06C(MagLifePC *);
extern "C" void func_0011DF7C(MagLifePC *);
extern "C" void func_0011DFD0(MagLifePC *);
extern "C" void func_0011EE00(MagLifePC *, int);
extern "C" void func_0011FF10(MagLifePC *, const BedPad *);
extern "C" void X_func_001207A8(...) asm("func_001207A8");
extern "C" void X_func_00120DEC(...) asm("func_00120DEC");
extern "C" void func_0012B788(void *, unsigned int);
extern "C" int func_0012C31C(MagLifePC *, int);
extern "C" void ror_assert(const char *, int, const char *);
extern const char D_002EAD28[];
extern const char D_002EAD60[];

extern "C" void func_00120788(MagLifePCMode *arg0, MagLifePC *arg1, DogVector *arg2, float arg3, float arg4)
{
    func_0011EE00(arg1, (int)arg2);
}

extern "C" void func_001207A8(MagLifePCMode *arg0, MagLifePC *arg1)
{
    DogActor *actor = arg1->m_actor;
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    if (actor->func_0010DB18() < 0) {
        float t = actor->func_0010DA4C();
        if (t >= 0.0f) {
            DogVector abs;
            float dt = func_0011D720(arg1);
            actor->func_00109348(t * 2.0f, (t + dt) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
    }
    move.m_w = 1.0f;
    vecTurnY(&move.m_x, actor->m_rot.m_y);
    func_00120788(arg0, arg1, &move, rot, turn);
}

extern "C" void live__13MagLifePCModeR9MagLifePC(MagLifePCMode *arg0, MagLifePC *arg1)
{
    X_func_001207A8();
    if (func_0011A054(arg1) != 0) {
        func_0011C1E8(arg1, 0, 0, 0);
    }
}

extern "C" void init__17MagLifePCModeNullR9MagLifePC(MagLifePCModeNull *arg0, MagLifePC *arg1)
{
    if (arg1->m_actor == 0) {
        return;
    }
    {
        int var_a1 = arg1->m_unkDC;
        unsigned int var_a2;
        if (arg1->m_unk54 == 1 || arg1->m_unk54 == 3) {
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
        if (arg1->m_mode_ride.m_unk04 != 0) {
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
            func_0011C1E8(arg1, var_a1, var_a2, 0);
        } else {
            func_0011C1E8(arg1, 1, 0, 0);
        }
    }
}

extern "C" void live__17MagLifePCModeNullR9MagLifePC(MagLifePCModeNull *arg0, MagLifePC *arg1)
{
    if (arg1->m_actor != 0) {
        func_0011C1E8(arg1, 1, 0, 0);
    }
}

// NON_MATCHING: 17/30 differ, 4 relocs differ (size 0x78, game 0x74), 3 edits
#ifdef NON_MATCHING
extern "C" void func_0011DFF8(MagLifePC *, int);
extern const int D_002EAD00[];
extern const int D_002EAD10[];
extern "C" void init__17MagLifePCModeWaitR9MagLifePC(MagLifePCModeWait *arg0, MagLifePC *arg1)
{
    int var_a1;
    int a1 = arg1->m_prev_move_input;
    int v1 = arg1->m_health_stat;
    if (a1 == 2) {
        if (v1 < 3) {
            a1 = v1;
        }
        var_a1 = D_002EAD00[a1];
    } else {
        var_a1 = D_002EAD10[v1];
    }
    func_0011A320(arg1, var_a1, -1);
    func_0011DFF8(arg1, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifepcmode", init__17MagLifePCModeWaitR9MagLifePC);
#endif

extern "C" void func_00120A54(MagLifePCModeWait *arg0, MagLifePC *arg1)
{
    int cur = arg1->m_health_stat;
    int prev = arg1->m_prev_health_stat;
    if (prev != cur) {
        if (prev == 1 && cur == 0) {
            func_0011A320(arg1, 8, -1);
        } else {
            func_0011A320(arg1, 0, -1);
        }
    }
    if (cur == 0 && (arg1->m_frames + 1) % 5400 == 0) {
        unsigned int r = func_0010423C(0, 7);
        if (r < 5U) {
            if (r != 4) {
                func_0011A320(arg1, r + 0x9F, -1);
                return;
            }
            DogVector pos;
            arg1->func_00119F88(&pos);
            if (func_001034B8() == 0x35 && pos.m_x >= 1000.0f) {
                func_0011A320(arg1, 0xA3, -1);
                return;
            }
            func_0011A320(arg1, func_0010423C(0, 3) + 0x9F, -1);
        }
    }
}

extern "C" void live__17MagLifePCModeWaitR9MagLifePC(MagLifePCModeWait *arg0, MagLifePC *arg1)
{
    func_0011BE00(arg1);
    X_func_001207A8(arg0, arg1);
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD28);

// NON_MATCHING: 40/136 differ, 5 relocs differ (size 0x220, game 0x210), 18 edits
#ifdef NON_MATCHING
extern "C" void func_0011B07C(MagLifePC *);
extern const int D_002973CC[][5];
extern "C" int pad__17MagLifePCModeWaitR9MagLifePCRC6BedPad(MagLifePCModeWait *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    unsigned int trigger = arg2->m_trigger;
    if ((trigger >> BEDPAD_BIT_CROSS) & 1) {
        func_0011B07C(arg1);
        return 1;
    }

    int turn = func_0011B204(arg1, arg1->m_actor->m_rot.m_y, func_0011B128(arg1));
    if (arg1->m_unkDC != 0) {
        func_0011C1E8(arg1, 5, 0U, 0);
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

    float mag = arg1->m_unk104;
    if (healthsw != 0) {
        int dir = 0;
        if (mag > 0.0f) {
            if (arg1->m_unk108 > 0.3f) {
                dir = 2;
            } else if (arg1->m_unk108 < -0.3f) {
                dir = 1;
            } else if (arg1->m_unk10C > 0.3f) {
                dir = 4;
            } else if (arg1->m_unk10C < -0.3f) {
                dir = 3;
            }
        }
        if ((unsigned int)(healthsw - 1) >= 2U) {
            ror_assert(D_002EAD28, 0x1D7, "1 <= healthsw && healthsw <= 2");
        }
        func_0011A320(arg1, D_002973CC[healthsw][dir], -1);
        return 0;
    }

    if (mag > 0.0f) {
        if (turn != 0 || health >= 2) {
            if (arg1->m_unkE0 == 1) {
                func_0011C1E8(arg1, 2, 0U, 0);
            } else if (arg1->m_unkE0 == 2) {
                func_0011C1E8(arg1, 3, 0U, 0);
            } else {
                ror_assert(D_002EAD28, 0x1F4, D_002EAD60);
            }
        } else {
            func_0011C1E8(arg1, 4, 0U, 0);
        }
        return 2;
    }
    func_00120A54(arg0, arg1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifepcmode", pad__17MagLifePCModeWaitR9MagLifePCRC6BedPad);
#endif

extern "C" void func_00120DEC(MagLifePCMode *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    DogActor *actor = arg1->m_actor;
    float diff = func_0011B128(arg1) - actor->m_rot.m_y;
    normAngle(&diff);
    float max = 0.2f;
    if (arg1->m_health_stat == 2) {
        max = 0.14f;
    }
    clampAbs(&diff, max);
    actor->addRotY(diff);
    actor->func_0010E7DC(diff);
    X_func_001207A8(arg0, arg1);
}

extern "C" void MagLifePCModeWalk2D__vfunc_01(MagLifePCModeWalk2D *arg0, MagLifePC *arg1)
{
    int e4 = arg1->m_health_stat;
    int ec = arg1->m_prev_move_input;
    if (e4 >= 3) {
        e4 = 2;
    }
    int r = func_0011BE30(arg1);
    int *last = &arg1->m_last0;
    if (r != 0 || ec == 2 || *last == 4) {
        return func_0011A320(arg1, D_002EAD68[e4], -1);
    }
    if (ec == 0) {
        return func_0011A320(arg1, D_002EAD78[e4], -1);
    }
    func_0011A320(arg1, D_002EAD88[e4], -1);
}

extern "C" void func_00121054(MagLifePCModeWalk2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    X_func_00120DEC(arg0, arg1, arg2);
}

extern "C" void MagLifePCModeWalk2D__vfunc_02(void) {
}

extern "C" int MagLifePCModeWalk2D__vfunc_03(MagLifePCModeWalk2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_unkDC != 0) {
        func_0011C1E8(arg1, 5, 0U, 0);
        return 2;
    }
    if (arg1->m_unk104 > 0.0f) {
        int r = func_0011B204(arg1, arg1->m_actor->m_rot.m_y, func_0011B128(arg1));
        int e4 = arg1->m_health_stat;
        if (r == 0 && e4 < 2) {
            func_0011C1E8(arg1, 4, 0U, 0);
            return 2;
        }
        if (arg1->m_unkE0 == 2) {
            func_0011C1E8(arg1, 3, 0U, 0);
            return 2;
        }
        func_00121054(arg0, arg1, arg2);
        return 1;
    }
    func_0011C1E8(arg1, 1, 0U, 0);
    return 0;
}

extern "C" void MagLifePCModeRun2D__vfunc_01(MagLifePCModeRun2D *arg0, MagLifePC *arg1)
{
    if (arg1->m_prev_move_input == 0) {
        return func_0011A320(arg1, 0x2F, -1);
    }
    func_0011A320(arg1, 0x31, -1);
}

extern "C" void func_001211AC(MagLifePCModeRun2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    X_func_00120DEC(arg0, arg1, arg2);
}

extern "C" void MagLifePCModeRun2D__vfunc_02(MagLifePCModeRun2D *arg0, MagLifePC *arg1)
{
    func_0011BDC0(arg1);
}

// NON_MATCHING: 26/58 differ, 3 relocs differ (size 0xE8, game 0xE4), 14 edits
#ifdef NON_MATCHING
extern "C" int MagLifePCModeRun2D__vfunc_03(MagLifePCModeRun2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_unkDC != 0) {
        func_0011C1E8(arg1, 5, 0U, 0);
        return 2;
    }
    if (arg1->m_unk104 > 0.0f) {
        if (func_0011B204(arg1, arg1->m_actor->m_rot.m_y, func_0011B128(arg1)) != 0) {
            if (arg1->m_unkE0 == 1) {
                func_0011C1E8(arg1, 2, 0U, 0);
                return 2;
            }
            func_001211AC(arg0, arg1, arg2);
            return 1;
        }
        func_0011C1E8(arg1, 4, 0U, 0);
        return 2;
    }
    func_0011C1E8(arg1, 1, 0U, 0);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifepcmode", MagLifePCModeRun2D__vfunc_03);
#endif

extern "C" void MagLifePCModeTurn__vfunc_01(MagLifePCModeTurn *arg0, MagLifePC *arg1)
{
    if (arg1->m_prev_move_input == 0) {
        func_0011A320(arg1, 0x32, -1);
    } else if (arg1->m_prev_move_input == 1) {
        func_0011A320(arg1, 0x34, -1);
    } else if (arg1->m_prev_move_input == 2) {
        func_0011A320(arg1, 0x36, -1);
    }
    arg0->m_unk04 = func_0011B128(arg1);
}

extern "C" void func_00121348(MagLifePCModeTurn *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    X_func_001207A8(arg0, arg1, arg2);
}

extern "C" void MagLifePCModeTurn__vfunc_02(void) {
}

extern "C" int MagLifePCModeTurn__vfunc_03(MagLifePCModeTurn *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    float diff = func_0011B128(arg1) - arg0->m_unk04;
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
    if (func_0011A054(arg1) != 0 || !ok) {
        int e0 = arg1->m_unkE0;
        if (e0 == 1) {
            func_0011C1E8(arg1, 2, 0U, 0);
            return 2;
        }
        if (e0 == 2) {
            func_0011C1E8(arg1, 3, 0U, 0);
            return 2;
        }
        func_0011C1E8(arg1, 1, 0U, 0);
        return 0;
    }
    func_00121348(arg0, arg1, arg2);
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD68);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD78);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD88);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmode", D_002EAD98);

extern "C" void init__22MagLifePCModeAtkWait2DR9MagLifePC(MagLifePCModeAtkWait2D *arg0, MagLifePC *arg1)
{
    int *last = &arg1->m_last0;
    int hhh = func_0012CA28(arg1);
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
        arg1->func_0011A27C(D_002EAD98[wc * 5 + hhh], -1);
    } else {
        func_0011A320(arg1, D_002EAD98[wc * 5 + hhh], -1);
    }
    func_0011DFD0(arg1);
    arg1->m_data = 0;
}

extern "C" float func_00121604(MagLifePCModeAtkWait2D *arg0, float fparg0)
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

// NON_MATCHING: 44/72 differ, 1 reloc differs (size 0x120, game 0x11C), 14 edits
#ifdef NON_MATCHING
extern "C" float func_0011CE5C(MagLifePC *self, DogVector *theOut, int theId, int theFlag);
extern "C" float func_0012BEDC(MagLifePC *arg0, float *theYaw, float *thePitch, const DogVector *thePos);
extern "C" void live__22MagLifePCModeAtkWait2DR9MagLifePC(MagLifePCModeAtkWait2D *arg0, MagLifePC *arg1)
{
    if (arg1->m_data == 0) {
        register int target PS2_REG("$6") = arg1->m_target_id;
        register float turn PS2_REG("$f12");
        if (target == 0) {
            goto block_5;
        }
        {
            DogVector pos;
            float yaw;
            float pitch;
            func_0011CE5C(arg1, &pos, target, 0);
            turn = func_00121604(arg0, func_0012BEDC(arg1, &yaw, &pitch, &pos));
        }
        if (turn == 0.0f) {
        block_5:
            arg1->m_data = 1;
            return;
        }
        arg1->m_actor->addRotY(turn);
        arg1->m_actor->func_0010E7DC(turn);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifepcmode", live__22MagLifePCModeAtkWait2DR9MagLifePC);
#endif

extern "C" int pad__22MagLifePCModeAtkWait2DR9MagLifePCRC6BedPad(MagLifePCModeAtkWait2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_actor->func_0010D9EC() < 0.0f) {
        X_func_001207A8(arg0, arg1);
        return 0;
    }
    if (arg1->m_unkDC == 0) {
        func_0011C1E8(arg1, 0, 0, 0);
        return 2;
    }
    if (arg1->m_unk104 > 0.0f) {
        func_0011C1E8(arg1, 6, 0, 0);
        return 2;
    }
    X_func_001207A8(arg0, arg1);
    return 0;
}

extern "C" void MagLifePCModeAtkMove2D__vfunc_01(MagLifePCModeAtkMove2D *arg0, MagLifePC *arg1)
{
    func_0011DF7C(arg1);
    arg1->m_unkF4 = -1;
}

extern "C" void func_00121888(void) {
}

extern "C" void MagLifePCModeAtkMove2D__vfunc_02(void) {
}

extern "C" int MagLifePCModeAtkMove2D__vfunc_03(MagLifePCModeAtkMove2D *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_unkDC == 0) {
        func_0011C1E8(arg1, 1, 0, 0);
        return 2;
    }
    if (!(arg1->m_unk104 > 0.0f)) {
        func_0011C1E8(arg1, 5, 0, 0);
        return 2;
    }
    func_0011FF10(arg1, arg2);
    return 0;
}

extern "C" void MagLifePCModeAttacking__vfunc_01(MagLifePCModeAttacking *arg0, MagLifePC *arg1)
{
    arg0->m_unk04 = 0;
    arg0->m_next = 0;
    arg0->m_unk0C = func_0012C31C(arg1, 0);
}

// NON_MATCHING: 4/204 differ, 6 edits
#ifdef NON_MATCHING
struct UtlEnemyInfo {
    DogVector m_pos;                // +0x00
    DogVector m_model_pos;          // +0x10
    int m_oid;                      // +0x20
    int m_uid;                      // +0x24
    int m_chrID;                    // +0x28
    float m_unk2C;                  // +0x2C
    float m_dist;                   // +0x30
    float m_ang;                    // +0x34
    int m_unk38;                    // +0x38
    int m_flg;                      // +0x3C
};
struct UtlEnemyInfoBuf {
    enum { MAX_INFO = 0x20 };
    UtlEnemyInfo m_info[MAX_INFO];
    int m_count;
    UtlEnemyInfoBuf() { m_count = 0; }
};
extern "C" void func_0012C014(MagLifePC *, float *, float *);
extern "C" float func_0012BC98(MagLifePC *, DogVector *, int, unsigned int);
extern "C" int func_00103A90(UtlEnemyInfoBuf *, int);
extern "C" int func_00102ADC(int);
extern "C" void func_00215BB4(float *);
float vecDist(const float *, const float *);
extern "C" void func_0011C974(MagLifePC *, int, int, int);
extern "C" int func_0011D1CC(MagLifePC *, int, int, int);
extern "C" void MagLifePCModeAttacking__vfunc_02(MagLifePCModeAttacking *arg0, MagLifePC *arg1)
{
    if (arg1->m_actor->func_0010A834() == 0) {
        if (arg0->m_next != 0) {
            arg0->m_next = 0;
            if (arg0->m_unk04 < 2) {
                arg0->m_unk04++;
                arg0->m_unk0C = func_0012C31C(arg1, arg0->m_unk04);
                if ((arg0->m_unk0C & 0xFFFF) == 4) {
                    arg0->m_next = 0;
                    arg0->m_unk04 = 1;
                }
                return;
            }
        } else {
            arg0->m_next = 0;
        }
        register MagLifePC *pc PS2_REG("$4") = arg1;
        arg0->m_unk04 = 0;
        func_0011C1E8(pc, 5, 2, 0);
        return;
    }

    func_001207A8(arg0, arg1);
    if ((short)(arg0->m_unk0C >> 16) == 1) {
        return;
    }
    float minT;
    float maxT;
    func_0012C014(arg1, &minT, &maxT);
    float t = arg1->m_actor->func_0010DA4C();
    if (t < minT || maxT < t) {
        return;
    }
    DogVector pos[8];
    float rad[8];
    for (int i = 0; i < 8; i++) {
        rad[i] = func_0012BC98(arg1, &pos[i], arg0->m_unk0C, i);
    }
    UtlEnemyInfoBuf eib;
    int num = func_00103A90(&eib, 0);
    if (num > 0) {
        for (int i = 0; i < num; i++) {
            if (eib.m_info[i].m_oid == 0) {
                ror_assert(D_002EAD28, 0x489, "eib.m_info[i].m_obj_id != 0");
            }
            if (func_00102ADC(eib.m_info[i].m_oid) != 0) {
                continue;
            }
            func_00215BB4(&eib.m_info[i].m_pos.m_x);
            for (int j = 0; j < 8; j++) {
                if (rad[j] <= 0.0f) {
                    break;
                }
                if (vecDist(&eib.m_info[i].m_pos.m_x, &pos[j].m_x) < eib.m_info[i].m_unk2C + rad[j]) {
                    func_0011C974(arg1, eib.m_info[i].m_oid, arg0->m_unk04, 0);
                    int snd = func_0011D1CC(arg1, (unsigned short)arg0->m_unk0C, arg0->m_unk04, 1);
                    if (snd > 0) {
                        func_001026B0(snd, 0, 0);
                    }
                    break;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifepcmode", MagLifePCModeAttacking__vfunc_02);
#endif

static inline int attackingCross_121C64(unsigned int buttons)
{
    return (buttons >> BEDPAD_BIT_CROSS) & 1;
}
extern "C" int MagLifePCModeAttacking__vfunc_03(MagLifePCModeAttacking *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (attackingCross_121C64(arg2->m_trigger)) {
        if ((unsigned short)((arg2->m_press >> BEDPAD_BIT_R1) & 1)) {
            if (arg1->m_actor->func_0010DA18() >= 0.7f) {
                arg0->m_next = 1;
            }
        }
    }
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
    func_0011DFD0(arg1);
    if (valid) {
        switch (type) {
        case 1:
            func_001026B0(0x1E, 0, 0);
            func_0011A320(arg1, 0x1C, -1);
            arg0->m_motion = 0x1C;
            break;
        case 2:
            func_001026B0(0x1F, 0, 0);
            if (arg1->m_health_stat == 2) {
                func_0011A320(arg1, 0x1E, -1);
                arg0->m_motion = 0x1E;
            } else {
                func_0011A320(arg1, 0x1D, -1);
                arg0->m_motion = 0x1D;
            }
            break;
        case 3:
            func_001026B0(0x22, 0, 0);
            arg0->m_motion = -1;
            break;
        case 4:
            func_001026B0(0x20, 0, 0);
            func_001026B0(1, 0, 0);
            func_0011A320(arg1, 0x20, -1);
            arg0->m_motion = 0x20;
            break;
        case 5:
            func_001026B0(0x20, 0, 0);
            func_001026B0(1, 0, 0);
            func_0011A320(arg1, 0x23, -1);
            arg0->m_motion = 0x23;
            break;
        case 7:
            func_0011A320(arg1, 0xB, -1);
            arg0->m_motion = 0xB;
            break;
        case 9:
            func_0011A320(arg1, 0x8B, -1);
            arg0->m_motion = 0x8B;
            break;
        case 10:
            func_0011A320(arg1, 0x8C, -1);
            arg0->m_motion = 0x8C;
            break;
        case 11:
            func_0011A320(arg1, 0x92, -1);
            arg0->m_motion = 0x92;
            break;
        case 12:
            func_0011A320(arg1, 0x8D, -1);
            arg0->m_motion = 0x8D;
            break;
        case 13:
            func_0011A320(arg1, 0x97, -1);
            arg0->m_motion = 0x97;
            break;
        case 14:
            func_0011A320(arg1, 0x9B, -1);
            arg0->m_motion = 0x9B;
            break;
        case 15:
            func_0011A320(arg1, 0x95, -1);
            arg0->m_motion = 0x95;
            break;
        case 16:
            func_0011A320(arg1, 0x96, -1);
            arg0->m_motion = 0x96;
            break;
        case 17:
        {
            int mot = arg0->m_motion;
            if (mot >= 0) {
                arg1->func_0011A27C(mot, -1);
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
    D_006E9840.vibrate(6);
}

extern "C" void live__19MagLifePCModeDamageR9MagLifePC(MagLifePCModeDamage *arg0, MagLifePC *arg1)
{
    X_func_001207A8(arg0, arg1);
    if (func_0011A054(arg1) != 0) {
        int dc = arg1->m_unkDC;
        if (arg1->m_unk54 == 1 || arg1->m_unk54 == 3) {
            func_0011C1E8(arg1, 7, 0U, 0);
            return;
        }
        if (arg1->m_mode_hold.m_count != 0) {
            func_0011C1E8(arg1, 8, 0U, 0);
            return;
        }
        if (arg1->m_mode_ride.m_unk04 != 0) {
            func_0011C1E8(arg1, 9, 3U, 0);
            return;
        }
        if (dc != 0) {
            func_0011C1E8(arg1, 5, 0U, 0);
            return;
        }
        func_0011C1E8(arg1, 1, 0U, 0);
        return;
    } else if (arg1->m_actor != 0 && arg1->m_actor->getMotionNo() < 2) {
        func_0011C1E8(arg1, 1, 0U, 0);
    }
}

extern "C" void init__17MagLifePCModeItemR9MagLifePC(MagLifePCModeItem *arg0, MagLifePC *arg1)
{
    int oid = arg1->m_data;
    if (oid == 0) {
        ror_assert(D_002EAD28, 0x5CE, "oid != 0");
    }
    DogVector pos;
    func_00102AB8(&pos, oid);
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
    arg1->m_unk0C = mot;
    func_0011A320(arg1, mot, -1);
}

extern "C" void live__17MagLifePCModeItemR9MagLifePC(MagLifePCModeItem *arg0, MagLifePC *arg1)
{
    int end = func_0011A054(arg1);
    int &mot = arg1->m_unk0C;
    MagScene *scene = arg1->m_scene;
    if (((mot - 0x81) & 1) == 0) {
        if (end != 0) {
            mot = mot + 1;
            func_0011A320(arg1, mot, -1);
            MagPCItemData itemdata[10];
            if (func_0011C64C(arg1, itemdata, 10, 50.0f) > 0) {
                if (func_0011CBF4(arg1, itemdata[0].m_obj_id) != 0) {
                    func_001026B0(3, 0, 0);
                    func_0011CC14(arg1, itemdata[0].m_obj_id);
                    int param[16];
                    param[0] = itemdata[0].m_unk14[0];
                    if (param[0] == 0xA64) {
                        func_0013F210(scene, 0x11, param, 1);
                        return;
                    }
                    scene->func_0013F280(0x11, param, 1);
                    return;
                }
                scene->func_0013F280(0x12, 0, 1);
            }
        }
    } else if (end != 0) {
        func_0011C1E8(arg1, 1, 0U, 0);
    }
}

extern "C" void init__18MagLifePCModeDogGoR9MagLifePC(MagLifePCModeDogGo *arg0, MagLifePC *arg1)
{
    int v = func_0011AF04(arg1);
    int mot = 0xF;
    if (arg1->m_unk54 == 3) {
        mot = 0x7E;
    } else if (v != 0) {
        mot = 0x12;
    } else if (arg1->m_health_stat == 2) {
        mot = 0x15;
    }
    func_0011A320(arg1, mot, -1);
    func_0011AF30(arg1, 0xF, 1);
    arg1->m_data = 1;
}

extern "C" void live__18MagLifePCModeDogGoR9MagLifePC(MagLifePCModeDogGo *arg0, MagLifePC *arg1)
{
    int s1 = arg1->m_data;
    int v1 = func_0011A054(arg1);
    if (s1 == 1) {
        if (v1 != 0) {
            func_0011AF30(arg1, 0xF, 2);
            func_0011C1E8(arg1, 0, 0, 0);
        }
    } else if (s1 == 2) {
        if (v1 != 0) {
            func_0011C1E8(arg1, 0, 0, 0);
        }
    }
}

extern "C" void init__20MagLifePCModeDogComeR9MagLifePC(MagLifePCModeDogCome *arg0, MagLifePC *arg1)
{
    arg1->m_prev_move_input = 0;
    arg1->m_unkE0 = 0;
    if (arg1->m_weapon != 3) {
        void *ctrl = &arg1->m_scene->m_bwn_ctrl;
        DogVector bwnPos;
        func_0012BA2C(ctrl, &bwnPos);
        DogVector pcPos;
        arg1->func_00119F88(&pcPos);
        float yaw;
        float dist = vecDistYaw(&pcPos.m_x, &yaw, &bwnPos.m_x);
        float diff = arg1->func_00119FB0() - yaw;
        if (diff < -DOG_PI) {
            diff += DOG_PI2;
        } else if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
        if (diff >= -DOG_PI * 0.25f && diff < DOG_PI * 0.25f && dist >= 100.0f && dist < 130.0f && func_0012B870(ctrl, 0) > 0) {
            func_0011C1E8(arg1, 0x12, 0U, 0);
            return;
        }
    }
    int v = func_0011AF04(arg1);
    int mot = 0x10;
    if (arg1->m_unk54 == 3) {
        mot = 0x7F;
    } else if (v != 0) {
        mot = 0x13;
    } else if (arg1->m_health_stat == 2) {
        mot = 0x16;
    }
    func_0011A320(arg1, mot, -1);
    func_0011AF30(arg1, 0x10, 1);
    arg1->m_data = 1;
}

extern "C" void live__20MagLifePCModeDogComeR9MagLifePC(MagLifePCModeDogCome *arg0, MagLifePC *arg1)
{
    if (((unsigned int) (arg1->m_data - 1) < 2U) && (func_0011A054(arg1) != 0)) {
        func_0011AF30(arg1, 0x10, 2);
        func_0011C1E8(arg1, 0, 0, 0);
    }
}

extern "C" void init__20MagLifePCModeDogStayR9MagLifePC(MagLifePCModeDogStay *arg0, MagLifePC *arg1)
{
    func_0011AF30(arg1, 0x11, 3);
    int v = func_0011AF04(arg1);
    int mot = 0x11;
    if (arg1->m_unk54 == 3) {
        mot = 0x80;
    } else if (v != 0) {
        mot = 0x14;
    } else if (arg1->m_health_stat == 2) {
        mot = 0x17;
    }
    func_0011A320(arg1, mot, -1);
    arg1->m_data = 1;
}

extern "C" void live__20MagLifePCModeDogStayR9MagLifePC(MagLifePCModeDogStay *arg0, MagLifePC *arg1)
{
    int s1 = arg1->m_data;
    int v1 = func_0011A054(arg1);
    if (s1 == 1) {
        if (v1 != 0) {
            func_0011C1E8(arg1, 0, 0, 0);
        }
    } else if (s1 == 2) {
        if (v1 != 0) {
            func_0011C1E8(arg1, 0, 0, 0);
        }
    }
}

extern "C" void init__17MagLifePCModeHoldR9MagLifePC(MagLifePCModeHold *arg0, MagLifePC *arg1)
{
    arg1->m_prev_move_input = 0;
    arg1->m_unkE0 = 0;
    func_0011DFD0(arg1);
    func_0011A320(arg1, 0xA, -1);
    arg1->m_data = 0;
}

extern "C" int pad__17MagLifePCModeHoldR9MagLifePCRC6BedPad(MagLifePCModeHold *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    int temp_s2;
    int temp_v1;

    temp_s2 = arg1->m_data;
    temp_v1 = func_0011A054(arg1);
    if (arg2->m_dirCount >= 0x10) {
        func_0011C1E8(arg1, 0xC, 0U, 0);
        return 2;
    }
    if (temp_s2 == 0) {
        if (!(arg1->m_unk104 > 0.0f)) {
            func_0011A320(arg1, 0xA, -1);
            goto block_8;
        }
        func_0011A320(arg1, 0xC, -1);
        arg1->m_data = 1;
        return 1;
    }
    if (temp_v1 != 0) {
        func_0011A320(arg1, 0xA, -1);
        arg1->m_data = 0;
    }
block_8:
    return 1;
}

extern "C" void init__23MagLifePCModeHoldAttackR9MagLifePC(MagLifePCModeHoldAttack *arg0, MagLifePC *arg1)
{
    func_0011A320(arg1, 0xD, -1);
    func_001026B0(0x2E, 0, 0);
}

extern "C" void init__19MagLifePCModeUnholdR9MagLifePC(MagLifePCModeUnhold *arg0, MagLifePC *arg1)
{
    func_0011A320(arg1, 0xE, -1);
}

extern "C" void init__17MagLifePCModeRideR9MagLifePC(MagLifePCModeRide *arg0, MagLifePC *arg1)
{
    switch (arg1->m_data) {
    case 2:
        func_0011A320(arg1, 0x89, -1);
        arg0->m_type = 1;
        break;
    case 7:
        func_0011A320(arg1, 0x90, -1);
        arg0->m_type = 2;
        break;
    case 10:
        func_0011A320(arg1, 0x98, -1);
        arg0->m_type = 3;
        break;
    case 12:
        func_0011A320(arg1, 0x9C, -1);
        arg0->m_type = 4;
        break;
    case 3:
        switch (arg0->m_type) {
        case 1:
            func_0011A320(arg1, 0x8A, -1);
            break;
        case 2:
            func_0011A320(arg1, 0x91, -1);
            break;
        case 3:
            func_0011A320(arg1, 0x98, -1);
            break;
        case 4:
            func_0011A320(arg1, 0x9C, -1);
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
    arg0->m_unk04 = 1;
    arg1->m_unk0C = 0;
}

extern "C" void live__17MagLifePCModeRideR9MagLifePC(MagLifePCModeRide *arg0, MagLifePC *arg1)
{
    X_func_001207A8(arg0, arg1);
    int &flag = arg1->m_unk0C;
    if (flag >= 2) {
        if (func_0011A054(arg1) != 0) {
            func_0011C1E8(arg1, 0, 0U, 0);
        }
    } else if (flag > 0 && func_0011A054(arg1) != 0) {
        if (arg0->m_type == 1) {
            func_0011A320(arg1, 0x8A, -1);
        } else if (arg0->m_type == 2) {
            func_0011A320(arg1, 0x91, -1);
        } else if (arg0->m_type == 3) {
            func_0011A320(arg1, 0x98, -1);
        } else if (arg0->m_type == 4) {
            func_0011A320(arg1, 0x9C, -1);
        }
        flag = 0;
    }
}

extern "C" int pad__17MagLifePCModeRideR9MagLifePCRC6BedPad(MagLifePCModeRide *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    int &flag = arg1->m_unk0C;
    if (flag <= 0 && arg1->m_unk104 > 0.0f) {
        int mot = func_0011A028(arg1);
        if ((unsigned int)(mot - 0x8A) < 4U) {
            func_0011A320(arg1, 0x8E, -1);
            flag |= 1;
        } else if ((unsigned int)(mot - 0x91) < 2U) {
            func_0011A320(arg1, 0x93, -1);
            flag |= 1;
        } else if (mot == 0x98) {
            func_0011A320(arg1, 0x99, -1);
            flag |= 1;
        } else if (mot == 0x9C) {
            func_0011A320(arg1, 0x9D, -1);
            flag |= 1;
        }
    }
    return 1;
}

extern "C" void func_00122C9C(MagLifePCModeRide *arg0, MagLifePC *arg1, int arg2)
{
    int &step = arg1->m_data;
    int &flag = arg1->m_unk0C;
    if (flag < 2) {
        step = arg2;
        switch (arg2) {
        case 6:
            func_0011A320(arg1, 0x8F, -1);
            flag = 2;
            arg0->m_unk04 = 0;
            return;
        case 9:
            func_0011A320(arg1, 0x94, -1);
            flag = 2;
            arg0->m_unk04 = 0;
            return;
        case 11:
            func_0011A320(arg1, 0x9A, -1);
            flag = 2;
            arg0->m_unk04 = 0;
            return;
        case 13:
            func_0011A320(arg1, 0x9E, -1);
            flag = 2;
            arg0->m_unk04 = 0;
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
    switch (arg1->m_unk54) {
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
    func_0011A320(arg1, var_s0, -1);
}

extern "C" void live__18MagLifePCModeRopedR9MagLifePC(MagLifePCModeRoped *arg0, MagLifePC *arg1)
{
    func_0011BE00(arg1);
    X_func_001207A8(arg0, arg1);
}

extern "C" int pad__18MagLifePCModeRopedR9MagLifePCRC6BedPad(MagLifePCModeRoped *arg0, MagLifePC *arg1, const BedPad *arg2)
{
    if (arg1->m_unkDC != 0) {
        func_0011C1E8(arg1, 5, 0U, 0);
        return 2;
    }
    int flag = arg1->m_unk54;
    int mot;
    if (flag == 1) {
        mot = 0x74;
    } else {
        if (flag != 3) {
            ror_assert(D_002EAD28, 0x8F7, "flag == MAG_CTRL_PC_ROPED5");
        }
        mot = 0x79;
    }
    if (func_0011A054(arg1) != 0 || func_0011A028(arg1) == mot) {
        int dir = 0;
        if (arg1->m_unk104 > 0.0f) {
            if (arg1->m_unk108 > 0.3f) {
                dir = 2;
            } else if (arg1->m_unk108 < -0.3f) {
                dir = 1;
            } else if (arg1->m_unk10C > 0.3f) {
                dir = 4;
            } else if (arg1->m_unk10C < -0.3f) {
                dir = 3;
            }
        }
        func_0011A320(arg1, mot + dir, -1);
        if (dir != 0) {
            int r = func_0010423C(0, 0x63);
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
                func_001026B0(snd, 0xF, 0);
            }
        }
    }
    return 1;
}

extern "C" void init__19MagLifePCModeReloadR9MagLifePC(MagLifePCModeReload *arg0, MagLifePC *arg1)
{
    func_0011DFD0(arg1);
    func_0011A320(arg1, 4, -1);
    func_0011D06C(arg1);
}

extern "C" void live__19MagLifePCModeReloadR9MagLifePC(MagLifePCModeReload *arg0, MagLifePC *arg1)
{
    if (func_0011A054(arg1) != 0) {
        int id = func_0011CE50(arg1);
        if ((unsigned int)id < MAG_MAX_ACTOR) {
            DogActor *actor = arg1->m_scene->getActor(id);
            actor->func_0010B1B0(actor->func_0010AA5C("wait2"), 1, 0.016666694f, -1, -1);
        }
        func_0011C1E8(arg1, 0, 0, 0);
    }
}

extern "C" void init__16MagLifePCModeHugR9MagLifePC(MagLifePCModeHug *arg0, MagLifePC *arg1)
{
    arg1->m_data = 0;
    func_0011A320(arg1, 5, -1);
    arg1->m_prev_move_input = 0;
    arg1->m_unkE0 = 0;
    func_0012B788((char *)arg1->m_scene + 0x2BD20, 0U);
}

extern "C" void live__16MagLifePCModeHugR9MagLifePC(MagLifePCModeHug *arg0, MagLifePC *arg1)
{
    int &step = arg1->m_data;
    void *ctrl = &arg1->m_scene->m_bwn_ctrl;
    if (step == 0) {
        DogVector bwnPos;
        func_0012BA2C(ctrl, &bwnPos);
        DogVector pcPos;
        DogVector *ppc = &pcPos;
        arg1->func_00119F88(ppc);
        bwnPos.set(bwnPos.m_x - ppc->m_x, bwnPos.m_y - ppc->m_y, bwnPos.m_z - ppc->m_z);
        float a = vecYaw(&bwnPos.m_x) - arg1->func_00119FB0();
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
            int work = func_0010423C(1, 2);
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
        arg1->getActor()->func_0010E7DC(diff);
    } else if (step == 1 || step == 2) {
        if (func_0012B870(ctrl, step) > 0) {
            func_0011A320(arg1, step + 0x18, -1);
            func_0012B788(ctrl, step);
            step = 3;
        }
    } else if (func_0011A054(arg1) != 0) {
        func_0011C1E8(arg1, 0, 0U, 0);
    }
}
