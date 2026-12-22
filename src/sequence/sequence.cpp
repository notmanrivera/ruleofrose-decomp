#include "ror.h"
#include "include_asm.h"
#include "mag/magscene.h"
#include "unk/0020ED9C.h"
#include "sdk/stdio.h"
extern MagScene D_006FBD80;
extern "C" void func_0017C45C(SctMap *self, int arg1, int arg2, int arg3);
extern "C" void func_0017C4F4(SctMap *self, int arg1, int arg2, int arg3);
// The sequence folder name ("SEQ"), func_0020E3D8.
extern char D_002D9910[0x40];

extern "C" int func_0020D624() { return 0; }

extern "C" int func_0020D62C() { return 0; }

extern "C" int func_0020D634() { return 0; }

extern "C" int func_0020D63C() { return 0; }

extern "C" int func_0020D644() { return 0; }

extern "C" int func_0020D64C() { return 0; }

extern "C" int func_0020D654() { return 0; }

extern "C" int func_0020D65C() { return 0; }

extern "C" int func_0020D664() { return 0; }

extern "C" int func_0020D66C() { return 0; }

extern "C" int func_0020D674() { return 0; }

extern "C" int func_0020D67C() { return 0; }

extern "C" int func_0020D684() { return 0; }

extern "C" int func_0020D68C() { return 0; }

extern "C" int func_0020D694() { return 0; }

extern "C" int func_0020D69C() { return 0; }

extern "C" int func_0020D6A4() { return 0; }

extern "C" int func_0020D6AC() { return 0; }

extern "C" int func_0020D6B4() { return 0; }

extern "C" int func_0020D6BC() { return 0; }

extern "C" int func_0020D6C4() { return 0; }

extern "C" int func_0020D6CC() { return 0; }

extern "C" int func_0020D6D4() { return 0; }

extern "C" int func_0020D6DC() { return 0; }

extern "C" int func_0020D6E4() { return 0; }

extern "C" int func_0020D6EC() { return 0; }

extern "C" int func_0020D6F4() { return 0; }

extern "C" int func_0020D6FC() { return 0; }

extern "C" int func_0020D704() { return 0; }

extern "C" int func_0020D70C() { return 0; }

extern "C" int func_0020D714() { return 0; }

extern "C" int func_0020D71C() { return 0; }

extern "C" int func_0020D724() { return 0; }

extern "C" int func_0020D72C() { return 0; }

extern "C" int func_0020D734() { return 0; }

extern "C" int func_0020D73C() { return 0; }

extern "C" int func_0020D744() { return 0; }

extern "C" int func_0020D74C() { return 0; }

extern "C" int func_0020D754() { return 0; }

extern "C" int func_0020D75C() { return 0; }

extern "C" int func_0020D764() { return 0; }

extern "C" int func_0020D76C() { return 0; }

extern "C" int func_0020D774() { return 0; }

extern "C" int func_0020D77C() { return 0; }

extern "C" int func_0020D784() { return 0; }

extern "C" int func_0020D78C() { return 0; }

extern "C" int func_0020D794() { return 0; }

extern "C" int func_0020D79C() { return 0; }

extern "C" int func_0020D7A4() { return 0; }

extern "C" int func_0020D7AC() { return 0; }

extern "C" int func_0020D7B4() { return 0; }

extern "C" int func_0020D7BC() { return 0; }

extern "C" int func_0020D7C4() { return 0; }

extern "C" int func_0020D7CC() { return 0; }

extern "C" int func_0020D7D4() { return 0; }

extern "C" int func_0020D7DC() { return 0; }

extern "C" int func_0020D7E4() { return 0; }

extern "C" int func_0020D7EC() { return 0; }

extern "C" int func_0020D7F4() { return 0; }

extern "C" int func_0020D7FC() { return 0; }

extern "C" int func_0020D804() { return 0; }

extern "C" int func_0020D80C() { return 0; }

