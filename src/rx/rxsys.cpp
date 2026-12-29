#include "include_asm.h"
#include "sdk/ctype.h"
#include "sdk/eekernel.h"
#include "sdk/libcdvd.h"
#include "sdk/libdev.h"
#include "sdk/libdma.h"
#include "sdk/libgraph.h"
#include "sdk/sifdev.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "rx/rxfile.h"
#include "rx/rxsys.h"
#include "rx/rxth.h"

// C .data/.bss: all of them are here; the function in asm, an interrupt handler, uses none.

#define MODULE_MAX 32
#define NAME_MAX 128
#define PRINT_MAX 0x1000
#define EXCEPTION_MAX 16

#define ROM_VERSION ((const char *)0x1FC00100)
#define ROM_DATE (*(int *)0x1FC00100)
#define ROM_MAKER ((const char *)0x1FC00108)

typedef struct RegisterName {       // a line of what ExceptionHandler prints
    const char *m_name;             // +0x00: 0: the end
    int m_first;                    // +0x04
    int m_count;                    // +0x08
    int m_unkC;                     // +0x0C
} RegisterName;

static RXSysPrintFunc gPrintFunc = 0;
static char gLibraryVersion[0x28] = "0300\0$RX_SCE_LIBRARY_VERSION:4";
static char gProductNumber[16] = "SCPS-00000";
static int gProductVersion = 100;
static int gCountry = 0;
static int gLanguage = 0;
static int gVideoMode = 0;
static int gWarningMode = 0;
static int gBootDevice = -1;
static int gSystemFile = 0;         // 1: system.ini is in gFileData
static int gIopRebooted = 0;
static int gRomDate = 0;
static int gPrintFile = -1;         // the host's file that printf writes to
static int gTtyp = 0;               // 1: printf has a module of the IOP instead
static char gBootDeviceName[NAME_MAX] = "";
static char gBootDir[NAME_MAX] = "";
static char gBootName[NAME_MAX] = "";
static const char *gCountryCodes[] = { "BI", "BA", "BE", "BI" };
static int gModuleCount = 0;
static const char *gVideoModeNames[] = { "NTSC", "PAL", 0 };
static const char *gCountryNames[] = { "JAPAN", "USA", "EUROPE", "ASIA", 0 };
static const char *gLanguageNames[] = {
    "JAPANESE", "ENGLISH", "GERMANY", "FRENCH", "ITALIAN", "SPANISH", "KOREAN", "CHINESE", 0
};
static const char *gWarningNames[] = { "NO", "YES", 0 };
static const char *gDeviceNames[] = { "HOST ", "CDROM", "MCARD", "HDD  " };
static int gPrintSize = 0;          // what waits in gPrintData

static char gMCardName[64];
static char gModuleNames[MODULE_MAX][32];
static int gDeviceEnable[RX_FILE_DEVICE_MAX];
static char gFileData[0x1000] __attribute__((aligned(64)));
static char gPrintData[PRINT_MAX] __attribute__((aligned(64)));
static struct {                     // a whole cache line: rxdebug's variables start at +0x40
    sceSifClientData m_client __attribute__((aligned(64)));
} gTtypClient;

static void SysSifInit(void);
static void SysSifTerm(void);
static void SysRpcInit(void);
static void SysRpcTerm(void);
static void AllocLockZone(void);
static void AllocUnlockZone(void);

static inline int IsCrlf(char theChar)
{
    return theChar == '\r' || theChar == '\n';
}

static inline int IsBlank(char theChar)
{
    return theChar == ' ' || theChar == '\t';
}

int rxSysDummyFunc(void)
{
    printf("rxSys:No Memory Allocate Func !\n");
    return 0;
}

RXSysMallocFunc rxSysSetMallocFunc(RXSysMallocFunc theFunc)
{
    RXSysMallocFunc old = g_rxMemAlloc;

    if (theFunc == 0) {
        g_rxMemAlloc = (RXSysMallocFunc)rxSysDummyFunc;
    } else {
        g_rxMemAlloc = theFunc;
    }
    return old;
}

RXSysMallocFunc rxSysSetMallocRFunc(RXSysMallocFunc theFunc)
{
    RXSysMallocFunc old = D_002DBE90;

    if (theFunc == 0) {
        D_002DBE90 = (RXSysMallocFunc)rxSysDummyFunc;
    } else {
        D_002DBE90 = theFunc;
    }
    return old;
}

RXSysReallocFunc rxSysSetReallocFunc(RXSysReallocFunc theFunc)
{
    RXSysReallocFunc old = D_002DBE94;

    if (theFunc == 0) {
        D_002DBE94 = (RXSysReallocFunc)rxSysDummyFunc;
    } else {
        D_002DBE94 = theFunc;
    }
    return old;
}

