#include "ror.h"
#include "include_asm.h"
#include "mag/magscene.h"
#include "unk/0020ED9C.h"
#include "sdk/stdio.h"
extern MagScene D_006FBD80;
extern "C" void sctMapSetFlags(SctMap *self, int arg1, int arg2, int arg3);
extern "C" void sctMapClearFlags(SctMap *self, int arg1, int arg2, int arg3);
// The sequence folder name ("SEQ"), seqInitDir.
char g_seqDebugName[0x40] = { 0 };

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

extern "C" int vmSetSectorFlag(int arg0, int arg1, int arg2, int, int, int)
{
    switch (arg0 - 0xC8) {
    case 0:
        sctMapSetFlags(D_006FBD80.getSctMap(), arg1, arg2, -1);
        break;
    case 1:
        sctMapClearFlags(D_006FBD80.getSctMap(), arg1, arg2, -1);
        break;
    }
    return 0;
}

extern "C" int vmGetEffectKind(int arg0, int *arg1, int *arg2)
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

#include "mag/magsystem.h"
#include "mag/magscenefocus.h"
#include "game/gamman.h"
#include "unk/EffMan.h"
extern "C" int vmGetEffectKind(int, int *, int *);
extern "C" void sceneSetFocusMode(MagScene *, int);
extern "C" void sceneMoveFocusDist(MagScene *, int, float, float, int);
extern "C" float focusLerpStart(MagScene *, MagSceneFocusLerp *, float, float, int);
extern "C" void gamAddObjectEffect(GamMan *, void *, int);
extern "C" int gamGetObjectEffect(GamMan *, int);
extern "C" void gamStopGlint(GamMan *, int);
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
// Arguments of command 0x0D (the scene's focus), by its mode.
struct SeqFocusStrength {
    float m_strength;           // +0x00: below 0 keeps the current one
    float m_rate;               // +0x04
    int m_frames;               // +0x08
};
struct SeqFocusFar {
    int m_which;                // +0x00: 1 or 2
    float m_far;                // +0x04: below 0 keeps the current one
    float m_rate;               // +0x08
    int m_frames;               // +0x0C
};
extern "C" int vmEffect(unsigned int arg0, int arg1, void *arg2, int arg3, int arg4, int arg5)
{
    SeqEffParam param;

    if (arg0 / 100 == 2) {
        return vmSetSectorFlag(arg0, arg1, (int)arg2, arg3, arg4, arg5);
    }

    switch (arg0) {
    case 0x0D:
        switch ((unsigned int)arg1) {
        case 0:
            sceneSetFocusMode(g_magSystem.getScene(), ((int *)arg2)[0]);
            break;
        case 1:
        {
            SeqFocusStrength *arg = (SeqFocusStrength *)arg2;
            float strength = arg->m_strength;
            float rate = arg->m_rate;
            int frames = arg->m_frames;
            D_006FBD80.m_focus.m_strength = focusLerpStart(&D_006FBD80, &D_006FBD80.m_focus.m_lerpStrength,
                                                          strength < 0.0f ? D_006FBD80.m_focus.m_strength : strength,
                                                          rate, frames);
            break;
        }
        case 2:
        {
            SeqFocusFar *arg = (SeqFocusFar *)arg2;
            sceneMoveFocusDist(g_magSystem.getScene(), arg->m_which, arg->m_far, arg->m_rate, arg->m_frames);
            break;
        }
        default:
            return 0;
        }
        break;
    case 0x15:
    {
        DogActor *actor = (DogActor *)gamGetActor(&g_gamMan, arg1);
        switch ((unsigned int)arg2) {
        case 0:
            actor->startBlink();
            break;
        case 1:
            actor->blinkOnce();
            break;
        case 2:
            actor->stopBlink();
            break;
        case 3:
            actor->holdEyesClosed();
            break;
        default:
            return 0;
        }
        break;
    }
    case 0x26:
        param.m_kind = 0x15;
        param.m_delay = 0;
        param.u.m_26.m_actor = gamGetActor(&g_gamMan, ((int *)arg2)[0]);
        param.u.m_26.m_sub = *(SeqEffPayload30 *)((int *)arg2 + 1);
        gamAddObjectEffect(&g_gamMan, (void *)arg1, effSpawn(D_006FBD80.getEffMan(), (Eff0Arg *)&param));
        break;
    case 0x62:
    {
        int idx = gamGetObjectEffect(&g_gamMan, arg1);
        ((Eff0VCall *)D_006FBD80.getEffMan()->m_ptrs[idx])->setVisible(((int *)arg2)[0] != 0);
        break;
    }
    case 0x63:
        break;
    case 0x64:
        gamStartGlint(&g_gamMan, arg1, (int)arg2, 0);
        break;
    case 0x65:
        gamStopGlint(&g_gamMan, arg1);
        break;
    default:
    {
        int flag;
        if (vmGetEffectKind(arg0, &param.m_kind, &flag) >= 0) {
            param.m_delay = 0;
            *(SeqEffPayload70 *)param.u.m_raw = *(SeqEffPayload70 *)arg2;
            int effId = effSpawn(D_006FBD80.getEffMan(), (Eff0Arg *)&param);
            if (flag != 0) {
                gamAddObjectEffect(&g_gamMan, (void *)arg1, effId);
            }
        }
        break;
    }
    }

    return 0;
}