extern "C" int func_0020D814() { return 0; }

extern "C" int func_0020D81C() { return 0; }

extern "C" int func_0020D824() { return 0; }

extern "C" int func_0020D82C() { return 0; }

extern "C" int func_0020D834() { return 0; }

extern "C" int func_0020D83C() { return 0; }

extern "C" int func_0020D844() { return 0; }

extern "C" int func_0020D84C() { return 0; }

extern "C" int func_0020D854() { return 0; }

extern "C" int func_0020D85C() { return 0; }

extern "C" int func_0020D864() { return 0; }

extern "C" int func_0020D86C() { return 0; }

extern "C" int func_0020D874() { return 0; }

extern "C" int func_0020D87C() { return 0; }

extern "C" int func_0020D884() { return 0; }

extern "C" int func_0020D88C() { return 0; }

extern "C" int func_0020D894() { return 0; }

extern "C" int func_0020D89C() { return 0; }

extern "C" int func_0020D8A4() { return 0; }

extern "C" int func_0020D8AC() { return 0; }

extern "C" int func_0020D8B4() { return 0; }

extern "C" int func_0020D8BC() { return 0; }

extern "C" int func_0020D8C4() { return 0; }

extern "C" int func_0020D8CC() { return 0; }

extern "C" int func_0020D8D4() { return 0; }

extern "C" int func_0020D8DC() { return 0; }

extern "C" int func_0020D8E4() { return 0; }

extern "C" int func_0020D8EC() { return 0; }

extern "C" int func_0020D8F4() { return 0; }

extern "C" int func_0020D8FC() { return 0; }

extern "C" int func_0020D904() { return 0; }

extern "C" int func_0020D90C() { return 0; }

extern "C" int func_0020D914() { return 0; }

extern "C" int func_0020D91C() { return 0; }

extern "C" int func_0020D924() { return 0; }

extern "C" int func_0020D92C() { return 0; }

extern "C" int func_0020D934() { return 0; }

extern "C" int func_0020D93C() { return 0; }

extern "C" int func_0020D944() { return 0; }

extern "C" int func_0020D94C() { return 0; }

extern "C" int func_0020D954() { return 0; }

extern "C" int func_0020D95C() { return 0; }

extern "C" int func_0020D964() { return 0; }

extern "C" int func_0020D96C() { return 0; }

extern "C" int func_0020D974() { return 0; }

extern "C" int func_0020D97C() { return 0; }

extern "C" int func_0020D984() { return 0; }

extern "C" int func_0020D98C() { return 0; }

extern "C" int func_0020D994() { return 0; }

extern "C" int func_0020D99C() { return 0; }

extern "C" int func_0020D9A4() { return 0; }

extern "C" int func_0020D9AC() { return 0; }

extern "C" int func_0020D9B4() { return 0; }

extern "C" int func_0020D9BC() { return 0; }

extern "C" int func_0020D9C4() { return 0; }

extern "C" int func_0020D9CC() { return 0; }

extern "C" int func_0020D9D4() { return 0; }

extern "C" int func_0020D9DC() { return 0; }

extern "C" int func_0020D9E4() { return 0; }

extern "C" int func_0020D9EC() { return 0; }

extern "C" int func_0020D9F4() { return 0; }

extern "C" int func_0020D9FC() { return 0; }

extern "C" int func_0020DA04() { return 0; }

extern "C" int func_0020DA0C() { return 0; }

extern "C" int func_0020DA14() { return 0; }

extern "C" int func_0020DA1C() { return 0; }

extern "C" int func_0020DA24() { return 0; }

extern "C" int func_0020DA2C() { return 0; }

extern "C" int func_0020DA34() { return 0; }

extern "C" int func_0020DA3C() { return 0; }

extern "C" int func_0020DA44() { return 0; }

extern "C" int func_0020DA4C() { return 0; }

extern "C" int func_0020DA54() { return 0; }

