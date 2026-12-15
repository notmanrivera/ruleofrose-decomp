#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "mag/magsystem.h"
extern "C" int func_00118FEC__9MagSystem(void *sys);
extern "C" int func_00119090__9MagSystem(void *sys);
extern "C" int func_00169F94(unsigned int oid, int hitType, unsigned int targetOid, float range);
static inline unsigned int HfmInRange(int n, int lo, int hi)
{
    if (n < lo) return 0;
    if (n > hi) return 0;
    return 1;
}
void *operator new(unsigned int size);
extern "C" int func_001DA228(void *objStat, int kind, void *param);
extern "C" void func_001DA740(void *obj, int kind, void *param);
extern int _vt$10HfmOutWalk;
extern int _vt$10HfmOutSlap;
extern int _vt$12HfmOutBitten;
extern int _vt$13HfmOutCounter;
extern int _vt$11HfmOutBreak;
extern int _vt$10HfmOutRide;
extern int _vt$10HfmOutDead;
extern int _vt$9HfmOutWin;
extern int _vt$10HfmOutTest;
struct HfmMain;
struct HfmOutBitten;
extern "C" int func_001693EC(EmyOut *out, int a, int b, int c);
extern "C" int func_00145814(HfmMain *self);
extern "C" int func_001FAC60(unsigned int kind, int oid, int a, int b, int c, unsigned int target, int d);
struct HfmOutRide;
extern "C" int func_001442DC(int id);
extern "C" int func_00144308(int v);
extern "C" int func_00167D88(EmyOut *out, float *pos, float dist);
extern "C" int func_0017C340(void *map, float *pos, void *cells, int mode, float r, float h);
extern "C" int func_001694CC(EmyOut *out, int snd);
extern "C" int func_001680A0(EmyOut *out, int mtn, int flg);
extern "C" void func_00147A28(HfmOutRide *self);
extern "C" void func_00147E04(HfmOutRide *self);
extern "C" void func_00147E94(HfmOutRide *self);
extern "C" void func_00147F00(HfmOutRide *self);
extern "C" void func_00148060(HfmOutRide *self);
extern "C" void func_001480E0(HfmOutRide *self);
extern "C" void func_001481B8(HfmOutRide *self);
extern "C" void func_0014827C(HfmOutRide *self);
extern "C" void func_00148304(HfmOutRide *self);
extern "C" void func_0014837C(HfmOutRide *self);

struct HfmVtblEntry {
    short m_delta;
    short m_pad;
    int m_fn;
};

struct HfmStateTable {
    unsigned char m_unk00;
    unsigned char m_count;
    unsigned char m_pad02[0xA];
    signed char *m_table;
};

struct HfmCmdArg {
    int m_unk00;
    int m_arg1;
    int m_arg2;
    int m_arg3;
    int m_arg4;
};

struct HfmGlobalFbdSub {
    unsigned char m_pad00[0x68];
    int m_unk68;                        // +0x68
    unsigned char m_pad6C[0x10];
    int m_unk7C;                        // +0x7C
};

struct HfmMain : EmyMain {
    int m_unk204;                       // +0x204
    int m_unk208;                       // +0x208
    int m_unk20C;                       // +0x20C
    int m_unk210;                       // +0x210
    int m_unk214;                       // +0x214
    int m_unk218;                       // +0x218
    int m_unk21C;                       // +0x21C
    unsigned char m_pad220[8];          // +0x220..+0x227
    unsigned char m_unk228;             // +0x228
    unsigned char m_pad229;             // +0x229
    unsigned char m_unk22A;             // +0x22A
    unsigned char m_pad22B;             // +0x22B
    int m_waitLen;                      // +0x22C: set by setWait
    int m_waitCnt;                      // +0x230: counted up by tickWait
    int m_unk234;                       // +0x234
    int m_unk238;                       // +0x238
    int m_unk23C;                       // +0x23C

    ~HfmMain();
    void updateState();
    void execState();
    int enterState();
    int tickWait();
    void setWait(int theN);
};
STATIC_ASSERT(sizeof(HfmMain) == 0x240, HfmMain_size);

struct HfmOutWalk : EmyOut {
    int m_stepTimer;                    // +0x38: frames in the current step, cleared by setStep

    void enter();
    int exec();
    void exit();
    void setStep(int theStep);
};
STATIC_ASSERT(sizeof(HfmOutWalk) == 0x3C, HfmOutWalk_size);

struct HfmOutSlap : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50
    int m_unk54;                        // +0x54
    float m_unk58;                      // +0x58
    int m_unk5C;                        // +0x5C
    int m_unk60;                        // +0x60
    int m_unk64;                        // +0x64

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutSlap) == 0x68, HfmOutSlap_size);

struct HfmOutBreak : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct HfmOutWalk2 : EmyOut {
    int m_unk38;                        // +0x38

    void enter();
    int exec();
    void exit();
    void setStep(int theStep);
};
STATIC_ASSERT(sizeof(HfmOutWalk2) == 0x3C, HfmOutWalk2_size);

struct HfmOutRide : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50
    int m_unk54;                        // +0x54
    int m_unk58;                        // +0x58
    int m_unk5C;                        // +0x5C
    int m_unk60;                        // +0x60
    int m_unk64;                        // +0x64
    int m_unk68;                        // +0x68
    int m_unk6C;                        // +0x6C
    int m_unk70;                        // +0x70
    int m_unk74;                        // +0x74
    int m_unk78;                        // +0x78
    int m_unk7C;                        // +0x7C
    int m_unk80;                        // +0x80
    int m_unk84;                        // +0x84
    float m_unk88[3];                   // +0x88..+0x93
    float m_unk94;                      // +0x94

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutRide) == 0x98, HfmOutRide_size);

struct HfmOutDead : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct HfmOutWin : EmyOut {
    float m_unk38;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutWin) == 0x3C, HfmOutWin_size);

struct HfmOutBitten : EmyOut {
    int m_unk38;                        // +0x38

    void enter();
    int exec();
    void exit();
};

struct HfmOutCounter : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(HfmOutCounter) == 0x44, HfmOutCounter_size);

struct HfmOutTest : EmyOut {
    void enter();
};

extern int _vt$7HfmMain;

extern int D_002EF418[];
extern int D_006FBD80;
extern int D_00727AE4;
extern int D_00727B1C;
extern int D_007B2580;

extern "C" int X_dtor_7EmyMain(EmyMain *, int) asm("_$_7EmyMain");
extern "C" int func_00103DE4(void);
extern "C" int func_0010423C(int, int);
extern "C" int func_00104394(int, int, int);
extern "C" float func_001044B8(float, float);
extern "C" int func_00117FC4__9MagSystemUiiPfT3(void *, unsigned int, int, int, int);
extern "C" int func_0012A7CC(void *);
extern "C" int func_00131184(void *, int, int, int);
extern "C" int func_001311BC(void *, int, int, int);
extern "C" int func_0013166C(void *, int, int);
extern "C" void func_001357B0(void *, int, int);
extern "C" int func_0013F528__8MagScenePii(void *, int *, int);
extern "C" int func_001442DC(int);
extern "C" int func_00145760(HfmMain *);
extern "C" int X_func_00145788(HfmMain *) asm("func_00145788");
extern "C" void func_00145A10(HfmOutWalk *, float *);
extern "C" void func_00145CC8(HfmOutWalk *, int);
extern "C" void func_00146628(HfmOutWalk2 *, float *);
extern "C" void func_001468E0(HfmOutWalk2 *, int);
extern "C" void func_00146944(HfmOutWalk2 *, int);
extern "C" void func_00146AE4(HfmOutRide *);
extern "C" void func_00146BF0(HfmOutRide *);
extern "C" void func_00146C8C(HfmOutRide *, float);
extern "C" int func_00146D88(HfmOutRide *);
extern "C" int func_001473E4(HfmOutRide *);
extern "C" void func_00147760(HfmOutRide *);
extern "C" int func_00147840(HfmOutRide *);
extern "C" int func_00148450(HfmOutRide *);
extern "C" int func_001484EC(HfmOutRide *);
extern "C" void func_00148620(HfmOutRide *);
extern "C" void func_00148A00(HfmOutRide *);
extern "C" void func_00148AF0(HfmOutRide *);
extern "C" void func_00148BD0(HfmOutRide *);
extern "C" void func_00148CB4(HfmOutRide *);
extern "C" void func_00165570(EmyMain *);
extern "C" int func_00165734(...);
extern "C" int func_00166AD0(...);
extern "C" int func_00166B74(EmyOut *, float *);
extern "C" int func_00166C8C(EmyOut *, float *);
extern "C" int func_00166DA4(EmyOut *, int);
extern "C" void func_00166F50(EmyOut *, int, float);
extern "C" void func_001670DC(EmyOut *, float *, float);
extern "C" int func_00167D88(EmyOut *, float *, float);
extern "C" float func_00167E38(EmyOut *);
extern "C" int func_001680A0(EmyOut *, int, int);
extern "C" int func_001682B0(EmyOut *);
extern "C" int func_001693EC(EmyOut *, int, int, int);
extern "C" int func_001694CC(EmyOut *, int);
extern "C" int func_0016968C(void *, int);
extern "C" void func_00169810(int, unsigned int);
extern "C" int func_00169BAC(float, float, int, int, void *);
extern "C" int func_00176CC8(void *, void *);
extern "C" int func_0017C340(void *, float *, void *, int, float, float);
extern "C" int func_00180EA8(void *, int);
extern "C" int func_001CA8E8(void *, unsigned short, int, unsigned short, int, int, int);
extern "C" int func_001CC250(void *, int, int, unsigned short, int, int, int);
extern "C" int func_001CBE38(int, unsigned int);
extern "C" int func_001D19A8(void *, int);
extern "C" int func_001D89C4(void *, float *);
extern "C" int func_001DA228(void *, int, void *);
extern "C" int func_001DC48C(void *, unsigned short, int, void *);
extern "C" int func_001F603C(int, int, int, int, float, float, int);
extern "C" int func_001FAC60(unsigned int, int, int, int, int, unsigned int, int);

