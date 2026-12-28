// unk/0012CCAC.cpp: the muzzle flash of the player's gun.
#include "ror.h"
#include "mag/maglifepc.h"
#include "mag/magscene.h"
#include "unk/EffMan.h"
#include "unk/EffWater1.h"

// The effect's argument in the 0x80 bytes the game's spawns reserve for any.
struct EffMuzzleFlash1Param : public EffMuzzleFlash1Arg {
    unsigned char m_pad1C[0x64];        // +0x1C
};
STATIC_ASSERT(sizeof(EffMuzzleFlash1Param) == 0x80, EffMuzzleFlash1Param_size);

extern "C" int pcGetWeaponChrNo(MagLifePC *self);

// Starts effect 38 (EffMuzzleFlash1) at the player model's "gun_mazzle" node.
extern "C" void pcMuzzleFlash(MagLifePC *self)
{
    unsigned int id = pcGetWeaponChrNo(self);
    if (id >= 0x80) {
        return;
    }
    DogActor *actor = &self->m_scene->m_actor[id];
    int node = actor->getNodeIndexByName("gun_mazzle");
    if (node < 0) {
        return;
    }
    float mat[4][4];
    actor->vfunc17(mat, node);
    EffMuzzleFlash1Param arg;
    arg.m_kind = 38;
    arg.m_pos.x = mat[3][0];
    arg.m_pos.y = mat[3][1];
    arg.m_pos.z = mat[3][2];
    arg.m_delay = 0;
    effSpawn(self->m_scene->getEffMan(), &arg);
}
