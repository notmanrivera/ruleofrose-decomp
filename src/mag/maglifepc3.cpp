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

extern PcWeaponInfo D_00298178[];

// Names of the attack heights, for a debug print; nothing reads them.
const char *D_00297148[] = {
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

extern "C" float pcGetMotionSpeed(MagLifePC *arg0)
{
    float temp_f20;

    if ((unsigned int) arg0->m_health_stat >= 5U) {
        ror_assert(__FILE__, 0x69, "0 <= m_health_stat && m_health_stat < HEALTH_END");
    }
    temp_f20 = g_healthSpeed[(unsigned int) arg0->m_health_stat];
    return temp_f20 * arg0->m_actor->getMotionFrameSpeed();
}

extern "C" int func_0011D790(MagLifePC *arg0, int arg1, int arg2, int arg3, int arg4, float fparg0)
{
    ror_assert(__FILE__, 0xBA, "0");
    return -1;
}

extern "C" int pcPlayMotion(MagLifePC *arg0, const char *theMotion, int arg2, const char *arg3, int arg4, float fparg0)
{
    if (theMotion == 0) {
        ror_assert(__FILE__, 0xC5, "theMotion");
    }
    if (arg0->m_actor == 0) {
        ror_assert(__FILE__, 0xC6, "m_actor");
    }
    int var_v0 = -1;
    if (theMotion != 0 && arg0->m_actor != 0) {
        int var_s0;
        int var_s5 = -1;
        if (arg0->m_ctrlMode == 2) {
            char *temp_s3 = &s_jnfcName[5];
            char *temp_s6 = s_jnfcName;
            strcpy(temp_s3, theMotion + 3);
            var_s0 = arg0->m_actor->getMotionIDByFullName(temp_s6);
            if (var_s0 < 0) {
                var_s0 = arg0->m_actor->getMotionIDByFullName(theMotion);
                if (var_s0 < 0) {
                    var_v0 = var_s0;
                    goto end;
                }
            }
            if (arg3 != 0) {
                strcpy(temp_s3, arg3 + 3);
                var_s5 = arg0->m_actor->getMotionIDByFullName(temp_s6);
                if (var_s5 < 0) {
                    var_s5 = arg0->m_actor->getMotionIDByFullName(arg3);
                }
            }
        } else {
            var_s0 = arg0->m_actor->getMotionIDByName(theMotion);
            if (var_s0 < 0) {
                var_v0 = var_s0;
                goto end;
            }
            if (arg3 != 0) {
                var_s5 = arg0->m_actor->getMotionIDByName(arg3);
            }
        }
        return arg0->m_actor->changeMotion(var_s0, arg2, fparg0, var_s5, arg4);
    }
end:
    return var_v0;
}

extern "C" int pcLoadMotionFile(MagLifePC *arg0, int arg1, const char *theFileName, int theIndex)
{
    char work[0x800 + 0x40];
    if (!theFileName) {
        ror_assert(__FILE__, 0xFC, "theFileName");
    }
    arg0->m_actor->unloadMotions(arg1);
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
    void *p = g_bedMemory.alloc(bytes, __FILE__, 0x121, 0, 1);
    if (!(p != __null)) {
        ror_assert(__FILE__, 0x122, "p != __null");
    }
    if (!((((int)p) % 64) == 0)) {
        ror_assert(__FILE__, 0x123, "(((int)p)%64)==0");
    }
    req.m_offset = pfh1.getFileOffset(theIndex);
    req.m_seekMode = 0;
    req.m_buf = p;
    req.m_size = bytes;
    req.m_closeOnEnd = 1;
    reader.beginRead(&req, 0);
    BedPfh pfh2(p);
    if (arg0->m_actor->attachMotionPack(&pfh2, arg1) <= 0) {
        g_bedMemory.free(p);
        return 0;
    }
    return 1;
}

extern "C" void pcLoadWeaponMotions(MagLifePC *arg0, int arg1, int arg2)
{
    int temp_s3 = 3;
    if (arg2 >= 0) {
        temp_s3 = arg2;
    }
    arg0->m_actor->unloadMotions(temp_s3);
    int var_s2 = 0;
    if (arg1 < 0) {
        switch (arg0->m_attack_stat) {
        case 0:
            return;
        case 1:
            var_s2 = 0;
            break;
        case 2:
            var_s2 = 3;
            break;
        case 3:
            var_s2 = 2;
            break;
        case 4:
            var_s2 = 1;
            break;
        default:
            ror_assert(__FILE__, 0x168, "0");
            break;
        }
    } else {
        var_s2 = arg1;
    }
    arg0->m_actor->loadMotionPack("data/ch/pc/pc/MOTIONPK.RPK", var_s2, temp_s3);
}

extern "C" void pcUpdateWeapon(MagLifePC *arg0)
{
    if (arg0->m_actor != 0) {
        int wep = pcGetWeaponKind(arg0, pcGetWeaponUid(arg0));
        arg0->m_weapon = wep;
        if (arg0->m_actor->getMotionNoByName(D_00298178[wep].m_motion) < 0) {
            pcLoadWeaponMotions(arg0, s_weaponPack[arg0->m_weapon], -1);
            pcPlayArmMotion(arg0);
            if (arg0->m_actor->m_motion_now.getMainMotionNo() <= 0) {
                pcInitMode(arg0, 1);
            }
        }
    }
}

extern "C" int pcForceMotionNo(MagLifePC *arg0, int theNo, float fparg0)
{
    if (theNo < 0) {
        ror_assert(__FILE__, 0x1E3, "theNo >= 0");
    }
    if (arg0->m_forced_motion_no < 0) {
        func_0011D790(arg0, theNo, 0, -1, -1, fparg0);
        arg0->m_forced_motion_no = theNo;
    }
    return -1;
}

extern "C" int pcForceMotion(MagLifePC *arg0, const char *theMotion, float fparg0)
{
    int temp_s2;

    if (theMotion == 0) {
        ror_assert(__FILE__, 0x1F6, "theMotion != __null");
    }
    temp_s2 = arg0->m_actor->getMotionNoByFullName(theMotion);
    if (arg0->m_forced_motion_no < 0) {
        pcPlayMotion(arg0, theMotion, 0, 0, -1, fparg0);
        arg0->m_forced_motion_no = temp_s2;
    }
    return -1;
}

extern "C" int pcIsForcedMotionOver(MagLifePC *arg0)
{
    if (arg0->m_forced_motion_no < 0) {
        return 1;
    }
    if (arg0->m_actor == 0) {
        ror_assert(__FILE__, 0x20E, "m_actor");
    }
    if (arg0->m_actor->isMotionRunning() == 0) {
        arg0->m_forced_motion_no = -1;
        return 1;
    }
    return 0;
}