static inline int HfmAnimDone(EmyOut *self, void *world)
{
    int ret = func_001D19A8(world, self->m_id);
    if (ret != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return ret;
}

extern "C" int func_001445D8(void)
{
    switch (func_00119090__9MagSystem(&D_006E9840)) {
        case 0: return 0x4E554C4C;
        case 1: return 0x57414954;
        case 2: return 0x464F4C57;
        case 3: return 0x53544159;
        case 4: return 0x46494E44;
        case 5: return 0x46444544;
        case 6: return 0x4D4F5645;
        case 7: return 0x4D564544;
        case 8: return 0x524F5441;
        case 9: return 0x52544544;
        case 10: return 0x44414D47;
        case 11: return 0x4241524B;
        case 12: return 0x00485547;
        default: return 0;
    }
}

extern "C" int func_001446B8(HfmCmdArg *arg0)
{
    const int tbl[26] = {
        0x4B4C434B, 0x0001000B,
        0x4256494C, 0x0001000C,
        0x424C4E44, 0x0001000D,
        0x42464D4C, 0x0001000E,
        0x4243504C, 0x0001000F,
        0x53504D30, 0x0001000B,
        0x73706D30, 0x0001000B,
        0x00000000, 0x0001000B,
        0x0001000B, 0x0001000B,
        0x53504D31, 0x0001000C,
        0x73706D31, 0x0001000C,
        0x00000001, 0x0001000C,
        0x0001000C, 0x0001000C,
    };
    unsigned int i;

    if (func_00103DE4() == 0) {
        return 0;
    }
    for (i = 0; i < 26; i += 2) {
        if (tbl[i] == arg0->m_arg1) {
            int off = 0x12540;
            func_001357B0((char *)&D_006E9840 + off, tbl[i + 1], arg0->m_arg2);
            return 0;
        }
    }
    {
        int off = 0x12540;
        func_001357B0((char *)&D_006E9840 + off, 0x1000B, arg0->m_arg2);
    }
    return 0;
}

// NON_MATCHING: 50/64 differ, 6 relocs differ (size 0x100, game 0x104), 28 edits
#ifdef NON_MATCHING
struct DogActor006FE6A0Base {
    char pad[0x94];
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(int, int);
};
struct DogActor006FE6A0 : DogActor006FE6A0Base {
    char pad2[0x438];
};
extern "C" int X_func_00103E4C(void) asm("func_00103E4C");
extern "C" int X_func_00103E94(void) asm("func_00103E94");
extern "C" int X_func_0010B620(void *, int, const char *, const char **) asm("func_0010B620__8DogActoriPCcPPCc");
extern DogActor006FE6A0 D_006FE6A0[];
extern "C" int func_00144820(HfmCmdArg *arg0)
{
    int temp_v1 = arg0->m_arg1;

    if (temp_v1 == 0x64697370 || temp_v1 == 0x44495350 || temp_v1 == 1) {
        int idx = X_func_00103E4C();
        if (idx >= 0) {
            D_006FE6A0[idx].v8(0, idx);
        }
    } else {
        int idx = X_func_00103E4C();
        if (idx >= 0) {
            D_006FE6A0[idx].v8(1, idx);
        }
        idx = X_func_00103E94();
        if (idx >= 0) {
            X_func_0010B620(&D_006FE6A0[idx], 0, 0, 0);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", func_00144820);
#endif

extern "C" int func_00144924(HfmCmdArg *arg0)
{
    int off = 0x12540;

    func_00131184((char *)&D_006E9840 + off, arg0->m_arg1, 7, 1);
    return 0;
}

extern "C" int func_00144960(HfmCmdArg *arg0)
{
    int off = 0x12540;

    func_001311BC((char *)&D_006E9840 + off, arg0->m_arg1, 7, 1);
    return 0;
}

extern "C" int func_0014499C(HfmCmdArg *arg0)
{
    int arr[8];
    int off = 0x12540;
    register int a PS2_REG("$7") = arg0->m_arg2;
    register int b PS2_REG("$3") = arg0->m_arg3;
    int c = arg0->m_arg4;

    arr[0] = a;
    arr[2] = c;
    arr[1] = b;
    arr[3] = 0;
    arr[4] = 0;
    arr[5] = 0;
    func_0013F528__8MagScenePii((char *)&D_006E9840 + off, arr, arg0->m_arg1);
    return 0;
}

extern "C" int func_001449FC(HfmCmdArg *arg0)
{
    func_00117FC4__9MagSystemUiiPfT3(&D_006E9840, (unsigned int)arg0->m_arg1, arg0->m_arg2, arg0->m_arg3, arg0->m_arg4);
    return 0;
}

extern "C" int func_00144A34(void)
{
    return D_00727B1C;
}

extern "C" int func_00144A40(void)
{
    int off = 0x2BD20;
    HfmGlobalFbdSub *p = (HfmGlobalFbdSub *)((char *)&D_006FBD80 + off);
    int v;

    v = 0;
    if (p->m_unk7C != 0) {
        v = p->m_unk68;
    }
    return v;
}

extern "C" int func_00144A6C(void)
{
    return D_00727AE4;
}

extern "C" int func_00144A78(void)
{
    int off = 0x2BD20;

    func_0012A7CC((char *)&D_006FBD80 + off);
    return 0;
}

extern "C" int func_00144AA8(void)
{
    int off = 0x12540;

    func_0013166C((char *)&D_006E9840 + off, 0x14, 0);
    return 0;
}

// NON_MATCHING: 329/346 differ, 30 relocs differ (size 0x568, game 0x540), 322 edits
#ifdef NON_MATCHING
struct HfmCmdArg;
extern "C" short func_001034E4(int);
extern "C" void func_0012A758(MagLifeBwnCtrl *, int, int, int);
extern "C" void func_0012A808(MagLifeBwnCtrl *, MagBwnVec4 *);
extern "C" void func_0012A89C(MagLifeBwnCtrl *, MagBwnVec4 *);
extern "C" void func_0012AA70(MagLifeBwnCtrl *, const float *);
extern "C" void func_0012AAC0(MagLifeBwnCtrl *, float);
extern "C" void func_0012AAE8(MagLifeBwnCtrl *, float);
extern "C" int func_0012AB10(MagLifeBwnCtrl *);
extern "C" int func_00144820(HfmCmdArg *);
extern "C" void func_00215BB4(float *);
extern "C" int func_00144AE0(HfmCmdArg *arg0)
{
    int off = 0x2BD20;
    MagLifeBwnCtrl *ctrl = (MagLifeBwnCtrl *)((char *)&D_006FBD80 + off);

    switch ((unsigned int)arg0->m_unk00) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        return func_001445D8();
    case 4:
    case 5:
        break;
    case 0x14: {
        MagBwnVec4 v;
        float *p;
        func_00215BB4((float *)arg0->m_arg1);
        p = (float *)arg0->m_arg1;
        v.x = p[0];
        v.y = p[1];
        v.z = p[2];
        v.w = p[3];
        func_0012A89C(ctrl, &v);
        break;
    }
    case 0x15: {
        MagBwnVec4 v;
        float *p;
        func_00215BB4((float *)arg0->m_arg1);
        p = (float *)arg0->m_arg1;
        v.x = p[0];
        v.y = p[1];
        v.z = p[2];
        v.w = p[3];
        func_0012A808(ctrl, &v);
        break;
    }
    case 0x1E:
        break;
    case 0x1F:
        func_00215BB4((float *)arg0->m_arg1);
        func_0012AA70(ctrl, (const float *)arg0->m_arg1);
        break;
    case 0x20:
    case 0x23:
        return (func_0012AB10(ctrl) != 0) ? 0 : -0x33333334;
    case 0x21:
        func_0012AAC0(ctrl, *(float *)arg0->m_arg1);
        break;
    case 0x22:
        func_0012AAE8(ctrl, *(float *)arg0->m_arg1);
        break;
    case 0x24:
        return 1;
    case 0x73746664: {
        int mode = 0;
        switch (arg0->m_arg2) {
        case 0x4147494E:
        case 0x6167696E:
        case 1:
            mode = 1;
            break;
        case 0x4F544852:
        case 0x6F746872:
        case 0:
            mode = 0;
            break;
        }
        func_0012A758((MagLifeBwnCtrl *)((char *)&D_006FBD80 + 0x2BD20), arg0->m_arg1, 1, mode);
        break;
    }
    case 0x7365706F: {
        int on = 0;
        if (arg0->m_arg1 == 0x4F4E || arg0->m_arg1 == 0x6F6E || arg0->m_arg1 == 1) {
            on = 1;
        }
        ((MagScene *)&D_006FBD80)->m_unk022CC = on;
        break;
    }
    case 0x73657063: {
        int a = arg0->m_arg1;
        int b = arg0->m_arg2;
        int c = arg0->m_arg3;
        if (a >= 0x100) {
            a = 0xFF;
        }
        if (b >= 0x100) {
            b = 0xFF;
        }
        if (c >= 0x100) {
            c = 0xFF;
        }
        ((MagScene *)&D_006FBD80)->m_tex_info.func_0011626C(a, b, c);
        break;
    }
    case 0x616D7362: {
        int idx = func_001034E4(arg0->m_arg1);
        if (idx < 0) {
            idx = 0;
        }
        ((MagScene *)&D_006FBD80)->m_actor[idx].func_0010B620(arg0->m_arg2, (const char *)arg0->m_arg3, (const char **)arg0->m_arg4);
        break;
    }
    case 0x73706D6E:
        return func_001446B8(arg0);
    case 0x65716473:
        return func_00144820(arg0);
    case 0x696C7473:
        return func_0014499C(arg0);
    case 0x77687469:
        return func_00144924(arg0);
    case 0x7768746F:
        return func_00144960(arg0);
    case 0x676D6E72:
        return ((MagScene *)&D_006FBD80)->m_menu_ret;
    case 0x61646C74:
        return func_001449FC(arg0);
    case 0x67667273:
        return func_00144A34();
    case 0x69667363:
        return func_00144A40();
    case 0x67666974:
        return func_00144A6C();
    case 0x72637374:
        return func_00144AA8();
    case 0x636C6664:
        return func_00144A78();
    default:
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", func_00144AE0);
#endif

extern "C" void func_00145020(HfmMain *self) {
    register int c7 PS2_REG("$3") = 7;
    register int c32 PS2_REG("$8") = 0x32;
    register int one PS2_REG("$2") = 1;
    register int three PS2_REG("$5") = 3;
    register int c14 PS2_REG("$6") = 0x14;
    register int cD PS2_REG("$7") = 0xD;
    EmyOut *out;
    tagColParam param;

    ((int *)self->m_padEC)[3] = c7;
    ((int *)self->m_padEC)[10] = c32;
    ((int *)self->m_padEC)[2] = three;
    ((int *)self->m_padEC)[4] = three;
    ((int *)self->m_padEC)[5] = three;
    ((int *)self->m_padEC)[7] = c14;
    ((int *)self->m_padEC)[9] = cD;
    self->m_unk228 = 0;
    self->m_pad229 = 0;
    self->m_unk22A = 0;
    ((int *)self->m_padEC)[0] = one;
    ((int *)self->m_padEC)[1] = one;
    ((int *)self->m_padEC)[8] = one;
    self->m_stateFlags[1] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[5] = one;
    self->m_stateFlags[6] = one;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[7] = 0;
    self->m_stateFlags[8] = 0;
    self->m_stateFlags[9] = 0;

    out = (EmyOut *)operator new(0x4C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutWalk;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x68);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutSlap;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12HfmOutBitten;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x44);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13HfmOutCounter;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11HfmOutBreak;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x98);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutRide;
    self->m_outs[6] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutDead;
    self->m_outs[7] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9HfmOutWin;
    self->m_outs[8] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10HfmOutTest;
    self->m_outs[9] = out;

    func_001DA228(self->m_objStat, 0x18, &param);
    param.m_unk04 = 2;
    func_001DA740(self->m_objStat, 0x18, &param);
    self->m_waitCnt = 0;
    self->m_waitLen = 0;
    self->m_unk238 = 0;
}

HfmMain::~HfmMain()
{
    m_vtbl = &_vt$7HfmMain;
    X_dtor_7EmyMain(this, 0);
}

extern "C" void func_001452FC(HfmMain *self)
{
    struct {
        unsigned short sp0;
        unsigned short sp2;
        int sp4;
    } stack;

    func_001DA228(self->m_objStat, 0x67, &stack.sp4);
    if (stack.sp4 != 0) {
        char *base;
        func_001DA228(self->m_objStat, 0x66, &stack.sp0);
        base = (char *)&D_007812C0;
        func_001DC48C(base + 0x22220, stack.sp0, 0xF, &stack.sp2);
        if (stack.sp2 != 0xFFFF) {
            func_001CA8E8(base, stack.sp2, stack.sp4, stack.sp0, 0, -1, 1);
        } else {
            func_001CC250(base, -1, stack.sp4, stack.sp0, 0, 0, 1);
        }
        func_00169810(self->m_id, stack.sp4);
    }
}

extern "C" void HfmMain__vfunc_04(HfmMain *self)
{
    int next;
    int seen;

    if ((self->m_thinkEnable != 0) && (next = self->m_nextState, (next == -1))) {
        if ((self->m_unk208 != 0) && (func_001442DC(self->m_id) != next)) {
            self->m_nextState = 1;
            self->m_unk234 = func_0010423C(0x3C, 0x78);
            return;
        }
        if ((self->m_unk20C != 0) && ((self->m_flags30 & 0x11) == 1)) {
            self->m_unk22A = self->m_unk22A + 1;
            const int tbl[6] = { 0, 10, 30, 50, 70, 100 };
            if (func_0010423C(0, 0x63) < tbl[self->m_unk22A]) {
                self->m_unk22A = 0;
                self->m_nextState = 2;
                return;
            }
        }
        if (self->m_actionDone != 0) {
            seen = X_func_00145788(self);
            if (self->m_unk228 != 0) {
                if (seen == 0) {
                    self->m_unk228 = 0;
                    if (self->m_unk214 != 0) {
                        self->m_nextState = 4;
                        return;
                    }
                }
            } else if (seen != 0) {
                self->m_unk228 = 1;
                if (self->m_unk210 != 0) {
                    self->m_nextState = 3;
                    return;
                }
            }
            if ((self->m_unk218 != 0) && (self->isHpBelowQuarter() != 0)) {
                self->m_nextState = 5;
            } else if ((self->m_unk21C != 0) && (func_00145760(self) != 0)) {
                self->m_nextState = 6;
            }
        }
    }
}

void HfmMain::updateState()
{
    HfmMain *self = this;
    int flags;
    int next;
    int res;

    self->m_stateChanged = 0;
    flags = self->m_flags30;
    if (flags & 2) {
        self->m_curState = 7;
        self->m_brain->m_state = 7;
        self->m_stateChanged = 1;
    } else {
        next = self->m_nextState;
        if (next != -1) {
            res = func_0016968C(self->m_brain, next);
            self->m_unk228 = 0;
            if (res != 0) {
                self->m_curState = res;
                self->m_stateChanged = 1;
            } else {
                self->m_brain->m_state = self->m_curState;
            }
        } else if (flags & 1) {
            self->m_brain->m_state = self->m_curState;
            self->m_stateChanged = 1;
        }
    }
    self->m_flags30 = 0;
}

void HfmMain::execState()
{
    HfmMain *self = this;
    EmyOut *curOut;
    HfmVtblEntry *vt;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (HfmVtblEntry *)((char *)curOut->m_vtbl + 0x20);
        ((void (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
        vt = (HfmVtblEntry *)((char *)self->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (HfmVtblEntry *)((char *)curOut->m_vtbl + 0x18);
    self->m_nextState = ((int (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
}

static inline bool HfmStateBelowLimit(int state) { return state < 0xA; }
static inline void HfmWriteFlag(char *slot, int value) { *(int *)(slot + 0x200) = value; }
static inline void HfmWriteStateFlag(int self, int index, int value) { char *slot = (char *)((index * 4) + self); HfmWriteFlag(slot, value); }

int HfmMain::enterState()
{
    HfmMain *self = this;
    int cur;
    EmyOut *obj;
    HfmVtblEntry *vt;
    HfmStateTable *tbl;
    unsigned char count;
    register signed char *base PS2_REG("$7");

    cur = self->m_curState;
    if (HfmStateBelowLimit(cur) && (cur > 0)) {
        obj = ((EmyOut **)self->m_outs)[cur];
        self->m_curOut = obj;
        vt = (HfmVtblEntry *)((char *)obj->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)obj + vt->m_delta);
    }
    tbl = (HfmStateTable *)self->m_stateTable;
    count = tbl->m_count;
    base = tbl->m_table;
    base += self->m_curState * count;
    for (int i = 0; i < count; ++i) {
        if (base[i] != 0) {
            HfmWriteStateFlag((int)((char *)self + 4), i, 1);
        } else {
            HfmWriteStateFlag((int)((char *)self + 4), i, 0);
        }
    }
    return 0;
}

extern "C" int func_00145744(void)
{
    return func_00165734();
}

extern "C" int func_00145758(void)
{
    return 0;
}

extern "C" int func_00145760(HfmMain *)
{
    return func_00118FEC__9MagSystem(&D_006E9840) == 4;
}

extern "C" void func_00145788(HfmMain *self)
{
    float f;
    int v;

    func_001DA228(self->m_objStat, 0x5F, &f);
    v = 0;
    if (D_007A3350 != 0) {
        v = D_007A3350->m_oid;
    }
    func_00169BAC(f, 3.14159265f, 1, v, self->m_objStat);
}

extern "C" int HfmMain__vfunc_07(void)
{
    return 1;
}

int HfmMain::tickWait()
{
    int v = m_waitCnt + 1;
    m_waitCnt = v;
    return m_waitLen < v;
}

void HfmMain::setWait(int theN)
{
    m_waitLen = theN;
    m_waitCnt = 0;
}

extern "C" int func_00145814(HfmMain *self)
{
    int v = self->m_unk234 - 1;
    self->m_unk234 = v;
    return (unsigned int)~v >> 0x1F;
}

extern "C" void func_0014582C(HfmMain *self, int delta)
{
    int v = self->m_unk234 - delta;
    self->m_unk234 = (v < 0) ? 0 : v;
}

void HfmOutWalk::enter()
{
    HfmOutWalk *self = this;
    func_00166DA4(self, 0x64);
    func_001680A0(self, 0xC, 0);
    self->m_step = 0;
    self->setStep(3);
    self->m_owner->m_unk150 = 0;
}

int HfmOutWalk::exec()
{
    HfmOutWalk *self = this;
    float sp[4];
    int step;
    int state;
    int r;
    int v;

    state = self->m_step;
    step = self->m_stepTimer + 1;
    self->m_stepTimer = step;
    switch (state) {
        case 0:
            r = func_0010423C(1, 0x5F);
            if (r < 0x51) {
                func_00145A10(self, sp);
                v = 0;
                if (D_007A3350 != 0) {
                    v = D_007A3350->m_oid;
                }
                if (func_00169BAC(114.9999924f, 6.283185124397278f, 0, v, (void *)self->m_objStat) == 0) {
                    func_001670DC(self, sp, 0.0f);
                    self->setStep(1);
                    break;
                }
            }
            func_00145CC8(self, r);
            break;
        case 1:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                self->setStep(0);
            }
            break;
        case 2:
            if (step >= 0x1E) {
                self->setStep(0);
            }
            break;
        case 3:
            if (HfmAnimDone(self, &D_007812C0) != 0) {
                self->setStep(0);
            }
            break;
    }
    return -1;
}

// NON_MATCHING: 94/169 differ, 3 relocs differ (size 0x2A4, game 0x2B8), 41 edits
#ifdef NON_MATCHING
extern "C" int func_00166B74(EmyOut *out, float *pos);
extern "C" int func_001DA228(void *obj, int kind, void *out);
extern "C" float func_001044B8(float minVal, float maxVal);
extern "C" int func_0016976C(const float *a, const float *b);
static inline void HfmCopyVec4(float *dst, const float *src) { int n = 4; while (n--) *dst++ = *src++; }
extern "C" void func_00145A10(HfmOutWalk *self, float *out)
{
    register float *pOut PS2_REG("$17") = out;
    float scales[4] = { 1.0f, 0.7f, 0.39999998f, 0.099999994f };
    float pos[4];
    float selfPos[4];
    register float *pSelfPos PS2_REG("$19") = selfPos;
    float cand[4];
    float rx[4];
    float rz[4];
    int i;
    register float *pScales PS2_REG("$18");
    register float minR PS2_REG("$f20");
    register float maxR PS2_REG("$f21");

    func_00166B74(self, pSelfPos);
    minR = -574.99994f;
    maxR = 574.99994f;
    func_001DA228((void *)self->m_objStat, 0x59, pos);
    rx[0] = func_001044B8(minR, maxR);
    rz[0] = func_001044B8(minR, maxR);
    pScales = scales;
    for (i = 0; i < 4; i++) {
        rx[1] = rx[0] * *pScales;
        rz[1] = rz[0] * *pScales;
        HfmCopyVec4(cand, pos);
        cand[0] += rx[1];
        cand[2] += rz[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmCopyVec4(pOut, cand);
            return;
        }
        cand[0] = pos[0] - rx[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmCopyVec4(pOut, cand);
            return;
        }
        cand[2] = pos[2] - rz[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmCopyVec4(pOut, cand);
            return;
        }
        cand[0] = pos[0] + rx[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmCopyVec4(pOut, cand);
            return;
        }
        pScales++;
    }
    HfmCopyVec4(pOut, pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", func_00145A10);
#endif

extern "C" void func_00145CC8(HfmOutWalk *self, int arg1)
{
    if (arg1 < 0x5B) {
        func_001682B0(self);
        return self->setStep(2);
    }
    func_001680A0(self, 0xC, 0);
    self->setStep(3);
}

void HfmOutWalk::exit()
{
    func_00166AD0();
}

void HfmOutWalk::setStep(int theStep)
{
    if (m_step != theStep) {
        m_step = theStep;
        m_stepTimer = 0;
    }
}

void HfmOutSlap::enter()
{
    HfmOutSlap *self = this;
    self->m_unk44 = 0x2D;
    self->m_unk38 = 0;
    self->m_unk3C = 0;
    self->m_unk40 = 0;
    self->m_unk48 = 0;
    func_00166DA4(self, 0x64);
    func_00166F50(self, self->m_targetOid, 10.0f);
    self->m_owner->m_unk150 = 0;
    self->m_step = 0;
}

extern "C" int HfmOutSlap__vfunc_03(HfmOutSlap *self)
{
    int ret = -1;

    switch (self->m_step) {
    case 0:
        self->m_unk44++;
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                self->m_unk64 = 0;
                if ((unsigned int)self->m_unk44 >= 0x2EU) {
                    self->m_unk3C = 0;
                    if (self->m_unk38 != 0 && self->m_unk40 == 0x15) {
                        goto slap_20;
                    }
                    if (func_0010423C(0, 0x63) < 0x32) {
                    slap_20:
                        self->m_unk40 = 0x14;
                        self->m_unk4C = 0xE;
                        self->m_unk50 = 0x11;
                        self->m_unk58 = 90.0f;
                        self->m_unk54 = 0;
                    } else {
                        self->m_unk40 = 0x15;
                        self->m_unk4C = 8;
                        self->m_unk50 = 0xB;
                        self->m_unk58 = 85.0f;
                        self->m_unk54 = 0;
                    }
                } else {
                    self->m_unk3C = 1;
                    self->m_unk40 = 0x16;
                    self->m_unk4C = 0x4B;
                    self->m_unk50 = 0x4E;
                    self->m_unk54 = 0x46;
                    self->m_unk58 = 105.0f;
                }
                func_001694CC(self, 0x13);
                func_001680A0(self, self->m_unk40, 0);
                self->m_unk44 = 0;
                self->m_unk5C = 0;
                self->m_step = 1;
                self->m_unk60 = 0;
            } else {
                return 8;
            }
        }
        break;
    case 1: {
        int thresh;
        self->m_unk48++;
        switch (self->m_unk40) {
        case 0x14:
            thresh = 0xD;
            break;
        case 0x16:
            thresh = 0x3A;
            break;
        case 0x15:
            thresh = 0;
            break;
        }
        if (self->m_unk48 > thresh) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        }
        if (self->m_unk48 > self->m_unk54 && self->m_unk64 == 0) {
            func_001694CC(self, 0x38);
            self->m_unk64 = 1;
        }
        if ((float)HfmInRange(self->m_unk48, self->m_unk4C, self->m_unk50) != 0.0f) {
            if (self->m_unk5C == 0 && func_00118FEC__9MagSystem(&D_006E9840) != 9) {
                self->m_unk5C = 1;
                unsigned int pcOid = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                if (func_00169F94((unsigned int)self->m_id, 1, pcOid, self->m_unk58) != 0) {
                    int dmg = (self->m_unk3C == 0) ? ((self->m_unk38 == 0) ? 0x26 : 0x27) : 0x28;
                    func_001694CC(self, 0x10);
                    func_001FAC60(0xBU, self->m_id, 0, 0, dmg, pcOid, 0);
                }
            }
            if (self->m_unk60 == 0 && func_00119090__9MagSystem(&D_006E9840) != 0xA && func_00119090__9MagSystem(&D_006E9840) != 0xD) {
                self->m_unk60 = 1;
                unsigned int dogOid = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (func_00169F94((unsigned int)self->m_id, 1, dogOid, self->m_unk58) != 0) {
                    int dmg = (self->m_unk3C == 0) ? ((self->m_unk38 == 0) ? 0x26 : 0x27) : 0x28;
                    func_001694CC(self, 0x10);
                    func_001FAC60(0xBU, self->m_id, 0, 0, dmg, dogOid, 0);
                }
            }
        }
        if (self->m_unk48 == self->m_unk50) {
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
            self->m_unk48 = 0;
            self->m_step = (self->m_unk3C == 0) ? 2 : 3;
        }
        break;
    }
    case 2:
        if (HfmAnimDone(self, &D_007812C0) != 0) {
            if (func_00169BAC(91.99999237060547f, 1.0471974611282349f, 1, self->m_targetOid, (void *)self->m_objStat) != 0 &&
                func_0010423C(0, 0x63) < 0x32) {
                self->m_unk38++;
                if (self->m_unk40 == 0x15) {
                    self->m_unk40 = 0x14;
                    self->m_unk4C = 0xE;
                    self->m_unk50 = 0x11;
                    self->m_unk58 = 90.0f;
                } else {
                    self->m_unk40 = 0x15;
                    self->m_unk4C = 8;
                    self->m_unk50 = 0xB;
                    self->m_unk58 = 85.0f;
                }
                func_001694CC(self, 0x13);
                func_001694CC(self, 0x38);
                func_001680A0(self, self->m_unk40, 0);
                self->m_unk44 = 0;
                self->m_step = 1;
            } else {
                self->m_unk38 = 0;
                goto next_slap;
            }
        }
        break;
    case 3:
        if (HfmAnimDone(self, &D_007812C0) != 0) {
        next_slap:
            if (func_0010423C(0, 0x63) < 0x32) {
                ret = 7;
            } else {
                func_00166F50(self, self->m_targetOid, 10.0f);
                self->m_step = 0;
            }
        }
        break;
    }
    return ret;
}

void HfmOutSlap::exit()
{
    func_00166AD0();
}

void HfmOutBreak::enter()
{
    HfmOutBreak *self = this;
    func_00166DA4(self, 0x64);
    self->m_step = 0;
    self->m_owner->setThinkEnable(0);
    self->m_owner->m_unk150 = 0;
}

int HfmOutBreak::exec()
{
    HfmOutBreak *self = this;
    int state = self->m_step;

    switch (state) {
        case 0:
            func_001680A0(self, 0x30, 0);
            func_001694CC(self, 0x2A);
            self->m_step = 1;
            break;
        case 1:
            if (HfmAnimDone(self, &D_007812C0) != 0) {
                self->m_owner->setThinkEnable(1);
                return 7;
            }
            break;
    }
    return -1;
}

void HfmOutBreak::exit()
{
    func_00166AD0();
}

void HfmOutWalk2::enter()
{
    HfmOutWalk2 *self = this;
    func_00166DA4(self, 0x64);
    func_001680A0(self, 0xC, 0);
    self->m_step = 0;
    self->setStep(3);
    self->m_owner->m_unk150 = 0;
}

int HfmOutWalk2::exec()
{
    HfmOutWalk2 *self = this;
    float sp[4];
    int step;
    int state;
    int r;

    state = self->m_step;
    step = self->m_unk38 + 1;
    self->m_unk38 = step;
    switch (state) {
        case 0:
            r = func_0010423C(1, 0x5F);
            if (r < 0x51) {
                func_00146628(self, sp);
                if (emyVecLength3(sp) >= 114.9999924f) {
                    func_001670DC(self, sp, 0.0f);
                    self->setStep(1);
                    break;
                }
            }
            func_001468E0(self, r);
            break;
        case 1:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                self->setStep(0);
            }
            break;
        case 2:
            if (step >= 0x1E) {
                self->setStep(0);
            }
            break;
        case 3:
            if (HfmAnimDone(self, &D_007812C0) != 0) {
                self->setStep(0);
            }
            break;
    }
    return -1;
}

// NON_MATCHING: 2/174 differ, 5 edits
#ifdef NON_MATCHING
extern "C" int func_00166B74(EmyOut *self, float *pos);
extern "C" float func_001044B8(float a, float b);
extern "C" int func_0016976C(const float *p1, const float *p2);

static inline void HfmWalk2CopyVec4(float *dst, const float *src)
{
    int n = 4;
    while (n--) {
        *dst++ = *src++;
    }
}

extern "C" void func_00146628(HfmOutWalk2 *self, float *out)
{
    float scales[4] = { 1.0f, 0.7f, 0.4f, 0.1f };
    float pos[4];
    float selfPos[4];
    register float *pSelfPos PS2_REG("$19") = selfPos;
    float cand[4];
    float rx[4];
    float rz[4];
    int i;
    register float *pScales PS2_REG("$18");
    register float minR PS2_REG("$f20");
    register float maxR PS2_REG("$f21");

    func_00166B74(self, pSelfPos);
    minR = -574.99994f;
    maxR = 574.99994f;
    func_001DA228((void *)self->m_objStat, 0x59, pos);
    rx[0] = func_001044B8(minR, maxR);
    rz[0] = func_001044B8(minR, maxR);
    pScales = scales;
    for (i = 0; i < 4; i++) {
        rx[1] = rx[0] * *pScales;
        rz[1] = rz[0] * *pScales;
        HfmWalk2CopyVec4(cand, pos);
        cand[0] += rx[1];
        cand[2] += rz[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] - rx[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        cand[2] = pos[2] - rz[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] + rx[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            HfmWalk2CopyVec4(out, cand);
            return;
        }
        pScales++;
    }
    HfmWalk2CopyVec4(out, pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", func_00146628);
#endif

extern "C" void func_001468E0(HfmOutWalk2 *self, int arg1)
{
    if (arg1 < 0x5B) {
        func_00146944(self, 1);
        return self->setStep(2);
    }
    func_001680A0(self, 0xC, 0);
    self->setStep(3);
}

extern "C" void func_00146944(HfmOutWalk2 *self, int anim)
{
    float v;

    v = self->m_owner->m_motSpeed;
    if (v != 0.0f) {
        v = v * 0.016666666f;
    } else {
        v = 0.016666666f;
    }
    func_001F603C(self->m_id, anim, -1, 0x100, v, 32769.0f, 1);
}

void HfmOutWalk2::exit()
{
    func_00166AD0();
}

void HfmOutWalk2::setStep(int theStep)
{
    if (m_step != theStep) {
        m_step = theStep;
        m_unk38 = 0;
    }
}

void HfmOutRide::enter()
{
    HfmOutRide *self = this;
    func_00166DA4(self, 0x64);
    self->m_owner->m_unk150 = 0;
    func_00146AE4(self);
}

int HfmOutRide::exec()
{
    HfmOutRide *self = this;
    int mode;
    int ret;
    int res;

    mode = self->m_unk40;
    ret = -1;
    switch (mode) {
        case 0:
            res = func_00146D88(self);
block_11:
            ret = res;
            break;
        case 1:
            res = func_001473E4(self);
            goto block_11;
        case 2:
            res = func_00147840(self);
            goto block_11;
        case 3:
            res = func_001484EC(self);
            goto block_11;
    }
    return ret;
}

void HfmOutRide::exit()
{
    HfmOutRide *self = this;
    func_00166AD0();
    ((HfmMain *)self->m_owner)->m_unk238 = 0;
}

extern "C" void func_00146AE4(HfmOutRide *self)
{
    int off = 0x12540;
    int r;
    int t0;
    int t1;
    int timer;

    self->m_unk3C = 0;
    self->m_unk48 = 0;
    self->m_unk58 = 0;
    self->m_unk5C = func_0010423C(0x3C, 0x5A);
    r = func_0010423C(0, 0x63);
    if (func_0013166C((char *)&D_006E9840 + off, 0x16, 0) != 0) {
        t0 = 0xA;
        t1 = 0x4B;
    } else {
        t0 = 0x14;
        t1 = 0x23;
    }
    if (r < t0) {
        self->m_unk40 = 0;
        timer = func_00104394(0xA, 0x96, 3);
        self->m_step = 0;
        self->m_unk38 = timer;
    } else if (r < t1) {
        self->m_unk40 = 1;
        timer = func_00104394(0xA, 0x50, 3);
        self->m_step = 0;
        self->m_unk38 = timer;
    } else if (r < 0x55) {
        self->m_step = 0;
        self->m_unk40 = 2;
    } else {
        self->m_step = 0;
        self->m_unk40 = 3;
    }
    func_0010423C(0, 0x63);
    func_00166F50(self, self->m_targetOid, 114.9999924f);
}

extern "C" void func_00146BF0(HfmOutRide *self)
{
    int timer;

    self->m_unk3C = 0;
    self->m_unk48 = 0;
    self->m_unk58 = 0;
    self->m_unk5C = func_0010423C(0x3C, 0x5A);
    if (func_0010423C(0, 0x63) < 0x4B) {
        self->m_unk40 = 0;
        timer = func_00104394(0xA, 0x96, 3);
        self->m_step = 0;
        self->m_unk38 = timer;
    } else {
        self->m_unk40 = 1;
        timer = func_00104394(0xA, 0x50, 3);
        self->m_step = 0;
        self->m_unk38 = timer;
    }
    func_00166F50(self, self->m_targetOid, 114.9999924f);
}

extern "C" void func_00146C8C(HfmOutRide *self, float dist)
{
    struct {
        float vec[4];
        int sp10;
        int sp14;
    } stack;
    char *base;
    char *s1;

    func_00166B74(self, stack.vec);
    stack.vec[3] = self->m_unk94;
    func_00167D88(self, stack.vec, dist);
    base = (char *)&D_006E9840;
    s1 = base + 0x12540;
    if (func_0013166C(s1, 0x15, (int)stack.vec) == 0) {
        func_00167D88(self, stack.vec, 30.0f);
        if (func_0013166C(s1, 0x15, (int)stack.vec) == 0) {
            func_00166C8C(self, stack.vec);
            func_0017C340(base + 0x9796C, stack.vec, &stack.sp10, 0, 40.0f, 0.0f);
            if (stack.sp14 != 0) {
                func_001D89C4((void *)self->m_objStat, stack.vec);
            }
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF318);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF328);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF338);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF348);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF358);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF368);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF378);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF388);

INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", func_00146D88);

extern "C" int func_001473E4(HfmOutRide *self)
{
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 2) {
                return 8;
            }
            func_001680A0(self, 0x16, 0);
            self->m_unk84 = 0;
            self->m_unk54 = 0x46;
            func_001694CC(self, 0x13);
            self->m_unk48 = 0;
            self->m_step = 1;
            self->m_unk80 = 0;
            self->m_unk7C = 0;
        }
        break;
    case 1:
        self->m_unk48++;
        if (self->m_unk48 > self->m_unk54 && self->m_unk84 == 0) {
            func_001694CC(self, 0x38);
            self->m_unk84 = 1;
        }
        if (self->m_unk48 >= 0x42) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        } else {
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
        }
        if ((float)HfmInRange(self->m_unk48, 0x4B, 0x4E) != 0.0f) {
            if (self->m_unk7C == 0 && func_00118FEC__9MagSystem(&D_006E9840) != 9) {
                self->m_unk7C = 1;
                register unsigned int pcOid PS2_REG("$6") = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                unsigned int targetPc = pcOid;
                if (func_00169F94((unsigned int)self->m_id, 1, pcOid, 105.0f) != 0) {
                    func_001694CC(self, 0x10);
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x28, targetPc, 0);
                }
            }
            if (self->m_unk80 == 0 && func_00119090__9MagSystem(&D_006E9840) != 0xA && func_00119090__9MagSystem(&D_006E9840) != 0xD) {
                self->m_unk80 = 1;
                unsigned int targetDog = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (func_00169F94((unsigned int)self->m_id, 1, targetDog, 105.0f) != 0) {
                    func_001694CC(self, 0x10);
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x28, targetDog, 0);
                }
            }
        }
        if (self->m_unk48 == 0x4E) {
            self->m_step = 2;
        }
        break;
    case 2:
        self->m_unk48++;
        if (self->m_unk48 >= 0x59) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        } else {
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
        }
        if (HfmAnimDone(self, &D_007812C0) != 0) {
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
            self->m_unk48 = 0;
            func_00146AE4(self);
        }
        break;
    }
    return -1;
}

