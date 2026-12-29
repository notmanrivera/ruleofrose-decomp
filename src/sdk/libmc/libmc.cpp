#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/libmc.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

// C .data/.bss: all of it is explained; only some functions are still asm.

// The same memory without the data cache: what the IOP has just written.
#define UNCACHED(type, p) ((type *)((unsigned int)(p) | 0x20000000))

#define NAME_SIZE 0x400

// What the calls answer before the IOP hears of them.
#define ERR_NOT_READY -100
#define ERR_SEMA -101
#define ERR_OLD_MCSERV -120
#define ERR_OLD_MCMAN -121
#define ERR_BUSY -200
#define ERR_NO_NAME -210
#define ERR_RPC -91

// Arguments of the commands on a file or a card.
typedef struct {
    int m_fd;                       // +0x00
    int m_port;                     // +0x04
    int m_slot;                     // +0x08
    int m_size;                     // +0x0C
    int m_offset;                   // +0x10
    int m_origin;                   // +0x14
    void *m_buffer;                 // +0x18
    void *m_reply;                  // +0x1C
    unsigned char m_data[0x10];     // +0x20
} McParam;                          // 0x30

// Arguments of the commands that take a name.
typedef struct {
    int m_port;                     // +0x000
    int m_slot;                     // +0x004
    int m_flags;                    // +0x008
    int m_maxent;                   // +0x00C
    void *m_table;                  // +0x010
    char m_name[NAME_SIZE];         // +0x014
} McNameParam;                      // 0x414

// What the IOP sends besides the result: the ends of a read that are not
// whole cache lines, or the state of the card.
typedef union {
    struct {
        int m_headSize;             // +0x00
        int m_tailSize;             // +0x04
        unsigned char *m_head;      // +0x08
        unsigned char *m_tail;      // +0x0C
        unsigned char m_headData[0x40]; // +0x10
        unsigned char m_tailData[0x40]; // +0x50
    } m_ends;
    struct {
        int m_type;                 // +0x00
        int m_free;                 // +0x04
        int m_unk8[0x22];           // +0x08
        int m_format;               // +0x90
    } m_info;
    unsigned char m_space[0xC0];
} McReply;

char g_mcVersion[16] = "PsIIlibmc   3020";
static int s_mcCommand = 0;
static int s_mcSema = -1;
static int s_endSema = -1;

static sceSifClientData s_mcClient __attribute__((aligned(64)));
static int *s_infoType;
static int *s_infoFree;
static int *s_infoFormat;
static sceMcTblGetDir s_fileInfo __attribute__((aligned(64)));
static McParam s_mcParam __attribute__((aligned(16)));
static McNameParam s_nameParam __attribute__((aligned(16)));
static McReply s_reply __attribute__((aligned(64)));
static char s_directory[0x1000] __attribute__((aligned(64)));
static int s_mcResult[0x10] __attribute__((aligned(64)));

// Sends a command; its end is told by `end`, and sceMcSync gives the answer.
#define SEND(number, param, end, data) \
    if (sceSifCallRpc(&s_mcClient, number, SIF_RPCM_NOWAIT, &param, sizeof(param), s_mcResult, 4, end, data)) { \
        SignalSema(s_mcSema); \
        return ERR_RPC; \
    }

#define BEGIN() \
    if (!s_mcClient.serve) { \
        return ERR_NOT_READY; \
    } \
    if (PollSema(s_mcSema) < 0) { \
        return ERR_BUSY; \
    }

#define CHECK_NAME(condition) \
    if (!(condition)) { \
        SignalSema(s_mcSema); \
        return ERR_NO_NAME; \
    }

