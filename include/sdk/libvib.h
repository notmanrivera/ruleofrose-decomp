// Sony libvib (SDK 3.0), reconstructed: only what the game's code uses.
// Function names come from tools/sce_symbols.py; the rest is ours.
#ifndef SDK_LIBVIB_H
#define SDK_LIBVIB_H

#ifdef __cplusplus
extern "C" {
#endif

int sceVibGetProfile(int socket, unsigned char *profile);
int sceVibSetActParam(int socket, int profileSize, unsigned char *profile,
                      int dataSize, unsigned char *data);

#ifdef __cplusplus
}
#endif

#endif
