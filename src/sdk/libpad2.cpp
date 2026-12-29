// The pads, through the controller's bus (libdbc). C, reconstructed from the game's machine code.
#include "sdk/libpad2.h"
#include "sdk/eekernel.h"
#include "sdk/libdbc.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

// Where a button is in what the pad sends.
typedef struct {
    int m_present;                  // +0x00
    int m_bits;                     // +0x04: 1, or 8 for a pressure or a stick
    int m_byte;                     // +0x08
    int m_bit;                      // +0x0C
} PadButton;                        // 0x10

// What the IOP writes: two copies, the one with the higher count is the last.
typedef struct {
    unsigned char m_state;          // +0x00
    unsigned char m_request;        // +0x01
    unsigned char m_size;           // +0x02: of the buttons
    unsigned char m_profileSize;    // +0x03
    int m_linked;                   // +0x04
    int m_unk8[5];                  // +0x08
    unsigned char m_data[0x60];     // +0x1C: the buttons, then the profile
    int m_count;                    // +0x7C
} PadDma;                           // 0x80

typedef struct {
    int m_used;                     // +0x000
    int m_linked;                   // +0x004
    int m_lastCount;                // +0x008
    int m_depNumber;                // +0x00C
    PadDma *m_dma;                  // +0x010
    PadButton m_buttons[50];        // +0x014
} PadSocket;                        // 0x334

char g_pad2Version[16] = "PsIIlibpad2 3020";
static struct {
    int m_started;
    int m_unk4[3];
} s_pad2 = {0};
static PadSocket s_sockets[16];

static void scePad2InitDmaDBuff(int socket);
static int scePad2LinkDriver(int socket);
static PadDma *scePad2GetSide(int socket);
static PadDma *scePad2GetSide2(int socket);
static int scePad2CheckDma(int socket);
static int scePad2SetButtonOrder(unsigned char *profile, PadButton *buttons);

int scePad2Init(int mode) {
    int i;

    s_pad2.m_started = 1;
    for (i = 0; i < 16; i++) {
        s_sockets[i].m_used = 0;
        s_sockets[i].m_linked = 0;
        s_sockets[i].m_lastCount = 0;
        s_sockets[i].m_depNumber = 0;
    }
    return 1;
}

int scePad2End(void) {
    int i;
    int result;

    s_pad2.m_started = 0;
    for (i = 0; i < 16; i++) {
        if (s_sockets[i].m_used) {
            result = scePad2DeleteSocket(i);
            if (result < 0) {
                return result;
            }
        }
    }
    return 1;
}

int scePad2CreateSocket(scePad2SocketParam *param, void *dmaBuf) {
    sceDbcSocketParam dbc;
    int socket;

    if ((unsigned int)dmaBuf & 0x3F) {
        scePrintf("libpad2: buffer addr is not 64 byte align. %08x\n", dmaBuf);
        return -1;
    }
    if (param) {
        dbc.option = param->option;
        dbc.port = param->port;
        dbc.slot = param->slot;
        dbc.number = param->number;
        memcpy(dbc.name, param->name, 16);
    } else {
        dbc.option = 0;
        dbc.port = 0;
        dbc.slot = 0;
        dbc.number = 0;
        dbc.name[0] = 0;
    }
    dbc.type = 1;
    dbc.option |= 1;
    socket = sceDbcCreateSocket(&dbc, dmaBuf, (char *)dmaBuf + sizeof(PadDma));
    if (socket < 0) {
        return socket;
    }
    s_sockets[socket].m_used = 1;
    s_sockets[socket].m_dma = (PadDma *)dmaBuf;
    scePad2InitDmaDBuff(socket);
    return socket;
}

int scePad2DeleteSocket(int socket) {
    int result = sceDbcDeleteSocket(socket);

    if (result < 0) {
        return result;
    }
    s_sockets[socket].m_used = 0;
    s_sockets[socket].m_linked = 0;
    s_sockets[socket].m_depNumber = 0;
    return 1;
}

int scePad2Read(int socket, void *data) {
    PadDma *side;
    int size;

    if (s_sockets[socket].m_used == 0) {
        return -1;
    }
    if (s_sockets[socket].m_linked == 0 && scePad2LinkDriver(socket) < 0) {
        return -1;
    }
    side = scePad2GetSide(socket);
    size = side->m_size;
    if (size && side->m_data) {
        memcpy(data, side->m_data, size);
        scePad2SetButtonOrder(side->m_data + side->m_size, s_sockets[socket].m_buttons);
    }
    if (side->m_linked == 0) {
        return -1;
    }
    return side->m_size;
}

int scePad2GetButtonProfile(int socket, unsigned char *profile) {
    PadDma *side;
    int size;

    scePad2GetState(socket);
    if (s_sockets[socket].m_linked == 0 && scePad2LinkDriver(socket) < 0) {
        return -1;
    }
    side = scePad2GetSide2(socket);
    size = side->m_profileSize;
    if (size && side->m_data) {
        memcpy(profile, side->m_data + side->m_size, size);
        scePad2SetButtonOrder(side->m_data + side->m_size, s_sockets[socket].m_buttons);
    }
    if (side->m_linked == 0) {
        return -1;
    }
    return side->m_profileSize;
}