RXSysFreeFunc rxSysSetFreeFunc(RXSysFreeFunc theFunc)
{
    RXSysFreeFunc old = g_rxMemFree;

    if (theFunc == 0) {
        g_rxMemFree = (RXSysFreeFunc)rxSysDummyFunc;
    } else {
        g_rxMemFree = theFunc;
    }
    return old;
}

// how many characters are before the end of the line
int SearchCrlf(const char *theText)
{
    int count = 0;

    while (*theText != 0 && !IsCrlf(*theText)) {
        theText++;
        count++;
    }
    return count;
}

int SearchBlank(const char *theText)
{
    int count = 0;

    while (*theText != 0 && !IsBlank(*theText)) {
        theText++;
        count++;
    }
    return count;
}

const char *SkipCrlf(const char *theText)
{
    while (*theText != 0 && IsCrlf(*theText)) {
        theText++;
    }
    return theText;
}

const char *SkipBlank(const char *theText)
{
    while (*theText != 0 && IsBlank(*theText)) {
        theText++;
    }
    return theText;
}

void strcpyn(char *theOut, const char *theText, int theCount)
{
    int i;
    char c;

    for (i = 0; i < theCount; i++) {
        c = *theText++;
        if (c == 0) {
            break;
        }
        *theOut++ = c;
    }
    *theOut = 0;
}

void strcpynlower(char *theOut, const char *theText, int theCount)
{
    int i;
    char c;

    for (i = 0; i < theCount; i++) {
        c = *theText++;
        if (c == 0) {
            break;
        }
        if (c == '\\') {
            c = '/';
        }
        *theOut++ = tolower(c);
    }
    *theOut = 0;
}

