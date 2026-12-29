// Sony libmc (SDK 3.0), reconstructed: only what the game's code uses.
// Function names come from tools/sce_symbols.py; struct layouts follow the
// EE libmc manual and match mcd/mcdman.cpp.
#ifndef SDK_LIBMC_H
#define SDK_LIBMC_H

#ifdef __cplusplus
#include "ror.h"

extern "C" {
#else
#include "target.h"
#endif

typedef struct {
    unsigned char Resv2;
    unsigned char Sec;
    unsigned char Min;
    unsigned char Hour;
    unsigned char Day;
    unsigned char Month;
    unsigned short Year;
} sceMcStDateTime;

typedef struct {
    sceMcStDateTime _Create;        // +0x00
    sceMcStDateTime _Modify;        // +0x08
    unsigned int FileSizeByte;      // +0x10
    unsigned short AttrFile;        // +0x14
    unsigned short Reserve1;        // +0x16
    unsigned int Reserve2;          // +0x18
    unsigned int PdaAplNo;          // +0x1C
    unsigned char EntryName[32];    // +0x20
} sceMcTblGetDir;

typedef struct {
    unsigned char Head[4];          // +0x000: "PS2D"
    unsigned short Reserv1;         // +0x004
    unsigned short OffsLF;          // +0x006
    unsigned int Reserv2;           // +0x008
    unsigned int TransRate;         // +0x00C
    int BgColor[4][4];              // +0x010
    float LightDir[3][4];           // +0x050
    float LightColor[3][4];         // +0x080
    float Ambient[4];               // +0x0B0
    unsigned char TitleName[68];    // +0x0C0
    unsigned char FnameView[64];    // +0x104
    unsigned char FnameCopy[64];    // +0x144
    unsigned char FnameDel[64];     // +0x184
    unsigned char Reserve3[512];    // +0x1C4
} sceMcIconSys;

STATIC_ASSERT(sizeof(sceMcStDateTime) == 0x08, sceMcStDateTime_size);
STATIC_ASSERT(sizeof(sceMcTblGetDir) == 0x40, sceMcTblGetDir_size);
STATIC_ASSERT(sizeof(sceMcIconSys) == 0x3C4, sceMcIconSys_size);

int sceMcInit(void);
int sceMcEnd(void);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int origin);
int sceMcRead(int fd, void *buff, int size);
int sceMcWrite(int fd, const void *buff, int size);
int sceMcFlush(int fd);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcChdir(int port, int slot, const char *newdir, char *currentdir);
int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);
int sceMcDelete(int port, int slot, const char *name);
int sceMcFormat(int port, int slot);
int sceMcUnformat(int port, int slot);
int sceMcGetEntSpace(int port, int slot, const char *path);
int sceMcRename(int port, int slot, const char *org, const char *newname);
int sceMcGetSlotMax(int port);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcChangeThreadPriority(int priority);
int sceMcSetFileInfo(int port, int slot, const char *name, const sceMcTblGetDir *info, unsigned int valid);
int sceMcUdCheckNewCard(void);

#ifdef __cplusplus
}
#endif

#endif
