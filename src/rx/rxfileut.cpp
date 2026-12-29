#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "rx/filelocal.h"
#include "rx/rxfile.h"
#include "rx/rxsys.h"

int rxFileLoad(const char *theName, void *theOut)
{
    return _FileGetLoadFunc()(theName, theOut);
}

int rxFileGetSize(const char *theName)
{
    return _FileGetGetSizeFunc()(theName);
}

RXFileLoadFunc rxFileSetFileLoadFunc(RXFileLoadFunc theFunc)
{
    RXFileLoadFunc old = _FileGetLoadFunc();

    if (theFunc == 0) {
        theFunc = rxFileLoadDirect;
    }
    _FileSetLoadFunc(theFunc);
    return old;
}

RXFileGetSizeFunc rxFileSetFileGetSizeFunc(RXFileGetSizeFunc theFunc)
{
    RXFileGetSizeFunc old = _FileGetGetSizeFunc();

    if (theFunc == 0) {
        theFunc = rxFileGetSizeDirect;
    }
    _FileSetGetSizeFunc(theFunc);
    return old;
}

int rxFileGetSizeDirect(const char *theName)
{
    int result;
    int file;

    if (theName == 0) {
        return RX_FILE_NOT_FOUND;
    }
    result = RX_FILE_NOT_FOUND;
    FlushCache(0);
    file = rxFileOpen(theName, RX_O_RDONLY);
    if (file != -1) {
        result = rxFileSeek(file, 0, RX_SEEK_END);
        rxFileClose(file);
    }
    if (D_002DC1B0) {
        printf("[seek]: %s (%dBytes)\n", theName, result);
    }
    return result;
}

int rxFileLoadDirect(const char *theName, void *theOut)
{
    int result;
    int file;

    if (theName == 0) {
        return RX_FILE_NOT_FOUND;
    }
    result = RX_FILE_NOT_FOUND;
    FlushCache(0);
    file = rxFileOpen(theName, RX_O_RDONLY);
    if (file != -1) {
        result = rxFileSeek(file, 0, RX_SEEK_END);
        rxFileSeek(file, 0, RX_SEEK_SET);
        if (rxFileRead(file, theOut, result) != result) {
            result = RX_FILE_ERROR;
            rxFileClose(file);
        } else {
            rxFileClose(file);
            FlushCache(0);
        }
    }
    if (D_002DC1B0) {
        printf("[read]: %s $%X (%dBytes)\n", theName, theOut, result);
    }
    return result;
}

int rxFileSave(const char *theName, const void *theData, int theSize)
{
    int file;

    FlushCache(0);
    file = rxFileOpen(theName, RX_O_WRONLY | RX_O_CREAT | RX_O_TRUNC);
    if (file == -1) {
        theSize = RX_FILE_ERROR;
    } else if (rxFileWrite(file, theData, theSize) != theSize) {
        theSize = RX_FILE_ERROR;
        rxFileClose(file);
    } else {
        rxFileClose(file);
    }
    if (D_002DC1B0) {
        printf("[write]: %s $%X (%dBytes)\n", theName, theData, theSize);
    }
    return theSize;
}
