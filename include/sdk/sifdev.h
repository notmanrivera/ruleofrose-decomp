// Sony sifdev (SDK 3.0), reconstructed: only what the game's code uses.
#ifndef SDK_SIFDEV_H
#define SDK_SIFDEV_H

#define SCE_RDONLY 0x0001
#define SCE_WRONLY 0x0002
#define SCE_CREAT 0x0200
#define SCE_TRUNC 0x0400

#ifdef __cplusplus
extern "C" {
#endif

int sceOpen(const char *filename, int flag, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int nbyte);
int sceWrite(int fd, const void *buf, int nbyte);
int sceLseek(int fd, int offset, int where);
int sceIoctl(int fd, int req, void *arg);
int sceFsReset(void);
int sceSifInitIopHeap(void);

#ifdef __cplusplus
}
#endif

#endif
