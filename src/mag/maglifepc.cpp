#include "ror.h"
#include "include_asm.h"
#include "sdk/math.h"
#include "mag/maglifepc.h"
#include "mag/magsystem.h"
#include "dog/dogcamera.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif

static inline void incHold(MagLifePCModeHold *m)
{
    ++m->m_count;
}
static inline int decHold(MagLifePCModeHold *m)
{
    return --m->m_count;
}
static inline void initVecFromFloats(DogVector *dst, const float *p)
{
    dst->m_x = p[0];
    dst->m_y = p[1];
    dst->m_z = p[2];
    dst->m_w = p[3];
}
static inline void setEntityPos(DogEntity *e, const float *p)
{
    float v[4] __attribute__((aligned(16)));
    initVecFromFloats((DogVector *)v, p);
    e->m_pos = *(DogVector *)v;
    e->m_dirty = 1;
}
static inline void subVec(DogVector *a, const DogVector *b)
{
    a->m_x -= b->m_x;
    a->m_y -= b->m_y;
    a->m_z -= b->m_z;
    a->m_w = 1.0f;
}
static inline void setEntityRotY(DogEntity *e, float y)
{
    e->m_rot.m_y = y;
    e->normalizeRot();
    e->m_dirty = 1;
}
static inline unsigned int padTriggerU(const BedPad *p)
{
    return p->m_trigger;
}
static inline int padTriggerI(const BedPad *p)
{
    return p->m_trigger;
}
static inline void normAngle(float *a)
{
    if (*a < -DOG_PI) {
        *a += DOG_PI2;
    } else if (*a >= DOG_PI) {
        *a -= DOG_PI2;
    }
}
static inline int isInRange(float x, float lim)
{
    return (-lim <= x && x < lim);
}

#define PC_ASSERT(e, line) ((e) ? (void)0 : ror_assert(D_002E9F28, line, #e))

struct MagPCSubMode {
    long long m_words[2];
};

extern MagLifeMotionState s_pcMotionStates[];
extern int D_00297140;
extern int s_pcFootstepSounds;
extern const char D_002E9F28[];
extern const char D_002E9F40[];

float vecYaw(const float *v);

extern "C" {
void utlPlaySound3(int theA, int theB, int theC);
void utlPlaySound4(int theA, int theB, int theC, int theD);
int func_0010346C();
int pcCalcHealthStat(MagLifePC *self);
int pcReadMoveStick(MagLifePC *self, BedPad *thePad);
int pcCalcAttackStat(MagLifePC *self, BedPad *thePad);
void pcUpdateInput(MagLifePC *self, BedPad *thePad);
void pcCallDog(MagLifePC *self, int theType, int theFlag);
int pcModePad(MagLifePC *self, BedPad *thePad);
int pcIsBlending(MagLifePC *self);
void pcSetMode(MagLifePC *self, int theMode, int theA, int theForce);
void pcInitMode(MagLifePC *self, int theA);
int pcGetHp(MagLifePC *self);
int pcGetMaxHp(MagLifePC *self);
int pcGetWeaponUid(MagLifePC *self);
int pcListItemsAhead(MagLifePC *self, MagPCItemData *theData, int theNum, float theRange);
int pcGetWeaponKind(MagLifePC *self, int theA);
int pcGetWeaponChrNo(MagLifePC *self);
int pcHasBullets(MagLifePC *self);
void pcUpdateWeapon(MagLifePC *self);
int pcIsModeMoving(MagLifePC *self);
float pcCheckMove(MagLifePC *self, DogVector *thePos, DogVector *theDelta, DogVector *theOut, float theA, float theB);
void pcMoveByMotion(MagLifePC *self);
void pcRideThrowOff(MagLifePCModeRide *theMode, MagLifePC *thePC, int theMsg);
void bwnCtrlCall(MagLifeBwnCtrl *theCtrl, int theA);
void bwnCtrlStay(MagLifeBwnCtrl *theCtrl, int theA);
int bwnCtrlGo(MagLifeBwnCtrl *theCtrl, int theA);
void pcPickTarget(MagLifePC *self);
void func_0012CE34(MagLifePC *self);
void mimuPrintVec(float *theVec);
}