extern "C" int func_0020DA5C() { return 0; }

extern "C" int func_0020DA64() { return 0; }

extern "C" int func_0020DA6C() { return 0; }

extern "C" int func_0020DA74() { return 0; }

extern "C" int func_0020DA7C() { return 0; }

extern "C" int func_0020DA84() { return 0; }

extern "C" int func_0020DA8C() { return 0; }

extern "C" int func_0020DA94() { return 0; }

extern "C" int func_0020DA9C() { return 0; }

extern "C" int func_0020DAA4() { return 0; }

extern "C" int func_0020DAAC() { return 0; }

extern "C" int func_0020DAB4() { return 0; }

extern "C" int func_0020DABC() { return 0; }

extern "C" int func_0020DAC4() { return 0; }

extern "C" int func_0020DACC() { return 0; }

extern "C" int func_0020DAD4() { return 0; }

extern "C" int func_0020DADC() { return 0; }

extern "C" int func_0020DAE4() { return 0; }

extern "C" int func_0020DAEC() { return 0; }

extern "C" int func_0020DAF4() { return 0; }

extern "C" int func_0020DAFC() { return 0; }

extern "C" int func_0020DB04() { return 0; }

extern "C" int func_0020DB0C() { return 0; }

extern "C" int func_0020DB14() { return 0; }

extern "C" int func_0020DB1C() { return 0; }

extern "C" int func_0020DB24() { return 0; }

extern "C" int func_0020DB2C() { return 0; }

extern "C" int func_0020DB34() { return 0; }

extern "C" int func_0020DB3C() { return 0; }

extern "C" int func_0020DB44() { return 0; }

extern "C" int func_0020DB4C() { return 0; }

extern "C" int func_0020DB54() { return 0; }

extern "C" int func_0020DB5C() { return 0; }

extern "C" int func_0020DB64() { return 0; }

extern "C" int func_0020DB6C() { return 0; }

extern "C" int func_0020DB74() { return 0; }

extern "C" int func_0020DB7C() { return 0; }

extern "C" int func_0020DB84() { return 0; }

extern "C" int func_0020DB8C() { return 0; }

extern "C" int func_0020DB94() { return 0; }

extern "C" int func_0020DB9C() { return 0; }

extern "C" int func_0020DBA4() { return 0; }

extern "C" int func_0020DBAC() { return 0; }

extern "C" int func_0020DBB4() { return 0; }

extern "C" int func_0020DBBC() { return 0; }

extern "C" int func_0020DBC4() { return 0; }

extern "C" int func_0020DBCC() { return 0; }

extern "C" int func_0020DBD4() { return 0; }

extern "C" int func_0020DBDC() { return 0; }

extern "C" int func_0020DBE4() { return 0; }

extern "C" int func_0020DBEC() { return 0; }

extern "C" int func_0020DBF4() { return 0; }

extern "C" int func_0020DBFC() { return 0; }

extern "C" int func_0020DC04() { return 0; }

extern "C" int func_0020DC0C() { return 0; }

extern "C" int func_0020DC14() { return 0; }

extern "C" int func_0020DC1C() { return 0; }

extern "C" int func_0020DC24() { return 0; }

extern "C" int func_0020DC2C() { return 0; }

extern "C" int func_0020DC34() { return 0; }

extern "C" int func_0020DC3C() { return 0; }

extern "C" int func_0020DC44() { return 0; }

extern "C" int func_0020DC4C() { return 0; }

extern "C" int func_0020DC54() { return 0; }

extern "C" int func_0020DC5C() { return 0; }

extern "C" int func_0020DC64() { return 0; }

extern "C" int func_0020DC6C() { return 0; }

extern "C" int func_0020DC74() { return 0; }

extern "C" int func_0020DC7C() { return 0; }

extern "C" int func_0020DC84() { return 0; }

extern "C" int func_0020DC8C() { return 0; }

extern "C" int func_0020DC94() { return 0; }