extern "C" void func_00147760(HfmOutRide *self)
{
    int off = 0x12540;

    self->stopVoice();
    self->m_owner->m_unk150 = 0;
    if (self->m_unk60 == 0) {
        func_0013166C((char *)&D_006E9840 + off, 6, 0);
    } else {
        func_0013166C((char *)&D_006E9840 + off, 9, 0);
    }
    func_001680A0(self, 0x2F, 0);
    ((HfmMain *)self->m_owner)->m_unk238 = 1;
    func_001694CC(self, 0x39);
    self->m_owner->setThinkEnable(1);
    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
    self->m_unk48 = 0;
    self->m_step = 7;
    {
        EmyMain *owner = self->m_owner;
        self->m_unk84 = 0;
        owner->setThinkEnable(1);
    }
}

extern "C" int func_00147840(HfmOutRide *self)
{
    float vec[4];
    int cells[2];
    int off = 0x8542C;
    unsigned int state = self->m_step;

    if (state == 4 || state == 9 || state == 10) {
        if (func_001442DC(self->m_id) != -1) {
            func_00144308(1);
            func_00147760(self);
            return -1;
        }
    }
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 2) {
                return 8;
            }
            func_00167D88(self, vec, 150.0f);
            func_0017C340((char *)&D_006FBD80 + off, vec, cells, 0, 40.0f, 0.0f);
            if (cells[1] == 0) {
                func_00146BF0(self);
            } else {
                func_001694CC(self, 0x13);
                func_001694CC(self, 0x38);
                func_001680A0(self, 0x1C, 0);
                self->m_unk48 = 0;
                self->m_step = 1;
            }
        }
        break;
    case 1:
        func_00147A28(self);
        break;
    case 2:
        func_00147E04(self);
        break;
    case 3:
        func_00147E94(self);
        break;
    case 4:
        func_00147F00(self);
        break;
    case 9:
        func_00148304(self);
        break;
    case 10:
        func_0014837C(self);
        break;
    case 5:
        func_00148060(self);
        break;
    case 6:
        func_001480E0(self);
        break;
    case 7:
        func_001481B8(self);
        break;
    case 8:
        func_0014827C(self);
        break;
    }
    return -1;
}