extern "C" void pcResumeMode(MagLifePC *self)
{
    self->clearMotionState();
    *(MagPCSubMode *)&self->m_no = *(MagPCSubMode *)&self->m_last0;
    *(u_long128 *)&self->m_last0 = U128_ZERO;
    pcInitMode(self, 0);
}

extern "C" int pcCalcHealthStat(MagLifePC *self)
{
    if (self->m_forced_health_stat >= 0) {
        return self->m_forced_health_stat;
    }
    if (self->m_ctrlMode == 1) {
        return 3;
    }
    if (self->m_ctrlMode == 3) {
        return 4;
    }
    float life = (float)pcGetHp(self);
    register float maxLife PS2_REG("$f0") = (float)pcGetMaxHp(self);
    float threshold = 0.29999999f;
    life /= maxLife;
    if (life <= threshold) {
        return 2;
    }
    return self->m_stamina < 0x12D;
}


extern "C" int pcReadMoveStick(MagLifePC *self, BedPad *thePad)
{
    int r = 0;
    float s = thePad->getStick(&self->m_stickX, &self->m_stickY);
    self->m_stick_change = thePad->getChange();
    if (self->m_analog_stick_min <= s) {
        self->m_stick_mag = s;
        if (s > 0.96999997f && self->m_health_stat != 2) {
            r = 2;
            self->m_unk84 = 0;
            if (self->m_prev_move_input != 2) {
                D_00297140 = g_magSystem.m_frame;
            }
        } else {
            self->m_unk84 = 0;
            r = 1;
        }
    } else {
        self->m_stick_mag = 0.0f;
        self->m_unk84 = 0;
    }
    return r;
}


extern "C" int pcCalcAttackStat(MagLifePC *self, BedPad *thePad)
{
    if (self->m_ctrlMode == 2) {
        return 0;
    }
    if (self->m_health_stat >= 3) {
        return 0;
    }
    int k = self->m_no;
    if (k < 7 || (k >= 0xA && k <= 0xB)) {
        if (k == 0xA) {
            return -1;
        }
        int r = 0;
        if ((thePad->m_press >> BEDPAD_BIT_R1) & 1) {
            r = self->m_weapon + 1;
        }
        return r;
    }
    return 0;
}

extern "C" void pcUpdateInput(MagLifePC *self, BedPad *thePad)
{
    self->m_prev_health_stat = self->m_health_stat;
    self->m_health_stat = pcCalcHealthStat(self);
    self->m_prev_move_input = self->m_move_input;
    self->m_move_input = pcReadMoveStick(self, thePad);
    self->m_prev_aim_input = self->m_attack_stat;
    self->m_attack_stat = pcCalcAttackStat(self, thePad);
    if (self->m_attack_stat < 0) {
        self->m_attack_stat = self->m_prev_aim_input;
    }
}


extern "C" void live__9MagLifePC(MagLifePC *self)
{
    if (self->m_actor != 0) {
        MagScene *scene = self->m_scene;
        if (self->m_ctrlMode == 3) {
            scene->m_shadow_fade = 0.1f;
        } else if (scene->m_shadow_fade > 1.0f) {
            scene->m_shadow_fade = 1.0f;
        } else if (scene->m_shadow_fade < 1.0f) {
            scene->m_shadow_fade += 0.05f;
        }
        self->m_frame++;
        self->playFootstep(&s_pcFootstepSounds);
        if (self->m_no == 0xB) {
            pcPickTarget(self);
        } else {
            MagLifePCMode *mode = self->m_current_mode_ptr;
            if (mode != 0) {
                mode->live(*self);
            } else {
                pcSetMode(self, self->m_no, 0, 0);
            }
        }
#ifdef ROR_ENHANCE
        ror_enhance_pc_live(self);
#endif
        self->m_frames++;
        if (pcIsModeMoving(self) == 0) {
            pcMoveByMotion(self);
        }
        self->m_unkF8 = 0;
    }
}