extern "C" int func_0020DC9C() { return 0; }

extern "C" int func_0020DCA4() { return 0; }

extern "C" int func_0020DCAC() { return 0; }

extern "C" int func_0020DCB4() { return 0; }

extern "C" int func_0020DCBC() { return 0; }

extern "C" int func_0020DCC4() { return 0; }

extern "C" int func_0020DCCC() { return 0; }

extern "C" int func_0020DCD4() { return 0; }

extern "C" int func_0020DCDC() { return 0; }

extern "C" int func_0020DCE4() { return 0; }

extern "C" int func_0020DCEC() { return 0; }

extern "C" int func_0020DCF4() { return 0; }

extern "C" int func_0020DCFC() { return 0; }

extern "C" int func_0020DD04() { return 0; }

extern "C" int func_0020DD0C() { return 0; }

extern "C" int func_0020DD14() { return 0; }

extern "C" int func_0020DD1C() { return 0; }

extern "C" int func_0020DD24() { return 0; }

extern "C" int func_0020DD2C() { return 0; }

extern "C" int func_0020DD34() { return 0; }

extern "C" int func_0020DD3C() { return 0; }

extern "C" int func_0020DD44() { return 0; }

extern "C" int func_0020DD4C() { return 0; }

extern "C" int func_0020DD54() { return 0; }

extern "C" int func_0020DD5C() { return 0; }

extern "C" int func_0020DD64() { return 0; }

extern "C" int func_0020DD6C() { return 0; }

extern "C" int func_0020DD74() { return 0; }

extern "C" int func_0020DD7C() { return 0; }

extern "C" int func_0020DD84() { return 0; }

extern "C" int func_0020DD8C() { return 0; }

extern "C" int func_0020DD94() { return 0; }

extern "C" int func_0020DD9C() { return 0; }

extern "C" int func_0020DDA4() { return 0; }

extern "C" int func_0020DDAC() { return 0; }

extern "C" int func_0020DDB4() { return 0; }

extern "C" int func_0020DDBC() { return 0; }

extern "C" int func_0020DDC4() { return 0; }

extern "C" int func_0020DDCC() { return 0; }

extern "C" int func_0020DDD4() { return 0; }

extern "C" int func_0020DDDC() { return 0; }

extern "C" int func_0020DDE4() { return 0; }

extern "C" int func_0020DDEC() { return 0; }

extern "C" int func_0020DDF4() { return 0; }

extern "C" int func_0020DDFC() { return 0; }

extern "C" int func_0020DE04() { return 0; }

extern "C" int func_0020DE0C() { return 0; }

extern "C" int func_0020DE14() { return 0; }

extern "C" int func_0020DE1C() { return 0; }

extern "C" int func_0020DE24() { return 0; }

extern "C" int func_0020DE2C() { return 0; }

extern "C" int func_0020DE34(int arg0, int arg1, int arg2)
{
    switch (arg0 - 0xC8) {
    case 0:
        func_0017C45C(D_006FBD80.getSctMap(), arg1, arg2, -1);
        break;
    case 1:
        func_0017C4F4(D_006FBD80.getSctMap(), arg1, arg2, -1);
        break;
    }
    return 0;
}

