#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/rxsnd.h"
#include "rx/rxth.h"
#include "rx/sndlocal.h"

#define ALIGN64(n) (((n) + 63) & ~63)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct SndIopMallocParam {  // RX_SND_RPC_IOP_MALLOC
    int m_fromEnd;
    int m_size;
    int m_unk8;
} SndIopMallocParam;

typedef struct SndIopCopyParam {    // RX_SND_RPC_IOP_COPY
    int m_out;
    int m_in;
    int m_size;
} SndIopCopyParam;

static RXSndIopMallocFunc gMallocFunc = rxSndIopMallocDirect;
static RXSndIopMallocFunc gMallocRFunc = rxSndIopMallocRDirect;
static RXSndIopFreeFunc gFreeFunc = rxSndIopFreeDirect;

// For the ends of a transfer that are not aligned, one for each thread.
typedef struct SndIopInfo {
    unsigned char m_buffer[RX_THREAD_MAX][0x20];    // here
    int m_iopBuffer[RX_THREAD_MAX];                 // in the IOP
} __attribute__((aligned(64))) SndIopInfo;

static SndIopInfo gInfo;

void MemCopy(unsigned char *theOut, const unsigned char *theIn, int theSize)
{
    int i;

    if (theOut < theIn) {
        for (i = 0; i < theSize; i++) {
            *theOut++ = *theIn++;
        }
    } else {
        theOut = theOut + theSize - 1;
        theIn = theIn + theSize - 1;
        for (i = 0; i < theSize; i++) {
            *theOut-- = *theIn--;
        }
    }
}

int rxSndIopMallocDirect(int theSize)
{
    SndIopMallocParam param;
    int address;

    theSize = ALIGN64(theSize);
    param.m_fromEnd = 0;
    param.m_unk8 = 0;
    param.m_size = theSize;
    address = _SndRpcCall(RX_SND_RPC_IOP_MALLOC, 0, 0, &param, sizeof(param));
    if (address == 0) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : can't allocate IOP heap '%d'\n", theSize);
        }
        return 0;
    }
    return address;
}

int rxSndIopMallocRDirect(int theSize)
{
    SndIopMallocParam param;
    int address;

    theSize = ALIGN64(theSize);
    param.m_fromEnd = 1;
    param.m_unk8 = 0;
    param.m_size = theSize;
    address = _SndRpcCall(RX_SND_RPC_IOP_MALLOC, 0, 0, &param, sizeof(param));
    if (address == 0) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : can't allocate IOP heap '%d'\n", theSize);
        }
        return 0;
    }
    return address;
}

void rxSndIopFreeDirect(int theAddress)
{
    int param;

    param = theAddress;
    _SndRpcCall(RX_SND_RPC_IOP_FREE, 0, 0, &param, sizeof(param));
}

void rxSndIopSetMallocFunc(RXSndIopMallocFunc theFunc)
{
    gMallocFunc = theFunc != 0 ? theFunc : rxSndIopMallocDirect;
}

void rxSndIopSetMallocRFunc(RXSndIopMallocFunc theFunc)
{
    gMallocRFunc = theFunc != 0 ? theFunc : rxSndIopMallocRDirect;
}

void rxSndIopSetFreeFunc(RXSndIopFreeFunc theFunc)
{
    gFreeFunc = theFunc != 0 ? theFunc : rxSndIopFreeDirect;
}

int rxSndIopMalloc(int theSize)
{
    return gMallocFunc(theSize);
}

int rxSndIopMallocR(int theSize)
{
    return gMallocRFunc(theSize);
}

void rxSndIopFree(int theAddress)
{
    gFreeFunc(theAddress);
}