extern "C" int pcIsAttackStance(MagLifePC *self)
{
    return self->m_attack_stat != 0;
}


extern "C" int func_0011AF10(MagLifePC *self)
{
    if (self->m_no == 0x17) return self->m_frame;
    return -1;
}


extern "C" void pcCallDog(MagLifePC *self, int theType, int theFlag)
{
    switch (theType) {
    case 15:
        if (theFlag & 1) {
            utlPlaySound3(0x26, 0x27, 0x28);
        }
        if (theFlag & 2) {
            bwnCtrlGo((MagLifeBwnCtrl *)&self->m_scene->m_bwn_ctrl, 0);
        }
        break;
    case 16:
        if (theFlag & 1) {
            utlPlaySound4(0x25, 0x38, 0x23, 0x24);
        }
        if (theFlag & 2) {
            bwnCtrlCall((MagLifeBwnCtrl *)&self->m_scene->m_bwn_ctrl, 0);
        }
        break;
    case 17:
        if (theFlag & 1) {
            utlPlaySound3(0x29, 0x2A, 0x37);
        }
        if (theFlag & 2) {
            bwnCtrlStay((MagLifeBwnCtrl *)&self->m_scene->m_bwn_ctrl, 0);
        }
        break;
    default:
        ror_assert(D_002E9F28, 0x416, D_002E9F40);
        break;
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E96F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9700);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9710);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9720);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9730);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9740);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9750);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9758);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9768);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9778);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9780);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9790);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E97A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E97B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E97C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E97D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E97D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E97E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E97F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9800);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9808);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9818);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9828);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9830);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9840);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9850);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9858);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9868);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9878);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9880);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9890);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9898);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E98A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E98A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E98B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E98C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E98D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E98E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E98F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9900);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9910);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9918);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9928);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9938);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9948);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9958);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9968);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9978);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9988);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9990);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E99A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E99B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E99C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E99D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E99E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E99F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A20);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A30);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A50);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A70);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A88);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9A98);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9AA8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9AB8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9AC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9AD0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9AE0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9AF0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B20);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B30);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B50);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B70);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9B90);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9BA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9BB0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9BB8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9BC8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9BD8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9BE8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9BF8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C08);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C18);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C38);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C48);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C58);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C68);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C78);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C88);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9C98);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9CA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9CB0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9CC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9CD0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9CE0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9CF0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9D00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9D10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9D28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9D40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9D58);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9D70);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9D88);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9DA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9DB8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9DD0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9DE8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E20);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E38);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E50);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E70);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9E90);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9EA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9EB0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9EC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9ED0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9ED8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9EE0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9EE8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9EF0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", s_pcFootstepSounds);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9F28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002E9F40);

extern "C" void pcTryPickUp(MagLifePC *self)
{
    MagPCItemData itemdata[10];
    if (pcListItemsAhead(self, itemdata, 10, 50.0f) > 0) {
        if (!(itemdata[0].m_obj_id != 0)) ror_assert(D_002E9F28, 0x429, "itemdata[0].m_obj_id != 0");
        pcSetMode(self, 0x13, itemdata[0].m_obj_id, 0);
    }
}

// Eight zero bytes follow this function's string in the game, aligned to 8:
// most likely a constant of a function below that is still asm.
PS2_ONLY(__asm__(".section .rodata\n    .align 3\n    .word 0, 0\n.section .text"));