extern "C" int func_0020DEA8(int arg0, int *arg1, int *arg2)
{
    if ((unsigned int)arg0 >= 50) {
        return -1;
    }
    const signed char tbl[50][2] = {
        { -1, 0 }, { 0x12, 1 }, { 0x2D, 1 }, { 0x0E, 1 },
        { 0x0F, 1 }, { 0x14, 1 }, { 0x17, 1 }, { 0x1D, 0 },
        { 0x31, 0 }, { 0x05, 1 }, { 0x28, 1 }, { 0x26, 0 },
        { 0x09, 0 }, { -1, 0 }, { 0x01, 0 }, { 0x02, 0 },
        { 0x03, 1 }, { 0x04, 1 }, { 0x07, 1 }, { 0x0D, 0 },
        { 0x11, 0 }, { -1, 0 }, { 0x16, 1 }, { 0x18, 1 },
        { -1, 0 }, { 0x29, 1 }, { 0x2B, 1 }, { 0x2F, 1 },
        { 0x30, 1 }, { 0x33, 1 }, { 0x21, 1 }, { 0x22, 1 },
        { 0x23, 1 }, { 0x24, 1 }, { 0x25, 1 }, { 0x32, 1 },
        { 0x08, 0 }, { 0x34, 1 }, { 0x15, 1 }, { 0x1A, 0 },
        { 0x1B, 0 }, { 0x1C, 0 }, { -1, 0 }, { -1, 0 },
        { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 },
        { -1, 0 }, { -1, 0 },
    };
    *arg1 = tbl[arg0][0];
    *arg2 = tbl[arg0][1];
    return *arg1;
}