// NON_MATCHING: 237/251 differ, 42 relocs differ (size 0x3EC, game 0x3DC), 32 edits
#ifdef NON_MATCHING
extern "C" void func_00147A28(HfmOutRide *self)
{
    self->m_unk48++;
    if (self->m_unk48 >= 7) {
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        ((HfmMain *)self->m_owner)->m_unk238 = 1;
    } else {
        self->m_owner->setThinkEnable(1);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
    }

    if (HfmAnimDone(self, &D_007812C0) == 0) {
        if ((float)HfmInRange(self->m_unk48, 0x1B, 0x20) == 0.0f) {
            return;
        }
        if (func_00169BAC(60.0f, 0.78539814f, 1, self->m_targetOid, (void *)self->m_objStat) == 0) {
            return;
        }
        int off = 0x12540;
        MagScene *scene = (MagScene *)((char *)&D_006E9840 + off);
        if (func_0013166C(scene, 0x16, 0) != 0) {
            return;
        }
        if (D_007812C0.chkSysFlg(0x2000)) {
            return;
        }
        if (!D_007812C0.chkSysFlg(4)) {
            return;
        }
        {
                int anim;
                ((HfmMain *)self->m_owner)->m_unk238 = 0;
                self->m_owner->setThinkEnable(0);
                ((HfmMain *)self->m_owner)->setWait(0x28);
                func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x40);
                func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
                func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
                self->m_unk94 = scene->m_actor[func_001CBE38((int)&D_007812C0, (unsigned int)self->m_id)].func_0010A650();
                func_001CBE38((int)&D_007812C0, (unsigned int)self->m_targetOid);
                int side = (double)func_00167E38(self) >= 1.57079632679489661923;
                self->m_unk60 = side;
                ((HfmMain *)self->m_owner)->m_unk23C = side;
                if (self->m_unk60 == 0) {
                    self->m_owner->m_unk150 = 3;
                    func_0013166C(scene, 2, 0);
                    anim = 0x1D;
                    func_00167D88(self, self->m_unk88, 45.0f);
                    float yaw = (float)((double)self->m_unk94 - 3.14159265358979323846);
                    if ((double)yaw < -3.14159265358979323846) {
                        yaw = (float)((double)yaw + 6.28318530717958647692);
                    }
                    if ((double)yaw > 3.14159265358979323846) {
                        yaw = (float)((double)yaw - 6.28318530717958647692);
                    }
                    self->m_unk94 = yaw;
                } else {
                    self->m_owner->m_unk150 = 4;
                    func_0013166C(scene, 7, 0);
                    anim = 0x1E;
                    func_00167D88(self, self->m_unk88, 60.0f);
                }
                func_00146C8C(self, -3.0f);
                func_001680A0(self, anim, 0);
                self->m_unk48 = 0;
                self->m_step = 2;
        }
    } else {
        self->m_owner->setThinkEnable(1);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
        ((HfmMain *)self->m_owner)->m_unk238 = 0;
        self->m_unk48 = 0;
        self->m_unk84 = 0;
        func_00146AE4(self);
        func_001694CC(self, 0x39);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", func_00147A28);
#endif

extern "C" void func_00147E04(HfmOutRide *self)
{
    if (HfmAnimDone(self, &D_007812C0) == 0) {
        func_00146C8C(self, -3.0f);
        return;
    }
    func_00146C8C(self, -3.0f);
    func_001680A0(self, (self->m_unk60 == 0) ? 0x24 : 0x25, 0x100);
    func_00148450(self);
}

extern "C" void func_00147E94(HfmOutRide *self)
{
    if (HfmAnimDone(self, &D_007812C0) != 0) {
        func_001680A0(self, (self->m_unk60 == 0) ? 0x24 : 0x25, 0x100);
        func_00148450(self);
    }
}

extern "C" void func_00147F00(HfmOutRide *self)
{
    int sysState;
    int timer;
    int anim;

    func_001693EC(self, 5, 0xF, 0x25);
    sysState = func_00118FEC__9MagSystem(&D_006E9840);
    if (sysState != 9) {
        func_00146C8C(self, -3.0f);
        timer = self->m_unk68 - 1;
        self->m_unk68 = timer;
        self->m_unk64 = self->m_unk64 - 1;
        if (timer <= 0) {
            self->m_unk70 = func_0010423C(1, 3);
            if (func_0010423C(0, 0x63) < 0x32) {
                self->m_unk74 = 1;
                self->m_unk4C = 0xC;
                anim = 0x28;
            } else {
                self->m_unk74 = 0;
                self->m_unk4C = 0xC;
                anim = 0x26;
            }
            func_001680A0(self, anim, 0);
            self->stopVoice();
            func_001694CC(self, D_002EF418[func_0010423C(0, 4)]);
            func_001694CC(self, 0x38);
            self->m_step = 5;
            return;
        }
        if (sysState == 3) {
            self->stopVoice();
            func_001680A0(self, (self->m_unk60 == 0) ? 0x21 : 0x22, 0x100);
            self->m_step = 9;
        }
    }
}

extern "C" void func_00148060(HfmOutRide *self)
{
    int frame;
    int left;

    frame = self->m_unk48 + 1;
    self->m_unk48 = frame;
    if (frame == self->m_unk4C) {
        func_001694CC(self, 0x10);
        func_001FAC60(0xB, self->m_id, 0, 0, 0x2B, (unsigned int)self->m_targetOid, 0);
        self->m_unk48 = 0;
        left = self->m_unk70 - 1;
        self->m_unk70 = left;
        if (left == 0) {
            self->m_step = 3;
        } else {
            self->m_step = 6;
        }
    }
}

extern "C" void func_001480E0(HfmOutRide *self)
{
    int anim;
    int nextState;

    if (HfmAnimDone(self, &D_007812C0) != 0) {
        if (func_00118FEC__9MagSystem(&D_006E9840) == 3) {
            func_001680A0(self, (self->m_unk60 == 0) ? 0x21 : 0x22, 0x100);
            nextState = 9;
        } else {
            if (self->m_unk74 == 0) {
                anim = 0x28;
                self->m_unk74 = 1;
                self->m_unk4C = 0xC;
            } else {
                self->m_unk74 = 0;
                self->m_unk4C = 0xC;
                anim = 0x26;
            }
            func_001680A0(self, anim, 0);
            self->stopVoice();
            func_001694CC(self, 0x38);
            nextState = 5;
        }
        self->m_step = nextState;
    }
}

extern "C" void func_001481B8(HfmOutRide *self)
{
    int frame;

    frame = self->m_unk48 + 1;
    self->m_unk48 = frame;
    if ((frame >= 0x29) && (self->m_unk84 == 0)) {
        func_001694CC(self, 0x37);
        self->m_unk84 = 1;
    }
    if (HfmAnimDone(self, &D_007812C0) != 0) {
        ((HfmMain *)self->m_owner)->m_unk238 = 0;
        func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x40);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
        func_00146AE4(self);
    }
}

