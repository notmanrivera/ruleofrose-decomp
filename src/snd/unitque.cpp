// snd/unitque.cpp: the unit queue the movie player buffers its sound in
// (snd/rxmpeg.cpp).
#include "ror.h"
#include "msg/msgman.h"

extern "C" void assertFailed(const char *theFile, int theLine, const char *theExpr);
extern "C" MsgQueue *msgQueueMake(int theSize);
extern "C" void msgQueueFree(MsgQueue *theQue);
extern "C" void msgQueueReset(MsgQueue *theQue);
extern int (*g_rxMemAlloc)(int);                 // malloc (rx/ memory hooks)
extern void (*g_rxMemFree)(int);                // free

// Allocates an empty queue of theSize bytes.
extern "C" MsgQueue *msgQueueMake(int theSize)
{
    int p = g_rxMemAlloc(theSize + 0x40);
    MsgQueue *pQue = (MsgQueue *)p;
    if (p) {
        pQue->m_size = theSize;
        msgQueueReset(pQue);
    }
    pQue ? (void)0 : assertFailed(__FILE__, 27, "pQue");
    return pQue;
}

extern "C" void msgQueueFree(MsgQueue *theQue)
{
    if (theQue) {
        g_rxMemFree((int)theQue);
    }
}

extern "C" void msgQueueReset(MsgQueue *theQue)
{
    theQue->m_wpos = 0;
    theQue->m_pos = 0;
    theQue->m_used = 0;
    theQue->m_hasHeader = 0;
}
