// libpad2 and libvib: one pad on port 0, from the keyboard or an SDL gamepad
// (port/src/host/video.cpp has the mapping).
#include "../enhance.h"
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

// As BedPad::vibrate packs it: the profile says which motors, the data has
// the small one in bit 0 and the big one's force next to it.
int sceVibSetActParam(int, int, unsigned char *profile, int, unsigned char *data)
{
    ROR_SDK("libvib");
    const int small = *profile & 1 ? *data & 1 : -1;
    const int big = *profile == 3 ? (data[0] >> 1 | data[1] << 7) & 0xFF : *profile == 2 ? *data : -1;
    ror_rumble(small, big);
    return 1;
}

}  // extern "C"
