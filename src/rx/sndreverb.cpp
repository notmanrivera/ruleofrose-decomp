#include "include_asm.h"
#include "rx/rxsnd.h"
#include "rx/sndlocal.h"

typedef struct SndReverbParam {     // RX_SND_RPC_REVERB
    int m_core;
    int m_item;                     // 0: type, 2: depth, 3: feedback, 4: delay time
    union {
        int m_value;
        short m_depth[2];
    } m_u;
} SndReverbParam;

void rxSndReverbSetTypeCore(int theCore, int theType)
{
    SndReverbParam *param;

    theCore = theCore < 0 ? 0 : theCore > 1 ? 1 : theCore;
    theType = theType < 0 ? 0 : theType > 9 ? 9 : theType;
    _SndRpcPacketOpen(RX_SND_RPC_REVERB, 0, sizeof(SndReverbParam));
    param = (SndReverbParam *)_SndRpcPacketGetSend();
    param->m_core = theCore;
    param->m_item = 0;
    param->m_u.m_value = theType;
    _SndRpcPacketClose();
}

void rxSndReverbSetDepthCore(int theCore, int theLeft, int theRight)
{
    SndReverbParam *param;

    theCore = theCore < 0 ? 0 : theCore > 1 ? 1 : theCore;
    _SndRpcPacketOpen(RX_SND_RPC_REVERB, 0, sizeof(SndReverbParam));
    param = (SndReverbParam *)_SndRpcPacketGetSend();
    param->m_core = theCore;
    param->m_item = 2;
    param->m_u.m_depth[0] = theLeft;
    param->m_u.m_depth[1] = theRight;
    _SndRpcPacketClose();
}

void rxSndReverbSetFeedbackCore(int theCore, int theValue)
{
    SndReverbParam *param;

    theCore = theCore < 0 ? 0 : theCore > 1 ? 1 : theCore;
    _SndRpcPacketOpen(RX_SND_RPC_REVERB, 0, sizeof(SndReverbParam));
    param = (SndReverbParam *)_SndRpcPacketGetSend();
    param->m_core = theCore;
    param->m_item = 3;
    param->m_u.m_value = theValue;
    _SndRpcPacketClose();
}

void rxSndReverbSetDelayTimeCore(int theCore, int theValue)
{
    SndReverbParam *param;

    theCore = theCore < 0 ? 0 : theCore > 1 ? 1 : theCore;
    _SndRpcPacketOpen(RX_SND_RPC_REVERB, 0, sizeof(SndReverbParam));
    param = (SndReverbParam *)_SndRpcPacketGetSend();
    param->m_core = theCore;
    param->m_item = 4;
    param->m_u.m_value = theValue;
    _SndRpcPacketClose();
}

void rxSndReverbSetType(int theType)
{
    rxSndReverbSetTypeCore(0, theType);
    rxSndReverbSetTypeCore(1, theType);
}

void rxSndReverbSetDepth(int theLeft, int theRight)
{
    rxSndReverbSetDepthCore(0, theLeft, theRight);
    rxSndReverbSetDepthCore(1, theLeft, theRight);
}

void rxSndReverbSetFeedback(int theValue)
{
    rxSndReverbSetFeedbackCore(0, theValue);
    rxSndReverbSetFeedbackCore(1, theValue);
}

void rxSndReverbSetDelayTime(int theValue)
{
    rxSndReverbSetDelayTimeCore(0, theValue);
    rxSndReverbSetDelayTimeCore(1, theValue);
}

void _SndReverbInit(void)
{
}

void _SndReverbTerm(void)
{
}
