// The RX library's files (rxfile.c, rxfileut.c, rxfilesif.c, filereq.c).
// Function and type names are the original ones (notes/RX.md); prototypes are
// ours, from the code and from how the game calls them.
#ifndef RX_RXFILE_H
#define RX_RXFILE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*RXFileLoadFunc)(const char *theName, void *theOut);
typedef int (*RXFileGetSizeFunc)(const char *theName);
typedef int (*RXFileCdromSearchFunc)(const char *theName, unsigned int *theSector, int *theSize);
typedef void (*RXFileHddIOErrorFunc)(const char *theName, int theError);

extern int D_002DC1B0;              // rxFileDebug's: print what the library does

// The devices, of _FileDeviceGetProc and rxSysGetBootDevice.
enum {
    RX_FILE_DEVICE_HOST = 0,
    RX_FILE_DEVICE_CDROM = 1,
    RX_FILE_DEVICE_MEMCARD = 2,         // no procedures
    RX_FILE_DEVICE_HDD = 3,
    RX_FILE_DEVICE_MAX = 4
};

// rxFileGetStatus; 0: not open
enum {
    RX_FILE_STATUS_OPEN = 1,
    RX_FILE_STATUS_PAUSED = 2,
    RX_FILE_STATUS_BUSY = 4,
    RX_FILE_STATUS_END = 8
};

struct RXFileBranch;
typedef int (*RXFileBranchFunc)(int theData, struct RXFileBranch *theBranch);

// When the reading of a file gets to m_position, it goes on from m_target (a sound's loop)
typedef struct RXFileBranch {
    unsigned int m_position;        // +0x00
    unsigned char m_on;             // +0x04
    unsigned char m_id;             // +0x05: rxFileEnableBranch's
    unsigned char m_count;          // +0x06
    unsigned char m_times;          // +0x07: 0: always
    int m_target;                   // +0x08: -1: the file's end
    RXFileBranchFunc m_func;        // +0x0C: says if it is to be taken; 0: yes
    int m_data;                     // +0x10: for m_func
} RXFileBranch;

typedef struct RXFileMark {
    unsigned int m_position;        // +0x00
    unsigned char m_on;             // +0x04
    unsigned char m_id;             // +0x05: rxFileEnableStrMark's
    int m_data;                     // +0x08
} RXFileMark;

typedef struct RXFileMarkFound {
    int m_offset;                   // +0x00: from the stream's pointer
    int m_data;                     // +0x04
} RXFileMarkFound;

// rxfile.c
void rxFileInit(void);
void rxFileTerm(void);
int rxFileDebug(int theOn);                                             // returns the old value
int rxFileThChange(int theThread);
int rxFileSetDeviceStatus(int theDevice, int theKind, int theValue);
int rxFileGetDeviceStatus(int theDevice, int theKind);
int rxFileSetDevice(int theDevice);                                     // returns the old one
int rxFileGetDevice(void);
int rxFileSetThreadDevice(int theThread, int theDevice);
void rxFileSetRootDir(const char *theName);
char *rxFileGetRootDir(void);
void rxFileChgDir(const char *theName);
char *rxFileGetDir(void);
void rxFilePushDir(void);
void rxFilePopDir(void);
char *rxFileGetLastName(void);
void rxFileSetDivideSize(int theSize);
void rxFileProc(void);
int rxFileOpen(const char *theName, int theFlags);                      // RX_O_*; -1: error
int rxFileOpenStr(const char *theName, void *theBuffer, int theBufferSize, int theLowMark);
int rxFileOpenDirect(int theDevice, const char *theName, int theFlags);
void rxFileClose(int theFile);
void rxFileCloseAsync(int theFile);
int rxFileGetStatus(int theFile);
int rxFileRead(int theFile, void *theOut, int theSize);
int rxFileWrite(int theFile, const void *theData, int theSize);
int rxFileSeek(int theFile, int theOffset, int theWhence);              // RX_SEEK_*
int rxFileSync(int theFile, int theNoWait);                             // 1: still busy
int rxFileSetBranch(int theFile, const RXFileBranch *theBranches, int theCount, int theData);
void rxFileEnableBranch(int theFile, int theID, int theOn);
int rxFilePauseStr(int theFile, int theOn);
void *rxFileGetStrPtr(int theFile);
int rxFileGetStrPtrOffset(int theFile);
int rxFileGetStrBufferSize(int theFile);
int rxFileGetStrLeft(int theFile);
void rxFileIncStrPtr(int theFile, int theSize);
int rxFileGetStrPos(int theFile, int theOffset);
int rxFileSetStrMark(int theFile, const RXFileMark *theMarks, int theCount);
void rxFileEnableStrMark(int theFile, int theID, int theOn);
int rxFileEnumStrMark(int theFile, RXFileMarkFound *theOut, int theMax, int theSize);
void rxFileSetDeviceName(int theDevice, const char *theName);
const char *rxFileGetDeviceName(int theDevice);

// rxfileut.c. All return the size, or a RX_FILE_ERROR.
int rxFileLoad(const char *theName, void *theOut);
int rxFileGetSize(const char *theName);
RXFileLoadFunc rxFileSetFileLoadFunc(RXFileLoadFunc theFunc);           // 0: rxFileLoadDirect
RXFileGetSizeFunc rxFileSetFileGetSizeFunc(RXFileGetSizeFunc theFunc);  // 0: rxFileGetSizeDirect
int rxFileGetSizeDirect(const char *theName);
int rxFileLoadDirect(const char *theName, void *theOut);
int rxFileSave(const char *theName, const void *theData, int theSize);

// rxfilesif.c
int rxSifMakePath(char *theOut, const char *theName);
int rxSifLoadExec(const char *theName, int theArgCount, char **theArgs);
int rxSifLoadFile(const char *theName, void *theOut);
int rxSifLoadModule(const char *theName, int theArgSize, const char *theArgs);
int rxSifLoadModules(const char **theNames, int theCount);
int rxSifRebootIop(const char *theName);

// filecdrom.c
RXFileCdromSearchFunc rxFileSetCdromSearchFileFunc(RXFileCdromSearchFunc theFunc);  // returns the old one
int func_00247EB8(int theOn);               // read the clock now and then; returns the old value
int func_00247F00(void);
int func_00247FD0(unsigned int theLayer);   // of the disc, from the next search; returns the old one
int func_00248008(void);

// filereq.c
void rxFileSetOverrideDevice(int theDevice, int theOverride);
int rxFileGetOverrideDevice(int theDevice);
void rxFileAppOverrideDevice(int theDevice, int theOverride);
int rxFileRefOverrideDevice(int theDevice);
void rxFileSetHddIOErrorCallback(RXFileHddIOErrorFunc theFunc);
RXFileHddIOErrorFunc rxFileGetHddIOErrorCallback(void);
int func_00249B20(int theInterval);         // sets the request thread's; returns the old one
int func_00249B78(void);

#ifdef __cplusplus
}
#endif

#endif
