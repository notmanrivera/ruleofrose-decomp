#include "include_asm.h"
#include "mag/maglifepc.h"
#include "mag/maglifebwn.h"
#include "mag/magscene.h"
#include "utl/utlgame.h"

#include "utl/utlenemy.h"
#include "utl/utlbtl.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif

struct PairF {
    float a;
    float b;
};

extern "C" DogVector *getActorPosPtr(MagLifeControlChara *);   // mag/maglife.cpp
extern "C" float getActorRotY(MagLifeControlChara *);   // mag/maglife.cpp
extern "C" float pcGetTargetPos(MagLifePC *, DogVector *, int, int);
extern "C" int pcGetBullets(MagLifePC *);
extern "C" int func_0011D1B0(MagLifePC *, int);
extern "C" int pcGetAttackSound(MagLifePC *, int, int, int);   // mag/maglifepc2.cpp
extern "C" int pcPickAttackHeight(MagLifePC *, int, float);
extern "C" int pcPlayMotion(MagLifePC *, const char *, int, const char *, int, float);
extern "C" void pcStopArmMotion(MagLifePC *);   // mag/maglifepcmove.cpp
extern "C" float pcGetEyePos(MagLifePC *arg0, DogVector *arg1);
extern "C" const char *pcGetAttackMotion(MagLifePC *arg0, unsigned int theWeapon, unsigned int theHeight, unsigned int theCombo);
extern "C" int pcGetAttackHeightAt(MagLifePC *arg0, const float *arg1, int arg2);
extern "C" void ror_assert(const char *, int, const char *);
float vecDistXZ(const float *, const float *);
void vecDirToRot(float *theDir, float *theRot);

extern const char *D_00298228[4][5][3];
extern const char D_002EC8B0[];
extern const PairF s_pcAttackFramesDefault;
extern const PairF s_pcAttackFramesStomp;
extern const PairF s_pcAttackFramesUnarmed[4];
extern const PairF s_pcAttackFramesWeaponTwo[4][3];
extern const PairF s_pcAttackFramesWeaponThree[4][3];
extern const char D_002ECAD8[];
extern const char D_002ECAF8[];
extern const char D_002ECB18[];

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC4B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC4D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC4F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC510);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC530);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC550);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC570);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC590);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC5B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC5D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC5E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC608);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC628);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC648);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC668);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC680);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC6B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC6D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC6D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC6E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC6F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC708);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC718);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC720);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC730);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC740);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC750);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC760);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC770);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC780);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC790);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC7A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC7B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC7B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC7C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC7D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC7E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC7F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC800);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC810);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC820);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC830);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC840);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC850);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC860);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC870);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC880);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC890);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC8A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002EC8B0);

extern "C" float pcGetEyePos(MagLifePC *arg0, DogVector *arg1)
{
    DogActor *actor = arg0->m_actor;
    arg1->m_x = actor->m_pos.m_x;
    arg1->m_y = actor->m_pos.m_y;
    arg1->m_z = actor->m_pos.m_z;
    arg1->m_y += -120.0f;
    if (arg0->m_actor == 0) {
        ror_assert(D_002EC8B0, 0xFB, "m_actor");
    }
    return arg0->m_actor->m_rot.m_y;
}

extern "C" int pcGetWeaponChrNo(MagLifePC *);
extern const char *s_pcWeaponHitNodeNames[8];

