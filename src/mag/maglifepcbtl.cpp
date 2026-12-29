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
extern "C" float pcGetEyePos(MagLifePC *pc, DogVector *outPos);
extern "C" const char *pcGetAttackMotion(MagLifePC *pc, unsigned int theWeapon, unsigned int theHeight, unsigned int theCombo);
extern "C" int pcGetAttackHeightAt(MagLifePC *pc, const float *targetPos, int targetOid);
extern "C" void ror_assert(const char *, int, const char *);
float vecDistXZ(const float *, const float *);
void vecDirToRot(float *theDir, float *theRot);

extern const char *s_pcAttackComboMotions[4][5][3];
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

extern "C" float pcGetEyePos(MagLifePC *pc, DogVector *outPos)
{
    DogActor *actor = pc->m_actor;
    outPos->m_x = actor->m_pos.m_x;
    outPos->m_y = actor->m_pos.m_y;
    outPos->m_z = actor->m_pos.m_z;
    outPos->m_y += -120.0f;
    if (pc->m_actor == 0) {
        ror_assert(D_002EC8B0, 0xFB, "m_actor");
    }
    return pc->m_actor->m_rot.m_y;
}

extern "C" int pcGetWeaponChrNo(MagLifePC *);
extern const char *s_pcWeaponHitNodeNames[8];

extern "C" float pcGetHitPos(MagLifePC *pc, DogVector *outPos, int attackCode, unsigned int theHitNo)
{
    if (pc->m_forced_attack >= 0) {
        return 0.0f;
    }

    int type = attackCode & 0xFFFF;
    int equipchrid = pcGetWeaponChrNo(pc);
    float hitRadius;
    const char *nodeName;

    if (type == 4) {
        equipchrid = -1;
        hitRadius = 50.0f;
        nodeName = "Bip01 R Toe0";
    } else if (pc->m_weapon == 1) {
        if (equipchrid < 0) {
            return 0.0f;
        }
        hitRadius = 1.0f;
        nodeName = "gun_mazzle";
        if (equipchrid < 0) {
            ror_assert(D_002EC8B0, 0x130, "equipchrid >= 0");
        }
    } else if (pc->m_weapon == 2 || pc->m_weapon == 3) {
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
        hitRadius = 5.0f;
        nodeName = s_pcWeaponHitNodeNames[theHitNo];
    } else if (type == 2) {
        if (theHitNo != 0) {
            nodeName = "Bip01 R Toe0";
        } else {
            nodeName = "Bip01 R Calf";
        }
        if (equipchrid >= 0) {
            ror_assert(D_002EC8B0, 0x14D, "equipchrid < 0");
        }
        hitRadius = 10.0f;
    } else {
        if (equipchrid >= 0) {
            return 0.0f;
        }
        hitRadius = 10.0f;
        nodeName = "b_fg_r";
    }

    DogActor *actor;
    if ((unsigned int)equipchrid >= 0x80U) {
        actor = pc->m_actor;
    } else {
        actor = pc->m_scene->getActor(equipchrid);
    }
    if (actor == 0) {
        ror_assert(D_002EC8B0, 0x16A, "actor");
    }

    float mat[4][4];
    int node = actor->getNodeIndexByName(nodeName);
    if (node >= 0) {
        actor->vfunc17(mat, node);
    } else {
        return 0.0f;
    }
    *(u_long128 *)outPos = *(u_long128 *)mat[3];
    return hitRadius;
}

extern "C" float pcGetAngleTo(MagLifePC *pc, float *theYaw, float *thePitch, const DogVector *thePos)
{
    DogVector pos = pc->m_actor->m_pos;
    DogVector dir;
    DogVector *dirPtr = &dir;
    *dirPtr = *thePos;
    dirPtr->m_x -= pos.m_x;
    dirPtr->m_y -= pos.m_y;
    dirPtr->m_z -= pos.m_z;
    dirPtr->m_w = 1.0f;
    DogVector rot;
    vecDirToRot(&dirPtr->m_x, &rot.m_x);
    *theYaw = rot.m_y;
    *thePitch = rot.m_x;
    float deltaYaw = *theYaw - pc->m_actor->m_rot.m_y;
    if (deltaYaw < -DOG_PI) {
        deltaYaw += DOG_PI2;
    } else if (deltaYaw > DOG_PI) {
        deltaYaw -= DOG_PI2;
    }
    return deltaYaw;
}

