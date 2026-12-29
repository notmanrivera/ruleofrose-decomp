// The decoder's errors. C, reconstructed from the game's machine code.
#include "mpeglocal.h"

void _ErrMessage(const char *message) {
    scePrintf(_sceMpegErrorFormat, message);
}

void _sceMpegStopIpuDma(void) {
    int on = DIntr();

    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = 0;
    *D4_CHCR = 0;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    if (on) {
        EIntr();
    }
    *D3_QWC = 0;
    *D4_QWC = 0;
    *IPU_CTRL = 0x40000000;
}

void _sceMpegErrorBdec(sceMpegSys *sys) {
    sceMpegCbData data;
    int on;

    _sceMpegError(sys, "Error code detected(BDEC)");
    data.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(sys->m_mpeg, &data);
    *IPU_CTRL = 0x40000000;
    data.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(sys->m_mpeg, &data);
    on = DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = 0;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    if (on) {
        EIntr();
    }
    *D3_QWC = 0;
}

// After the string above: the order of the game's .rodata.
const char _sceMpegErrorFormat[] = "[MPEG ERROR]%s\n";

void _sceMpegError(sceMpegSys *sys, const char *message) {
    sceMpegCbDataError data;

    if (sys->m_mpeg && sys && sys->m_handlers[sceMpegCbError].m_function) {
        data.message = message;
        data.type = sceMpegCbError;
        _sceMpegDispatchMpegCallback(sys->m_mpeg, (sceMpegCbData *)&data);
    } else {
        _ErrMessage(message);
    }
}

void _sceMpegError1(sceMpegSys *sys, const char *format, int value) {
    char message[0x100];

    sceSnprintf(message, sizeof(message), format, value);
    _sceMpegError(sys, message);
}