extern "C" float pcGetHitPos(MagLifePC *arg0, DogVector *arg1, int arg2, unsigned int theHitNo)
{
    if (arg0->m_forced_attack >= 0) {
        return 0.0f;
    }

    int type = arg2 & 0xFFFF;
    int equipchrid = pcGetWeaponChrNo(arg0);
    float ret;
    const char *p;

    if (type == 4) {
        equipchrid = -1;
        ret = 50.0f;
        p = "Bip01 R Toe0";
    } else if (arg0->m_weapon == 1) {
        if (equipchrid < 0) {
            return 0.0f;
        }
        ret = 1.0f;
        p = "gun_mazzle";
        if (equipchrid < 0) {
            ror_assert(D_002EC8B0, 0x130, "equipchrid >= 0");
        }
    } else if (arg0->m_weapon == 2 || arg0->m_weapon == 3) {
        // D_002EC900..D_002EC938: the weapon-node names the asm .data table
        // s_pcWeaponHitNodeNames points at. The compiler's local-static pool places them
        // between "equipchrid >= 0" and the assert string below, where the
        // game keeps them; build/cpp_syms.ld defines the eight labels for
        // the .data relocations the partial file still keeps in asm.
        static const char p_hit0[8] = "p_hit";
        static const char p_hit1[8] = "p_hit1";
        static const char p_hit2[8] = "p_hit2";
        static const char p_hit3[8] = "p_hit3";
        static const char p_hit4[8] = "p_hit4";
        static const char p_hit5[8] = "p_hit5";
        static const char p_hit6[8] = "p_hit6";
        static const char p_hit7[8] = "p_hit7";
        if (equipchrid < 0) {
            return 0.0f;
        }
        if (theHitNo >= 8U) {
            ror_assert(D_002EC8B0, 0x13C, "theHitNo >= 0 && theHitNo < MAX_WEAPON_NODE");
        }
        ret = 5.0f;
        p = s_pcWeaponHitNodeNames[theHitNo];
    } else if (type == 2) {
        if (theHitNo != 0) {
            p = "Bip01 R Toe0";
        } else {
            p = "Bip01 R Calf";
        }
        if (equipchrid >= 0) {
            ror_assert(D_002EC8B0, 0x14D, "equipchrid < 0");
        }
        ret = 10.0f;
    } else {
        if (equipchrid >= 0) {
            return 0.0f;
        }
        ret = 10.0f;
        p = "b_fg_r";
    }

    DogActor *actor;
    if ((unsigned int)equipchrid >= 0x80U) {
        actor = arg0->m_actor;
    } else {
        actor = arg0->m_scene->getActor(equipchrid);
    }
    if (actor == 0) {
        ror_assert(D_002EC8B0, 0x16A, "actor");
    }

    float mat[4][4];
    int node = actor->getNodeIndexByName(p);
    if (node >= 0) {
        actor->vfunc17(mat, node);
    } else {
        return 0.0f;
    }
    *(u_long128 *)arg1 = *(u_long128 *)mat[3];
    return ret;
}

extern "C" float pcGetAngleTo(MagLifePC *arg0, float *theYaw, float *thePitch, const DogVector *thePos)
{
    DogVector pos = arg0->m_actor->m_pos;
    DogVector dir;
    DogVector *dp = &dir;
    *dp = *thePos;
    dp->m_x -= pos.m_x;
    dp->m_y -= pos.m_y;
    dp->m_z -= pos.m_z;
    dp->m_w = 1.0f;
    DogVector rot;
    vecDirToRot(&dp->m_x, &rot.m_x);
    *theYaw = rot.m_y;
    *thePitch = rot.m_x;
    float d = *theYaw - arg0->m_actor->m_rot.m_y;
    if (d < -DOG_PI) {
        d += DOG_PI2;
    } else if (d > DOG_PI) {
        d -= DOG_PI2;
    }
    return d;
}

extern "C" void pcGetAttackFrames(MagLifePC *arg0, float *arg1, float *arg2)
{
    int n = arg0->m_atk_height;
    PairF def = s_pcAttackFramesDefault;
    const PairF *p;
    if (n >= 4) {
        p = &s_pcAttackFramesStomp;
    } else {
        switch (arg0->m_atk_weapon) {
        case 0:
            p = &s_pcAttackFramesUnarmed[n];
            break;
        case 1:
            p = &def;
            break;
        case 2:
            p = &s_pcAttackFramesWeaponTwo[n][arg0->m_atk_combo];
            break;
        case 3:
            p = &s_pcAttackFramesWeaponThree[n][arg0->m_atk_combo];
            break;
        default:
            p = &def;
            break;
        }
    }
    *arg1 = p->a;
    *arg2 = p->b;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesDefault);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesStomp);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesUnarmed);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesWeaponTwo);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesWeaponThree);

extern "C" const char *pcGetAttackMotion(MagLifePC *arg0, unsigned int theWeapon, unsigned int theHeight, unsigned int theCombo)
{
    if (theCombo >= 3U) {
        ror_assert(D_002EC8B0, 0x250, "theCombo >= 0 && theCombo < 3");
    }
    if (theWeapon >= 4U) {
        ror_assert(D_002EC8B0, 0x251, D_002ECAD8);
    }
    if (theHeight >= 5U) {
        ror_assert(D_002EC8B0, 0x252, D_002ECAF8);
    }
    if (theWeapon == 1 && pcGetBullets(arg0) <= 0) {
        return D_002ECB18;
    }
    return D_00298228[theWeapon][theHeight][theCombo];
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECAD8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECAF8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB18);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB38);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB48);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB58);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB68);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB78);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECB90);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECBA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECBB0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECBC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECBD0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECBE0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECBF0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC00);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC10);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC20);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC30);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC40);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC50);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC60);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC70);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC80);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC90);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECC98);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECCA0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECCA8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECCB8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECCC8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECCD8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECCE8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECCF8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECD08);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECD18);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECD28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", D_002ECD38);