extern "C" void pcGetAttackFrames(MagLifePC *pc, float *outStart, float *outEnd)
{
    int atkHeight = pc->m_atk_height;
    PairF def = s_pcAttackFramesDefault;
    const PairF *frames;
    if (atkHeight >= 4) {
        frames = &s_pcAttackFramesStomp;
    } else {
        switch (pc->m_atk_weapon) {
        case 0:
            frames = &s_pcAttackFramesUnarmed[atkHeight];
            break;
        case 1:
            frames = &def;
            break;
        case 2:
            frames = &s_pcAttackFramesWeaponTwo[atkHeight][pc->m_atk_combo];
            break;
        case 3:
            frames = &s_pcAttackFramesWeaponThree[atkHeight][pc->m_atk_combo];
            break;
        default:
            frames = &def;
            break;
        }
    }
    *outStart = frames->a;
    *outEnd = frames->b;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesDefault);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesStomp);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesUnarmed);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesWeaponTwo);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcbtl", s_pcAttackFramesWeaponThree);

extern "C" const char *pcGetAttackMotion(MagLifePC *pc, unsigned int theWeapon, unsigned int theHeight, unsigned int theCombo)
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
    if (theWeapon == 1 && pcGetBullets(pc) <= 0) {
        return D_002ECB18;
    }
    return s_pcAttackComboMotions[theWeapon][theHeight][theCombo];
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

extern "C" void pcPlayAttack(MagLifePC *pc, unsigned int weapon, unsigned int height, unsigned int theCombo)
{
    if ((unsigned int) (theCombo + 1) >= 4U) {
        ror_assert(D_002EC8B0, 0x291, "theCombo >= -1 && theCombo < 3");
    }
    if (weapon >= 4U) {
        ror_assert(D_002EC8B0, 0x292, D_002ECAD8);
    }
    if (height >= 5U) {
        ror_assert(D_002EC8B0, 0x293, D_002ECAF8);
    }
    pc->m_atk_weapon = weapon;
    pc->m_atk_height = height;
    pc->m_atk_combo = theCombo;
    pcPlayMotion(pc, pcGetAttackMotion(pc, weapon, height, theCombo), 0, 0, -1, 0.01666669361293316f);
    pcStopArmMotion(pc);
    utlPlaySound(pcGetAttackSound(pc, height, theCombo, 0), 0, 0);
}