int rxSysIsModuleLoaded(const char *theName)
{
    int i;
    char (*name)[32];

    if (theName == 0) {
        return 0;
    }
    name = gModuleNames;
    for (i = 0; i < gModuleCount; i++) {
        if (strcmp(theName, *name++) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *ExtractFileName(const char *theName)
{
    int i;

    for (i = strlen(theName) - 1; i >= 0; i--) {
        if (theName[i] == '/' || theName[i] == '\\' || theName[i] == ':' || theName[i] == ',') {
            break;
        }
    }
    return &theName[i] + 1;
}

const char *ExtractFileExt(const char *theName)
{
    int length;
    int i;

    theName = ExtractFileName(theName);
    length = strlen(theName);
    for (i = length - 1; i >= 0; i--) {
        if (theName[i] == '.') {
            break;
        }
    }
    if (i < 0) {
        return theName + length;
    }
    return &theName[i] + 1;
}

int CheckComment(const char *theLine)
{
    if (*theLine == 0 || *theLine == '-' || *theLine == '#') {
        return 1;
    }
    return 0;
}

int CheckSkipName(const char *theName)
{
    if (CheckComment(theName)) {
        return 1;
    }
    return rxSysIsModuleLoaded(ExtractFileName(theName)) != 0;
}

void rxSysAppendModuleName(const char *theName)
{
    if (gModuleCount < MODULE_MAX) {
        strcpynlower(gModuleNames[gModuleCount++], theName, 31);
    }
}

void AppendSkipModuleName(const char **theNames)
{
    while (*theNames != 0) {
        rxSysAppendModuleName(*theNames++);
    }
}

void rxSysUpdateCdMmode(void)
{
    int type = sceCdGetDiskType();

    if (type == SCECdPS2DVD || type == SCECdDVDV) {
        sceCdMmode(SCECdDVD);
    } else {
        sceCdMmode(SCECdCD);
    }
}

static char gIopImage[0x100] = "ioprp300.img";
static const char *gDefaultModules =    // nothing uses it
    "/usr/local/sce/iop/modules/sio2man.irx\n/usr/local/sce/iop/modules/padman.irx\n";
static const char *gSkipModules[] = { "sifcmd.irx", "fileio.irx", "cdvdman.irx", "cdvdfsv.irx", 0 };
static const char *gHostSkipModules[] = { "sio2man.irx", "padman.irx", "mcman.irx", "mcserv.irx", 0 };
static const char *gUsbSkipModules[] = { "usbd.irx", 0 };

void rxSysRebootIop(const char *theImage)
{
    if (gBootDevice == RX_FILE_DEVICE_CDROM) {
        printf("Iop Rebooting : %s\n", theImage);
        rxSysUpdateCdMmode();
        while (rxSifRebootIop(theImage) == 0) {
        }
        if (0) {        // the game keeps these texts and has no code that prints them
            printf("\n****************************\n");
            printf("***   Can't Reboot IOP   ***\n");
            printf("****************************\n\n");
        }
        sceSifInitRpc(0);
        sceSifInitIopHeap();
        while (sceCdInit(0) == 0) {
        }
        rxSysUpdateCdMmode();
        sceFsReset();
        gIopRebooted = 1;
    } else {
        printf("Skip Iop Reboot: %s\n", theImage);
    }
}

int rxSysLoadIopModule(const char *theList)
{
    char name[0x100];
    char argData[0x400];
    char line[0x200];
    const char *args;
    const char *text;
    int argSize;
    int length;
    const char *ext;

    while (*theList != 0) {
        theList = SkipBlank(theList);
        length = SearchCrlf(theList);
        strcpyn(line, theList, length);
        theList = SkipCrlf(theList + length);
        if (CheckComment(line)) {
            continue;
        }
        name[0] = 0;
        argData[0] = 0;
        argSize = 0;
        text = line;
        length = SearchBlank(text);
        strcpynlower(name, text, length);
        text = SkipBlank(text + length);
        while (*text != 0) {
            length = SearchBlank(text);
            strcpyn(argData + argSize, text, length);
            argSize += length + 1;
            text = SkipBlank(text + length);
        }
        args = argSize > 0 ? argData : 0;
        if (CheckSkipName(name)) {
            continue;
        }
        ext = ExtractFileExt(name);
        if (strcmp("irx", ext) == 0) {
            rxSysAppendModuleName(ExtractFileName(name));
            while (rxSifLoadModule(name, argSize, args) == 0) {
            }
        } else if (strcmp("img", ext) != 0) {
            printf("Illigal Module Name:%s\n", name);
        }
    }
    return 1;
}

static inline void AppendName(char *theOut, const char *theName)
{
    strcpy(theOut + strlen(theOut), theName);
}

int rxSysLoadIopconf(char *theOut, const char *theDir)
{
    char name[0x100];
    int size;

    if (gIopRebooted == 0) {
        strcpy(name, theDir);
        AppendName(name, gIopImage);
        rxSysRebootIop(name);
    }
    size = rxSifLoadFile("iopconf.cnf", theOut);
    if (size <= 0) {
        return 0;
    }
    theOut[size] = 0;
    return 1;
}

void rxSysCdInit(int theNoCheck)
{
    int mode = theNoCheck != 0;

    printf("initializing CD (%d) ...\n", mode);
    while (sceCdInit(mode) == 0) {
    }
    printf("complete\n");
    gDeviceEnable[RX_FILE_DEVICE_CDROM] = 1;
}

void rxSysLoadIopModules(void)
{
    char *data = gFileData;

    gIopRebooted = 0;
    gModuleCount = 0;
    AppendSkipModuleName(gSkipModules);
    if (gBootDeviceName[0] != 0) {
        AppendSkipModuleName(gHostSkipModules);
        if (gBootDeviceName[0] == 'a') {
            AppendSkipModuleName(gUsbSkipModules);
        }
    }
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    if (gBootDevice == RX_FILE_DEVICE_CDROM) {
        rxSysCdInit(0);
    }
    printf("IOP Modules Load Start\n");
    rxFileChgDir(0);
    if (gBootDevice == RX_FILE_DEVICE_CDROM) {
        while (rxSysLoadIopconf(data, "modules/") == 0) {
        }
        while (rxSysLoadIopModule(data) == 0) {
        }
    } else if (rxSysLoadIopconf(data, "modules/") == 0 || rxSysLoadIopModule(data) == 0) {
        rxFileChgDir("/usr/local/sce/iop/modules/");
        if (rxSysLoadIopconf(data, "") == 0 || rxSysLoadIopModule(data) == 0) {
            rxFileChgDir(0);
            printf("IOP Modules Load Failed\n");
            exit(1);
        }
    }
    rxFileChgDir(0);
    if (gBootDevice != RX_FILE_DEVICE_CDROM && rxSysIsModuleLoaded("cdvdman.irx")) {
        rxSysCdInit(1);
    }
    if (rxSysIsModuleLoaded("mcman.irx")) {
        gDeviceEnable[RX_FILE_DEVICE_MEMCARD] = 1;
    }
    printf("IOP Modules Load End\n");
}

void func_00240A70(int theDevice, int theEnable)
{
    gDeviceEnable[theDevice] = theEnable;
}

int rxSysIsDeviceEnable(int theDevice)
{
    if (theDevice < 0) {
        theDevice = gBootDevice;
    }
    return gDeviceEnable[theDevice];
}

int rxSysGetBootDevice(void)
{
    return gBootDevice;
}

// without rxSysSetBootFileName: a development machine (128 MB) has the host
void rxSysScanBootDevice(void)
{
    if (gBootDevice >= 0) {
        gDeviceEnable[gBootDevice] = 1;
    } else if (GetMemorySize() <= 0x2000000) {
        gBootDevice = RX_FILE_DEVICE_CDROM;
        gDeviceEnable[RX_FILE_DEVICE_CDROM] = 1;
    } else {
        gDeviceEnable[RX_FILE_DEVICE_HOST] = 1;
        gBootDevice = RX_FILE_DEVICE_HOST;
    }
}

int strsearch(const char *theText, const char **theNames)
{
    int i = 0;

    while (*theNames != 0) {
        if (strcmp(theText, *theNames) == 0) {
            return i;
        }
        theNames++;
        i++;
    }
    return -1;
}

void rxSysLoadSystemFile(void)
{
    char text[32];
    int size;
    int index;

    gSystemFile = 0;
    size = rxSifLoadFile("system.ini", gFileData);
    if (size <= 0) {
        return;
    }
    gFileData[size] = 0;
    gSystemFile = 1;
    if (rxSysGetSystemString(gProductNumber, "SYSTEM", "NUMBER")) {
        printf(" Number  :%s\n", gProductNumber);
    }
    if (rxSysGetSystemString(text, "SYSTEM", "VERSION")) {
        gProductVersion = atoi(text);
        printf(" Version :%d\n", gProductVersion);
    }
    if (rxSysGetSystemString(text, "SYSTEM", "VMODE")) {
        index = strsearch(text, gVideoModeNames);
        if (index >= 0) {
            gVideoMode = index;
            printf(" VMode   :%s\n", gVideoModeNames[index]);
        }
    }
    if (rxSysGetSystemString(text, "SYSTEM", "COUNTRY")) {
        index = strsearch(text, gCountryNames);
        if (index >= 0) {
            gCountry = index;
            printf(" Country :%s\n", gCountryNames[index]);
        }
    }
    if (rxSysGetSystemString(text, "SYSTEM", "LANGUAGE")) {
        index = strsearch(text, gLanguageNames);
        if (index >= 0) {
            gLanguage = index;
            printf(" Language:%s\n", gLanguageNames[index]);
        }
    }
    if (rxSysGetSystemString(text, "SYSTEM", "WARNING")) {
        index = strsearch(text, gWarningNames);
        if (index >= 0) {
            gWarningMode = index;
            printf(" Warning :%s\n", gWarningNames[index]);
        }
    }
}

static int gDevInit = 0;

void rxSysDevInit(void)
{
    if (gDevInit != 0) {
        return;
    }
    gDevInit = 1;
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVif1Reset();
    sceDevVu1Reset();
    sceGsResetPath();
    sceDmaReset(1);
    rxSysThInit();
    SysSifInit();
}

void ScanRomVersion(void)
{
    const char *maker = "Sony Computer Entertainment Inc.";

    if (strncmp(ROM_MAKER, maker, strlen(maker)) == 0) {
        gRomDate = ROM_DATE;
    }
}

void rxSysInit(void)
{
    int i;

    gLibraryVersion[0] = '0';
    rxSysDevInit();
    gRomDate = 0;
    ScanRomVersion();
    rxSysSetMallocFunc(0);
    rxSysSetMallocRFunc(0);
    rxSysSetReallocFunc(0);
    rxSysSetFreeFunc(0);
    for (i = 0; i < RX_FILE_DEVICE_MAX; i++) {
        gDeviceEnable[i] = 0;
    }
    rxSysScanBootDevice();
    printf("BootDevice = %d\n", gBootDevice);
    printf("Rom Date = %04X/%02X/%02X\n", gRomDate >> 16, (gRomDate >> 8) & 0xFF, gRomDate & 0xFF);
    func_002433D8();
    rxFileInit();
    if (gBootDeviceName[0] != 0) {
        rxFileSetDeviceName(gBootDevice, gBootDeviceName);
    }
    rxFileSetThreadDevice(RX_THREAD_MAIN, gBootDevice);
    rxFileSetThreadDevice(RX_THREAD_BG, gBootDevice);
    rxFileSetRootDir(gBootDir);
    rxSysLoadIopModules();
    for (i = 0; i < RX_FILE_DEVICE_MAX; i++) {
        printf("Device[%s] %s\n", gDeviceNames[i], gDeviceEnable[i] ? "OK" : "--");
    }
    rxSysLoadSystemFile();
    strcpy(gMCardName, gCountryCodes[rxSysGetCountry()]);
    AppendName(gMCardName, rxSysGetProductNumber());
    SysRpcInit();
}

const char *SearchSection(const char *theData, const char *theSection)
{
    int length;
    int i;

    if (theSection == 0) {
        return theData;
    }
    length = strlen(theSection);
    while (*theData != 0) {
        if (*theData == '[') {
            theData++;
            for (i = 0; i < length; i++) {
                if (*theData++ != theSection[i]) {
                    break;
                }
            }
            if (i == length && *theData == ']') {
                return SkipCrlf(theData + SearchCrlf(theData));
            }
        }
        theData = SkipCrlf(theData + SearchCrlf(theData));
    }
    return 0;
}

// The text up to the '='; returns where that is.
const char *GetIdentString(char *theOut, const char *theData)
{
    int length = 0;

    theOut[0] = 0;
    for (;;) {      // while (1) compiles to another loop
        if (*theData == 0) {
            return theData;
        } else if (IsCrlf(*theData)) {
            return theData;
        } else if (*theData == '=') {
            break;
        } else {
            theOut[length++] = *theData++;
            theOut[length] = 0;
        }
    }
    while (length > 0 && IsBlank(theOut[length - 1])) {
        length--;
    }
    theOut[length] = 0;
    return theData;
}

const char *SearchIdent(const char *theData, const char *theIdent)
{
    char ident[0x100];
    int length = strlen(theIdent);
    int i;

    while (1) {
        theData = SkipBlank(theData);
        if (*theData == 0 || *theData == '[') {
            break;
        }
        if (*theData != '#' && !IsCrlf(*theData)) {
            theData = GetIdentString(ident, theData);
            if (strlen(ident) == length) {
                for (i = 0; i < length; i++) {
                    if (ident[i] != theIdent[i]) {
                        break;
                    }
                }
                if (i == length) {
                    return SkipBlank(SkipBlank(theData) + 1);
                }
            }
        }
        theData = SkipCrlf(theData + SearchCrlf(theData));
    }
    return 0;
}

int rxSysGetIniString(char *theOut, const char *theData, const char *theSection, const char *theIdent)
{
    int length;

    *theOut = 0;
    theData = SearchSection(theData, theSection);
    if (theData == 0) {
        return 0;
    }
    theData = SearchIdent(theData, theIdent);
    if (theData == 0) {
        return 0;
    }
    length = 0;
    for (; *theData != 0 && !IsCrlf(*theData); theData++, length++) {
        if (*theData == '\\' && IsCrlf(theData[1])) {
again:
            theData = SkipCrlf(theData + 1);
            if (*theData == '#') {
                while (*theData != 0 && !IsCrlf(*theData)) {
                    theData++;
                }
                if (*theData == 0) {
                    break;
                }
                goto again;
            }
            if (*theData != ' ' && *theData != '\t') {
                break;
            }
        }
        *theOut++ = *theData;
    }
    *theOut = 0;
    return length;
}

int GetIdentCount(const char *theData)
{
    int count = 0;

    while (1) {
        theData = SkipBlank(theData);
        if (*theData == 0 || *theData == '[') {
            break;
        }
        if (*theData != '#' && !IsCrlf(*theData)) {
            count++;
        }
        theData = SkipCrlf(theData + SearchCrlf(theData));
    }
    return count;
}

int GetIdent(char *theOut, const char *theData, int theIndex)
{
    int count = 0;

    *theOut = 0;
    while (1) {
        theData = SkipBlank(theData);
        if (*theData == 0 || *theData == '[') {
            break;
        }
        if (*theData != '#' && !IsCrlf(*theData)) {
            if (count == theIndex) {
                GetIdentString(theOut, theData);
                return strlen(theOut);
            }
            count++;
        }
        theData = SkipCrlf(theData + SearchCrlf(theData));
    }
    return 0;
}

int rxSysGetIniIdentCount(const char *theData, const char *theSection)
{
    theData = SearchSection(theData, theSection);
    if (theData == 0) {
        return 0;
    }
    return GetIdentCount(theData);
}

int rxSysGetIniIdentString(char *theOut, const char *theData, const char *theSection, int theIndex)
{
    theData = SearchSection(theData, theSection);
    if (theData == 0) {
        return 0;
    }
    return GetIdent(theOut, theData, theIndex);
}

int rxSysGetSystemString(char *theOut, const char *theSection, const char *theIdent)
{
    if (gSystemFile == 0) {
        return 0;
    }
    return rxSysGetIniString(theOut, gFileData, theSection, theIdent);
}

int rxSysGetSystemIdentCount(const char *theSection)
{
    if (gSystemFile == 0) {
        return 0;
    }
    return rxSysGetIniIdentCount(gFileData, theSection);
}

int rxSysGetSystemIdentString(char *theOut, const char *theSection, int theIndex)
{
    if (gSystemFile == 0) {
        return 0;
    }
    return rxSysGetIniIdentString(theOut, gFileData, theSection, theIndex);
}

int rxSysRpcBind2(sceSifClientData *theClient, unsigned int theId)
{
    int i;
    int j;

    printf("rxsys: binding IOP module %08X ...\n", theId);
    for (i = 0; i < 10; i++) {
        theClient->serve = 0;
        if (sceSifBindRpc(theClient, theId, 0) < 0) {
            break;
        }
        for (j = 0; j < 10000; j++) {
        }
        if (theClient->serve != 0) {
            break;
        }
    }
    FlushCache(0);
    if (theClient->serve != 0) {
        printf("rxsys : binding completed\n");
        return 1;
    }
    printf("rxsys : bind error\n");
    return 0;
}

void TtypRpcInit(void)
{
    sceSifInitRpc(0);
    if (rxSysRpcBind2(&gTtypClient.m_client, 0x80000220)) {
        gTtyp = 1;
    }
}

void TtypPrint(char *theText, int theSize)
{
    sceSifCallRpc(&gTtypClient.m_client, 0x10, SIF_RPCM_NOWAIT, theText, theSize, 0, 0, 0, 0);
    while (sceSifCheckStatRpc(&gTtypClient.m_client)) {
    }
}

void tcpPrintInit(void)
{
    char name[NAME_MAX];

    if (gBootDeviceName[0] != 0) {
        TtypRpcInit();
        if (gTtyp == 0) {
            strcpy(name, gBootDeviceName);
            AppendName(name, ">");
            gPrintFile = rxSysOpen(name, RX_O_WRONLY);
        }
    }
}

void tcpPrintTerm(void)
{
    if (gPrintFile >= 0) {
        rxSysClose(gPrintFile);
        gPrintFile = -1;
    }
    gTtyp = 0;
}

void rxSysTerm(void)
{
    tcpPrintTerm();
    SysRpcTerm();
    rxFileTerm();
    func_002433E0();
    SysSifTerm();
    rxSysThTerm();
    rxSysRemoveExceptionHandler();
}

int rxSysGetIopRebooted(void)
{
    return gIopRebooted;
}

void rxSysSetIopImageName(const char *theName)
{
    strcpy(gIopImage, theName);
}

int rxSysGetMachineType(void)
{
    return 1;
}

int rxSysGetSceLibraryVersion(void)
{
    return 300;
}

int rxSysGetVideoMode(void)
{
    return gVideoMode;
}

int rxSysGetVSyncPerSecond(void)
{
    return rxSysGetVideoMode() == 0 ? 60 : 50;
}

const char *rxSysGetProductNumber(void)
{
    return gProductNumber;
}

int rxSysGetProductVersion(void)
{
    return gProductVersion;
}

int rxSysGetCountry(void)
{
    return gCountry;
}

int rxSysGetLanguage(void)
{
    return gLanguage;
}

int rxSysGetWarningMode(void)
{
    return gWarningMode;
}

const char *rxSysGetBootDir(void)
{
    return gBootDir;
}

const char *rxSysGetBootName(void)
{
    return gBootName;
}

int rxSysGetMemorySize(void)
{
    return GetMemorySize();
}

int IsCdFileName(const char *theName)
{
    int length = strlen(theName);

    if (strncmp(theName, "cdrom0:", 7) == 0) {
        return 1;
    }
    return length >= 3 && theName[length - 1] == '1' && theName[length - 2] == ';';
}

const char *SkipDriveName(const char *theName)
{
    const char *name;

    if (theName[1] == ':') {
        return ExtractFileName(theName);
    }
    if (gBootDevice == RX_FILE_DEVICE_HOST) {
        for (name = theName; *name != 0; name++) {
            if (*name == ',') {
                return name + 1;
            }
        }
    }
    for (name = theName; *name != 0; name++) {
        if (*name == ':') {
            return name + 1;
        }
    }
    return theName;
}

void rxSysSetBootFileName(const char *theName)
{
    const char *name;

    int length;

    if (theName == 0) {
        return;
    }
    rxSysDevInit();
    gBootDevice = IsCdFileName(theName) != 0;
    name = SkipDriveName(theName);
    length = name - theName;
    if (theName[1] == ':') {
        length = 0;
    }
    if (gBootDevice != RX_FILE_DEVICE_CDROM) {
        strcpynlower(gBootDeviceName, theName, length);
        if (strcmp(gBootDeviceName, "host0:") == 0) {
            gBootDeviceName[0] = 0;
        }
        tcpPrintInit();
    }
    printf("BootDev = %s\n", gBootDeviceName);
    theName = name;
    name = ExtractFileName(theName);
    length = name - theName;
    strcpynlower(gBootDir, theName, length);
    printf("BootDir = %s\n", gBootDir);
    name = ExtractFileName(theName);
    length = strlen(name);
    if (length >= 3 && name[length - 1] == '1' && name[length - 2] == ';') {
        length -= 2;
    }
    strcpynlower(gBootName, name, length);
    printf("BootName = %s\n", gBootName);
}

const char *rxSysGetMCardName(void)
{
    return gMCardName;
}

RXSysPrintFunc rxSysSetPrintFunc(RXSysPrintFunc theFunc)
{
    RXSysPrintFunc old = gPrintFunc;

    gPrintFunc = theFunc;
    return old;
}

int AllocSyncFunc(RXThWakeupArgs *theArgs)
{
    return 1;
}

int IsTcpPrint(void)
{
    return gTtyp || gPrintFile >= 0;
}

int printf(const char *theFormat, ...)
{
    char text[0x400];
    va_list args;
    int locked = 0;
    int result;

    rxSysDevInit();
    if (gTtyp == 0 && gPrintFile >= 0) {
        locked = func_00249D48();
        if (gPrintFile >= 0 && locked == 0) {
            AllocLockZone();
        }
    }
    func_0024A8C8();
    result = 1;
    va_start(args, theFormat);
    vsprintf(text, theFormat, args);
    va_end(args);
    if (gPrintFunc != 0) {
        result = gPrintFunc(text);
    }
    if (result != 0) {
        result = strlen(text);
        if (!IsTcpPrint()) {
            scePrintf(text);
        } else {
            if (gPrintSize + result < PRINT_MAX) {
                strcpy(gPrintData + gPrintSize, text);
                gPrintSize += result;
            }
            if (gPrintSize > 0) {
                FlushCache(0);
                if (gTtyp != 0) {
                    TtypPrint(gPrintData, gPrintSize + 1);
                    gPrintSize = 0;
                } else if (locked == 0) {
                    sceWrite(gPrintFile, gPrintData, gPrintSize + 1);
                    gPrintSize = 0;
                }
            }
        }
    }
    func_0024A958();
    if (gTtyp == 0 && gPrintFile >= 0 && locked == 0) {
        AllocUnlockZone();
    }
    return result;
}

static void SysRpcInit(void)
{
}

static void SysRpcTerm(void)
{
}

static int CreateSemaDirect(int theMaxCount, int theInitCount)
{
    struct SemaParam param;

    param.maxCount = theMaxCount;
    param.initCount = theInitCount;
    return CreateSema(&param);
}

int rxSysRpcOpen(RXSysRpc *theRpc, unsigned int theId)
{
    int i;

    theRpc->m_sema = CreateSemaDirect(1, 1);
    printf("rxsys : binding IOP module %08X ...\n", theId);
    while (1) {
        if (sceSifBindRpc(&theRpc->m_client, theId, 0) < 0) {
            printf("rxsys : bind error '%08X'\n", theId);
            return 0;
        }
        for (i = 0; i < 10000; i++) {
        }
        if (theRpc->m_client.serve != 0) {
            break;
        }
    }
    FlushCache(0);
    printf("rxsys : binding completed\n");
    return 1;
}

void rxSysRpcClose(RXSysRpc *theRpc)
{
    if (theRpc->m_sema >= 0) {
        DeleteSema(theRpc->m_sema);
        theRpc->m_sema = -1;
    }
}

void RpcCallFinishedCallback(void *theRpc);

void rxSysRpcCall(RXSysRpc *theRpc, int theCommand, void *theSend, int theSendSize, void *theReceive,
                  int theReceiveSize)
{
    func_0024A8C8();
    WaitSema(theRpc->m_sema);
    FlushCache(0);
    sceSifCallRpc(&theRpc->m_client, theCommand, SIF_RPCM_NOWAIT, theSend, theSendSize, theReceive,
                  theReceiveSize, RpcCallFinishedCallback, theRpc);
    func_0024A958();
    while (sceSifCheckStatRpc(&theRpc->m_client) == 1) {
    }
    FlushCache(0);
}

// NON_MATCHING: the bytes are the same, but ExitHandler() is inline assembly (CLAUDE.md).
#ifdef NON_MATCHING
void RpcCallFinishedCallback(void *theRpc)
{
    iSignalSema(((RXSysRpc *)theRpc)->m_sema);
    ExitHandler();
}
#else
INCLUDE_ASM("asm/nonmatchings/rx/rxsys", RpcCallFinishedCallback);
#endif

static int gSifSemaP = -1;
static int gSifSema = -1;

static void SysSifInit(void)
{
    gSifSema = CreateSemaDirect(1, 1);
    gSifSemaP = CreateSemaDirect(1, 1);
}

static void SysSifTerm(void)
{
    DeleteSema(gSifSemaP);
    DeleteSema(gSifSema);
}

static void AllocLockZone(void)
{
    while (PollSema(gSifSema) == -1) {
        rxThSetWakeupFunc(AllocSyncFunc, 0, 0, 0);
        rxThSleep();
    }
}

static void AllocUnlockZone(void)
{
    SignalSema(gSifSema);
}

void AllocLockZoneP(void)
{
    while (PollSema(gSifSemaP) == -1) {
        rxThSetWakeupFunc(AllocSyncFunc, 0, 0, 0);
        rxThSleep();
    }
}

void AllocUnlockZoneP(void)
{
    SignalSema(gSifSemaP);
}

void UpdateCdMmode(const char *theName)
{
    if (IsCdFileName(theName)) {
        rxSysUpdateCdMmode();
    }
}

int rxSysOpen(const char *theName, int theFlags)
{
    int result;

    AllocLockZone();
    UpdateCdMmode(theName);
    result = sceOpen(theName, theFlags);
    AllocUnlockZone();
    return result;
}

int rxSysClose(int theFile)
{
    int result;

    AllocLockZone();
    result = sceClose(theFile);
    AllocUnlockZone();
    return result;
}

int rxSysRead(int theFile, void *theOut, int theSize)
{
    int result;

    AllocLockZone();
    result = sceRead(theFile, theOut, theSize);
    AllocUnlockZone();
    return result;
}

int rxSysWrite(int theFile, const void *theData, int theSize)
{
    int result;

    AllocLockZone();
    result = sceWrite(theFile, theData, theSize);
    AllocUnlockZone();
    return result;
}

int rxSysLseek(int theFile, int theOffset, int theWhence)
{
    int result;

    AllocLockZone();
    result = sceLseek(theFile, theOffset, theWhence);
    AllocUnlockZone();
    return result;
}

int rxSysIoctl(int theFile, int theRequest, void *theArg)
{
    int result;

    AllocLockZone();
    result = sceIoctl(theFile, theRequest, theArg);
    AllocUnlockZone();
    return result;
}

void rxSysLockSif(void)
{
    AllocLockZone();
}

void rxSysUnlockSif(void)
{
    AllocUnlockZone();
}

static RegisterName gRegisterNames[] = {
    { "\nat/v0-1    ", 1, 3 },
    { "\na0-3       ", 4, 4 },
    { "\nt0-3       ", 8, 4 },
    { "\nt4-9       ", 12, 4 },
    { "", 24, 2 },
    { "\ns0-8       ", 16, 4 },
    { "\ns4-7/k0-1  ", 20, 4 },
    { "", 26, 2 },
    { "\ngp/sp/fp/ra", 28, 4 },
    { 0 }
};
static int gExceptionUnk = 0;       // only written
static int gInException = 0;
static void *gOldHandlers[EXCEPTION_MAX] = { 0 };
static int gHandlerAdded = 0;

RXSysMallocFunc g_rxMemAlloc = 0;     // malloc
RXSysMallocFunc D_002DBE90 = 0;     // malloc, too
RXSysReallocFunc D_002DBE94 = 0;    // realloc
RXSysFreeFunc g_rxMemFree = 0;       // free

static void ExceptionHandler(unsigned int theStatus, unsigned int theCause, unsigned int theEpc,
                             unsigned int theBadVAddr, unsigned int theBadPAddr, u_long128 *theRegisters)
{
    int i;
    int j;
    int *stack;

    if (gInException != 0) {
        return;
    }
    gInException = 1;
    gExceptionUnk = 1;
    func_0025E300(2);
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVif1Reset();
    sceDevVu1Reset();
    sceGsResetPath();
    sceDmaReset(1);
    rxSysMonOpen();
    printf("epc     = %08x  status  = %08x  cause   = %08x\n", theEpc, theStatus, theCause);
    printf("badvadr = %08x  badpadr = %08x\n", theBadVAddr, theBadPAddr);
    for (i = 0; gRegisterNames[i].m_name != 0; i++) {
        printf("%s", gRegisterNames[i].m_name);
        for (j = 0; j < gRegisterNames[i].m_count; j++) {
            printf(" %08x", theRegisters[gRegisterNames[i].m_first + j]);
        }
    }
    printf("\n\n");
    stack = *(int **)&theRegisters[29];
    for (i = 0; i < 14; i++) {
        if ((int)stack > 0xFFFFF && (int)stack <= rxSysGetMemorySize() - 17) {
            printf("%08x: %08x %08x %08x %08x\n", stack, stack[0], stack[1], stack[2], stack[3]);
        }
        stack += 4;
    }
    while (1) {
    }
}

void rxSysAddExceptionHandler(void)
{
    int i;

    if (gHandlerAdded != 0) {
        return;
    }
    gHandlerAdded = 1;
    for (i = 1; i < 8; i++) {
        gOldHandlers[i] = SetDebugHandler(i, (void *)ExceptionHandler);
    }
    for (i = 10; i < 14; i++) {
        gOldHandlers[i] = SetDebugHandler(i, (void *)ExceptionHandler);
    }
}

void rxSysRemoveExceptionHandler(void)
{
    int i;

    if (gHandlerAdded == 0) {
        return;
    }
    gHandlerAdded = 0;
    for (i = 1; i < 8; i++) {
        SetDebugHandler(i, gOldHandlers[i]);
    }
    for (i = 10; i < 14; i++) {
        SetDebugHandler(i, gOldHandlers[i]);
    }
}