extern "C" void pcPlayAttack(MagLifePC *arg0, unsigned int arg1, unsigned int arg2, unsigned int theCombo)
{
    if ((unsigned int) (theCombo + 1) >= 4U) {
        ror_assert(D_002EC8B0, 0x291, "theCombo >= -1 && theCombo < 3");
    }
    if (arg1 >= 4U) {
        ror_assert(D_002EC8B0, 0x292, D_002ECAD8);
    }
    if (arg2 >= 5U) {
        ror_assert(D_002EC8B0, 0x293, D_002ECAF8);
    }
    arg0->m_atk_weapon = arg1;
    arg0->m_atk_height = arg2;
    arg0->m_atk_combo = theCombo;
    pcPlayMotion(arg0, pcGetAttackMotion(arg0, arg1, arg2, theCombo), 0, 0, -1, 0.01666669361293316f);
    pcStopArmMotion(arg0);
    utlPlaySound(pcGetAttackSound(arg0, arg2, theCombo, 0), 0, 0);
}

extern "C" void utlClearHitCone(void *);
extern "C" int utlHitLine(UtlHitLine *);
extern "C" int utlRandMean(int theMin, int theMax, int theNum);
extern "C" float utlRandFloat(float a, float b);
extern "C" void pcHitObject(MagLifePC *, int, int, int);
extern "C" float pcGetAimWeight(MagLifePC *, int);
extern "C" void pcUseBullet(MagLifePC *);
extern "C" void pcMuzzleFlash(MagLifePC *);
void vecTurnY(float *, float);
static inline void subVec(DogVector &a, const DogVector &b)
{
    a.m_x -= b.m_x;
    a.m_y -= b.m_y;
    a.m_z -= b.m_z;
    a.m_w = 1.0f;
}
extern "C" int pcStartAttack(MagLifePC *arg0, unsigned int theCombo)
{
    int ret;
    int height;

    if (!(arg0->m_no == 5 || arg0->m_no == 0xA)) {
        ror_assert(D_002EC8B0, 0x2AD, "m_submode.getMode() == MAG_PC_MODE_ATK_WAIT || m_submode.getMode() == MAG_PC_MODE_ATTACKING");
    }
    if (arg0->m_last0 == 5) {
        UtlEnemyList list;
        DogVector *pos = getActorPosPtr(arg0);
        int num = utlListEnemiesNear(&list, pos, getActorRotY(arg0), 0, 1, 500.0f);
        if (arg0->m_weapon != 1) {
            int i;
            if (num > 0 && (i = utlPickNearestEnemy(list, DOG_PI / 4.0f)) >= 0) {
                int id = list.m_info[i].m_obj_id;
                int uid = list.m_info[i].m_uid;
                arg0->m_target_id = id;
                arg0->m_target_unk = uid;
                arg0->m_unk1E0 = pcGetTargetPos(arg0, &arg0->m_target_position, id, 0);
            } else {
                arg0->m_target_id = 0;
                if (arg0->m_forced_attack >= 0) {
                    pcPlayAttack(arg0, arg0->m_forced_weapon, arg0->m_forced_attack, theCombo);
                    return (arg0->m_forced_weapon << 16) | arg0->m_forced_attack;
                }
                pcPlayAttack(arg0, arg0->m_weapon, 0, theCombo);
                return arg0->m_weapon << 16;
            }
        }
    }

    int forced = arg0->m_forced_attack;
    if (forced >= 0) {
        ret = (arg0->m_forced_weapon << 16) | forced;
        height = forced;
        pcPlayAttack(arg0, arg0->m_forced_weapon, forced, theCombo);
    } else {
        height = 0;
        if (arg0->m_target_id != 0) {
            height = pcGetAttackHeightAt(arg0, &arg0->m_target_position.m_x, arg0->m_target_id);
        }
        ret = (arg0->m_weapon << 16) | height;
        pcPlayAttack(arg0, arg0->m_weapon, height, theCombo);
    }

    if (height != 4 && arg0->m_weapon == 1) {
        if (pcGetBullets(arg0) <= 0) {
            utlPlaySound(0x80, 0, 0);
        } else {
            utlPlaySound(0x7F, 0, 0);
            pcMuzzleFlash(arg0);
            pcUseBullet(arg0);

            UtlEnemyList list;
            DogVector *me = getActorPosPtr(arg0);
            int num = utlListEnemiesNear(&list, me, getActorRotY(arg0), 2, 0, 800.0f);
            if (num >= 2) {
                for (int i = 0; i < num - 1; i++) {
                    for (int j = num - 1; j > i; j--) {
                        if (list.m_info[j].m_dist < list.m_info[j - 1].m_dist) {
                            UtlEnemyInfo tmp;
                            tmp = list.m_info[j];
                            list.m_info[j] = list.m_info[j - 1];
                            list.m_info[j - 1] = tmp;
                        }
                    }
                }
            }

            UtlHitLine hit;
            utlClearHitCone(&hit);
            DogVector pos;
            pcGetHitPos(arg0, &pos, ret, 0);
            hit.m_origin_pos = &pos.m_x;
            DogVector dir = arg0->m_target_position;
            subVec(dir, pos);
#ifdef ROR_ENHANCE
            if (g_enhance.aim == 0.0f)
#endif
            vecTurnY(&dir.m_x, (float)utlRandMean(-100000, 100000, 4) * DOG_PI / 180.0f / 10000.0f);
            hit.m_dir = &dir.m_x;
            hit.m_angle = 800.0f;
            hit.m_scale = 0.0f;
            int hits = 0;
            for (int i = 0; i < num; i++) {
                if (list.m_info[i].m_ang <= -1.5707963f || list.m_info[i].m_ang >= 1.5707963f) {
                    continue;
                }
                list.m_info[i].m_pos.m_w = list.m_info[i].m_radius;
                hit.m_target_pos = &list.m_info[i].m_pos.m_x;
                if (utlHitLine(&hit) != 0) {
                    hits++;
                    pcHitObject(arg0, list.m_info[i].m_obj_id, 0, 0);
                    float rate = pcGetAimWeight(arg0, list.m_info[i].m_obj_id) * ((800.0f - list.m_info[i].m_dist) / 800.0f);
                    if (rate <= utlRandFloat(0.0f, 1.0f)) {
                        break;
                    }
                }
            }
            if (hits > 0) {
                utlPlaySound(0x83, 0, 0);
            } else {
                utlPlaySound(0x85, 0, 0);
            }
        }
    }
    return ret;
}