extern "C" float pcGetStickYaw(MagLifePC *self)
{
    if (self->m_stick_change > self->m_stick_change_min) {
        DogVector v;
        v.m_x = self->m_stickX;
        v.m_y = 0.0f;
        v.m_z = -self->m_stickY;
        v.m_w = 1.0f;
        float yaw = vecYaw(&v.m_x);
        yaw += self->m_scene->getCamera()->getYaw();
        float r;
        if (yaw < -DOG_PI) {
            r = yaw + DOG_PI2;
        } else {
            r = yaw;
            if (r >= DOG_PI) {
                r -= DOG_PI2;
            }
        }
        self->m_stick_yaw = r;
    }
    return self->m_stick_yaw;
}

extern "C" int pcCanTurnTo(MagLifePC *self, float theA, float theB)
{
    if (pcIsBlending(self) != 0) {
        return 1;
    }
    float d = theB - theA;
    normAngle(&d);
    return isInRange(d, DOG_PI * 0.85f);
}


extern "C" int pcModePad(MagLifePC *self, BedPad *thePad)
{
    MagLifePCMode *mode = self->m_current_mode_ptr;
    if (mode) {
        return mode->pad(*self, *thePad);
    }
    return 0;
}


extern "C" void MagLifePC__vfunc_16(MagLifePC *self, BedPad *thePad)
{
    self->m_unkF8 = 1;
    if (self->m_actor == 0) {
        return;
    }
    int mode = self->m_no;
    if (mode < 1 || mode > 0xB) {
        return;
    }
#ifdef ROR_ENHANCE
    ror_keys_screen(ROR_SCREEN_PLAY, 0);
#endif
    self->m_weapon = pcGetWeaponKind(self, pcGetWeaponUid(self));
    pcUpdateInput(self, thePad);
    if (self->m_prev_aim_input != self->m_attack_stat) {
        self->m_forced_motion_no = -1;
        pcUpdateWeapon(self);
        if (self->m_prev_aim_input == 0) {
            pcSetMode(self, 0xB, 0, 0);
            self->m_data = 0;
            return;
        }
        if (self->m_attack_stat == 0) {
            pcSetMode(self, 0, 0, 0);
            return;
        }
    }
#ifdef ROR_ENHANCE
    if (ror_enhance_dodge(self, thePad)) return;
#endif
    if (mode < 0xB) {
        if (self->m_ctrlMode != 1 && self->m_ctrlMode != 3 && ((padTriggerU(thePad) >> BEDPAD_BIT_CROSS) & 1) && (mode == 5 || mode == 6)) {
            pcSetMode(self, 0xA, 0, 0);
            return;
        }
        if (mode == 0xA) {
            MagLifePCMode *m = self->m_current_mode_ptr;
            if (m != 0) {
                m->pad(*self, *thePad);
            }
        } else if (mode < 0xA) {
            if (((padTriggerI(thePad) >> BEDPAD_BIT_L1) & 1) && pcHasBullets(self) != 0) {
                pcSetMode(self, 0x14, 0, 0);
                return;
            }
            if (self->m_ctrlMode != 1 && func_0010346C() != 0 && ((MagLifeBwnCtrl *)&self->m_scene->m_bwn_ctrl)->m_level == 0) {
                unsigned int btn = thePad->m_trigger;
                int no = -1;
                if ((btn >> BEDPAD_BIT_TRIANGLE) & 1) {
                    no = 0;
                } else if ((btn >> BEDPAD_BIT_CIRCLE) & 1) {
                    no = 1;
                } else if ((btn >> BEDPAD_BIT_SQUARE) & 1) {
                    no = 2;
                }
                if (no >= 0) {
                    if (mode == 9) {
                        if (self->m_frames >= 0) {
                            pcCallDog(self, no + 0xF, 3);
                            self->m_frames = -100;
                        }
                    } else {
                        pcSetMode(self, no + 0xF, 0, 0);
                    }
                    return;
                }
            }
            while (1) {
                int r = pcModePad(self, thePad);
                if (r == 1) {
                    break;
                }
                if (r < 2) {
                    break;
                }
            }
        }
    }
}

