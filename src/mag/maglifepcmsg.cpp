// mag/maglifepcmsg.cpp: the player's message text.
#include "ror.h"
#include "mag/maglifepc.h"
#include "msg/msgman.h"

extern "C" void func_0012CE34(MagLifePC *)
{
}

// Writes message 0x11 into theBuffer (theMax bytes) with theParam as its
// first argument.
extern "C" char *func_0012CE3C(MagLifePC *, char *theBuffer, int theMax, int theParam)
{
    MagMsgReq req;
#line 54
    ASSERT(theBuffer);
    ASSERT(theMax >= 64);
    req.m_param[0] = theParam;
    req.m_source = func_001832E8(0x11);
    req.m_buf = theBuffer;
    req.m_size = theMax;
    MsgWinPair wins;
    wins.m_win[0].func_00184128(&req);
    theBuffer[theMax - 1] = 0;
    return theBuffer;
}