extern "C" void pcDamage(MagLifePC *arg0, int arg1, int arg2)
{
    if ((arg0->m_actor != 0) && ((arg0->m_no != 0xE) || (arg0->m_data >= 8))) {
        pcSetMode(arg0, 0xE, (unsigned int) arg1, 1);
        arg0->m_param = arg2;
    }
}

extern "C" int pcGetAttackHeight(MagLifePC *arg0)
{
    int node = arg0->m_target_id;
    if (node != 0) {
        DogVector vec;
        pcGetTargetPos(arg0, &vec, node, 0);
        return pcGetAttackHeightAt(arg0, &vec.m_x, arg0->m_target_id);
    }
    register int ret PS2_REG("$3") = arg0->m_forced_attack;
    if (ret < 0) ret = 0;
    return ret;
}

extern "C" int pcGetAttackHeightAt(MagLifePC *arg0, const float *arg1, int arg2)
{
    DogVector vec;
    pcGetEyePos(arg0, &vec);
    float dist = vecDistXZ(&vec.m_x, arg1);
    if (func_0011D1B0(arg0, arg2) == 0 && dist <= 80.0f) {
        return 4;
    }
    return pcPickAttackHeight(arg0, arg2, dist);
}

extern "C" void pcPickTarget(MagLifePC *arg0)
{
    if (arg0->m_no != 0xB) {
        ror_assert(D_002EC8B0, 0x4AF, "m_submode.getMode() == MAG_PC_MODE_TARGETTING");
    }
    if (arg0->m_weapon == 1) {
        utlPlaySound(0x7D, 0, 0);
    }
    arg0->m_target_id = 0;
    arg0->m_target_unk = -1;
    UtlEnemyInfoBuf list;
    list.m_count = 0;
    DogVector *a = getActorPosPtr(arg0);
    if (utlListEnemiesNear(&list, a, getActorRotY(arg0), 0, 1, 500.0f) > 0) {
        int i = utlPickNearestEnemy(list, 1.5707965f);
        if (i >= 0) {
            int id = list.m_info[i].m_obj_id;
            int u = list.m_info[i].m_uid;
            arg0->m_target_position = list.m_info[i].m_pos;
            arg0->m_target_id = id;
            arg0->m_target_unk = u;
        } else {
            arg0->m_target_id = 0;
        }
    } else {
        arg0->m_target_id = 0;
    }
    pcSetMode(arg0, 5, 0, 0);
}
