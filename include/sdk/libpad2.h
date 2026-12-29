// Sony libpad2 (SDK 3.0), reconstructed: only what the game's code uses.
// Function names come from tools/sce_symbols.py; the types are ours.
#ifndef SDK_LIBPAD2_H
#define SDK_LIBPAD2_H

#ifdef __cplusplus
extern "C" {
#endif

// Argument of scePad2CreateSocket, 0x20 bytes (layout from bed/bedpad.cpp).
typedef struct {
    int option;                 // +0x00
    int port;                   // +0x04
    int slot;                   // +0x08
    int number;                 // +0x0C
    unsigned char name[16];     // +0x10
} scePad2SocketParam;

int scePad2Init(int mode);
int scePad2End(void);
int scePad2CreateSocket(scePad2SocketParam *param, void *dmaBuf);
int scePad2DeleteSocket(int socket);
int scePad2GetState(int socket);            // 1: ready to read (BedPad::update)
int scePad2Read(int socket, void *data);    // buttons, then the sticks
int scePad2GetButtonProfile(int socket, unsigned char *profile);
int scePad2GetButtonInfo(int socket, unsigned char *data, int button);
void scePadReqIntToStr(int request, char *out);

#ifdef __cplusplus
}
#endif

#endif
