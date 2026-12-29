#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/filelocal.h"
#include "rx/rxsys.h"
#include "rx/rxth.h"

// C .data/.bss: all of them are here; the functions in asm (COP0) use them by name

#define REQUEST_MAX 64
#define REQUEST_NEXT(theIndex) (((theIndex) + 1) % REQUEST_MAX)
#define REQUEST_STACK_SIZE 0x10000
#define REQUEST_INTERVAL 2

typedef struct FileRequest {
    int m_canceled;                 // +0x00
    int m_device;                   // +0x04
    const char *m_name;             // +0x08
    int m_command;                  // +0x0C: RX_FILE_REQUEST_*
    int m_arg[3];                   // +0x10
    int m_failOnMissing;            // +0x1C: 0: try again until the file is there
    int m_running;                  // +0x20
    FileRequestFunc m_func;         // +0x24: called at the end
    int m_data;                     // +0x28
} FileRequest;

typedef struct FileRequestQueue {
    FileRequest m_requests[REQUEST_MAX];    // +0x000
    int m_head;                             // +0xB00: the next to write
    int m_tail;                             // +0xB04: the next to carry out
} FileRequestQueue;

typedef struct FileRequestThread {
    int m_interval;                         // +0x00000
    void (*m_syncProc)(int theInterval);    // +0x00004
    volatile int m_thread;                  // +0x00008
    volatile int m_exit;                    // +0x0000C: 1: to end, -1: ended
    unsigned char m_stack[REQUEST_STACK_SIZE];      // +0x00010
    FileRequestQueue m_queues[2];           // +0x10010: the second one has priority 1
} FileRequestThread;

// The device that does each one's work, and what it was at the start
static int gFileOverrideDevice[RX_FILE_DEVICE_MAX] = {
    RX_FILE_DEVICE_HOST, RX_FILE_DEVICE_CDROM, RX_FILE_DEVICE_MEMCARD, RX_FILE_DEVICE_HDD
};
static int gFileAppOverrideDevice[RX_FILE_DEVICE_MAX] = {
    RX_FILE_DEVICE_HOST, RX_FILE_DEVICE_CDROM, RX_FILE_DEVICE_MEMCARD, -1
};
static RXFileHddIOErrorFunc gFileHddIOErrorFunc = 0;
static int gFileRequestIndex[RX_FILE_DEVICE_MAX] = {0, 0, 0, 0};    // each device's thread

static FileRequestThread gFileRequestThread[1];

void CreateRequestThreadProc(int theIndex, int theInterval, void (*theSyncProc)(int));
void RequestThreadProc(void);
void func_002495E0(int theInterval);
void FileQueueInit(FileRequestQueue *theQueue);
int QueueInsertHead(FileRequestQueue *theQueue, int theDevice, const char *theName, int theCommand, int theArg0,
                    int theArg1, int theArg2, int theFailOnMissing, FileRequestFunc theFunc, int theData);
FileRequest *QueueGetTail(FileRequestQueue *theQueue);
void QueueRemoveTail(FileRequestQueue *theQueue);
int QueueGetCount(FileRequestQueue *theQueue);
int QueueGetLeft(FileRequestQueue *theQueue);
void QueueRemoveHasData(FileRequestQueue *theQueue, int theData, int theAll);

void _FileRequestInit(void)
{
    CreateRequestThreadProc(0, REQUEST_INTERVAL, func_002495E0);
}

INCLUDE_ASM("asm/nonmatchings/rx/filereq", _FileRequestTerm);

int _FileRequestInsert(int thePriority, int theDevice, const char *theName, int theCommand, int theArg0,
                       int theArg1, int theArg2, int theFailOnMissing, FileRequestFunc theFunc, int theData)
{
    return QueueInsertHead(&gFileRequestThread[gFileRequestIndex[theDevice]].m_queues[thePriority], theDevice, theName, theCommand,
                           theArg0, theArg1, theArg2, theFailOnMissing, theFunc, theData);
}

INCLUDE_ASM("asm/nonmatchings/rx/filereq", _FileRequestRemove);

