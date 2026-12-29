#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/filelocal.h"
#include "rx/rxfile.h"
#include "rx/rxsys.h"

static const char *gPrefixDef = "host0:";
static volatile int gHddStatus = 0;     // bit 0: busy
static char gPrefix[256];

void HddDetectIOError(const char *theName, int theError);
void HddMakeSifPath(char *theOut, const char *theName);
int HddSetStatus(int theKind, int theValue);
int HddGetStatus(int theKind);
int HddGetSize(const char *theName);
int HddCreate(const char *theName, int theKeep);
int HddRead(const char *theName, void *theOut, int theOffset, int theSize);
int HddWrite(const char *theName, int theOffset, void *theData, int theSize);
void func_002485C0(char *theOut, const char *theName);
const char *func_00248608(void);
void func_00248618(const char *theName);

void _FileDeviceHddInit(FileDeviceProc *theProc)
{
    theProc->m_makeSifPath = HddMakeSifPath;
    theProc->m_setStatus = HddSetStatus;
    theProc->m_getStatus = HddGetStatus;
    theProc->m_getSize = HddGetSize;
    theProc->m_create = HddCreate;
    theProc->m_read = HddRead;
    theProc->m_write = HddWrite;
    theProc->m_getDeviceName = func_00248608;
    theProc->m_setDeviceName = func_00248618;
    func_00248618(0);
}

void _FileDeviceHddTerm(void)
{
}

// Leaves the hard disk (its override device, rxFileSetOverrideDevice) when
// theError says that it failed.
void HddDetectIOError(const char *theName, int theError)
{
    // -5: EIO, -6: ENXIO, -19: ENODEV
    if (theError < -4 && (theError >= -6 || theError == (int)0xFFFF0005 || theError == -19)) {
        if (D_002DC1B0) {
            printf("rxFile: occured I/O error (%d), RX_FILE_DEVICE_HDD.\n", theError);
        }
        rxFileSetOverrideDevice(RX_FILE_DEVICE_HDD, rxFileRefOverrideDevice(RX_FILE_DEVICE_HDD));
        if (rxFileGetHddIOErrorCallback() != 0) {
            rxFileGetHddIOErrorCallback()(theName, theError);
        }
    }
}

// HddMakeSifPath
void HddMakeSifPath(char *theOut, const char *theName)
{
    func_002485C0(theOut, theName);
}

// HddSetStatus
int HddSetStatus(int theKind, int theValue)
{
    return 0;
}

// HddGetStatus
int HddGetStatus(int theKind)
{
    if (theKind == 1) {
        return gHddStatus & 1;
    }
    return 0;
}

int HddGetSize(const char *theName)
{
    char path[256];
    int file;
    int size;

    gHddStatus |= 1;
    func_002485C0(path, theName);
    file = rxSysOpen(path, RX_O_RDONLY);
    if (file < 0) {
        HddDetectIOError(theName, file);
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHddStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    size = rxSysLseek(file, 0, 2);
    rxSysClose(file);
    gHddStatus &= ~1;
    return size;
}

int HddCreate(const char *theName, int theKeep)
{
    char path[256];
    int file;

    gHddStatus |= 1;
    func_002485C0(path, theName);
    file = rxSysOpen(path, theKeep ? RX_O_WRONLY | RX_O_CREAT | RX_O_TRUNC : RX_O_WRONLY | RX_O_CREAT);
    if (file < 0) {
        HddDetectIOError(theName, file);
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHddStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    rxSysClose(file);
    gHddStatus &= ~1;
    return 1;
}

int HddRead(const char *theName, void *theOut, int theOffset, int theSize)
{
    char path[256];
    int file;
    int result;

    gHddStatus |= 1;
    func_002485C0(path, theName);
    FlushCache(0);
    file = rxSysOpen(path, RX_O_RDONLY);
    if (file < 0) {
        HddDetectIOError(theName, file);
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHddStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    rxSysLseek(file, theOffset, 0);
    result = rxSysRead(file, theOut, theSize);
    if (result <= 0) {
        rxSysClose(file);
        HddDetectIOError(theName, result);
        gHddStatus &= ~1;
        return RX_FILE_ERROR;
    }
    rxSysClose(file);
    FlushCache(0);
    gHddStatus &= ~1;
    return theSize;
}

int HddWrite(const char *theName, int theOffset, void *theData, int theSize)
{
    char path[256];
    int file;
    int result;

    gHddStatus |= 1;
    func_002485C0(path, theName);
    FlushCache(0);
    file = rxSysOpen(path, RX_O_WRONLY);
    if (file < 0) {
        HddDetectIOError(theName, file);
        if (D_002DC1B0) {
            printf("rxfile : failed to open file '%s'\n", path);
        }
        gHddStatus &= ~1;
        return RX_FILE_NOT_FOUND;
    }
    rxSysLseek(file, theOffset, 0);
    result = rxSysWrite(file, theData, theSize);
    if (result <= 0) {
        rxSysClose(file);
        HddDetectIOError(theName, result);
        gHddStatus &= ~1;
        return RX_FILE_ERROR;
    }
    rxSysClose(file);
    FlushCache(0);
    gHddStatus &= ~1;
    return theSize;
}

void func_002485C0(char *theOut, const char *theName)
{
    strcpy(theOut, gPrefix);
    strcpy(theOut + strlen(theOut), theName);
}

// GetDeviceName
const char *func_00248608(void)
{
    return gPrefix;
}

void func_00248618(const char *theName)
{
    if (theName == 0) {
        strcpy(gPrefix, gPrefixDef);
    } else {
        strcpy(gPrefix, theName);
    }
}
