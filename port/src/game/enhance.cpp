// The optional changes to the fights (enhance.h).
#include "enhance.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "mag/magscene.h"

extern "C" EmyMain *func_001636A4(EmyManager *self, int id);

enum { MODE_ATTACKING = 10, MODE_DAMAGE = 14 };     // MagLifePC::m_no
enum { DAMAGE_FALL_BACK = 4, DAMAGE_FALL_FRONT = 5 };   // MagLifePCModeDamage::m_type

static bool s_changed;      // the speed of her motion is not the game's
static bool s_fell;
static int s_fallMotion;    // the first motion of the fall
static int s_mercy;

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
        s_mercy = 0;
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
        if (s_mercy > 0)
            s_mercy--;
    }
    s_fell = fall;
    if (ratio != 1.0f || s_changed) {
        pc->m_actor->m_motion_now.m_speedRatio = ratio;
        s_changed = ratio != 1.0f;
    }
}

int ror_enhance_mercy()
{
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
