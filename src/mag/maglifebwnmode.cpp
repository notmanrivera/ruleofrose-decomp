#include "include_asm.h"
#include "mag/maglifebwn.h"
extern "C" int func_00125104(MagLifeBwn *);

extern "C" int func_00119B60(MagLifeBwn *, int, float);
extern "C" float func_00119FB0(MagLifeBwn *);
extern "C" int func_0011A028(MagLifeBwn *);
extern "C" int func_0011A03C(MagLifeBwn *);
extern "C" int func_0011A054(MagLifeBwn *);
extern "C" int func_00123BB8(MagLifeBwn *);
extern "C" int func_00124150(MagLifeBwn *);
extern "C" int func_00124D7C(MagLifeBwn *);
extern "C" int func_00124E18(MagLifeBwn *);
extern "C" int func_00125014(MagLifeBwn *);
extern "C" int X_live__14MagLifeBwnModeR10MagLifeBwn(MagLifeBwnMode *, MagLifeBwn *) asm("live__14MagLifeBwnModeR10MagLifeBwn");
extern "C" void ror_assert(const char *, int, const char *);
extern "C" int func_0011A320(MagLifeBwn *, int, short);
extern const char D_002EBC70[];
extern "C" void func_001264F8(MagLifeBwnModeRotate *, MagLifeBwn *);

