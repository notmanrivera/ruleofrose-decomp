// libpad2 and libvib: one pad on port 0, from the keyboard or an SDL gamepad
// (port/src/host/video.cpp has the mapping).
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

#include <string.h>

using namespace ror;

extern "C" {

int scePad2Init(int)
{
    ROR_SDK("libpad2");
    return 1;
}

int scePad2End(void)
{
    ROR_SDK("libpad2");
    return 1;
}

// The socket's parameters (include/sdk/libpad2.h): port at +0x04.
int scePad2CreateSocket(void *param, void *)
{
    ROR_SDK("libpad2");
    int port = param ? ((int *)param)[1] : 0;
    return port == 0 ? 0 : -1;   // one pad
}

int scePad2DeleteSocket(int)
{
    ROR_SDK("libpad2");
    return 1;
}

// 1: ready to read (BedPad::update reads only then).
int scePad2GetState(int socket)
{
    ROR_SDK("libpad2");
    return socket == 0 ? 1 : 0;
}

// Writes what BedPad expects (src/bed/bedpad.h): the buttons, 0 = pressed,
// then the sticks (right x, right y, left x, left y). Returns the size.
int scePad2Read(int socket, void *data)
{
    ROR_SDK("libpad2");
    if (socket != 0 || !data)
        return 0;
    uint16_t raw = (uint16_t)~pad_buttons();
    uint8_t *p = (uint8_t *)data;
    memcpy(p, &raw, 2);
    pad_sticks(p + 2);
    return 6;
}

int sceVibSetActParam(int, int, unsigned char *, int, unsigned char *)
{
    ROR_SDK("libvib");
    return 1;
}

}  // extern "C"