int scePad2GetState(int socket) {
    unsigned char state;
    int size;
    sceDbcHdrValue hdr;
    PadDma *side;

    if (s_sockets[socket].m_linked == 0 && scePad2LinkDriver(socket) < 0) {
        return 0;
    }
    if (scePad2CheckDma(socket)) {
        side = scePad2GetSide2(socket);
        if (side->m_linked == 0 && scePad2LinkDriver(socket) < 0) {
            s_sockets[socket].m_linked = 0;
            scePad2InitDmaDBuff(socket);
            return 0;
        }
        state = side->m_state;
    } else {
        hdr.bits.field0 = 12;
        hdr.bits.field1 = 2;
        hdr.bits.field2 = 1;
        hdr.bits.field3 = 1;
        if (sceDbcReceiveData(socket, hdr.value, &size, &state) < 0) {
            s_sockets[socket].m_linked = 0;
            scePad2InitDmaDBuff(socket);
            return 0;
        }
    }
    return state;
}

// A button of what scePad2Read gave: its value, or -1 if this pad does not have it.
int scePad2GetButtonInfo(int socket, unsigned char *data, int button) {
    PadButton info = s_sockets[socket].m_buttons[button];
    unsigned char value;

    if (info.m_present) {
        switch (info.m_bits) {
        case 1:
            if ((data[info.m_byte] >> info.m_bit) & 1) {
                return 0;
            }
            return 1;
        case 8:
            value = data[info.m_byte] >> info.m_bit;
            if (info.m_bit) {
                info.m_byte++;
                value |= data[info.m_byte] << (8 - info.m_bit);
            }
            return value;
        default:
            return -1;
        }
    }
    return -1;
}

static void scePad2InitDmaDBuff(int socket) {
    PadDma *dma = s_sockets[socket].m_dma;
    int i;

    for (i = 0; i < 2; i++) {
        dma[i].m_state = 0;
        dma[i].m_count = 0;
        dma[i].m_request = 0;
        dma[i].m_profileSize = 0;
        dma[i].m_size = 0;
        dma[i].m_linked = 0;
        memset(dma[i].m_data, 0xFF, 0x20);
    }
}

static int scePad2LinkDriver(int socket) {
    int number = sceDbcGetDepNumber(socket);

    if (number < 0) {
        return number;
    }
    s_sockets[socket].m_depNumber = number;
    s_sockets[socket].m_linked = 1;
    return number;
}

static PadDma *scePad2GetSide(int socket) {
    PadDma *sides[2];
    char *end;

    sides[0] = s_sockets[socket].m_dma;
    sides[1] = s_sockets[socket].m_dma + 1;
    end = (char *)&sides[0][2];
    SyncDCache(sides[0], end - 1);
    return sides[sides[0]->m_count < sides[1]->m_count];
}

static PadDma *scePad2GetSide2(int socket) {
    PadDma *sides[2];

    sides[0] = s_sockets[socket].m_dma;
    sides[1] = s_sockets[socket].m_dma + 1;
    SyncDCache(sides[0], sides[0] + 2);
    return sides[sides[0]->m_count < sides[1]->m_count];
}

// Whether the IOP has written since the last time.
static int scePad2CheckDma(int socket) {
    PadDma *side = scePad2GetSide(socket);

    if (side->m_count == 0 || side->m_count == s_sockets[socket].m_lastCount) {
        return 0;
    }
    s_sockets[socket].m_lastCount = side->m_count;
    return 1;
}

static int scePad2SetButtonOrder(unsigned char *profile, PadButton *buttons) {
    int bit = 0;
    int i;
    int toByte = 0;
    int toBit = 0;

    for (i = 0; i < 40; i++) {
        if ((*profile >> bit) & 1) {
            buttons[i].m_present = 1;
            buttons[i].m_byte = toByte;
            buttons[i].m_bit = toBit;
            if ((i >= 16 && i < 32) || (i >= 35 && i < 39)) {
                buttons[i].m_bits = 8;
                toByte++;
            } else {
                buttons[i].m_bits = 1;
                toBit++;
                if ((toBit & 7) == 0) {
                    toByte++;
                    toBit = 0;
                }
            }
        } else {
            buttons[i].m_present = 0;
            buttons[i].m_byte = 0;
            buttons[i].m_bit = 0;
        }
        bit++;
        if ((bit & 7) == 0) {
            profile++;
            bit = 0;
        }
    }
    return 1;
}

static const char *s_requests[4] = {"NOLINK", "STABLE", "EXECCMD", "ERROR"};

void scePadReqIntToStr(int request, char *out) {
    if ((unsigned int)request < 4) {
        strcpy(out, s_requests[request]);
    } else {
        strcpy(out, "");
    }
}
