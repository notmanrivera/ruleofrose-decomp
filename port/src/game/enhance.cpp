// The optional changes to the fights (enhance.h).
#include "enhance.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "mag/magscene.h"
#include "bed/bedpad.h"
#include "sdk/math.h"

extern "C" float func_0011B128(MagLifePC *self);
extern "C" void func_0011BDC0(MagLifePC *self);
extern "C" void func_0011C1E8(MagLifePC *self, int theMode, int theA, int theForce);
extern "C" float func_0011D720(MagLifePC *self);
extern "C" void func_0011EE00(MagLifePC *self, DogVector *move, float rot, float turn);
extern "C" void func_0011F884(MagLifePC *self, const char *theMotion, float theRotY, float theDt);
extern const char *D_002973B0[8];       // the steps with a weapon ready, by direction
extern const float D_002EACC0[8];       // and the way each one goes
extern "C" EmyMain *func_001636A4(EmyManager *self, int id);

enum { MODE_WAIT = 1, MODE_READY = 5, MODE_READY_MOVE = 6, MODE_ATTACKING = 10, MODE_DAMAGE = 14 };     // MagLifePC::m_no
enum { DAMAGE_FALL_BACK = 4, DAMAGE_FALL_FRONT = 5 };   // MagLifePCModeDamage::m_type

static bool s_changed;      // the speed of her motion is not the game's
static bool s_fell;
static int s_fallMotion;    // the first motion of the fall
static int s_mercy;
static int s_dodge;         // frames left of a dodge, then below 0 until the next one may start
static float s_dodgeYaw;
enum { DODGE_LENGTH = 9, DODGE_REST = 8 };     // the game runs 30 frames a second
static const float DODGE_SPEED = 3.0f, DODGE_PUSH = 17.0f;

static bool isFall(const MagLifePC *pc)
{
    return pc->m_no == MODE_DAMAGE
        && (pc->m_mode_damage.m_type == DAMAGE_FALL_BACK || pc->m_mode_damage.m_type == DAMAGE_FALL_FRONT);
}

void ror_enhance_pc_live(MagLifePC *pc)
{
    float ratio = 1.0f;
    bool fall = isFall(pc);
    if (pc->m_actor == 0) {
        s_changed = s_fell = false;
        s_mercy = s_dodge = 0;
        return;
    }
    if (fall) {
        // the fall itself keeps its pace; the motions after it (lying there,
        // getting up) do not
        int motion = pc->m_actor->getMotionNo();
        if (!s_fell)
            s_fallMotion = motion;
        else if (motion != s_fallMotion)
            ratio = g_enhance.getup;
        s_mercy = (int)g_enhance.mercy;
    } else {
        if (pc->m_no == MODE_ATTACKING && pc->m_weapon != 1)    // 1: the revolver
            ratio = g_enhance.swing;
        if (s_dodge > 0)
            ratio = DODGE_SPEED;
        if (s_mercy > 0)
            s_mercy--;
    }
    s_fell = fall;
    if (ratio != 1.0f || s_changed) {
        pc->m_actor->m_motion_now.m_speedRatio = ratio;
        s_changed = ratio != 1.0f;
    }
}

static float turnOf(float angle)
{
    while (angle < -DOG_PI)
        angle += DOG_PI2;
    while (angle >= DOG_PI)
        angle -= DOG_PI2;
    return angle;
}

// The steps she takes with a weapon ready, played fast; the game's own
// movement keeps her out of the walls.
int ror_enhance_dodge(MagLifePC *pc, BedPad *pad)
{
    if (g_enhance.dodge == 0.0f)
        return 0;
    if (pc->m_no < MODE_WAIT || pc->m_no > MODE_READY_MOVE || pc->m_health_stat >= 3 || pc->m_unk54 == 1) {
        s_dodge = 0;
        return 0;
    }
    const bool button = pc->m_attack_stat != 0 && (pad->m_trigger >> BEDPAD_BIT_CIRCLE & 1);
    if (s_dodge < 0) {
        s_dodge++;
        return button;          // too soon, and not a call for Brown
    }
    if (s_dodge == 0) {
        if (!ror_dodge_key() && !button)
            return 0;
        // where the stick points, or away from what she faces
        pc->m_unk114 = 9999.0f;         // makes func_0011B128 read the stick again
        s_dodgeYaw = turnOf(pc->m_unk104 > 0.0f ? func_0011B128(pc) : pc->m_actor->m_rot.m_y + DOG_PI);
        s_dodge = DODGE_LENGTH;
        for (int i = 0; i < 30; i++)    // 30 ticks of running: about 20 of her 1000
            func_0011BDC0(pc);
    }
    const int way = (int)((turnOf(s_dodgeYaw - pc->m_actor->m_rot.m_y) + DOG_PI2) * 4.0f / DOG_PI + 0.5f) & 7;
    // D_002973B0 is indexed as func_0011FF10 does: eighths of a turn from her front
    func_0011F884(pc, D_002973B0[way], turnOf(s_dodgeYaw - D_002EACC0[way]), func_0011D720(pc));
    // the steps alone are about 20 long; this adds 85, most of it at the start
    const float push = DODGE_PUSH * s_dodge / DODGE_LENGTH;
    DogVector move(sinf(s_dodgeYaw) * push, 0.0f, cosf(s_dodgeYaw) * push, 1.0f);
    func_0011EE00(pc, &move, 0.0f, 0.0f);
    if (--s_dodge == 0) {
        s_dodge = -DODGE_REST;
        func_0011C1E8(pc, pc->m_attack_stat != 0 ? MODE_READY : MODE_WAIT, 0, 1);
    }
    return 1;
}

int ror_enhance_mercy()
{
    if (s_dodge > 0)
        return 1;
    return g_enhance.mercy > 0.0f && (s_fell || s_mercy > 0);
}

int ror_enhance_damage(int target, int damage)
{
    if (g_enhance.boss == 1.0f)
        return damage;
    EmyMain *p = func_001636A4(&D_007B2140, target);
    if (p == 0)
        return damage;
    // EmyMain::GetType, as func_001639B4 calls it
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    switch (((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta)) {
    case 2:     // the Goat Sisters
    case 6:     // Hoffman
    case 7:     // Martha
    case 8:     // the Mermaid Princess
    case 9:     // the Stray Dog
        return (int)(damage * g_enhance.boss);
    }
    return damage;
}
