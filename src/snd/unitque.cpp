// snd/unitque.cpp: the unit queue the movie player buffers its sound in
// (snd/rxmpeg.cpp).
#include "ror.h"
#include "msg/msgman.h"

extern "C" void func_002155F4(const char *theFile, int theLine, const char *theExpr);
extern "C" MsgQueue *func_001830FC(int theSize);
extern "C" void func_0018316C(MsgQueue *theQue);
extern "C" void func_00183194(MsgQueue *theQue);
extern int (*D_002DBE8C)(int);                 // malloc (rx/ memory hooks)
extern void (*D_002DBE98)(int);                // free

// Allocates an empty queue of theSize bytes.
extern "C" MsgQueue *func_001830FC(int theSize)
{
    int p = D_002DBE8C(theSize + 0x40);
    MsgQueue *pQue = (MsgQueue *)p;
    if (p) {
        pQue->m_size = theSize;
        func_00183194(pQue);
    }
    pQue ? (void)0 : func_002155F4(__FILE__, 27, "pQue");
    return pQue;
}

extern "C" void func_0018316C(MsgQueue *theQue)
{
    if (theQue) {
        D_002DBE98((int)theQue);
    }
}

extern "C" void func_00183194(MsgQueue *theQue)
{
    theQue->m_wpos = 0;
    theQue->m_pos = 0;
    theQue->m_used = 0;
    theQue->m_unk0C = 0;
}