extern "C" void init__18MagLifeBwnModePathR10MagLifeBwn(MagLifeBwnModePath *arg0, MagLifeBwn *arg1)
{
    arg0->m_unk0C = 0;
    func_0011A03C(arg1);
    func_00125014(arg1);
    func_00124D7C(arg1);
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifebwnmode", D_002EBC70);

extern "C" int live__18MagLifeBwnModePathR10MagLifeBwn(MagLifeBwnModePath *arg0, MagLifeBwn *arg1)
{
    int mode = arg0->m_unk0C;
    if (mode == 0) {
        int res = func_00125104(arg1);
        if (res > 0) {
            int type = arg1->m_unk08;
            int unk0C = arg1->m_unk0C;
            if (arg1->m_unkCB8 >= 3) {
                type = 1;
            } else if (type == 4) {
                if (arg1->m_unkC9C > 500.0f) {
                    type = 2;
                } else {
                    type = 0;
                }
            }
            if (!(0 <= type && type < 4)) {
                ror_assert(D_002EBC70, 0x179, "0 <= type && type < 4");
            }
            int table[4] = { 0x57, 0x4E, 0x60, 0x45 };
            int mot = table[type] + unk0C;
            arg0->m_unk04 = mot;
            func_0011A320(arg1, mot, -1);
            func_00124D7C(arg1);
            arg0->m_unk08 = 0;
            arg0->m_unk0C = 2;
        } else if (res < 0) {
            func_0011A320(arg1, 0x43, -1);
            arg0->m_unk0C = 1;
        }
    } else if (mode == 1) {
        int st = func_00123BB8(arg1);
        if (func_0011A054(arg1) != 0 || st <= 0) {
            func_00125014(arg1);
            arg0->m_unk0C = 0;
        }
    } else if (mode == 2) {
        func_00124150(arg1);
        int sct75 = func_00119B60(arg1, 0, 75.0f);
        arg1->m_sctFlag = sct75;
        int sct37 = func_00119B60(arg1, 0, 37.5f);
        if (arg0->m_unk08 < 0x2000) {
            if (arg0->m_unk08 >= 0x1000) {
                if (sct75 == 0 && sct37 == 0) {
                    func_0011A320(arg1, arg0->m_unk04, -1);
                    arg0->m_unk08 = 0;
                }
            } else {
                if (sct75 == 3 && sct37 == sct75) {
                    func_0011A320(arg1, 0x6B, -1);
                    arg0->m_unk08 = 0x1000;
                } else if (sct75 == 2) {
                    func_0011A320(arg1, 0x69, -1);
                    arg0->m_unk08 = 0x1000;
                }
            }
        }
    } else {
        ror_assert(D_002EBC70, 0x1D4, "0");
    }
    return 1;
}

extern "C" int term__18MagLifeBwnModePathR10MagLifeBwni(MagLifeBwnModePath *arg0, MagLifeBwn *arg1, int arg2)
{
    if (arg2 == 0) {
        if (arg0->m_unk08 == 0x1000) {
            return 0;
        }
        int st = func_0011A028(arg1);
        if (st >= 0x60 && st < 0x68) {
            func_0011A320(arg1, 0x68, -1);
            return 0;
        }
        return 1;
    }
    if (arg0->m_unk08 == 0x1000) {
        func_00124150(arg1);
        int sct = func_00119B60(arg1, 0, 75.0f);
        arg1->m_sctFlag = sct;
        if (sct == 0) {
            arg0->m_unk08 = 0;
        }
        return 1;
    }
    func_00123BB8(arg1);
    return func_0011A054(arg1) != 0;
}

extern "C" void init__18MagLifeBwnModeTurnR10MagLifeBwn(MagLifeBwnModeTurn *arg0, MagLifeBwn *arg1)
{
    func_0011A320(arg1, arg1->m_unk0C + 0x2B, -1);
    func_00124D7C(arg1);
}

extern "C" void init__17MagLifeBwnModeOneR10MagLifeBwn(MagLifeBwnModeOne *arg0, MagLifeBwn *arg1)
{
    arg1->m_unkCC0 = 0;
    func_0011A320(arg1, 0, -1);
    func_0011A320(arg1, arg1->m_unk08, -1);
    func_00124E18(arg1);
}

extern "C" int live__17MagLifeBwnModeOneR10MagLifeBwn(MagLifeBwnModeOne *arg0, MagLifeBwn *arg1)
{
    if (arg1->m_unk0C == 0) {
        return X_live__14MagLifeBwnModeR10MagLifeBwn(arg0, arg1);
    }
    if (arg1->m_unkCC0 == 0) {
        func_00123BB8(arg1);
        if (func_0011A054(arg1) != 0) {
            arg1->m_unkCC0 = 1;
        }
    }
    return 0;
}

extern "C" void init__18MagLifeBwnModeWallR10MagLifeBwn(MagLifeBwnModeWall *arg0, MagLifeBwn *arg1)
{
    int table[4] = { 0x1D, 0x1F, 0x21, 0x23 };
    func_0011A320(arg1, table[arg1->m_unk08 % 4], -1);
    func_00124E18(arg1);
}

extern "C" void init__20MagLifeBwnModeRotateR10MagLifeBwn(MagLifeBwnModeRotate *arg0, MagLifeBwn *arg1)
{
    arg0->m_target_rot = *(float *)&arg1->m_unk08;
    func_001264F8(arg0, arg1);
}

extern "C" void func_001264F8(MagLifeBwnModeRotate *arg0, MagLifeBwn *arg1)
{
    float temp_f1;
    float var_f1;
    int var_a1;

    temp_f1 = arg0->m_target_rot;
    if (!(temp_f1 >= -3.141593039035797f) || !(temp_f1 < 3.141593039035797f)) {
        ror_assert(D_002EBC70, 0x278, "(m_target_rot >= -DOG_PI) && (m_target_rot < DOG_PI)");
    }
    arg1->m_unkCC0 = 0;
    var_f1 = arg0->m_target_rot - func_00119FB0(arg1);
    if (var_f1 < -3.141593039035797f) {
        var_f1 += 6.283186078071594f;
    } else if (var_f1 >= 3.141593039035797f) {
        var_f1 -= 6.283186078071594f;
    }
    var_a1 = 0x39;
    arg0->m_diff_rot = var_f1;
    if (!(var_f1 < -1.5707962810993195f)) {
        var_a1 = 0x2C;
        if (!(var_f1 < -0.7853981405496597f)) {
            var_a1 = 0x2B;
            if (!(var_f1 < -0.034906589426100254f)) {
                var_a1 = 0x3A;
                if (!(var_f1 > 1.5707962810993195f)) {
                    var_a1 = 0x2F;
                    if (!(var_f1 > 0.7853981405496597f)) {
                        if (var_f1 > 0.034906589426100254f) {
                            var_a1 = 0x2E;
                            goto block_16;
                        }
                        arg1->m_unkCC0 = 1;
                        arg1->m_unk08 = 1;
                        return;
                    }
                }
            }
        }
    }
block_16:
    func_0011A320(arg1, var_a1, -1);
    func_00124D7C(arg1);
}

extern "C" int live__20MagLifeBwnModeRotateR10MagLifeBwn(MagLifeBwnModeRotate *arg0, MagLifeBwn *arg1)
{
    if (arg1->m_unkCC0 != 0) {
        return 0;
    }
    if (func_00123BB8(arg1) == -1) {
        func_0011A320(arg1, 2, -1);
        return 0;
    }
    float tmp = arg0->m_target_rot - func_00119FB0(arg1);
    float diff;
    if (tmp < -DOG_PI) {
        diff = tmp + DOG_PI2;
    } else {
        diff = tmp;
        if (diff >= DOG_PI) {
            diff -= DOG_PI2;
        }
    }
    if ((diff > -0.034906589426100254f && diff < 0.034906589426100254f) || (diff * arg0->m_diff_rot < 0.0f)) {
        arg1->m_unkCC0 = 1;
    }
    arg0->m_diff_rot = diff;
    if (func_0011A054(arg1) != 0) {
        func_001264F8(arg0, arg1);
    }
    return 0;
}