extern "C" int message__9MagLifePCiiPv(MagLifePC *self, int theMsg, int theArg, void *theData)
{
    if (self->m_actor == 0) {
        return -365;
    }
    switch (theMsg) {
    case 0:
        pcSetMode(self, 8, 0, 0);
        incHold(&self->m_mode_hold);
        break;
    case 1:
        if (decHold(&self->m_mode_hold) == 0) {
            pcSetMode(self, 0xD, 0, 0);
        }
        break;
    case 2:
    case 7:
    case 10:
    case 12:
        pcSetMode(self, 9, theMsg, 0);
        break;
    case 6:
    case 9:
    case 11:
    case 13:
        pcRideThrowOff(&self->m_mode_ride, self, theMsg);
        break;
    case 14:
        self->func_0012CDB0();
        break;
    case 15:
        self->func_0012CDDC();
        break;
    case 16:
        self->func_0012CE08();
        break;
    case 17:
        func_0012CE34(self);
        break;
    case 18:
        return self->m_stamina;
    case 19:
        self->m_stamina = theArg;
        break;
    case 20:
        if (self->m_stamina < 300) {
            self->m_stamina = 300;
        }
        break;
    case 21:
        if (self->m_actor != 0) {
            float *p = (float *)theArg;
            float deltaBuf[4] __attribute__((aligned(16)));
            DogVector &delta = *(DogVector *)deltaBuf;
            initVecFromFloats(&delta, p);
            DogVector pos = self->m_actor->m_pos;
            subVec(&delta, &pos);
            DogVector out;
            int r;
            if (pcCheckMove(self, &pos, &delta, &out, self->m_move_radius + self->m_wall_offset, self->m_wall_offset) < 0.0f) {
                setEntityPos(self->m_actor, p);
                mimuPrintVec(p);
                r = 1;
            } else {
                mimuPrintVec(p);
                r = 0;
            }
            float rotY = p[3];
            normAngle(&rotY);
            setEntityRotY(self->m_actor, rotY);
            self->m_actor->setBaseRotY(rotY);
            return r;
        }
        break;
    case 22:
        if (self->m_actor != 0) {
#ifdef ROR_ENHANCE
            if (ror_enhance_mercy()) return 1;      // busy: no foe takes hold of her
#endif
            if (self->m_no == 9) {
                return 1;
            }
            if (self->m_no == 0xE) {
                if (self->m_data == 4 || self->m_data == 5 || self->m_data == 0x11) {
                    return 1;
                }
            }
        }
        break;
    case 23:
        self->m_forced_weapon = theArg >> 16;
        self->m_forced_attack = (short)theArg;
        pcUpdateWeapon(self);
        break;
    case 24:
        self->m_forced_health_stat = theArg;
        break;
    default:
        ror_assert(D_002E9F28, 0x647, D_002E9F40);
        break;
    }
    return 0;
}

extern "C" void pcSetParam(MagLifePC *self, int theType, float theValue)
{
    switch (theType) {
    case 6:
        PC_ASSERT(theValue >= 0.0f && theValue < 1.0f, 0x653);
        self->m_analog_stick_min = theValue;
        break;
    case 7:
        PC_ASSERT(theValue > 0.0f && theValue < 90.0f, 0x657);
        self->m_forward_cos = cosf(theValue * DOG_PI / 180.0f);
        break;
    case 8:
        PC_ASSERT(theValue > 0.0f && theValue < 90.0f, 0x65B);
        self->m_unk200 = cosf(theValue * DOG_PI / 180.0f);
        break;
    case 9:
        PC_ASSERT(theValue >= 0.0f && theValue < 10.0f, 0x65F);
        self->m_turn_rate = theValue;
        break;
    case 10:
        PC_ASSERT(theValue > 0.0f && theValue < 180.0f, 0x664);
        self->m_unk208 = theValue / 180.0f;
        break;
    case 11:
        PC_ASSERT(theValue > 0.0f && theValue < 1.0f, 0x66A);
        self->m_stick_change_min = theValue;
        break;
    case 12:
        PC_ASSERT(theValue > 0.0f && theValue < 1000.0f, 0x66E);
        self->m_move_radius = theValue;
        break;
    case 13:
        PC_ASSERT(theValue > 0.0f && theValue < 1000.0f, 0x672);
        self->m_wall_offset = theValue;
        break;
    case 14:
        self->m_debug_draw = theValue;
        break;
    default:
        ror_assert(D_002E9F28, 0x679, D_002E9F40);
        break;
    }
}

