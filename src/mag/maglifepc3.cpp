#include "include_asm.h"
#include "mag/maglifepc.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "sdk/string.h"
#include "utl/filereader.h"

extern BedMemory g_bedMemory;

struct PcWeaponInfo {
    const char *m_motion;
    int m_unk04[5];
}; // size 0x18

extern "C" void pcInitMode(MagLifePC *, int);
extern "C" int pcGetWeaponUid(MagLifePC *self);
extern "C" int pcGetWeaponKind(MagLifePC *, int);
extern "C" void pcPlayArmMotion(MagLifePC *);
extern "C" void ror_assert(const char *, int, const char *);
extern "C" int func_0011D790(MagLifePC *, int, int, int, int, float);
extern "C" int pcPlayMotion(MagLifePC *, const char *, int, const char *, int, float);
extern "C" void pcLoadWeaponMotions(MagLifePC *, int, int);

extern PcWeaponInfo s_pcWeaponTable[];

// Names of the attack heights, for a debug print; nothing reads them.
const char *s_pcAttackHeightNames[] = {
    "ATK_HEIGHT_NORMAL",
    "ATK_HEIGHT_HI",
    "ATK_HEIGHT_LO",
    "ATK_HEIGHT_ML",
    "ATK_HEIGHT_STOMP",
};

// The bones a motion drives when only the upper body plays it: both arms,
// then the right arm first (mag/maglifepcmove).
const char *g_pcUpperBodyBoneNames[] = {
    "Bip01 Spine",
    "Bip01 Spine1",
    "Bip01 Neck",
    "Bip01 Head",
    "Bip01 L Clavicle",
    "Bip01 L UpperArm",
    "Bip01 L Forearm",
    "Bip01 L Hand",
    "b_fg_l",
    "Bip01 R Clavicle",
    "Bip01 R UpperArm",
    "Bip01 R Forearm",
    "Bip01 R Hand",
    "b_fg_r",
    0,
};
const char *g_pcBothArmBones[] = {
    "Bip01 R Clavicle",
    "Bip01 R UpperArm",
    "Bip01 R Forearm",
    "Bip01 R Hand",
    "b_fg_r",
    "Bip01 L Clavicle",
    "Bip01 L UpperArm",
    "Bip01 L Forearm",
    "Bip01 L Hand",
    "b_fg_l",
    0,
};

// A motion's name with its first three letters changed to "jnfc_".
static char s_jnfcName[64] = "jnfc_";

// Index of the weapon's model in its pack, per weapon.
static int s_weaponPack[4] = { 0, 3, 2, 1 };

// Walking speed per health state.
extern const float g_healthSpeed[5];
const float g_healthSpeed[5] = { 1.0f, 1.0f, 1.0f, 0.0f, 0.0f };

extern "C" float pcGetMotionSpeed(MagLifePC *pc)
{
    float healthSpeed;

    if ((unsigned int) pc->m_health_stat >= 5U) {
        ror_assert(__FILE__, 0x69, "0 <= m_health_stat && m_health_stat < HEALTH_END");
    }
    healthSpeed = g_healthSpeed[(unsigned int) pc->m_health_stat];
    return healthSpeed * pc->m_actor->getMotionFrameSpeed();
}

extern "C" int func_0011D790(MagLifePC *pc, int motionNo, int loopCnt, int blendMotion, int blendFlag, float fparg0)
{
    ror_assert(__FILE__, 0xBA, "0");
    return -1;
}

extern "C" int pcPlayMotion(MagLifePC *pc, const char *theMotion, int loopCnt, const char *blendMotion, int blendFlag, float fparg0)
{
    if (theMotion == 0) {
        ror_assert(__FILE__, 0xC5, "theMotion");
    }
    if (pc->m_actor == 0) {
        ror_assert(__FILE__, 0xC6, "m_actor");
    }
    int changeResult = -1;
    if (theMotion != 0 && pc->m_actor != 0) {
        int motionId;
        int blendId = -1;
        if (pc->m_ctrlMode == 2) {
            char *jnfcSub = &s_jnfcName[5];
            char *jnfcBuf = s_jnfcName;
            strcpy(jnfcSub, theMotion + 3);
            motionId = pc->m_actor->getMotionIDByFullName(jnfcBuf);
            if (motionId < 0) {
                motionId = pc->m_actor->getMotionIDByFullName(theMotion);
                if (motionId < 0) {
                    changeResult = motionId;
                    goto end;
                }
            }
            if (blendMotion != 0) {
                strcpy(jnfcSub, blendMotion + 3);
                blendId = pc->m_actor->getMotionIDByFullName(jnfcBuf);
                if (blendId < 0) {
                    blendId = pc->m_actor->getMotionIDByFullName(blendMotion);
                }
            }
        } else {
            motionId = pc->m_actor->getMotionIDByName(theMotion);
            if (motionId < 0) {
                changeResult = motionId;
                goto end;
            }
            if (blendMotion != 0) {
                blendId = pc->m_actor->getMotionIDByName(blendMotion);
            }
        }
        return pc->m_actor->changeMotion(motionId, loopCnt, fparg0, blendId, blendFlag);
    }
end:
    return changeResult;
}