extern "C" int seqInitDir(int arg0, int arg1)
{
    if (1) {
        return snprintf(g_seqDebugName, 0x40, "SEQ");
    } else {
        snprintf(g_seqDebugName, 0x40, "seq");
        snprintf(g_seqDebugName, 0x40, "SEQ_ENG");
        snprintf(g_seqDebugName, 0x40, "SEQ_FRE");
        snprintf(g_seqDebugName, 0x40, "SEQ_GER");
        snprintf(g_seqDebugName, 0x40, "SEQ_SPA");
        snprintf(g_seqDebugName, 0x40, "SEQ_ITA");
        snprintf(g_seqDebugName, 0x40, "seq_eng");
        snprintf(g_seqDebugName, 0x40, "seq_fre");
        snprintf(g_seqDebugName, 0x40, "seq_ger");
        snprintf(g_seqDebugName, 0x40, "seq_spa");
        snprintf(g_seqDebugName, 0x40, "seq_ita");
        return 0;
    }
}

extern "C" int seqGetDir()
{
    return (int)&g_seqDebugName;
}


extern "C" char *seqGetGlobalName(char *arg0, int arg1, int arg2)
{
    if (arg2 != 0) {
        snprintf(arg0, arg1, "data/SEQ/G000.GRB");
    } else {
        snprintf(arg0, arg1, "data/seq/seq_global/g000.seq");
    }
    return arg0;
}

extern "C" void scrManInit(ScrMan *arg0)
{
    arg0->m_queuePool.init();
    arg0->m_donePool.init();
    arg0->m_hookPool.init();
}

extern "C" void scrManDtor(ScrMan *arg0, int arg1)
{
    if (arg1 & 1) {
        return ::operator delete(arg0);
    }
}

extern "C" void scrRestart(ScrMan *arg0)
{
    scrFreeThreads(arg0);
    scrSetup(arg0);
}


#include "bed/bedmemory.h"
#include "game/gamflags.h"
#include "game/gamstat.h"
#include "sdk/string.h"
extern char *D_007B4910;
extern char *D_007B4914;
extern ScrVmRegs g_scrSavedArgs[];
extern int g_scrStackPool;
extern int g_scrStackUsed;
extern ScrBlock780 *g_scrSlotStacks[];
extern "C" void scrClearVars(ScrMan *);
extern "C" void scrFreeThreads(ScrMan *);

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

extern "C" void scrSetup(ScrMan *self)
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
    self->m_varBufA = (char *)g_bedMemory.alloc(0xA00, __FILE__, __LINE__, 0, 1);
    self->m_varBufB = (char *)g_bedMemory.alloc(0xA00, __FILE__, __LINE__, 0, 1);
#line 489
    self->m_buf0 = g_bedMemory.alloc(0x20000, __FILE__, __LINE__, 0, 1);
    self->m_buf1 = g_bedMemory.alloc(0x18000, __FILE__, __LINE__, 0, 1);
    self->m_buf2 = g_bedMemory.alloc(0x30000, __FILE__, __LINE__, 0, 1);
    self->m_unk0C = 0;
#line 501
    g_scrStackPool = (int)g_bedMemory.alloc(0x10000, __FILE__, __LINE__, 0, 1);
    memset(&g_scrStackUsed, 0, 0x80);
#line 504
    g_scrSlotStacks[0] = (ScrBlock780 *)g_bedMemory.alloc(sizeof(ScrBlock780), __FILE__, __LINE__, 0, 1);
    g_scrSlotStacks[1] = (ScrBlock780 *)g_bedMemory.alloc(sizeof(ScrBlock780), __FILE__, __LINE__, 0, 1);
    g_scrSlotStacks[2] = (ScrBlock780 *)g_bedMemory.alloc(sizeof(ScrBlock780), __FILE__, __LINE__, 0, 1);
    self->m_slotBase[0] = 0;
    self->m_slotBase[1] = 0;
    self->m_slotBase[2] = 0;
    self->m_padDC14[0] = 0;
    D_007B4910 = self->m_varBufA;
    D_007B4914 = (char *)((ScrStack *)g_scrStackPool + 8);
    memset(self->m_varBufB, 0, 0x800);
    scrClearVars(self);
    float a = 100.0f;
    float b = 100.0f;
    float c = 1.56f;
    ScrSetVar(self, 9, *(int *)&a);
    ScrSetVar(self, 48, *(int *)&b);
    ScrSetVar(self, 48, *(int *)&c);
    memset(g_scrSavedArgs, 0xCCCCCCCC, 0x400);
    self->m_unkDC00 = 0;
    self->m_unkDC04 = 0;
}