extern "C" void pcPushMode(MagLifePC *self)
{
#line 1666
    if ((unsigned int)self->m_submode_level >= 4)
        ror_assert(D_002E9F28, 1666, "m_submode_level >= 0 && m_submode_level < MAX_SUBMODE_STACK");
    ((MagPCSubMode *)self->m_submode_stack)[self->m_submode_level] = *(MagPCSubMode *)&self->m_no;
    self->m_submode_level++;
}


extern "C" void pcPopMode(MagLifePC *self)
{
#line 1674
    if ((unsigned int)(self->m_submode_level - 1) >= 4)
        ror_assert(D_002E9F28, 1674, "m_submode_level > 0 && m_submode_level <= MAX_SUBMODE_STACK");
    self->m_submode_level--;
    *(MagPCSubMode *)&self->m_no = ((MagPCSubMode *)self->m_submode_stack)[self->m_submode_level];
}


extern "C" void setActor__9MagLifePCP8DogActorii(MagLifePC *self, DogActor *theActor, int theA, int theB)
{
    self->m_actor = theActor;
    self->m_unk50 = theA;
    self->m_ctrlMode = theB;
    self->m_prev_move_input = -1;
    self->m_health_stat = pcCalcHealthStat(self);
    if (getFadeState(self->m_scene) != 5) {
        self->m_zeroLink = 1;
    } else {
        self->m_zeroLink = 0;
    }
    pcSetMode(self, 0, 0, 0);
}


extern "C" void pcTickStamina(MagLifePC *self)
{
    if (self->m_tired_timer < 0) {
        self->m_tired_timer = 0;
    }
    self->m_tired_timer++;
    if (self->m_tired_timer > 10) {
        self->m_tired_timer = 0;
        int n = self->m_stamina - 10;
        self->m_stamina = n < 0 ? 0 : n;
    }
}


extern "C" void pcRecoverStamina(MagLifePC *self)
{
    self->m_stamina++;
    if (self->m_stamina > 1000) {
        self->m_stamina = 1000;
    }
    if (self->m_stamina < 0) {
        self->m_stamina = 0;
    }
}


extern "C" int pcIsBlending(MagLifePC *self)
{
    DogActor *actor = self->m_actor;
    if (actor) {
        return actor->isBlending();
    }
    return 0;
}


extern "C" void reset4MapJump__9MagLifePC(MagLifePC *self)
{
    *(u_long128 *)&self->m_last0 = U128_ZERO;
    self->clearSector();
    pcSetMode(self, 0, 0, 0);
    self->m_mode_hold.m_count = 0;
    self->m_mode_ride.m_active = 0;
    self->m_prev_aim_input = 0;
    self->m_prev_move_input = 0;
    self->m_prev_health_stat = 0;
    unsigned int id = pcGetWeaponChrNo(self);
    if (id < 0x80) {
        DogActor *actor = self->m_scene->getActor(id);
        actor->changeMotion(actor->getMotionIDByName("wait2"), 1, 0.016666694f, -1, -1);
    }
}

