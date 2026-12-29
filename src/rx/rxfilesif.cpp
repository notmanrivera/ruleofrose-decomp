#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "rx/filelocal.h"
#include "rx/rxfile.h"
#include "rx/rxsys.h"

// The name the IOP knows: the current device's prefix, its folders and theName
int rxSifMakePath(char *theOut, const char *theName)
{
    char path[256];
    FileDeviceProc *proc;

    if (theName == 0) {
        return 0;
    }
    proc = _FileDeviceGetProc(_FileGetDevice());
    path[0] = 0;
    if (*_FileGetDir(_FileGetDevice()) != '/' && *theName != '/') {
        strcpy(path, _FileGetRootDir(_FileGetDevice()));
    }
    if (*theName != '/') {
        const char *dir = _FileGetDir(_FileGetDevice());

        strcpy(path + strlen(path), dir);
    }
    strcpy(path + strlen(path), theName);
    if (proc->m_makeSifPath == 0) {
        return 0;
    }
    proc->m_makeSifPath(theOut, path);
    FlushCache(0);
    return 1;
}

int rxSifLoadExec(const char *theName, int theArgCount, char **theArgs)
{
    char path[256];
    int file;
    int i;

    if (rxSifMakePath(path, theName) == 0) {
        return RX_FILE_NOT_FOUND;
    }
    file = rxSysOpen(path, RX_O_RDONLY);
    if (file < 0) {
        if (D_002DC1B0) {
            printf("rxfile : Failed to open file '%s'\n", path);
        }
        return RX_FILE_NOT_FOUND;
    }
    rxSysClose(file);
    printf("LoadExecPS2:%s\n", path);
    printf("argc = %d\n", theArgCount);
    for (i = 0; i < theArgCount; i++) {
        printf("argv[%d] =%s\n", i, theArgs[i]);
    }
    sceSifExitCmd();
    LoadExecPS2(path, theArgCount, theArgs);
    return RX_FILE_ERROR;
}

int rxSifLoadFile(const char *theName, void *theOut)
{
    char path[256];
    int file;
    int size;
    int read;

    if (rxSifMakePath(path, theName) == 0) {
        return RX_FILE_NOT_FOUND;
    }
    file = rxSysOpen(path, RX_O_RDONLY);
    if (file < 0) {
        if (D_002DC1B0) {
            printf("rxfile : Failed to open file '%s'\n", path);
        }
        return RX_FILE_NOT_FOUND;
    }
    size = rxSysLseek(file, 0, RX_SEEK_END);
    if (size < 0) {
        rxSysClose(file);
        if (D_002DC1B0) {
            printf("rxfile : Failed to seek file '%s'\n", path);
        }
        return RX_FILE_ERROR;
    }
    rxSysLseek(file, 0, RX_SEEK_SET);
    read = rxSysRead(file, theOut, size + 0x80);
    if (read < 0) {
        rxSysClose(file);
        if (D_002DC1B0) {
            printf("rxfile : Failed to load file '%s'\n", path);
        }
        return RX_FILE_ERROR;
    }
    rxSysClose(file);
    FlushCache(0);
    if (D_002DC1B0) {
        printf("rxfile : Load file   '%s' (%d [%d] Bytes)\n", path, size, read);
    }
    return size;
}

// theArgs: strings one after another, theArgSize bytes in all
int rxSifLoadModule(const char *theName, int theArgSize, const char *theArgs)
{
    char path[256];
    int file;
    int i;
    int offset;

    if (rxSifMakePath(path, theName) == 0) {
        return 0;
    }
    file = rxSysOpen(path, RX_O_RDONLY);
    if (file < 0) {
        if (D_002DC1B0) {
            printf("rxfile : Failed to open module '%s'\n", path);
        }
        return 0;
    }
    rxSysClose(file);
    if (D_002DC1B0) {
        printf("rxfile : Load module '%s'\n", path);
    }
    i = 0;
    offset = 0;
    while (offset < theArgSize) {
        if (D_002DC1B0) {
            printf("  arg[%d] '%s'\n", i, theArgs + offset);
        }
        i++;
        offset += strlen(theArgs + offset) + 1;
    }
    if (sceSifLoadModule(path, theArgSize, theArgs) < 0) {
        if (D_002DC1B0) {
            printf("rxfile : Failed to load module '%s'\n", path);
        }
        return 0;
    }
    return 1;
}

int rxSifLoadModules(const char **theNames, int theCount)
{
    int i;

    for (i = 0; i < theCount; i++) {
        if (rxSifLoadModule(theNames[i], 0, "") == 0) {
            return 0;
        }
    }
    return 1;
}

int rxSifRebootIop(const char *theName)
{
    char path[256];

    if (rxSifMakePath(path, theName) == 0) {
        return 0;
    }
    if (sceSifRebootIop(path) == 0) {
        if (D_002DC1B0) {
            printf("rxfile : Failed to Reboot Iop '%s'\n", path);
        }
        return 0;
    }
    while (sceSifSyncIop() == 0) {
    }
    if (D_002DC1B0) {
        printf("rxfile : Reboot Iop '%s'\n", path);
    }
    return 1;
}
