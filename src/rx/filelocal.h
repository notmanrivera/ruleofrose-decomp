// What the RX library's file layer (rxfile.c, file*.c) shares between its own
// files. Function names are the original ones (notes/RX.md); types are ours.
#ifndef RX_FILELOCAL_H
#define RX_FILELOCAL_H

#include "rx/rxfile.h"

#ifdef __cplusplus
extern "C" {
#endif

// What the functions of a device return.
enum { RX_FILE_ERROR = -1, RX_FILE_NOT_FOUND = -2 };

// A device's functions.
typedef struct FileDeviceProc {
    void (*m_makeSifPath)(char *theOut, const char *theName);           // +0x00
    int (*m_getStatus)(int theKind);                                    // +0x04
    int (*m_setStatus)(int theKind, int theValue);                      // +0x08
    int (*m_getSize)(const char *theName);                              // +0x0C
    int (*m_create)(const char *theName, int theKeep);                  // +0x10
    int (*m_read)(const char *theName, void *theOut, int theOffset, int theSize);       // +0x14
    int (*m_write)(const char *theName, int theOffset, void *theData, int theSize);     // +0x18
    void (*m_setDeviceName)(const char *theName);                       // +0x1C
    const char *(*m_getDeviceName)(void);                               // +0x20
} FileDeviceProc;

// filedev.c
void _FileDeviceInit(void);
void _FileDeviceTerm(void);
FileDeviceProc *_FileDeviceGetProc(int theDevice);

// fileloc.c: the current thread's device and each device's folders and names
void _FileLocalInit(void);
void _FileLocalTerm(void);
int _FileThChange(int theThread);           // all these that set return the former value
int _FileSetDevice(int theDevice);          // -1: the one the game started from
int _FileGetDevice(void);
int _FileSetThreadDevice(int theThread, int theDevice);
void _FileSetRootDir(int theDevice, const char *theName);
char *_FileGetRootDir(int theDevice);
void _FileSetDir(int theDevice, const char *theName);
char *_FileGetDir(int theDevice);
void _FilePushDir(int theDevice);
void _FilePopDir(int theDevice);
void _FileSetLastName(int theDevice, const char *theName);
char *_FileGetLastName(int theDevice);
int _FileSetDivideSize(int theDevice, int theSize);
int _FileGetDivideSize(int theDevice);
RXFileLoadFunc _FileGetLoadFunc(void);
RXFileLoadFunc _FileSetLoadFunc(RXFileLoadFunc theFunc);
RXFileGetSizeFunc _FileGetGetSizeFunc(void);
RXFileGetSizeFunc _FileSetGetSizeFunc(RXFileGetSizeFunc theFunc);

// filereq.c: the threads that carry out what rxfile.c asks for
enum { RX_FILE_REQUEST_CREATE = 0, RX_FILE_REQUEST_GET_SIZE = 1, RX_FILE_REQUEST_READ = 2,
       RX_FILE_REQUEST_WRITE = 3 };

typedef void (*FileRequestFunc)(int theData, int theArg, int theResult);

void _FileRequestInit(void);
void _FileRequestTerm(void);
// 0: the queue is full
int _FileRequestInsert(int thePriority, int theDevice, const char *theName, int theCommand, int theArg0,
                       int theArg1, int theArg2, int theFailOnMissing, FileRequestFunc theFunc, int theData);
void _FileRequestRemove(int theDevice, int theData, int theAll);

// filehost.c, filecdrom.c, filehdd.c
void _FileDeviceCdromCheck(int theInterval);
void _FileDeviceHostInit(FileDeviceProc *theProc);
void _FileDeviceHostTerm(void);
void _FileDeviceCdromInit(FileDeviceProc *theProc);
void _FileDeviceCdromTerm(void);
void _FileDeviceHddInit(FileDeviceProc *theProc);
void _FileDeviceHddTerm(void);

#ifdef __cplusplus
}
#endif

#endif