extern "C" void func_0014827C(HfmOutRide *self)
{
    int frame;

    frame = self->m_unk48 + 1;
    self->m_unk48 = frame;
    if ((frame >= 0x29) && (self->m_unk84 == 0)) {
        func_001694CC(self, 0x37);
        self->m_unk84 = 1;
    }
    if (HfmAnimDone(self, &D_007812C0) != 0) {
        ((HfmMain *)self->m_owner)->m_unk238 = 0;
        func_00146AE4(self);
    }
}

extern "C" void func_00148304(HfmOutRide *self)
{
    if (func_00118FEC__9MagSystem(&D_006E9840) == 3) {
        if (((HfmMain *)self->m_owner)->tickWait() != 0) {
            return func_00147760(self);
        }
    } else {
        func_001680A0(self, (self->m_unk60 == 0) ? 0x24 : 0x25, 0x100);
        func_00148450(self);
    }
}

extern "C" void func_0014837C(HfmOutRide *self)
{
    self->m_unk6C = self->m_unk6C - 1;
    func_001693EC(self, 1, 0xA, 0x13);
    if (func_00118FEC__9MagSystem(&D_006E9840) == 3) {
        if (((HfmMain *)self->m_owner)->tickWait() != 0) {
            self->stopVoice();
            return func_00147760(self);
        }
    } else if (self->m_unk6C <= 0) {
        self->stopVoice();
        func_001FAC60(0xB, self->m_id, 0, 0, 0x2B, (unsigned int)self->m_targetOid, 0);
        func_001680A0(self, (self->m_unk60 == 0) ? 0x24 : 0x25, 0x100);
        func_00148450(self);
    }
}

