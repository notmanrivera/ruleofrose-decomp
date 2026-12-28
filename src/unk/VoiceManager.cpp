#include "include_asm.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "unk/SeManager.h"
#include "unk/VoiceManager.h"
static inline void *getGamSnd(GamMan *g) { return g->m_snd; }
extern "C" void seStop(SeManager *self, int theIdx);
extern int _vt$12VoiceManager;
// Translated mechanically from m2c drafts: only what matches byte for byte.

#include "dog/dogactor.h"
extern DogActor D_006FE6A0[];
extern float g_seActorFallbackPos[];
extern const char D_002FE7D8[];
extern const char D_002FE7E0[];
extern const char D_002FE7F0[];
extern const char D_002FE800[];

static inline int getNodeIndexByName_F6F4C(DogActor *actor, const char *p)
{
    if (!actor->m_i3r_root) ror_assert(D_002FE7E0, 0x131, D_002FE7F0);
    if (!p) ror_assert(D_002FE7E0, 0x131, D_002FE800);
    return func_0022B3D8(actor->m_i3r_root, p);
}

extern "C" void sePlayAtActor(SeManager *self, int arg1, int arg2, int arg3)
{
    register int one PS2_REG("$9") = 1;
    float mat[4][4];
    float *pos;
    DogActor *actor = &D_006FE6A0[arg2];

    self->m_entries[self->m_count].m_id = arg1;
    self->m_entries[self->m_count].m_actorNo = arg2;
    self->m_entries[self->m_count].m_timer = arg3;
    *(int *)g_gamMan.m_snd = one;
    unsigned int node = getNodeIndexByName_F6F4C(actor, D_002FE7D8);
    if (node < 100) {
        actor->vfunc17(mat, node);
        pos = mat[3];
    } else {
        g_seActorFallbackPos[0] = actor->m_pos.m_x;
        g_seActorFallbackPos[1] = actor->m_pos.m_y;
        g_seActorFallbackPos[2] = actor->m_pos.m_z;
        pos = g_seActorFallbackPos;
    }
    gamSndPlaySeAt((GamSndMan *)(getGamSnd(&g_gamMan)), arg1, 0, (EffVec4 *)pos, 0);
    self->m_count++;
}

extern "C" void sePlay(SeManager *self, int arg1, int arg2, int arg3, int arg4)
{
    int left;
    int right;

    self->m_entries[self->m_count].m_id = arg1;
    self->m_entries[self->m_count].m_actorNo = 0;
    self->m_entries[self->m_count].m_timer = arg4;
    left = (arg3 >= 0) ? ((0x3F - arg3) * arg2) / 64 : arg2;
    right = (arg3 <= 0) ? ((arg3 + 0x3F) * arg2) / 64 : arg2;
    gamSndPlaySe((GamSndMan *)(getGamSnd(&g_gamMan)), arg1, left, right, 1.0f, 0, 0, 0);
    self->m_count++;
}

extern "C" void seManagerTick(SeManager *self)
{
    for (int i = 0; i < self->m_count; i++) {
        if (self->m_entries[i].m_timer != 0) {
            if (--self->m_entries[i].m_timer == 0) {
                seStop(self, i--);
            }
        }
    }
}

extern "C" void seStopAll(SeManager *self)
{
    int n = self->m_count;
    for (int i = 0; i < n; i++) {
        seStop(self, 0);
    }
}

extern "C" void seStop(SeManager *self, int idx)
{
    if (idx < self->m_count) {
        gamSndSeMessage((GamSndMan *)(getGamSnd(&g_gamMan)), self->m_entries[idx].m_id, 1, 0);
        int last = --self->m_count;
        if (last != idx) {
            self->m_entries[idx] = self->m_entries[last];
        }
    }
}

extern "C" void seStopOf(SeManager *self, int arg1, int arg2)
{
    for (int i = 0; i < self->m_count; i++) {
        if (self->m_entries[self->m_count].m_actorNo == arg2 &&
            self->m_entries[self->m_count].m_id == arg1) {
            seStop(self, i--);
        }
    }
}

extern "C" void __12VoiceManager(VoiceManager *self)
{
    self->m_timer = 0;
    self->m_vtable = &_vt$12VoiceManager;
}

extern "C" void dtor_12VoiceManager(VoiceManager *self, int theFlags)
{
    self->m_vtable = &_vt$12VoiceManager;
    func_001F7644(self);
    if (theFlags & 1) {
        return __builtin_delete(self);
    }
}

#include "dog/dogactor.h"
extern DogActor D_006FE6A0[];
extern float g_seActorFallbackPos[];
extern const char D_002FE7D8[];
extern const char D_002FE7E0[];
extern const char D_002FE7F0[];
extern const char D_002FE800[];
static inline int getNodeIndexByName_S(DogActor *actor, const char *p)
{
    if (!actor->m_i3r_root) ror_assert(D_002FE7E0, 0x131, D_002FE7F0);
    if (!p) ror_assert(D_002FE7E0, 0x131, D_002FE800);
    return func_0022B3D8(actor->m_i3r_root, p);
}

extern "C" void voicePlayAtActor(VoiceManager *self, int arg1, int arg2, int arg3)
{
    register int one PS2_REG("$8") = 1;
    self->m_actorId = arg2;
    float mat[4][4];
    float *pos;

    DogActor *actor = &D_006FE6A0[arg2];
    self->m_timer = arg3;
    self->m_id = arg1;
    *(int *)g_gamMan.m_snd = one;
    unsigned int node = getNodeIndexByName_S(actor, D_002FE7D8);
    if (100 > node) {
        actor->vfunc17(mat, node);
        pos = mat[3];
    } else {
        g_seActorFallbackPos[0] = actor->m_pos.m_x;
        g_seActorFallbackPos[1] = actor->m_pos.m_y;
        g_seActorFallbackPos[2] = actor->m_pos.m_z;
        pos = g_seActorFallbackPos;
    }
    gamSndPlayStreamAt((GamSndMan *)(getGamSnd(&g_gamMan)), arg1, -1, (EffVec4 *)pos, 0, 0);
}

INCLUDE_RODATA("asm/nonmatchings/unk/VoiceManager", D_002FE7D8);

INCLUDE_RODATA("asm/nonmatchings/unk/VoiceManager", D_002FE7E0);

INCLUDE_RODATA("asm/nonmatchings/unk/VoiceManager", D_002FE7F0);

INCLUDE_RODATA("asm/nonmatchings/unk/VoiceManager", D_002FE800);