// NON_MATCHING: 119/269 differ, 20 relocs differ (size 0x434, game 0x440), 76 edits
#ifdef NON_MATCHING
#include "mag/magsystem.h"
#include "mag/magscenefocus.h"
#include "game/gamman.h"
#include "unk/EffMan.h"
extern "C" int func_0020DE34(int, int, int);
extern "C" int func_0020DEA8(int, int *, int *);
extern "C" void func_00140B20(MagScene *, int);
extern "C" void func_00140D94(MagScene *, int, float, float, int);
extern "C" float func_00140E60(MagScene *, MagSceneFocusLerp *, float, float, int);
extern "C" void func_001CBA0C(GamMan *, void *, int);
extern "C" int func_001CBAFC(GamMan *, int);
extern "C" void func_001CBB80(GamMan *, int);
struct SeqEff0VCall {
    unsigned short m_flags;             // +0x00
    unsigned short m_pad02;             // +0x02
    int m_timer;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    float m_zDepth;                     // +0x10
    void *m_parent;                     // +0x14
    int m_kind;                         // +0x18
    int m_delay;                        // +0x1C
    virtual void v1();                  // +0x08
    virtual void v2();                  // +0x10
    virtual void v3();                  // +0x18
    virtual void v4();                  // +0x20
    virtual int v5();                   // +0x28
    virtual void v6();                  // +0x30
    virtual void v7();                  // +0x38
    virtual void v8();                  // +0x40
    virtual void v9();                  // +0x48
    virtual void v10(int);              // +0x50
};
struct SeqEffPayload30 {
    int m_data[0x30 / 4];
};
struct SeqEffPayload70 {
    int m_data[0x70 / 4];
};
struct SeqEffParam {
    int m_kind;
    int m_unk04;
    int m_delay;
    void *m_parent;
    union {
        int m_raw[0x70 / 4];
        struct {
            int m_actor;
            SeqEffPayload30 m_sub;
        } m_26;
    } u;
};
extern "C" int func_0020DF98(unsigned int arg0, int arg1, void *arg2)
{
    SeqEffParam param;

    if (arg0 / 100 == 2) {
        return func_0020DE34(arg0, arg1, (int)arg2);
    }

    switch (arg0) {
    case 0x0D:
        switch (arg1) {
        case 0:
            func_00140B20(&D_006E9840.m_scene, ((int *)arg2)[0]);
            break;
        case 1:
        {
            float strength = ((float *)arg2)[0];
            if (strength < 0.0f) {
                strength = D_006FBD80.m_focus.m_strength;
            }
            D_006FBD80.m_focus.m_strength = func_00140E60(
                &D_006FBD80,
                &D_006FBD80.m_focus.m_lerpStrength,
                strength,
                ((float *)arg2)[1],
                ((int *)arg2)[2]);
            break;
        }
        case 2:
            func_00140D94(
                &D_006E9840.m_scene,
                ((int *)arg2)[0],
                ((float *)arg2)[1],
                ((float *)arg2)[2],
                ((int *)arg2)[3]);
            break;
        default:
            return 0;
        }
        break;
    case 0x15:
    {
        DogActor *actor = (DogActor *)func_001CBDB8(&D_007812C0, arg1);
        switch ((int)arg2) {
        case 0:
            actor->func_0010F70C();
            break;
        case 1:
            actor->func_0010F73C();
            break;
        case 2:
            actor->func_0010F7A0();
            break;
        case 3:
            actor->func_0010F808();
            break;
        default:
            return 0;
        }
        break;
    }
    case 0x26:
        param.m_kind = 0x15;
        param.m_delay = 0;
        param.u.m_26.m_actor = func_001CBDB8(&D_007812C0, ((int *)arg2)[0]);
        param.u.m_26.m_sub = *(SeqEffPayload30 *)((int *)arg2 + 1);
        func_001CBA0C(&D_007812C0, (void *)arg1, func_00176CC8((EffMan *)D_006FBD80.m_eff_man, (Eff0Arg *)&param));
        break;
    case 0x62:
    {
        int idx = func_001CBAFC(&D_007812C0, arg1);
        ((SeqEff0VCall *)((EffMan *)D_006FBD80.m_eff_man)->m_ptrs[idx])->v10(((int *)arg2)[0] != 0);
        break;
    }
    case 0x63:
        break;
    case 0x64:
        func_001CB8E4(&D_007812C0, arg1, (int)arg2, 0);
        break;
    case 0x65:
        func_001CBB80(&D_007812C0, arg1);
        break;
    default:
    {
        int flag;
        if (func_0020DEA8(arg0, &param.m_kind, &flag) >= 0) {
            param.m_delay = 0;
            *(SeqEffPayload70 *)param.u.m_raw = *(SeqEffPayload70 *)arg2;
            int effId = func_00176CC8((EffMan *)D_006FBD80.m_eff_man, (Eff0Arg *)&param);
            if (flag != 0) {
                func_001CBA0C(&D_007812C0, (void *)arg1, effId);
            }
        }
        break;
    }
    }

    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/sequence/sequence", func_0020DF98);
#endif

extern "C" int func_0020E3D8(int arg0, int arg1)
{
    if (1) {
        return snprintf(D_002D9910, 0x40, "SEQ");
    } else {
        snprintf(D_002D9910, 0x40, "seq");
        snprintf(D_002D9910, 0x40, "SEQ_ENG");
        snprintf(D_002D9910, 0x40, "SEQ_FRE");
        snprintf(D_002D9910, 0x40, "SEQ_GER");
        snprintf(D_002D9910, 0x40, "SEQ_SPA");
        snprintf(D_002D9910, 0x40, "SEQ_ITA");
        snprintf(D_002D9910, 0x40, "seq_eng");
        snprintf(D_002D9910, 0x40, "seq_fre");
        snprintf(D_002D9910, 0x40, "seq_ger");
        snprintf(D_002D9910, 0x40, "seq_spa");
        snprintf(D_002D9910, 0x40, "seq_ita");
        return 0;
    }
}

extern "C" int func_0020E400()
{
    return (int)&D_002D9910;
}


extern "C" char *func_0020E40C(char *arg0, int arg1, int arg2)
{
    if (arg2 != 0) {
        snprintf(arg0, arg1, "data/SEQ/G000.GRB");
    } else {
        snprintf(arg0, arg1, "data/seq/seq_global/g000.seq");
    }
    return arg0;
}

extern "C" void func_0020E454(ScrMan *arg0)
{
    arg0->m_queuePool.init();
    arg0->m_donePool.init();
    arg0->m_hookPool.init();
}

extern "C" void func_0020E63C(ScrMan *arg0, int arg1)
{
    if (arg1 & 1) {
        return ::operator delete(arg0);
    }
}

extern "C" void func_0020E664(ScrMan *arg0)
{
    func_0020F37C(arg0);
    func_0020E690(arg0);
}


#include "bed/bedmemory.h"
#include "game/gamflags.h"
#include "game/gamstat.h"
#include "sdk/string.h"
extern char *D_007B4910;
extern char *D_007B4914;
extern ScrBlock80 D_007B4920[];
extern int D_007B4D20;
extern int D_007B4D30;
extern ScrBlock780 *D_002D9E08[];
extern "C" void func_0020F1A8(ScrMan *);
extern "C" void func_0020F37C(ScrMan *);

#line 420 "sequence/sequence.cpp"
static inline void ScrClearSlot(GamList<ScrCtxElem> *slot)
{
    if (!slot->empty()) {
        slot->clear();
    }
}

static inline void ScrSetVar(ScrMan *self, int no, int val)
{
    ((GamSysWork *)self->m_varBufA)->m_var[no] = val;
}

extern "C" void func_0020E690(ScrMan *self)
{
    self->m_slot0 = (ScrCtxList *)new GamDynPool<ScrCtxElem>(0x40);
    self->m_slot1 = (ScrCtxList *)new GamDynPool<ScrCtxElem>(0x40);
    self->m_slot2 = (ScrCtxList *)new GamDynPool<ScrCtxElem>(0x40);
    self->m_slot3 = (ScrCtxList *)new GamDynPool<ScrCtxElem>(0x40);
    self->m_slot3 = 0;
    ScrClearSlot((GamList<ScrCtxElem> *)self->m_slot0);
    ScrClearSlot((GamList<ScrCtxElem> *)self->m_slot1);
    ScrClearSlot((GamList<ScrCtxElem> *)self->m_slot2);
    self->m_hookPool.clearUsed();
    self->m_savedCtx = 0;
#line 484
    self->m_varBufA = (char *)D_006E9800.alloc(0xA00, __FILE__, __LINE__, 0, 1);
    self->m_varBufB = (char *)D_006E9800.alloc(0xA00, __FILE__, __LINE__, 0, 1);
#line 489
    self->m_buf0 = D_006E9800.alloc(0x20000, __FILE__, __LINE__, 0, 1);
    self->m_buf1 = D_006E9800.alloc(0x18000, __FILE__, __LINE__, 0, 1);
    self->m_buf2 = D_006E9800.alloc(0x30000, __FILE__, __LINE__, 0, 1);
    self->m_unk0C = 0;
#line 501
    D_007B4D20 = (int)D_006E9800.alloc(0x10000, __FILE__, __LINE__, 0, 1);
    memset(&D_007B4D30, 0, 0x80);
#line 504
    D_002D9E08[0] = (ScrBlock780 *)D_006E9800.alloc(sizeof(ScrBlock780), __FILE__, __LINE__, 0, 1);
    D_002D9E08[1] = (ScrBlock780 *)D_006E9800.alloc(sizeof(ScrBlock780), __FILE__, __LINE__, 0, 1);
    D_002D9E08[2] = (ScrBlock780 *)D_006E9800.alloc(sizeof(ScrBlock780), __FILE__, __LINE__, 0, 1);
    self->m_slotBase[0] = 0;
    self->m_slotBase[1] = 0;
    self->m_slotBase[2] = 0;
    self->m_padDC14[0] = 0;
    D_007B4910 = self->m_varBufA;
    D_007B4914 = (char *)((ScrStack *)D_007B4D20 + 8);
    memset(self->m_varBufB, 0, 0x800);
    func_0020F1A8(self);
    float a = 100.0f;
    float b = 100.0f;
    float c = 1.56f;
    ScrSetVar(self, 9, *(int *)&a);
    ScrSetVar(self, 48, *(int *)&b);
    ScrSetVar(self, 48, *(int *)&c);
    memset(D_007B4920, 0xCCCCCCCC, 0x400);
    self->m_unkDC00 = 0;
    self->m_unkDC04 = 0;
}