int sceMcInit(void) {
    struct SemaParam param;
    int tries = 0;
    int n;
    int result;

    if (s_mcSema < 0) {
        param.initCount = 1;
        param.maxCount = 1;
        param.option = (unsigned int)"sceMc_sema_regs";
        s_mcSema = CreateSema(&param);
        if (s_mcSema == -1) {
            return ERR_SEMA;
        }
        param.maxCount = 1;
        param.initCount = 0;
        param.option = (unsigned int)"sceMc_sema_timer";
        s_endSema = CreateSema(&param);
        if (s_endSema == -1) {
            DeleteSema(s_mcSema);
            s_mcSema = -1;
            return ERR_SEMA;
        }
    }
    sceMcSync(0, 0, 0);
    WaitSema(s_mcSema);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&s_mcClient, 0x80000400, 0) < 0) {
            scePrintf("bind error libmc \n");
            while (1) {
            }
        }
        if (s_mcClient.serve) {
            break;
        }
        n = 0x100000;
        while (--n) {
        }
        tries++;
        if (tries >= 0x200) {
            scePrintf("bind error libmc \n");
            return ERR_RPC;
        }
    }
    result = sceSifCallRpc(&s_mcClient, 0xFE, 0, &s_mcParam, sizeof(s_mcParam), s_mcResult, 0xC, 0, 0);
    SignalSema(s_mcSema);
    if (result < 0) {
        s_mcClient.serve = 0;
        return ERR_RPC;
    }
    if (s_mcResult[1] < 0x20A) {
        scePrintf("libmc: too old release of mcserv.irx\n");
        s_mcClient.serve = 0;
        return ERR_OLD_MCSERV;
    }
    if (s_mcResult[2] < 0x20E) {
        scePrintf("libmc: too old release of mcman.irx\n");
        s_mcClient.serve = 0;
        return ERR_OLD_MCMAN;
    }
    return s_mcResult[0];
}

int sceMcEnd(void) {
    if (s_mcSema >= 0) {
        sceMcSync(0, 0, 0);
        DeleteSema(s_mcSema);
        s_mcSema = -1;
        DeleteSema(s_endSema);
    }
    return 1;
}

void mceSifRpcEndFunc(void *data) {
    iSignalSema(s_endSema);
}

