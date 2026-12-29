#include "include_asm.h"
#include "sdk/ctype.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/filelocal.h"
#include "rx/rxfile.h"
#include "rx/rxsys.h"
#include "rx/rxth.h"

#define FILE_STACK_SIZE 0x800

typedef struct FileThreadInfo {
    int m_device;                           // +0x00
    RXFileLoadFunc m_loadFunc;              // +0x04
    RXFileGetSizeFunc m_getSizeFunc;        // +0x08
} FileThreadInfo;

typedef struct FileDeviceThreadInfo {       // a device's, for one thread
    char m_dir[0x80];                       // +0x000
    char m_stack[FILE_STACK_SIZE];          // +0x080: _FilePushDir's, from the end
    int m_stackPos;                         // +0x880
    char m_lastName[0x80];                  // +0x884
} FileDeviceThreadInfo;

typedef struct FileDeviceInfo {
    int m_divideSize;                       // +0x000
    char m_rootDir[0x80];                   // +0x004
    FileDeviceThreadInfo m_threads[RX_THREAD_MAX];  // +0x084
} FileDeviceInfo;

typedef struct FileLocalInfo {
    int m_thread;                           // +0x0000
    FileThreadInfo m_threads[RX_THREAD_MAX];        // +0x0004
    FileDeviceInfo m_devices[RX_FILE_DEVICE_MAX];   // +0x001C
} FileLocalInfo;

static FileLocalInfo gInfo;

FileDeviceInfo *GetDeviceInfo(int theDevice);
FileDeviceThreadInfo *GetDeviceThreadInfo(int theDevice);
FileThreadInfo *GetCurrentThreadInfo(void);
const char *cutToken(char *theOut, const char *theName);
void cutTailDir(char *theDir);
int isUpperDir(const char *theName);

void _FileLocalInit(void)
{
    FileDeviceInfo *device;
    FileDeviceThreadInfo *deviceThread;
    FileThreadInfo *thread;
    int i;
    int j;
    int k;

    gInfo.m_thread = 0;
    device = gInfo.m_devices;
    for (i = 0; i < RX_FILE_DEVICE_MAX; i++, device++) {
        device->m_divideSize = -1;
        strcpy(device->m_rootDir, "");
        deviceThread = device->m_threads;
        for (j = 0; j < RX_THREAD_MAX; j++, deviceThread++) {
            strcpy(deviceThread->m_dir, "");
            deviceThread->m_stackPos = FILE_STACK_SIZE - 1;
            strcpy(deviceThread->m_lastName, "");
        }
    }
    thread = gInfo.m_threads;
    for (k = 0; k < RX_THREAD_MAX; k++, thread++) {
        thread->m_device = RX_FILE_DEVICE_HOST;
        thread->m_loadFunc = rxFileLoadDirect;
        thread->m_getSizeFunc = rxFileGetSizeDirect;
    }
}

void _FileLocalTerm(void)
{
}

int _FileThChange(int theThread)
{
    int old = gInfo.m_thread;

    switch (theThread) {
    case 0:
    case 1:
        gInfo.m_thread = theThread;
        break;
    default:
        if (D_002DC1B0) {
            printf("rxfile : unknow thread type '%d'\n", theThread);
        }
        break;
    }
    return old;
}

int _FileSetDevice(int theDevice)
{
    FileThreadInfo *thread = GetCurrentThreadInfo();
    int old = thread->m_device;

    if (theDevice == -1) {
        theDevice = rxSysGetBootDevice();
    }
    if (rxSysIsDeviceEnable(theDevice) == 0) {
        if (D_002DC1B0) {
            printf("rxfile : device disabled %d\n", theDevice);
        }
        return old;
    }
    switch (theDevice) {
    case RX_FILE_DEVICE_HOST:
    case RX_FILE_DEVICE_CDROM:
    case RX_FILE_DEVICE_HDD:
        thread->m_device = theDevice;
        if (D_002DC1B0) {
            printf("rxfile : device changed %d\n", theDevice);
        }
        break;
    case RX_FILE_DEVICE_MEMCARD:
    default:
        if (D_002DC1B0) {
            printf("rxfile : unknown device type '%d'\n", theDevice);
        }
        break;
    }
    return old;
}

int _FileGetDevice(void)
{
    return GetCurrentThreadInfo()->m_device;
}

int _FileSetThreadDevice(int theThread, int theDevice)
{
    FileThreadInfo *thread = &gInfo.m_threads[theThread];
    int old = thread->m_device;

    if (theDevice == -1) {
        theDevice = rxSysGetBootDevice();
    }
    if (rxSysIsDeviceEnable(theDevice) == 0) {
        if (D_002DC1B0) {
            printf("rxfile : device disabled %d\n", theDevice);
        }
        return old;
    }
    switch (theDevice) {
    case RX_FILE_DEVICE_HOST:
    case RX_FILE_DEVICE_CDROM:
    case RX_FILE_DEVICE_HDD:
        thread->m_device = theDevice;
        if (D_002DC1B0) {
            printf("rxfile : device changed %d\n", theDevice);
        }
        break;
    case RX_FILE_DEVICE_MEMCARD:
    default:
        if (D_002DC1B0) {
            printf("rxfile : unknown device type '%d'\n", theDevice);
        }
        break;
    }
    return old;
}