void CreateRequestThreadProc(int theIndex, int theInterval, void (*theSyncProc)(int))
{
    FileRequestThread *thread = &gFileRequestThread[theIndex];

    thread->m_interval = theInterval + 1;
    thread->m_syncProc = theSyncProc;
    thread->m_thread = -1;
    thread->m_exit = 0;
    FileQueueInit(&thread->m_queues[0]);
    FileQueueInit(&thread->m_queues[1]);
    while ((thread->m_thread = rxThCreateThread(RequestThreadProc, thread->m_stack, REQUEST_STACK_SIZE, theInterval,
                                                thread)) == -1) {
        if (D_002DC1B0) {
            printf("rxfile : failed to create thread\n");
        }
    }
    rxThSetEnable(thread->m_thread, 1);
}

INCLUDE_ASM("asm/nonmatchings/rx/filereq", RequestThreadProc);

void func_002495E0(int theInterval)
{
    _FileDeviceCdromCheck(theInterval);
}

void HostCdromHddSyncProc(void)
{
}

void MemCardSyncProc(void)
{
}

void FileQueueInit(FileRequestQueue *theQueue)
{
    theQueue->m_head = 0;
    theQueue->m_tail = 0;
}

INCLUDE_ASM("asm/nonmatchings/rx/filereq", QueueInsertHead);

FileRequest *QueueGetTail(FileRequestQueue *theQueue)
{
    return QueueGetCount(theQueue) > 0 ? &theQueue->m_requests[theQueue->m_tail] : 0;
}

void QueueRemoveTail(FileRequestQueue *theQueue)
{
    if (QueueGetCount(theQueue) > 0) {
        theQueue->m_tail = REQUEST_NEXT(theQueue->m_tail);
    }
}

int QueueGetCount(FileRequestQueue *theQueue)
{
    int count = theQueue->m_head - theQueue->m_tail;

    return count < 0 ? count + REQUEST_MAX : count;
}

int QueueGetLeft(FileRequestQueue *theQueue)
{
    int left = REQUEST_MAX - QueueGetCount(theQueue);

    return left > 0 ? left - 1 : left;  // a full queue would look empty
}

INCLUDE_ASM("asm/nonmatchings/rx/filereq", QueueRemoveHasData);

#define DEVICE_CLAMP(theDevice) \
    ((theDevice) < 0 ? 0 : (theDevice) >= RX_FILE_DEVICE_MAX ? RX_FILE_DEVICE_MAX - 1 : (theDevice))

void rxFileSetOverrideDevice(int theDevice, int theOverride)
{
    theDevice = theDevice == -1 ? rxSysGetBootDevice() : theDevice;
    theOverride = theOverride == -1 ? rxSysGetBootDevice() : theOverride;
    theDevice = DEVICE_CLAMP(theDevice);
    theOverride = DEVICE_CLAMP(theOverride);
    gFileOverrideDevice[theDevice] = theOverride;
}

int rxFileGetOverrideDevice(int theDevice)
{
    theDevice = theDevice == -1 ? rxSysGetBootDevice() : theDevice;
    theDevice = DEVICE_CLAMP(theDevice);
    return gFileOverrideDevice[theDevice];
}

void rxFileAppOverrideDevice(int theDevice, int theOverride)
{
    gFileAppOverrideDevice[theDevice] = theOverride;
}

int rxFileRefOverrideDevice(int theDevice)
{
    return gFileAppOverrideDevice[theDevice];
}

void rxFileSetHddIOErrorCallback(RXFileHddIOErrorFunc theFunc)
{
    gFileHddIOErrorFunc = theFunc;
}

RXFileHddIOErrorFunc rxFileGetHddIOErrorCallback(void)
{
    return gFileHddIOErrorFunc;
}

int func_00249B20(int theInterval)
{
    int old = func_00249B78();

    rxThSetInterval(gFileRequestThread[0].m_thread, theInterval);
    gFileRequestThread[0].m_interval = theInterval + 1;
    return old;
}

int func_00249B78(void)
{
    return gFileRequestThread[0].m_interval - 1;
}