extern "C" void utlClearHitCone(void *);
extern "C" int utlHitLine(UtlHitLine *);
extern "C" int utlRandMean(int theMin, int theMax, int theNum);
extern "C" float utlRandFloat(float minRange, float maxRange);
extern "C" void pcHitObject(MagLifePC *, int, int, int);
extern "C" float pcGetAimWeight(MagLifePC *, int);
extern "C" void pcUseBullet(MagLifePC *);
extern "C" void pcMuzzleFlash(MagLifePC *);
void vecTurnY(float *, float);
static inline void subVec(DogVector &lhs, const DogVector &rhs)
{
    lhs.m_x -= rhs.m_x;
    lhs.m_y -= rhs.m_y;
    lhs.m_z -= rhs.m_z;
    lhs.m_w = 1.0f;
}
extern "C" int pcStartAttack(MagLifePC *pc, unsigned int theCombo)
{
    int attackCode;
    int height;

    if (!(pc->m_no == 5 || pc->m_no == 0xA)) {
        ror_assert(D_002EC8B0, 0x2AD, "m_submode.getMode() == MAG_PC_MODE_ATK_WAIT || m_submode.getMode() == MAG_PC_MODE_ATTACKING");
    }
    if (pc->m_last0 == 5) {
        UtlEnemyList list;
        DogVector *pos = getActorPosPtr(pc);
        int num = utlListEnemiesNear(&list, pos, getActorRotY(pc), 0, 1, 500.0f);
        if (pc->m_weapon != 1) {
            int i;
            if (num > 0 && (i = utlPickNearestEnemy(list, DOG_PI / 4.0f)) >= 0) {
                int targetId = list.m_info[i].m_obj_id;
                int uid = list.m_info[i].m_uid;
                pc->m_target_id = targetId;
                pc->m_target_unk = uid;
                pc->m_unk1E0 = pcGetTargetPos(pc, &pc->m_target_position, targetId, 0);
            } else {
                pc->m_target_id = 0;
                if (pc->m_forced_attack >= 0) {
                    pcPlayAttack(pc, pc->m_forced_weapon, pc->m_forced_attack, theCombo);
                    return (pc->m_forced_weapon << 16) | pc->m_forced_attack;
                }
                pcPlayAttack(pc, pc->m_weapon, 0, theCombo);
                return pc->m_weapon << 16;
            }
        }
    }

    int forced = pc->m_forced_attack;
    if (forced >= 0) {
        attackCode = (pc->m_forced_weapon << 16) | forced;
        height = forced;
        pcPlayAttack(pc, pc->m_forced_weapon, forced, theCombo);
    } else {
        height = 0;
        if (pc->m_target_id != 0) {
            height = pcGetAttackHeightAt(pc, &pc->m_target_position.m_x, pc->m_target_id);
        }
        attackCode = (pc->m_weapon << 16) | height;
        pcPlayAttack(pc, pc->m_weapon, height, theCombo);
    }

    if (height != 4 && pc->m_weapon == 1) {
        if (pcGetBullets(pc) <= 0) {
            utlPlaySound(0x80, 0, 0);
        } else {
            utlPlaySound(0x7F, 0, 0);
            pcMuzzleFlash(pc);
            pcUseBullet(pc);

            UtlEnemyList list;
            DogVector *pcPos = getActorPosPtr(pc);
            int num = utlListEnemiesNear(&list, pcPos, getActorRotY(pc), 2, 0, 800.0f);
            if (num >= 2) {
                for (int i = 0; i < num - 1; i++) {
                    for (int j = num - 1; j > i; j--) {
                        if (list.m_info[j].m_dist < list.m_info[j - 1].m_dist) {
                            UtlEnemyInfo swapInfo;
                            swapInfo = list.m_info[j];
                            list.m_info[j] = list.m_info[j - 1];
                            list.m_info[j - 1] = swapInfo;
                        }
                    }
                }
            }

            UtlHitLine hit;
            utlClearHitCone(&hit);
            DogVector pos;
            pcGetHitPos(pc, &pos, attackCode, 0);
            hit.m_origin_pos = &pos.m_x;
            DogVector dir = pc->m_target_position;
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
                    pcHitObject(pc, list.m_info[i].m_obj_id, 0, 0);
                    float rate = pcGetAimWeight(pc, list.m_info[i].m_obj_id) * ((800.0f - list.m_info[i].m_dist) / 800.0f);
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
    return attackCode;
}

extern "C" void pcDamage(MagLifePC *pc, int attackerOid, int damageParam)
{
    if ((pc->m_actor != 0) && ((pc->m_no != 0xE) || (pc->m_data >= 8))) {
        pcSetMode(pc, 0xE, (unsigned int) attackerOid, 1);
        pc->m_param = damageParam;
    }
}

extern "C" int pcGetAttackHeight(MagLifePC *pc)
{
    int node = pc->m_target_id;
    if (node != 0) {
        DogVector vec;
        pcGetTargetPos(pc, &vec, node, 0);
        return pcGetAttackHeightAt(pc, &vec.m_x, pc->m_target_id);
    }
    register int forcedHeight PS2_REG("$3") = pc->m_forced_attack;
    if (forcedHeight < 0) forcedHeight = 0;
    return forcedHeight;
}

extern "C" int pcGetAttackHeightAt(MagLifePC *pc, const float *targetPos, int targetOid)
{
    DogVector vec;
    pcGetEyePos(pc, &vec);
    float dist = vecDistXZ(&vec.m_x, targetPos);
    if (func_0011D1B0(pc, targetOid) == 0 && dist <= 80.0f) {
        return 4;
    }
    return pcPickAttackHeight(pc, targetOid, dist);
}

extern "C" void pcPickTarget(MagLifePC *pc)
{
    if (pc->m_no != 0xB) {
        ror_assert(D_002EC8B0, 0x4AF, "m_submode.getMode() == MAG_PC_MODE_TARGETTING");
    }
    if (pc->m_weapon == 1) {
        utlPlaySound(0x7D, 0, 0);
    }
    pc->m_target_id = 0;
    pc->m_target_unk = -1;
    UtlEnemyInfoBuf list;
    list.m_count = 0;
    DogVector *pcPos = getActorPosPtr(pc);
    if (utlListEnemiesNear(&list, pcPos, getActorRotY(pc), 0, 1, 500.0f) > 0) {
        int i = utlPickNearestEnemy(list, 1.5707965f);
        if (i >= 0) {
            int targetId = list.m_info[i].m_obj_id;
            int targetUid = list.m_info[i].m_uid;
            pc->m_target_position = list.m_info[i].m_pos;
            pc->m_target_id = targetId;
            pc->m_target_unk = targetUid;
        } else {
            pc->m_target_id = 0;
        }
    } else {
        pc->m_target_id = 0;
    }
    pcSetMode(pc, 5, 0, 0);
}
