#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/filelocal.h"
#include "rx/rxfile.h"
#include "rx/rxsys.h"

static const char *gPrefixDef = "host0:";
static volatile int gHostStatus = 0;    // bit 0: busy
static char gPrefix[256];

void HostMakeSifPath(char *theOut, const char *theName);
int HostSetStatus(int theKind, int theValue);
int HostGetStatus(int theKind);
int HostGetSize(const char *theName);
int HostCreate(const char *theName, int theKeep);
int HostRead(const char *theName, void *theOut, int theOffset, int theSize);
int HostWrite(const char *theName, int theOffset, void *theData, int theSize);
void MakePath(char *theOut, const char *theName);
const char *func_002467E8(void);
void SetDeviceName(const char *theName);

void _FileDeviceHostInit(FileDeviceProc *theProc)
{
    theProc->m_makeSifPath = HostMakeSifPath;
    theProc->m_setStatus = HostSetStatus;
    theProc->m_getStatus = HostGetStatus;
    theProc->m_getSize = HostGetSize;
    theProc->m_create = HostCreate;
    theProc->m_read = HostRead;
    theProc->m_write = HostWrite;
    theProc->m_getDeviceName = func_002467E8;
    theProc->m_setDeviceName = SetDeviceName;
    SetDeviceName(0);
}

void _FileDeviceHostTerm(void)
{
}

void HostMakeSifPath(char *theOut, const char *theName)
{
    MakePath(theOut, theName);
}

int HostSetStatus(int theKind, int theValue)
{
    return 0;
}

int HostGetStatus(int theKind)
{
    if (theKind == 1) {
        return gHostStatus & 1;
    }
    return 0;
}

int HostGetSize(const char *theName)
{
    char path[256];
    int file;
    int size;

    gHostStatus |= 1;
    MakePath(path, theName);
    file = rxSysOpen(path, RX_O_RDONLY);
    if (file < 0) {
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHostStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    size = rxSysLseek(file, 0, 2);
    rxSysClose(file);
    gHostStatus &= ~1;
    return size;
}

int HostCreate(const char *theName, int theKeep)
{
    char path[256];
    int file;

    gHostStatus |= 1;
    MakePath(path, theName);
    file = rxSysOpen(path, theKeep ? RX_O_WRONLY | RX_O_CREAT | RX_O_TRUNC : RX_O_WRONLY | RX_O_CREAT);
    if (file < 0) {
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHostStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    rxSysClose(file);
    gHostStatus &= ~1;
    return 1;
}

int HostRead(const char *theName, void *theOut, int theOffset, int theSize)
{
    char path[256];
    int file;

    gHostStatus |= 1;
    MakePath(path, theName);
    FlushCache(0);
    file = rxSysOpen(path, RX_O_RDONLY);
    if (file < 0) {
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHostStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    rxSysLseek(file, theOffset, 0);
    if (rxSysRead(file, theOut, theSize) <= 0) {
        rxSysClose(file);
        gHostStatus &= ~1;
        return RX_FILE_ERROR;
    }
    rxSysClose(file);
    FlushCache(0);
    gHostStatus &= ~1;
    return theSize;
}

int HostWrite(const char *theName, int theOffset, void *theData, int theSize)
{
    char path[256];
    int file;

    gHostStatus |= 1;
    MakePath(path, theName);
    FlushCache(0);
    file = rxSysOpen(path, RX_O_WRONLY);
    if (file < 0) {
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHostStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    rxSysLseek(file, theOffset, 0);
    if (rxSysWrite(file, theData, theSize) <= 0) {
        rxSysClose(file);
        gHostStatus &= ~1;
        return RX_FILE_ERROR;
    }
    rxSysClose(file);
    FlushCache(0);
    gHostStatus &= ~1;
    return theSize;
}

void MakePath(char *theOut, const char *theName)
{
    strcpy(theOut, gPrefix);
    strcpy(theOut + strlen(theOut), theName);
}

// GetDeviceName
const char *func_002467E8(void)
{
    return gPrefix;
}

void SetDeviceName(const char *theName)
{
    if (theName == 0) {
        strcpy(gPrefix, gPrefixDef);
    } else {
        strcpy(gPrefix, theName);
    }
}
