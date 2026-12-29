// The RX library's system layer (rxsys.c, rxdebug.c). Function and type names
// are the original ones (notes/RX.md); prototypes are ours, from the code.
#ifndef RX_RXSYS_H
#define RX_RXSYS_H

#include "sdk/sifrpc.h"

#ifdef __cplusplus
extern "C" {
#endif

// open flags (the SDK's SCE_RDONLY...)
#define RX_O_RDONLY 0x0001
#define RX_O_WRONLY 0x0002
#define RX_O_CREAT 0x0200
#define RX_O_TRUNC 0x0400
#define RX_O_NOWAIT 0x8000

#define RX_SEEK_SET 0
#define RX_SEEK_CUR 1
#define RX_SEEK_END 2

typedef int (*RXSysPrintFunc)(const char *theText);  // 0: printf prints nothing
typedef void *(*RXSysMallocFunc)(int theSize);
typedef void *(*RXSysReallocFunc)(void *thePtr, int theSize);
typedef void (*RXSysFreeFunc)(void *thePtr);

typedef struct RXSysRpc {           // a call waits for the one before it
    int m_sema;                     // +0x00
    sceSifClientData m_client __attribute__((aligned(64)));  // +0x40
} RXSysRpc;

// The game's heap, that the library calls through these (rxSysInit: a function
// that only complains).
extern RXSysMallocFunc g_rxMemAlloc;
extern RXSysMallocFunc D_002DBE90;
extern RXSysReallocFunc D_002DBE94;
extern RXSysFreeFunc g_rxMemFree;

RXSysMallocFunc rxSysSetMallocFunc(RXSysMallocFunc theFunc);  // these return the old one
RXSysMallocFunc rxSysSetMallocRFunc(RXSysMallocFunc theFunc);
RXSysReallocFunc rxSysSetReallocFunc(RXSysReallocFunc theFunc);
RXSysFreeFunc rxSysSetFreeFunc(RXSysFreeFunc theFunc);

void rxSysInit(void);
void rxSysTerm(void);
int rxSysIsModuleLoaded(const char *theName);
void rxSysAppendModuleName(const char *theName);
void rxSysUpdateCdMmode(void);
void rxSysRebootIop(const char *theImage);
int rxSysLoadIopModule(const char *theList);    // a module and its arguments in each line
int rxSysLoadIopconf(char *theOut, const char *theDir);
void rxSysCdInit(int theNoCheck);
void rxSysLoadIopModules(void);
void func_00240A70(int theDevice, int theEnable);
void rxSysScanBootDevice(void);
void rxSysLoadSystemFile(void);                 // system.ini
int rxSysGetIopRebooted(void);
void rxSysSetIopImageName(const char *theName);
void rxSysSetBootFileName(const char *theName);

// .ini files: `ident = text` in [sections]. Those of the text return its length.
int rxSysGetIniString(char *theOut, const char *theData, const char *theSection, const char *theIdent);
int rxSysGetIniIdentCount(const char *theData, const char *theSection);
int rxSysGetIniIdentString(char *theOut, const char *theData, const char *theSection, int theIndex);
int rxSysGetSystemString(char *theOut, const char *theSection, const char *theIdent);
int rxSysGetSystemIdentCount(const char *theSection);
int rxSysGetSystemIdentString(char *theOut, const char *theSection, int theIndex);

int rxSysGetMachineType(void);
int rxSysGetSceLibraryVersion(void);
int rxSysGetVideoMode(void);        // 0: NTSC, 1: PAL
int rxSysGetVSyncPerSecond(void);
const char *rxSysGetProductNumber(void);
int rxSysGetProductVersion(void);
int rxSysGetCountry(void);
int rxSysGetLanguage(void);
int rxSysGetWarningMode(void);
const char *rxSysGetBootDir(void);
const char *rxSysGetBootName(void);
int rxSysGetMemorySize(void);
const char *rxSysGetMCardName(void);

int rxSysRpcBind2(sceSifClientData *theClient, unsigned int theId);
int rxSysRpcOpen(RXSysRpc *theRpc, unsigned int theId);
void rxSysRpcClose(RXSysRpc *theRpc);
void rxSysRpcCall(RXSysRpc *theRpc, int theCommand, void *theSend, int theSendSize, void *theReceive,
                  int theReceiveSize);

void rxSysAddExceptionHandler(void);
void rxSysRemoveExceptionHandler(void);

void rxSysDevInit(void);
RXSysPrintFunc rxSysSetPrintFunc(RXSysPrintFunc theFunc);  // returns the old one
int rxSysGetBootDevice(void);       // a RX_FILE_DEVICE
int rxSysIsDeviceEnable(int theDevice);

int rxSysOpen(const char *theName, int theFlags);
int rxSysClose(int theFile);
int rxSysRead(int theFile, void *theOut, int theSize);
int rxSysWrite(int theFile, const void *theData, int theSize);
int rxSysLseek(int theFile, int theOffset, int theWhence);
int rxSysIoctl(int theFile, int theRequest, void *theArg);
void rxSysLockSif(void);
void rxSysUnlockSif(void);

// rxdebug.c: a text screen that shows what the game prints, and _exit's end
void rxSysMemDump(const unsigned char *theData, int theSize);
void rxSysMonVSync(void);
void rxSysMonClearLine(int theLine);
void rxSysMonScrollScreen(void);
void rxSysMonDrawScreen(void);
void rxSysMonNewLine(void);
void rxSysMonPutChar(char theChar);
int rxSysMonPrintFunc(const char *theText);
void rxSysMonSetDispMask(int theOn);
void rxSysMonClearScreen(void);
void rxSysMonSetWait(int theLineWait, int theCloseWait);  // in frames
unsigned int rxSysMonSetColor(unsigned int theColor);     // returns the old one
void rxSysExit(int theValue);
void rxSysMonOpen(void);
void rxSysMonClose(void);
void func_002433D8(void);
void func_002433E0(void);

#ifdef __cplusplus
}
#endif

#endif
