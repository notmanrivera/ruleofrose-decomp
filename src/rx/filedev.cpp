#include "include_asm.h"
#include "rx/filelocal.h"

static FileDeviceProc gaProc[RX_FILE_DEVICE_MAX];

void _FileDeviceInit(void)
{
    _FileDeviceHostInit(&gaProc[RX_FILE_DEVICE_HOST]);
    _FileDeviceCdromInit(&gaProc[RX_FILE_DEVICE_CDROM]);
    _FileDeviceHddInit(&gaProc[RX_FILE_DEVICE_HDD]);
}

void _FileDeviceTerm(void)
{
    _FileDeviceHostTerm();
    _FileDeviceCdromTerm();
    _FileDeviceHddTerm();
}

FileDeviceProc *_FileDeviceGetProc(int theDevice)
{
    switch (theDevice) {
    case RX_FILE_DEVICE_HOST:
    case RX_FILE_DEVICE_CDROM:
    case RX_FILE_DEVICE_HDD:
        return &gaProc[theDevice];
    }
    return 0;
}