extern "C" int func_00148450(HfmOutRide *self)
{
    int r;

    if (func_0010423C(0, 0x63) < 0x1E) {
        self->m_step = 0xA;
        self->m_unk6C = func_0010423C(0x14, 0x28);
        return func_001680A0(self, 0x23, 0x100);
    }
    self->m_step = 4;
    r = func_0010423C(0, 0x63);
    if (r < 0x27) {
        self->m_unk68 = 0x14;
    } else if (r < 0x4F) {
        self->m_unk68 = 0x2D;
    } else {
        self->m_unk68 = 0x4B;
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF3F0);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF3F8);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF400);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF408);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF410);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF418);

extern "C" int func_001484EC(HfmOutRide *self)
{
    struct {
        float vec[4];
        int sp10;
        int sp14;
    } stack;
    int off = 0x8542C;

    switch (self->m_step) {
        case 0:
            if (self->m_moveResult != 0) {
                self->m_owner->m_moveTask->stop();
                if (self->m_moveResult == 2) {
                    return 8;
                }
                func_00167D88(self, stack.vec, 98.0f);
                func_0017C340((char *)&D_006FBD80 + off, stack.vec, &stack.sp10, 0, 40.0f, 0.0f);
                if (stack.sp14 == 0) {
                    func_00146BF0(self);
                } else {
                    self->m_unk48 = 0;
                    func_001680A0(self, 0x18, 0);
                    func_001694CC(self, 0x13);
                    self->m_step = 1;
                }
            }
            break;
        case 1:
            func_00148620(self);
            break;
        case 2:
            func_00148AF0(self);
            break;
        case 3:
            func_00148BD0(self);
            break;
        case 4:
            func_00148CB4(self);
            break;
    }
    return -1;
}