extern "C" int pcLoadMotionFile(MagLifePC *pc, int slotIdx, const char *theFileName, int theIndex)
{
    char work[0x800 + 0x40];
    if (!theFileName) {
        ror_assert(__FILE__, 0xFC, "theFileName");
    }
    pc->m_actor->unloadMotions(slotIdx);
    FileReader reader;
    FileReadReq req;
    req.init();
    req.m_unk08 = 1;
    req.m_name = theFileName;
    req.m_buf = (void *)(((ADDRESS_INT)work / 64 + 1) * 64);
    req.m_size = 0x800;
    reader.beginRead(&req, 0);
    BedPfh pfh1(req.m_buf);
    if (pfh1.getFileOffset(0) != 2048) {
        ror_assert(__FILE__, 0x114, "pfh1.getFileOffset(0) == (2048)");
    }
    if (!(theIndex >= 0 && theIndex < pfh1.getNumFile())) {
        ror_assert(__FILE__, 0x116, "theIndex >= 0 && theIndex < pfh1.getNumFile()");
    }
    int size = pfh1.getFileSize(theIndex);
    if (size <= 0) {
        ror_assert(__FILE__, 0x11C, "0");
        return 0;
    }
    int bytes = (size + 2047) / 2048 * 2048;
    void *fileBuf = g_bedMemory.alloc(bytes, __FILE__, 0x121, 0, 1);
    if (!(fileBuf != __null)) {
        ror_assert(__FILE__, 0x122, "p != __null");
    }
    if (!((((int)fileBuf) % 64) == 0)) {
        ror_assert(__FILE__, 0x123, "(((int)p)%64)==0");
    }
    req.m_offset = pfh1.getFileOffset(theIndex);
    req.m_seekMode = 0;
    req.m_buf = fileBuf;
    req.m_size = bytes;
    req.m_closeOnEnd = 1;
    reader.beginRead(&req, 0);
    BedPfh pfh2(fileBuf);
    if (pc->m_actor->attachMotionPack(&pfh2, slotIdx) <= 0) {
        g_bedMemory.free(fileBuf);
        return 0;
    }
    return 1;
}

extern "C" void pcLoadWeaponMotions(MagLifePC *pc, int packNo, int slotNo)
{
    int targetSlot = 3;
    if (slotNo >= 0) {
        targetSlot = slotNo;
    }
    pc->m_actor->unloadMotions(targetSlot);
    int targetPack = 0;
    if (packNo < 0) {
        switch (pc->m_attack_stat) {
        case 0:
            return;
        case 1:
            targetPack = 0;
            break;
        case 2:
            targetPack = 3;
            break;
        case 3:
            targetPack = 2;
            break;
        case 4:
            targetPack = 1;
            break;
        default:
            ror_assert(__FILE__, 0x168, "0");
            break;
        }
    } else {
        targetPack = packNo;
    }
    pc->m_actor->loadMotionPack("data/ch/pc/pc/MOTIONPK.RPK", targetPack, targetSlot);
}

extern "C" void pcUpdateWeapon(MagLifePC *pc)
{
    if (pc->m_actor != 0) {
        int wep = pcGetWeaponKind(pc, pcGetWeaponUid(pc));
        pc->m_weapon = wep;
        if (pc->m_actor->getMotionNoByName(s_pcWeaponTable[wep].m_motion) < 0) {
            pcLoadWeaponMotions(pc, s_weaponPack[pc->m_weapon], -1);
            pcPlayArmMotion(pc);
            if (pc->m_actor->m_motion_now.getMainMotionNo() <= 0) {
                pcInitMode(pc, 1);
            }
        }
    }
}

extern "C" int pcForceMotionNo(MagLifePC *pc, int theNo, float fparg0)
{
    if (theNo < 0) {
        ror_assert(__FILE__, 0x1E3, "theNo >= 0");
    }
    if (pc->m_forced_motion_no < 0) {
        func_0011D790(pc, theNo, 0, -1, -1, fparg0);
        pc->m_forced_motion_no = theNo;
    }
    return -1;
}

extern "C" int pcForceMotion(MagLifePC *pc, const char *theMotion, float fparg0)
{
    int motionNo;

    if (theMotion == 0) {
        ror_assert(__FILE__, 0x1F6, "theMotion != __null");
    }
    motionNo = pc->m_actor->getMotionNoByFullName(theMotion);
    if (pc->m_forced_motion_no < 0) {
        pcPlayMotion(pc, theMotion, 0, 0, -1, fparg0);
        pc->m_forced_motion_no = motionNo;
    }
    return -1;
}

extern "C" int pcIsForcedMotionOver(MagLifePC *pc)
{
    if (pc->m_forced_motion_no < 0) {
        return 1;
    }
    if (pc->m_actor == 0) {
        ror_assert(__FILE__, 0x20E, "m_actor");
    }
    if (pc->m_actor->isMotionRunning() == 0) {
        pc->m_forced_motion_no = -1;
        return 1;
    }
    return 0;
}
