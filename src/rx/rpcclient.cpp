#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/rxsnd.h"
#include "rx/rxth.h"
#include "rx/sndlocal.h"

// C .data/.bss: all of them are here; the function in asm, an interrupt handler, uses them by name.

#define RPC_ID 0xD000
#define ALIGN64(n) (((n) + 63) & ~63)

typedef struct SndRpcPacket {       // one command of RX_SND_RPC_PACKETS; its data follow
    int m_command;
    int m_receiveSize;
    int m_sendSize;
} SndRpcPacket;

static int gSema = -1;              // free: no call is running
static int gSendSize = 0;           // of the packets, so far
static int gReceiveSize = 0;

// _SndRpcCall's, one for each thread; the answer starts with the result
static int gaRpcSend[RX_THREAD_MAX][0x100] __attribute__((aligned(64)));
static int gaRpcReceive[RX_THREAD_MAX][0x100] __attribute__((aligned(64)));
static sceSifClientData gRpcClientData __attribute__((aligned(64)));
static char gPacketSend[0x1000] __attribute__((aligned(64)));
static char gPacketReceive[0x1000] __attribute__((aligned(64)));

void func_0023FAC8(void *theParam);          // RpcCall's end: an interrupt handler

// CreateSemaDirect
int func_0023F960(int theMaxCount, int theInitCount)
{
    struct SemaParam param;

    memset(&param, 0, sizeof(param));
    param.maxCount = theMaxCount;
    param.initCount = theInitCount;
    return CreateSema(&param);
}

int RpcOpen(sceSifClientData *theClient, int theId)
{
    int i;

    if (rxSndGetDebugMode() & 4) {
        printf("binding IOP module %08X ...\n", theId);
    }
    while (1) {
        if (sceSifBindRpc(theClient, theId, 0) < 0) {
            if (rxSndGetDebugMode() & 1) {
                printf("bind error '%08X'\n", theId);
            }
            return 0;
        }
        for (i = 0; i < 10000; i++) {
            _SndDummy();
        }
        if (theClient->serve != 0) {
            break;
        }
    }
    FlushCache(0);
    if (rxSndGetDebugMode() & 4) {
        printf("... binding completed\n");
    }
    gSema = func_0023F960(1, 1);
    return 1;
}

void RpcClose(sceSifClientData *theClient)
{
    DeleteSema(gSema);
}

// NON_MATCHING: the bytes are the same, but ExitHandler() is inline assembly (CLAUDE.md).
#ifdef NON_MATCHING
void func_0023FAC8(void *theParam)
{
    iSignalSema(gSema);
    ExitHandler();
}
#else
INCLUDE_ASM("asm/nonmatchings/rx/rpcclient", func_0023FAC8);
#endif

void RpcCall(sceSifClientData *theClient, int theCommand, void *theSend, int theSendSize, void *theReceive,
             int theReceiveSize)
{
    func_0024A8C8();
    WaitSema(gSema);
    FlushCache(0);
    sceSifCallRpc(theClient, theCommand, SIF_RPCM_NOWAIT, theSend, theSendSize, theReceive, theReceiveSize,
                  func_0023FAC8, 0);
    func_0024A958();
    while (sceSifCheckStatRpc(theClient) == 1) {
    }
    FlushCache(0);
}

void _SndRpcInit(void)
{
    while (RpcOpen(&gRpcClientData, RPC_ID) == 0) {
    }
}

void _SndRpcTerm(void)
{
    RpcClose(&gRpcClientData);
}

int _SndRpcCall(int theCommand, void *theReceive, int theReceiveSize, const void *theSend, int theSendSize)
{
    int sendCount = (theSendSize + 3) / 4;
    int receiveCount = (theReceiveSize + 3) / 4;
    int *send;
    int sendSize;
    int i;

    for (i = 0; i < sendCount; i++) {
        gaRpcSend[_SndSysGetCurrentThread()][i] = ((const int *)theSend)[i];
    }
    send = gaRpcSend[_SndSysGetCurrentThread()];
    sendSize = ALIGN64(theSendSize);
    RpcCall(&gRpcClientData, theCommand, send, sendSize, gaRpcReceive[_SndSysGetCurrentThread()],
            ALIGN64(theReceiveSize + 4));
    for (i = 0; i < receiveCount; i++) {
        ((int *)theReceive)[i] = gaRpcReceive[_SndSysGetCurrentThread()][i + 1];
    }
    return gaRpcReceive[_SndSysGetCurrentThread()][0];
}

void _SndRpcPacketOpen(int theCommand, int theReceiveSize, int theSendSize)
{
    SndRpcPacket *packet;

    if (gSendSize + theSendSize + sizeof(SndRpcPacket) > sizeof(gPacketSend)
        || gReceiveSize + theReceiveSize > (int)sizeof(gPacketReceive)) {
        _SndRpcPacketFlush();
    }
    packet = (SndRpcPacket *)&gPacketSend[gSendSize];
    packet->m_command = theCommand;
    packet->m_receiveSize = theReceiveSize;
    packet->m_sendSize = theSendSize;
}

void *_SndRpcPacketGetReceive(void)
{
    return &gPacketReceive[gReceiveSize];
}

void *_SndRpcPacketGetSend(void)
{
    return &gPacketSend[gSendSize + sizeof(SndRpcPacket)];
}

void _SndRpcPacketClose(void)
{
    SndRpcPacket *packet = (SndRpcPacket *)&gPacketSend[gSendSize];

    gSendSize += packet->m_sendSize + sizeof(SndRpcPacket);
    gReceiveSize += packet->m_receiveSize;
}

void _SndRpcPacketFlush(void)
{
    if (gSendSize > 0) {
        SndRpcPacket *packet = (SndRpcPacket *)&gPacketSend[gSendSize];

        packet->m_command = 0;
        packet->m_receiveSize = 0;
        packet->m_sendSize = 0;
        gSendSize += sizeof(SndRpcPacket);
        RpcCall(&gRpcClientData, RX_SND_RPC_PACKETS, gPacketSend, ALIGN64(gSendSize), gPacketReceive,
                ALIGN64(gReceiveSize));
        gSendSize = 0;
        gReceiveSize = 4;           // the result comes first
    }
}