// NON_MATCHING: 5/248 differ, 1 reloc differs, 4 edits
#ifdef NON_MATCHING
extern "C" void func_00148620(HfmOutRide *self)
{
    float vec[4];

    self->m_unk48++;
    if (self->m_unk48 >= 7) {
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
    } else {
        self->m_owner->setThinkEnable(1);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
    }

    if (HfmAnimDone(self, &D_007812C0) == 0) {
        if ((float)HfmInRange(self->m_unk48, 0xF, 0x13) != 0.0f &&
            func_00169BAC(90.4999924f, 0.78539814f, 1, self->m_targetOid, (void *)self->m_objStat) != 0) {
            int off = 0x12540;
            MagScene *scene = (MagScene *)((char *)&D_006E9840 + off);
            if (!(bool)func_0013166C(scene, 0x16, 0) && !D_007812C0.chkSysFlg(0x2000)) {
                if (D_007812C0.chkSysFlg(4)) {
                    self->m_owner->setThinkEnable(0);
                    ((HfmMain *)self->m_owner)->setWait(0x28);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x40);
                    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
                    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
                    self->m_unk68 = func_0010423C(0x14, 0x28);
                    self->m_owner->m_unk150 = 2;
                    DogActor *actor = &scene->m_actor[func_001CBE38((int)&D_007812C0, (unsigned int)self->m_targetOid)];
                    func_00167D88(self, vec, 26.5f);
                    actor->m_pos.m_x = vec[0];
                    actor->m_pos.m_y = vec[1];
                    actor->m_pos.m_z = vec[2];
                    actor->m_dirty = 1;
                    self->m_unk94 = scene->m_actor[func_001CBE38((int)&D_007812C0, (unsigned int)self->m_id)].func_0010A650();
                    self->m_unk60 = ((double)func_00167E38(self) < 1.57079632679489661923) ^ 1;
                    ((HfmMain *)self->m_owner)->m_unk23C = self->m_unk60;
                    if (self->m_unk60 == 0) {
                        float yaw = (float)((double)self->m_unk94 - 3.14159265358979323846);
                        if ((double)yaw < -3.14159265358979323846) {
                            yaw = (float)((double)yaw + 6.28318530717958647692);
                        }
                        if ((double)yaw > 3.14159265358979323846) {
                            yaw = (float)((double)yaw - 6.28318530717958647692);
                        }
                        self->m_unk94 = yaw;
                        func_0013166C(scene, 0xA, 0);
                    } else {
                        func_0013166C(scene, 0xC, 0);
                    }
                    func_00146C8C(self, 15.0f);
                    func_001680A0(self, 0x1A, 0x100);
                    self->m_unk48 = 0;
                    register int step PS2_REG("$2") = 2;
                    self->m_step = step;
                    self->m_voiceHandle = func_001694CC(self, 0x2A);
                }
            }
        }
    } else {
        self->m_owner->setThinkEnable(1);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
        self->m_unk48 = 0;
        self->m_unk84 = 0;
        func_00146AE4(self);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", func_00148620);
#endif

extern "C" void func_00148A00(HfmOutRide *self)
{
    int off = 0x12540;

    self->m_owner->m_unk150 = 0;
    if (self->m_unk60 == 0) {
        func_0013166C((char *)&D_006E9840 + off, 0xB, 0);
    } else {
        func_0013166C((char *)&D_006E9840 + off, 0xD, 0);
    }
    func_001680A0(self, 0x19, 0);
    func_001694CC(self, 0x37);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x40);
    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x04000000);
    self->m_owner->setThinkEnable(1);
    self->m_unk48 = 0;
    self->m_unk84 = 0;
    self->m_step = 4;
}