void _FileSetRootDir(int theDevice, const char *theName)
{
    char *dir = GetDeviceInfo(theDevice)->m_rootDir;
    int i;

    if (theName == 0) {
        dir[0] = 0;
        return;
    }
    for (i = 0; *theName != 0; i++, theName++) {
        dir[i] = tolower(*theName);
        if (dir[i] == '\\') {
            dir[i] = '/';
        }
    }
    dir[i] = 0;
    if (i > 0 && dir[i - 1] != '/') {
        dir[i] = '/';
        dir[i + 1] = 0;
    }
}

char *_FileGetRootDir(int theDevice)
{
    return GetDeviceInfo(theDevice)->m_rootDir;
}

// theName may go up: "..", "..." (twice)
void _FileSetDir(int theDevice, const char *theName)
{
    char token[256];
    char *dir = GetDeviceThreadInfo(theDevice)->m_dir;
    int i;

    if (theName == 0) {
        dir[0] = 0;
        return;
    }
    while (*theName != 0) {
        theName = cutToken(token, theName);
        i = isUpperDir(token);
        if (i > 0 && strlen(dir) >= 3) {
            i--;
            while (i > 0) {
                cutTailDir(dir);
                i--;
            }
        } else if (token[0] == '/') {
            dir[0] = '/';
            dir[1] = 0;
        } else {
            strcpy(dir + strlen(dir), token);
        }
    }
    i = strlen(dir);
    if (i > 0 && dir[i - 1] != '/') {
        dir[i] = '/';
        dir[i + 1] = 0;
    }
}

char *_FileGetDir(int theDevice)
{
    return GetDeviceThreadInfo(theDevice)->m_dir;
}

void _FilePushDir(int theDevice)
{
    FileDeviceThreadInfo *info = GetDeviceThreadInfo(theDevice);
    int size = strlen(info->m_dir) + 1;
    int pos = info->m_stackPos - size;

    if (pos >= 0) {
        info->m_stackPos = pos;
        strcpy(&info->m_stack[pos], info->m_dir);
    } else if (D_002DC1B0) {
        printf("rxfile : name stack is overflow\n");
    }
}

void _FilePopDir(int theDevice)
{
    FileDeviceThreadInfo *info = GetDeviceThreadInfo(theDevice);

    if (info->m_stackPos < FILE_STACK_SIZE - 1) {
        strcpy(info->m_dir, &info->m_stack[info->m_stackPos]);
        info->m_stackPos += strlen(&info->m_stack[info->m_stackPos]) + 1;
    }
}

void _FileSetLastName(int theDevice, const char *theName)
{
    strcpy(GetDeviceThreadInfo(theDevice)->m_lastName, theName);
}

char *_FileGetLastName(int theDevice)
{
    return GetDeviceThreadInfo(theDevice)->m_lastName;
}

int _FileSetDivideSize(int theDevice, int theSize)
{
    FileDeviceInfo *info = GetDeviceInfo(theDevice);
    int old = info->m_divideSize;

    info->m_divideSize = theSize;
    return old;
}

int _FileGetDivideSize(int theDevice)
{
    return GetDeviceInfo(theDevice)->m_divideSize;
}

RXFileLoadFunc _FileGetLoadFunc(void)
{
    return GetCurrentThreadInfo()->m_loadFunc;
}

RXFileLoadFunc _FileSetLoadFunc(RXFileLoadFunc theFunc)
{
    FileThreadInfo *thread = GetCurrentThreadInfo();
    RXFileLoadFunc old = thread->m_loadFunc;

    thread->m_loadFunc = theFunc;
    return old;
}

RXFileGetSizeFunc _FileGetGetSizeFunc(void)
{
    return GetCurrentThreadInfo()->m_getSizeFunc;
}

RXFileGetSizeFunc _FileSetGetSizeFunc(RXFileGetSizeFunc theFunc)
{
    FileThreadInfo *thread = GetCurrentThreadInfo();
    RXFileGetSizeFunc old = thread->m_getSizeFunc;

    thread->m_getSizeFunc = theFunc;
    return old;
}

FileDeviceInfo *GetDeviceInfo(int theDevice)
{
    GetCurrentThreadInfo();
    return &gInfo.m_devices[theDevice];
}

FileDeviceThreadInfo *GetDeviceThreadInfo(int theDevice)
{
    return &GetDeviceInfo(theDevice)->m_threads[gInfo.m_thread];
}

FileThreadInfo *GetCurrentThreadInfo(void)
{
    return &gInfo.m_threads[gInfo.m_thread];
}

// Copies theName up to its first '/' (included) and returns what follows. A
// "./" would be left out, but the test looks past the end of the copy.
const char *cutToken(char *theOut, const char *theName)
{
    if (*theName == 0) {
        return theName;
    }
    while (*theName != 0) {
        if ((*theOut++ = *theName++) == '/') {
            break;
        }
    }
    if (theOut[0] == '.') {
        theOut = theOut[1] == '/' ? theOut - 2 : theOut;
    }
    *theOut = 0;
    return theName;
}

void cutTailDir(char *theDir)
{
    int length = strlen(theDir);

    if (length >= 2) {
        theDir[length - 1] = 0;
        length--;
        while (length > 0 && theDir[length - 1] != '/') {
            theDir[length - 1] = 0;
            length--;
        }
    }
}

// The number of dots of a "../"; 0: something else
int isUpperDir(const char *theName)
{
    int count = 0;
    int c;

    if (*theName != '.') {
        return 0;
    }
    c = *theName++;
    do {
        if (c != '.') {
            return 0;
        }
        c = *theName++;
        count++;
    } while (c != 0 && c != '/');
    return count;
}
