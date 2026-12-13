#ifndef UNK_MRTMAIN_H
#define UNK_MRTMAIN_H

#include "emy/emy.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "mag/magsystem.h"
#include "snd/sndman.h"

struct MrtMain : public EmyMain {
    unsigned char m_unk204;             // +0x204
    unsigned char m_pad205[0x03];       // +0x205..+0x207
    int m_stateActive[12];              // +0x208..+0x237
    unsigned char m_unk238;             // +0x238
    unsigned char m_pad239[0x03];       // +0x239..+0x23B

    ~MrtMain();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(MrtMain) == 0x23C, MrtMain_size);

struct MrtOutYyy : public EmyOut {
    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutYyy) == 0x38, MrtOutYyy_size);

struct MrtOutSerch : public EmyOut {
    int m_unk38;                        // +0x38

    int enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutSerch) == 0x3C, MrtOutSerch_size);

struct MrtOutAtk : public EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    float m_unk40[4];                   // +0x40..+0x4F

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutAtk) == 0x50, MrtOutAtk_size);

struct MrtOutWin : public EmyOut {
    float m_unk38;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(MrtOutWin) == 0x3C, MrtOutWin_size);

struct MrtMainVtbl2 {
    unsigned char m_pad[0x200];
    virtual void v1();
    virtual int v2();
};

struct MrtOutVtbl3 {
    unsigned char m_pad[0x34];
    virtual void v1();
    virtual void v2();
    virtual int v3();
};

struct MrtOutVtbl4 {
    unsigned char m_pad[0x34];
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
};

struct MrtVtblEntry {
    short m_delta;
    short m_index;
    void *m_fn;
};

struct MrtStateTable {
    unsigned char m_unk00;              // +0x00
    unsigned char m_count;              // +0x01
    unsigned char m_pad02[0x0A];        // +0x02..+0x0B
    signed char *m_matrix;              // +0x0C
};

struct MrtPadBits {
    unsigned short m_pad : 12;
    unsigned short m_b12 : 1;
};

extern int _vt$7MrtMain;
extern int _vt$11MrtOutSerch;
extern int _vt$9MrtOutAtk;
extern int _vt$9MrtOutWin;
extern MrtPadBits D_006E98FA;
extern GamTaskMan D_007A3D80;
extern SndMan D_007B2580;

extern "C" {

float func_001044B8(float, float);
int func_001330F4(MagScene *, int);
void func_00133144(MagScene *, int, int, int, int, int, float);

bool func_0014D308(MrtMain *);
int func_0014D320(MrtMain *);
int func_0014D328(MrtMain *);
int func_0014D33C(MrtMain *);
int func_0014D350(MrtMain *);
int func_0014D384(MrtMain *);
int func_0014D51C(EmyOut *);
int func_0014D598(EmyOut *);

void EmyMain__vfunc_01(EmyMain *, int);
int func_00165A68(EmyMain *);
int func_00165AA8(EmyMain *);
int func_00165D7C(EmyMain *);
void func_00166A1C(EmyOut *, int, void *, EmyMain *);
void func_00166AD0(EmyOut *);
void func_00166DA4(EmyOut *, int);
int func_00166F50(EmyOut *, int, float);
int func_001679B4(EmyOut *, int, int, float, float);
void func_001680A0(EmyOut *, int, int);
int func_0016968C(void *, int);
int func_00169BAC(int, int, void *, float, float);
int func_0017F8FC(SndMan *, int);

int func_001CBE38(GamMan *, unsigned int);
int func_001D19A8(GamMan *, unsigned int);
int func_001D19F8(GamMan *, unsigned int);

void func_001E9A3C(void *, unsigned int, int, float *, int, float, float);
void func_001F0434(void *, unsigned int, int, int, float, float, float, int, int);
int func_001F5350(unsigned int, unsigned int, float);
void func_001FAC60(int, int, int, void *, int, int, int);
float func_0026CB00(float, float);

}

#endif // UNK_MRTMAIN_H