extern "C" void func_00148AF0(HfmOutRide *self)
{
    int sysState;
    int timer;

    if (func_001442DC(self->m_id) != -1) {
        func_00144308(1);
        return func_00148A00(self);
    }
    func_00146C8C(self, 15.0f);
    sysState = func_00118FEC__9MagSystem(&D_006E9840);
    if (sysState != 9) {
        timer = self->m_unk68 - 1;
        self->m_unk68 = timer;
        if (timer <= 0) {
            self->m_unk48 = 0;
            func_001680A0(self, 0x35, 0);
            func_001694CC(self, 0x13);
            self->m_step = 3;
            return;
        }
        if (sysState == 3) {
            self->m_unk58 = 0;
            if (((HfmMain *)self->m_owner)->tickWait() != 0) {
                func_00148A00(self);
            }
        }
    }
}

extern "C" void func_00148BD0(HfmOutRide *self)
{
    int frame;

    frame = self->m_unk48 + 1;
    self->m_unk48 = frame;
    if (frame == 0x12) {
        func_00180EA8(&D_007B2580, self->m_voiceHandle);
        func_001694CC(self, 0x10);
        if (self->m_unk60 == 0) {
            func_001FAC60(0xBU, self->m_id, 0, 0, 0x29, (unsigned int)self->m_targetOid, 0);
        } else {
            func_001FAC60(0xBU, self->m_id, 0, 0, 0x2A, (unsigned int)self->m_targetOid, 0);
        }
        self->m_unk68 = func_0010423C(0x14, 0x28);
    }
    if (HfmAnimDone(self, &D_007812C0) != 0) {
        func_001680A0(self, 0x1A, 0x100);
        self->m_unk48 = 0;
        self->m_step = 2;
    }
}

extern "C" void func_00148CB4(HfmOutRide *self)
{
    int frame = self->m_unk48 + 1;
    self->m_unk48 = frame;
    if ((frame > 0) && (self->m_unk84 == 0)) {
        func_001694CC(self, 0x37);
        self->m_unk84 = 1;
    }
    if (HfmAnimDone(self, &D_007812C0) != 0) {
        func_00146AE4(self);
    }
}

struct HfmVec4 {
    long long xy;
    int z;
    int w;
};
struct HfmEffParam {
    int m_kind;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    HfmVec4 m_pos;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
void HfmOutDead::enter()
{
    HfmOutDead *self = this;
    HfmVec4 vec;
    HfmEffParam param;
    int off = 0x837E0;

    func_001DA228((void *)self->m_objStat, 5, &vec);
    {
        float f1 = -1.0f;
        register int z PS2_REG("$6") = vec.z;
        register long long xy PS2_REG("$7") = vec.xy;
        float f0 = 100.0f;
        int kind = 3;

        param.m_pos.z = z;
        param.m_kind = kind;
        param.m_pos.xy = xy;
        param.m_rot[0] = f1;
        param.m_rot[2] = f0;
    }
    register int num PS2_REG("$2") = 0x5A;
    param.m_num = num;
    param.m_pos.w = 0;
    param.m_rot[1] = 0.0f;
    param.m_unk08 = 0;
    func_00176CC8((char *)&D_006FBD80 + off, &param);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x40);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
    func_001680A0(self, 0x31, 0x100);
    func_00165570(self->m_owner);
    self->m_owner->m_unk150 = 0;
    ((EmyObjStatView *)self->m_objStat)->m_flags |= 0x400;
    ((EmyObjStatView *)self->m_objStat)->m_flags |= 0x2000;
}

int HfmOutDead::exec()
{
    return -1;
}

void HfmOutDead::exit()
{
    func_00166AD0();
}

void HfmOutWin::enter()
{
    HfmOutWin *self = this;
    self->m_unk38 = func_001044B8(114.99999237060547f, 172.49998474121094f);
    func_00166DA4(self, 0x64);
    func_00166F50(self, self->m_targetOid, self->m_unk38);
    self->m_step = 0;
    self->m_owner->m_unk150 = 0;
}

int HfmOutWin::exec()
{
    HfmOutWin *self = this;
    if ((self->m_step == 0) && (self->m_moveResult != 0)) {
        self->m_owner->m_moveTask->stop();
        func_001680A0(self, 0x16, 0x100);
        self->m_step = 1;
    }
    return -1;
}

void HfmOutWin::exit()
{
    func_00166AD0();
}

void HfmOutBitten::enter()
{
    HfmOutBitten *self = this;
    self->m_step = 0;
    func_001680A0(self, 0xD, 0x100);
}

int HfmOutBitten::exec()
{
    HfmOutBitten *self = this;
    int ret = -1;
    if (func_001442DC(self->m_id) == -1 && self->m_step == 0) {
        func_00144308(1);
        return 7;
    }
    switch (self->m_step) {
    case 0:
        func_001693EC(self, 0xA, 0x19, 0x32);
        if (func_00145814((HfmMain *)self->m_owner) == 0) {
            self->stopVoice();
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
            func_001680A0(self, 0xE, 0);
            self->m_unk38 = 0x19;
            func_001694CC(self, 0x12);
            self->m_step = 1;
        }
        break;
    case 1:
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        if (--self->m_unk38 == 0) {
            func_001FAC60(0xBU, self->m_id, 0, 0, 0x2D, (unsigned int)D_007812C0.m_dog->m_oid, 0);
            func_00144308(0);
            self->m_step = 2;
        }
        break;
    case 2:
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        if (HfmAnimDone(self, &D_007812C0) != 0) {
            ret = 7;
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
        }
        break;
    }
    return ret;
}

void HfmOutBitten::exit()
{
    func_00166AD0();
}

void HfmOutCounter::enter()
{
    HfmOutCounter *self = this;
    self->m_owner->m_unk150 = 0;
    func_001680A0(self, 0x34, 0);
    func_001694CC(self, 0x13);
    self->m_unk38 = 0;
    self->m_step = 0;
    self->m_owner->setThinkEnable(0);
    self->m_unk40 = 0;
    self->m_unk3C = 0;
    func_00166DA4(self, 0x64);
}

int HfmOutCounter::exec()
{
    HfmOutCounter *self = this;
    int ret = -1;

    switch (self->m_step) {
    case 0:
        self->m_unk38++;
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        if ((float)HfmInRange(self->m_unk38, 8, 0x17) != 0.0f) {
            if (self->m_unk3C == 0 && func_00118FEC__9MagSystem(&D_006E9840) != 9) {
                self->m_unk3C = 1;
                register unsigned int pcOid PS2_REG("$6") = (D_007812C0.m_pc != 0) ? D_007812C0.m_pc->m_oid : 0;
                unsigned int targetPc = pcOid;
                if (func_00169F94((unsigned int)self->m_id, 1, pcOid, 126.4999924f) != 0) {
                    func_001694CC(self, 0x10);
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x2C, targetPc, 0);
                }
            }
            if (self->m_unk40 == 0 && func_00119090__9MagSystem(&D_006E9840) != 0xA && func_00119090__9MagSystem(&D_006E9840) != 0xD) {
                self->m_unk40 = 1;
                unsigned int targetDog = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (func_00169F94((unsigned int)self->m_id, 1, targetDog, 126.4999924f) != 0) {
                    func_001694CC(self, 0x10);
                    func_001FAC60(0xBU, self->m_id, 0, 0, 0x2C, targetDog, 0);
                }
            }
        }
        if (self->m_unk38 == 0x17) {
            self->m_unk38 = 0;
            self->m_step = 2;
        }
        break;
    case 2:
        if ((unsigned int)self->m_unk38 < 0x1CU) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
        } else {
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
        }
        if (HfmAnimDone(self, &D_007812C0) != 0) {
            ret = 7;
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
            self->m_owner->setThinkEnable(1);
        }
        break;
    }
    return ret;
}

void HfmOutCounter::exit()
{
    func_00166AD0();
}

void HfmOutTest::enter()
{
    HfmOutTest *self = this;
    self->m_step = 0;
    func_001680A0(self, 0x10, 0);
    self->m_owner->m_unk150 = 0;
}

extern const double HfmDead_halfPi asm("D_002EF448") __attribute__((section(".rodata"), aligned(8))) = 1.5707963267948966;

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF450);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF458);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF460);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF468);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF470);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF480);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF490);

INCLUDE_RODATA("asm/nonmatchings/unk/HfmMain", D_002EF4A0);

INCLUDE_ASM("asm/nonmatchings/unk/HfmMain", HfmOutTest__vfunc_03);