int sceMcChangeThreadPriority(int priority) {
    BEGIN()
    s_mcParam.m_origin = priority;
    SEND(0x14, s_mcParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0x14;
    return 0;
}

int sceMcGetSlotMax(int port) {
    BEGIN()
    s_mcParam.m_port = port;
    if (sceSifCallRpc(&s_mcClient, 0x15, 0, &s_mcParam, sizeof(s_mcParam), s_mcResult, 4, 0, 0)) {
        SignalSema(s_mcSema);
        return ERR_RPC;
    }
    SignalSema(s_mcSema);
    return s_mcResult[0];
}

int sceMcOpen(int port, int slot, const char *name, int mode) {
    BEGIN()
    CHECK_NAME(name && *name)
    strncpy(s_nameParam.m_name, name, NAME_SIZE - 1);
    s_nameParam.m_name[NAME_SIZE - 1] = 0;
    s_nameParam.m_port = port;
    s_nameParam.m_flags = mode;
    s_nameParam.m_slot = slot;
    SEND(2, s_nameParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 2;
    return 0;
}

int sceMcMkdir(int port, int slot, const char *name) {
    int result = sceMcOpen(port, slot, name, 0x40);

    if (result == 0) {
        s_mcCommand = 0xB;
    }
    return result;
}

int sceMcClose(int fd) {
    BEGIN()
    s_mcParam.m_fd = fd;
    SEND(3, s_mcParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 3;
    return 0;
}

int sceMcSeek(int fd, int offset, int origin) {
    BEGIN()
    s_mcParam.m_fd = fd;
    s_mcParam.m_offset = offset;
    s_mcParam.m_origin = origin;
    SEND(4, s_mcParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 4;
    return 0;
}

void mceIntrReadFixAlign(void *data) {
    McReply *reply = UNCACHED(McReply, data);
    unsigned char *to;
    unsigned char *uncached;
    int i;

    if (reply->m_ends.m_headSize) {
        to = reply->m_ends.m_head;
        uncached = UNCACHED(unsigned char, to);
        for (i = 0; i < reply->m_ends.m_headSize; i++) {
            *uncached++ = *to++ = reply->m_ends.m_headData[i];
        }
    }
    if (reply->m_ends.m_tailSize) {
        to = reply->m_ends.m_tail;
        uncached = UNCACHED(unsigned char, to);
        for (i = 0; i < reply->m_ends.m_tailSize; i++) {
            *uncached++ = *to++ = reply->m_ends.m_tailData[i];
        }
    }
    iSignalSema(s_endSema);
}

int sceMcRead(int fd, void *buff, int size) {
    BEGIN()
    s_mcParam.m_fd = fd;
    s_mcParam.m_buffer = buff;
    s_mcParam.m_size = size;
    s_mcParam.m_reply = &s_reply;
    sceSifWriteBackDCache(buff, size);
    sceSifWriteBackDCache(&s_reply, sizeof(s_reply));
    SEND(5, s_mcParam, mceIntrReadFixAlign, &s_reply)
    s_mcCommand = 5;
    return 0;
}

// NON_MATCHING: registers ($a2/$a3) and the order of three stores, 7 words.
#ifdef NON_MATCHING
int sceMcWrite(int fd, const void *buff, int size) {
    const unsigned char *from = (const unsigned char *)buff;
    int head;
    int i;

    BEGIN()
    s_mcParam.m_fd = fd;
    if (size <= 0x10) {
        s_mcParam.m_origin = size;
        s_mcParam.m_size = 0;
        s_mcParam.m_buffer = 0;
    } else {
        head = (unsigned char *)((unsigned int)(from - 1) & 0xFFFFFFF0) - (from - 0x10);
        s_mcParam.m_origin = head;
        s_mcParam.m_buffer = (void *)(from + head);
        s_mcParam.m_size = size - head;
    }
    for (i = 0; (unsigned int)i < (unsigned int)s_mcParam.m_origin; i++) {
        s_mcParam.m_data[i] = from[i];
    }
    FlushCache(0);
    SEND(6, s_mcParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 6;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libmc/libmc", sceMcWrite);
#endif

int sceMcSync(int mode, int *cmd, int *result) {
    int done;

    if (s_mcCommand == 0) {
        return -1;
    }
    done = 0;
    if (PollSema(s_endSema) < 0) {
        done = 1;
    }
    if (mode == 0 && done) {
        WaitSema(s_endSema);
        done = 0;
    }
    done = done == 0;
    if (cmd) {
        *cmd = s_mcCommand;
    }
    if (done) {
        s_mcCommand = 0;
        if (result) {
            *result = s_mcResult[0];
        }
        SignalSema(s_mcSema);
    }
    return done;
}

void mceGetInfoApdx(void *data) {
    McReply *reply = UNCACHED(McReply, data);

    if (s_infoType) {
        *s_infoType = reply->m_info.m_type;
    }
    if (s_infoFree) {
        *s_infoFree = reply->m_info.m_free;
    }
    if (s_infoFormat) {
        *s_infoFormat = reply->m_info.m_format;
    }
    iSignalSema(s_endSema);
}

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format) {
    BEGIN()
    s_mcParam.m_port = port;
    s_mcParam.m_slot = slot;
    s_mcParam.m_reply = &s_reply;
    if (type) {
        s_mcParam.m_origin = 1;
    } else {
        s_mcParam.m_origin = 0;
    }
    if (free) {
        s_mcParam.m_offset = 1;
    } else {
        s_mcParam.m_offset = 0;
    }
    if (format) {
        s_mcParam.m_size = 1;
    } else {
        s_mcParam.m_size = 0;
    }
    s_infoType = type;
    s_infoFree = free;
    s_infoFormat = format;
    sceSifWriteBackDCache(&s_reply, sizeof(s_reply));
    SEND(1, s_mcParam, mceGetInfoApdx, &s_reply)
    s_mcCommand = 1;
    return 0;
}

int sceMcUdCheckNewCard(void) {
    if (sceSifCallRpc(&s_mcClient, 0x35, 0, &s_mcParam, sizeof(s_mcParam), s_mcResult, 4, mceSifRpcEndFunc, 0)) {
        scePrintf("sceMcUdCheckNewCard RPC faild\n");
        return ERR_RPC;
    }
    return s_mcResult[0];
}

int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table) {
    BEGIN()
    CHECK_NAME(name && *name)
    s_nameParam.m_port = port;
    s_nameParam.m_slot = slot;
    s_nameParam.m_flags = mode;
    s_nameParam.m_maxent = maxent;
    s_nameParam.m_table = table;
    strncpy(s_nameParam.m_name, name, NAME_SIZE - 1);
    s_nameParam.m_name[NAME_SIZE - 1] = 0;
    if (maxent >= 0) {
        sceSifWriteBackDCache(table, maxent * sizeof(sceMcTblGetDir));
    }
    SEND(0xD, s_nameParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0xD;
    return 0;
}

void mceStorePwd(void *data) {
    char *to = (char *)data;
    int length;

    if (to) {
        length = strlen(UNCACHED(char, s_directory)) < NAME_SIZE ? strlen(UNCACHED(char, s_directory)) : NAME_SIZE - 1;
        memcpy(to, UNCACHED(char, s_directory), length);
        to[length] = 0;
    }
    iSignalSema(s_endSema);
}

int sceMcChdir(int port, int slot, const char *newdir, char *currentdir) {
    BEGIN()
    CHECK_NAME(newdir && *newdir)
    s_nameParam.m_port = port;
    s_nameParam.m_slot = slot;
    s_nameParam.m_table = s_directory;
    strncpy(s_nameParam.m_name, newdir, NAME_SIZE - 1);
    s_nameParam.m_name[NAME_SIZE - 1] = 0;
    sceSifWriteBackDCache(s_directory, NAME_SIZE);
    SEND(0xC, s_nameParam, mceStorePwd, currentdir)
    s_mcCommand = 0xC;
    return 0;
}

int sceMcFormat(int port, int slot) {
    BEGIN()
    s_mcParam.m_port = port;
    s_mcParam.m_slot = slot;
    SEND(0x10, s_mcParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0x10;
    return 0;
}

int sceMcDelete(int port, int slot, const char *name) {
    BEGIN()
    CHECK_NAME(name && *name)
    strncpy(s_nameParam.m_name, name, NAME_SIZE - 1);
    s_nameParam.m_name[NAME_SIZE - 1] = 0;
    s_nameParam.m_port = port;
    s_nameParam.m_slot = slot;
    s_nameParam.m_flags = 0;
    SEND(0xF, s_nameParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0xF;
    return 0;
}

int sceMcFlush(int fd) {
    BEGIN()
    s_mcParam.m_fd = fd;
    SEND(0xA, s_mcParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0xA;
    return 0;
}

int sceMcSetFileInfo(int port, int slot, const char *name, const sceMcTblGetDir *info, unsigned int valid) {
    BEGIN()
    CHECK_NAME(name && *name)
    s_nameParam.m_port = port;
    s_nameParam.m_slot = slot;
    valid &= 7;
    s_nameParam.m_flags = valid;
    memcpy(&s_fileInfo, info, sizeof(s_fileInfo));
    s_nameParam.m_table = &s_fileInfo;
    strncpy(s_nameParam.m_name, name, NAME_SIZE - 1);
    s_nameParam.m_name[NAME_SIZE - 1] = 0;
    FlushCache(0);
    SEND(0xE, s_nameParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0xE;
    return 0;
}

int sceMcRename(int port, int slot, const char *org, const char *newname) {
    BEGIN()
    CHECK_NAME(org && *org && newname)
    s_nameParam.m_port = port;
    s_nameParam.m_slot = slot;
    s_nameParam.m_flags = 0x10;
    strncpy(s_nameParam.m_name, org, NAME_SIZE - 1);
    s_nameParam.m_name[NAME_SIZE - 1] = 0;
    strncpy((char *)s_fileInfo.EntryName, newname, sizeof(s_fileInfo.EntryName));
    s_nameParam.m_table = &s_fileInfo;
    FlushCache(0);
    SEND(0xE, s_nameParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0x13;
    return 0;
}

int sceMcUnformat(int port, int slot) {
    BEGIN()
    s_mcParam.m_port = port;
    s_mcParam.m_slot = slot;
    SEND(0x11, s_mcParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0x11;
    return 0;
}

int sceMcGetEntSpace(int port, int slot, const char *path) {
    BEGIN()
    CHECK_NAME(path && *path)
    s_nameParam.m_port = port;
    s_nameParam.m_slot = slot;
    strncpy(s_nameParam.m_name, path, NAME_SIZE - 1);
    s_nameParam.m_name[NAME_SIZE - 1] = 0;
    SEND(0x12, s_nameParam, mceSifRpcEndFunc, 0)
    s_mcCommand = 0x12;
    return 0;
}
