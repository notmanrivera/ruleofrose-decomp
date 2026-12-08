#include "ror.h"
#include "include_asm.h"
#include "task/cmnitask.h"
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
#include "sdk/string.h"
#include "utl/filereader.h"
extern "C" void __11FileReadReq(FileReadReq *);
extern int D_002D8FF4;
struct BgReadReq {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    const char *m_name;
    int m_offset;
    int m_unk14;
    void *m_buf;
    int m_size;
    int m_unk20;
};
class TskBGLoad : public CmnITask {
public:
    FileReader m_reader;
    BgReadReq m_req;
    int m_unk30;
    int m_pad34[3];
    char m_buf[0x840];
    TskBGLoad() {}
    virtual int get_task_type() { return 0x11; }
    virtual ~TskBGLoad();
};
class TskBGLoadMap : public TskBGLoad {
public:
    int m_step;
    int m_unk884;
    void **m_outBuf;
    TskBGLoadMap(int arg1, void **arg2) asm("func_001FD200");
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *) asm("TskBGLoadMap__vfunc_04");
    virtual void term() {}
    virtual void vfunc_07(int arg1, void **arg2) asm("TskBGLoadMap__vfunc_07");
};
class TskBGLoadArea : public TskBGLoad {
public:
    char m_fileName[0x100];
    int m_step;
    int m_unk984;
    TskBGLoadArea(const char *theName, int arg2, int arg3) asm("func_001FCEF8");
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *) asm("TskBGLoadArea__vfunc_04");
    virtual void term() {}
    virtual void vfunc_07(const char *theName, int arg2, int arg3) asm("TskBGLoadArea__vfunc_07");
};
struct BgIter {
    char *m_top;                    // +0x00
    int m_unk04;
    int m_end;                      // +0x08
    int m_no;                       // +0x0C
    union {
        char m_name[0xC];           // +0x10
        struct {
            int m_name0;
            int m_name1;
            int m_name2;
        };
    };
};
extern "C" char *strncpy(char *, const char *, unsigned int);
extern "C" int func_001FCC68(BgIter *self, const int *theName);
extern "C" int func_001BE564(void *theReader, int theA);

// NON_MATCHING: close, not identical yet.
#ifdef NON_MATCHING
extern "C" int func_001FCC20(BgIter *self)
{
    int r = 0;
    if (!self->m_end) {
        self->m_no++;
        r = 1;
        if (*(int *)(self->m_top + self->m_no * 0x10) == 0) {
            r = 0;
            self->m_end = 1;
        }
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", func_001FCC20);
#endif


extern "C" int func_001FCC68(BgIter *self, const int *theName)
{
    if (self->m_end) {
        return 0;
    }
    self->m_no++;
    int *p = (int *)(self->m_top + self->m_no * 0x10);
    while (*p) {
        if (p[0] == theName[0] && p[1] == theName[1]) {
            return 1;
        }
        p += 4;
        self->m_no++;
    }
    self->m_end = 1;
    return 0;
}


extern "C" void func_001FCCF4(BgIter *self, const char *theName)
{
  unsigned char new_var;
  int name[2];
  new_var = 0;
  memset(name, new_var, 8);
  strncpy((char *) name, theName, 8);
  func_001FCC68(self, name);
}


extern "C" void func_001FCD4C(BgIter *self, int theNo)
{
    self->m_no = theNo;
}


extern "C" char *func_001FCD54(BgIter *self)
{
  char *name;
  self->m_name2 = 0;
  self->m_name1 = 0;
  self->m_name0 = 0;
  strncpy(self->m_name, self->m_top + (self->m_no * 0x10), 8);
  return self->m_name;
}


extern "C" char *func_001FCDA4(BgIter *self)
{
    return self->m_top + self->m_no * 0x10;
}


extern "C" char *func_001FCDB8(BgIter *self)
{
  int new_var;
  return self->m_top + (*((int *) ((self->m_top + (new_var = self->m_no * 0x10)) + 8)));
}


extern "C" int func_001FCDD4(BgIter *self)
{
  char *new_var;
  new_var = (self->m_top + (self->m_no * 0x10)) + 8;
  return *((int *) (self->m_top + (*((int *) new_var))));
}


extern "C" int func_001FCDF4(BgIter *self)
{
  char *new_var;
  new_var = self->m_top + (self->m_no * 0x10);
  return *((int *) (new_var + 0xC));
}


extern "C" void TskBGLoad__vfunc_03(void) {
}

extern "C" void term__9TskBGLoad(void) {
}

extern "C" int TskBGLoad__vfunc_04(char *self)
{
    return func_001BE564(self + 4, 1) == 0;
}


extern "C" int func_001FCE40(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    FileReadReq *temp_s0;

    temp_s0 = (FileReadReq *)(arg0 + 0xC);
    M2C_FIELD(arg0, int *, 0x30) = 0;
    __11FileReadReq(temp_s0);
    if (arg5 != 0) {
        M2C_FIELD(arg0, int *, 0x18) = arg1;
        M2C_FIELD(arg0, int *, 0x14) = 1;
    } else {
        M2C_FIELD(arg0, int *, 0x14) = 0;
    }
    M2C_FIELD(arg0, int *, 0x1C) = arg4;
    M2C_FIELD(arg0, int *, 0x28) = arg3;
    M2C_FIELD(arg0, int *, 0x24) = arg2;
    M2C_FIELD(arg0, int *, 0x2C) = 1;
    M2C_FIELD(arg0, int *, 0x20) = 0;
    ((FileReader *)(arg0 + 4))->func_001BE524(temp_s0, 1);
    return 0;
}

TskBGLoadArea::TskBGLoadArea(const char *theName, int arg2, int arg3)
{
    vfunc_07(theName, arg2, arg3);
}

extern "C" void func_0021838C(char *, const char *, int);
void TskBGLoadArea::vfunc_07(const char *theName, int arg2, int arg3)
{
    func_0021838C(m_fileName, theName, 0x100);
    m_step = 0;
    m_unk984 = arg2;
    func_001FCE40((int)this, (int)m_fileName, (int)&m_buf[0x40 - ((int)m_buf % 0x40)], 0x800, 0, 1);
    m_step = 1;
}

INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", TskBGLoadArea__vfunc_04);

TskBGLoadMap::TskBGLoadMap(int arg1, void **arg2)
{
    vfunc_07(arg1, arg2);
}

void TskBGLoadMap::vfunc_07(int arg1, void **arg2)
{
    m_outBuf = arg2;
    m_step = 0;
    func_001FCE40((int)this, D_002D8FF4, (int)&m_buf[0x40 - ((int)m_buf % 0x40)], 0x800, 0, 1);
    m_step = 1;
}

INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", TskBGLoadMap__vfunc_04);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF010);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF020);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF028);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF040);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF058);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF068);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF078);