MagLifePC::MagLifePC()
    : m_unk84(0),
      m_stamina(1000),
      m_tired_timer(0),
      m_submode_level(0),
      m_attack_stat(0),
      m_move_input(0),
      m_health_stat(0),
      m_prev_aim_input(0),
      m_prev_move_input(0),
      m_prev_health_stat(0),
      m_forced_motion_no(-1),
      m_unkF8(0),
      m_unkFC(-1),
      m_unk100(-1),
      m_shellNum(0),
      m_current_mode_ptr(0),
      m_forced_weapon(-1),
      m_forced_attack(-1),
      m_forced_health_stat(-1),
      m_unk1B8(1),
      m_analog_stick_min(0.1f),
      m_turn_rate(0.07f),
      m_unk208(0.9f),
      m_stick_change_min(0.001f),
      m_move_radius(45.0f),
      m_wall_offset(20.0f),
      m_debug_draw(0.0f),
      m_weapon(0)
{
    setMotionStateTable(s_pcMotionStates);
    m_frame = -1;
    m_no = -1;
    m_forward_cos = cosf(5.0f * DOG_PI / 180.0f);
    m_unk200 = cosf(89.0f * DOG_PI / 180.0f);
}

extern "C" void pcSetMode(MagLifePC *self, int theMode, int theA, int theForce)
{
#line 2340
    if (theMode < 0) ror_assert(D_002E9F28, 2340, "theMode >= 0");
    if (self->m_no == theMode && theMode != 0 && !theForce) {
        return;
    }
    self->clearMotionState();
    self->vfunc09(theMode, theA);
    return pcInitMode(self, 1);
}


extern "C" void pcInitMode(MagLifePC *self, int theA)
{
    self->m_stick_change = 9999.0f;
    self->m_frames = 0;
    switch (self->m_no) {
    case 0:
        self->m_current_mode_ptr = &self->m_mode_null;
        break;
    case 1:
        self->m_current_mode_ptr = &self->m_mode_wait;
        break;
    case 2:
        self->m_current_mode_ptr = &self->m_mode_walk2d;
        break;
    case 3:
        self->m_current_mode_ptr = &self->m_mode_run2d;
        break;
    case 4:
        self->m_current_mode_ptr = &self->m_mode_turn;
        break;
    case 5:
        self->m_current_mode_ptr = &self->m_mode_atk_wait2d;
        break;
    case 6:
        self->m_current_mode_ptr = &self->m_mode_atk_move2d;
        break;
    case 10:
        self->m_current_mode_ptr = &self->m_mode_attacking;
        break;
    case 14:
        self->m_current_mode_ptr = &self->m_mode_damage;
        break;
    case 19:
        self->m_current_mode_ptr = &self->m_mode_item;
        break;
    case 15:
        self->m_current_mode_ptr = &self->m_mode_dog_go;
        break;
    case 16:
        self->m_current_mode_ptr = &self->m_mode_dog_come;
        break;
    case 17:
        self->m_current_mode_ptr = &self->m_mode_dog_stay;
        break;
    case 8:
        self->m_current_mode_ptr = &self->m_mode_hold;
        break;
    case 12:
        self->m_current_mode_ptr = &self->m_mode_hold_attack;
        break;
    case 13:
        self->m_current_mode_ptr = &self->m_mode_unhold;
        break;
    case 9:
        self->m_current_mode_ptr = &self->m_mode_ride;
        break;
    case 7:
        self->m_current_mode_ptr = &self->m_mode_roped;
        break;
    case 20:
        self->m_current_mode_ptr = &self->m_mode_reload;
        break;
    case 18:
        self->m_current_mode_ptr = &self->m_mode_hug;
        break;
    default:
        self->m_current_mode_ptr = 0;
        break;
    }
    if (theA != 0) {
        MagLifePCMode *mode = self->m_current_mode_ptr;
        if (mode != 0) {
            mode->init(*self);
        }
    }
}

extern "C" void termWorld__9MagLifePC(MagLifePC *self)
{
    self->vfunc09(-1, 0);
    self->m_current_mode_ptr = 0;
    self->m_stamina = 1000;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepc", D_002EA1E8);