// rxSndIopWrite's work. A transfer needs theData at a multiple of 16,
// theAddress at one of 4 and theSize a multiple of 16: the ends go through
// gInfo's buffers, and the IOP moves the rest to its place.
int func_002387B8(int theAddress, const void *theData, int theSize)
{
    int head = (int)theData & 15;

    if (head == 0 && (theSize & 15) == 0 && (theAddress & 3) == 0 && (theSize & 3) == 0) {
        sceSifDmaData dma;
        int id;

        FlushCache(0);
        dma.data = (int)theData;
        dma.addr = theAddress;
        dma.size = theSize;
        dma.mode = 0;
        id = sceSifSetDma(&dma, 1);
        while (sceSifDmaStat(id) >= 0) {
        }
        FlushCache(0);
    } else {
        int rest = theSize;
        int first = -head & 15;

        if (rest > 0 && head > 0) {
            int size = MIN(first, rest);

            func_002387B8(gInfo.m_iopBuffer[_SndSysGetCurrentThread()], (char *)theData - head, 0x20);
            rxSndIopMemCopy(theAddress, gInfo.m_iopBuffer[_SndSysGetCurrentThread()] + head, size);
            rest -= size;
        }
        if (rest >= 16) {
            int shift = -(theAddress & 3) & 3;
            int whole = MAX(rest - shift, 0) & ~15;

            if (whole > 0) {
                func_002387B8(theAddress + first + shift, (char *)theData + first, whole);
                if (shift > 0) {
                    rxSndIopMemCopy(theAddress + first, theAddress + first + shift, whole);
                }
                rest -= whole;
            }
        }
        if (rest > 0) {
            func_002387B8(gInfo.m_iopBuffer[_SndSysGetCurrentThread()], (char *)theData + theSize - rest,
                          (rest + 15) & ~15);
            rxSndIopMemCopy(theAddress + theSize - rest, gInfo.m_iopBuffer[_SndSysGetCurrentThread()], rest);
        }
    }
    return 1;
}

// rxSndIopRead's, the same the other way.
int func_002389C8(void *theOut, int theAddress, int theSize)
{
    int head = (int)theOut & 15;

    if (head == 0 && (theSize & 15) == 0 && (theAddress & 3) == 0 && (theSize & 3) == 0) {
        sceSifReceiveData receive;

        FlushCache(0);
        while (sceSifGetOtherData(&receive, (void *)theAddress, theOut, theSize, 0) < 0) {
        }
        FlushCache(0);
    } else {
        int rest = theSize;
        int low = theAddress & 3;
        int first = -low & 3;

        if (rest > 0 && first > 0) {
            unsigned char *buffer;
            int size = MIN(first, rest);

            func_002389C8(gInfo.m_buffer[_SndSysGetCurrentThread()], theAddress - low, 0x20);
            buffer = gInfo.m_buffer[_SndSysGetCurrentThread()];
            MemCopy((unsigned char *)theOut, buffer + low, size);
            rest -= size;
        }
        if (rest >= 4) {
            int shift = -head & 15;
            int whole = MAX(rest - shift, 0) & ~15;

            if (whole > 0) {
                func_002389C8((char *)theOut + first + shift, theAddress + first, whole);
                if (shift > 0) {
                    MemCopy((unsigned char *)theOut + first, (unsigned char *)theOut + first + shift, whole);
                }
                rest -= whole;
            }
        }
        if (rest > 0) {
            func_002389C8(gInfo.m_buffer[_SndSysGetCurrentThread()], theAddress + theSize - rest, (rest + 15) & ~15);
            MemCopy((unsigned char *)theOut + theSize - rest, gInfo.m_buffer[_SndSysGetCurrentThread()], rest);
        }
    }
    return 1;
}

int rxSndIopClear(int theAddress, int theSize)
{
    while (theSize > 0) {
        int size = theSize > 0x1000 ? 0x1000 : theSize;

        func_002387B8(theAddress, _SndGetZeroBuffer(), size);
        theSize -= size;
    }
    return 1;
}

int rxSndIopWriteMalloc(void *theData, int theSize)
{
    int address = rxSndIopMalloc(theSize);

    if (address == 0) {
        return 0;
    }
    func_002387B8(address, theData, theSize);
    return address;
}

int rxSndIopGetFreeSize(void)
{
    int param = 1;

    return _SndRpcCall(RX_SND_RPC_IOP_FREE_SIZE, 0, 0, &param, sizeof(param));
}

int rxSndIopGetRunFreeSize(void)
{
    int param = 2;

    return _SndRpcCall(RX_SND_RPC_IOP_FREE_SIZE, 0, 0, &param, sizeof(param));
}

void rxSndIopMemCopy(int theOut, int theIn, int theSize)
{
    SndIopCopyParam param;

    param.m_out = theOut;
    param.m_in = theIn;
    param.m_size = theSize;
    _SndRpcCall(RX_SND_RPC_IOP_COPY, 0, 0, &param, sizeof(param));
}

void _SndIopInit(void)
{
    memset(&gInfo, 0, sizeof(gInfo));
    gInfo.m_iopBuffer[0] = rxSndIopMalloc(0x20);
    gInfo.m_iopBuffer[1] = rxSndIopMalloc(0x20);
}

void _SndIopTerm(void)
{
    if (gInfo.m_iopBuffer[0] != 0) {
        rxSndIopFree(gInfo.m_iopBuffer[0]);
    }
    if (gInfo.m_iopBuffer[1] != 0) {
        rxSndIopFree(gInfo.m_iopBuffer[1]);
    }
}
