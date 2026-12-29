// The controllers' bus: the EE's side of dbcman, which libpad2 and libvib use. C, reconstructed
// from the game's machine code.
#include "include_asm.h"
#include "sdk/libdbc.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

// C .data/.bss: all of it is explained; only some functions are still asm.

#define DBC_DATA 0x80
#define DBC_BIG_DATA 0x2080

// What goes to dbcman and comes back. Each command has its own form of the same 0x90 bytes.
typedef union {
    struct {
        int m_value;                // the version, or the socket and other single values
        int m_result;
        int m_mode;
        int m_unkC;
        int m_unk10;
        int m_unk14;
    } word;
    struct {
        int m_option;
        int m_type;
        int m_port;
        int m_slot;
        int m_number;
        unsigned char m_name[16];
        int m_socket;
        void *m_dma0;
        void *m_dma1;
    } create;
    struct {
        int m_socket;
        int m_hdr;
        int m_size;
        unsigned char m_data[DBC_DATA];
        int m_result;
    } data;
} __attribute__((aligned(64))) DbcPacket;

// sceDbcSRData's: longer than the buffer that it uses.
typedef struct {
    int m_socket;
    int m_hdr;
    int m_size;
    int m_receiveSize;
    unsigned char m_data[DBC_DATA];
    unsigned char m_receive[DBC_DATA];
    int m_result;
} DbcBothPacket;

typedef struct {
    int m_socket;
    int m_hdr;
    int m_size;
    unsigned char m_data[DBC_BIG_DATA];
    int m_result;
} __attribute__((aligned(64))) DbcBigPacket;

char g_dbcVersion[16] = "PsIIlibdbc  3020";
static int s_dbcStarted = 0;
static int s_sendSide = 0;
static sceSifClientData s_dbcClient[2];
static sceSifClientData s_bigClient;
static sceSifClientData s_sendClient[2];
static DbcPacket s_dbcPacket;
static DbcBigPacket s_bigPacket;
static DbcPacket s_sendPacket[2];
static int s_work[32] __attribute__((aligned(64)));
static int s_connection[16];
static int s_dbcSema;

static void dbcPrintf(const char *format, ...);

#define DBC_CALL(command) \
    sceSifCallRpc(&s_dbcClient[0], command, 0, &s_dbcPacket, 0x90, &s_dbcPacket, 0x90, 0, 0)

int sceDbcGetModVersion(void) {
    DBC_CALL(0x80001363);
    return s_dbcPacket.word.m_value;
}

int sceDbcInit(void) {
    struct SemaParam sema;
    int version;
    int i;
    int n;

    if (s_dbcStarted == 1) {
        return 1;
    }
    s_dbcSema = 0;
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&s_dbcClient[0], 0x80001300, 0) < 0) {
            dbcPrintf("libdbc: bind failed\n");
            return 0;
        }
        if (s_dbcClient[0].serve) {
            break;
        }
        n = 0x10000;
        while (n--) {
        }
    }
    version = sceDbcGetModVersion();
    if (version >> 4 != 0x31) {
        scePrintf("libdbc: Module version mismatch ");
        scePrintf("[libdbc.a = %d.%02x, dbcman.irx = %d.%02x]\n", 3, 0x10, version >> 8, version & 0xFF);
        return 0;
    }
    while (1) {
        if (sceSifBindRpc(&s_bigClient, 0x8000131C, 0) < 0) {
            dbcPrintf("libdbc: bind failed\n");
            return 0;
        }
        if (s_bigClient.serve) {
            break;
        }
        n = 0x10000;
        while (n--) {
        }
    }
    for (i = 0; i < 2; i++) {
        while (1) {
            if (sceSifBindRpc(&s_sendClient[i], 0x8000131E + i, 0) < 0) {
                dbcPrintf("libdbc: bind failed\n");
                return 0;
            }
            if (s_sendClient[i].serve) {
                break;
            }
            n = 0x10000;
            while (n--) {
            }
        }
    }
    sema.initCount = 1;
    sema.maxCount = 0x7F;
    sema.option = (unsigned int)"sceDbc_sema";
    s_dbcSema = CreateSema(&sema);
    if (s_dbcSema < 0) {
        return 0;
    }
    for (n = 0; n < 16; n++) {
        s_connection[n] = 0;
    }
    dbcPrintf("libdbc: SifDmaAddr %08x\n", s_work);
    sceDbcSetWorkAddr(s_work);
    s_dbcStarted = 1;
    return 1;
}

int sceDbcEnd(void) {
    if (s_dbcStarted == 0) {
        return 0;
    }
    s_dbcStarted = 0;
    if (s_dbcSema >= 0) {
        DeleteSema(s_dbcSema);
    }
    return 1;
}

int sceDbcGetIopDmabuff(void) {
    if (DBC_CALL(0x80001305) < 0) {
        return 0;
    }
    return s_dbcPacket.word.m_result;
}

int sceDbcSetWorkAddr(void *work) {
    s_dbcPacket.create.m_type = (int)work;
    if (DBC_CALL(0x80001304) < 0) {
        dbcPrintf("sceDbcSetWorkAddr: rpc error\n");
        return 0;
    }
    return s_dbcPacket.word.m_value;
}

// NON_MATCHING: the order of the first stores, 6 words.
#ifdef NON_MATCHING
int sceDbcCreateSocket(sceDbcSocketParam *param, void *dma0, void *dma1) {
    DbcPacket *packet;
    int i;
    int result;

    if (s_dbcStarted == 0) {
        return 0;
    }
    WaitSema(s_dbcSema);
    packet = &s_dbcPacket;
    packet->create.m_option = param->option;
    packet->create.m_dma0 = dma0;
    packet->create.m_dma1 = dma1;
    packet->create.m_type = param->type;
    packet->create.m_port = param->port;
    packet->create.m_slot = param->slot;
    packet->create.m_number = param->number;
    for (i = 0; i < 16; i++) {
        packet->create.m_name[i] = param->name[i];
    }
    if (DBC_CALL(0x80001301) < 0) {
        dbcPrintf("sceDbcCreateSocket: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    result = packet->create.m_socket;
    SignalSema(s_dbcSema);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libdbc", sceDbcCreateSocket);
#endif

int sceDbcDeleteSocket(int socket) {
    int result;

    if (s_dbcStarted == 0) {
        return 0;
    }
    WaitSema(s_dbcSema);
    s_dbcPacket.word.m_value = socket;
    if (DBC_CALL(0x80001302) < 0) {
        dbcPrintf("sceDbcDeleteSocket: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    result = s_dbcPacket.word.m_result;
    SignalSema(s_dbcSema);
    return result;
}

int sceDbcGetDepNumber(int socket) {
    int result;

    SyncDCache(s_work, (char *)s_work + sizeof(s_work));
    DIntr();
    memcpy(s_connection, s_work, sizeof(s_connection));
    EIntr();
    if (s_connection[socket] != 1) {
        return -12;
    }
    WaitSema(s_dbcSema);
    s_dbcPacket.word.m_value = socket;
    if (DBC_CALL(0x80001303) < 0) {
        dbcPrintf("sceDbcGetDepNumber: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    result = s_dbcPacket.word.m_result;
    SignalSema(s_dbcSema);
    return result;
}

// 1: there is something at the other end, 3: there is not.
int sceDbcGetConnection(int socket) {
    SyncDCache(s_work, (char *)s_work + sizeof(s_work));
    DIntr();
    memcpy(s_connection, s_work, sizeof(s_connection));
    EIntr();
    if (s_connection[socket] == 1) {
        return 1;
    }
    return 3;
}

int sceDbcInitSocket(int socket) {
    int result;

    WaitSema(s_dbcSema);
    s_dbcPacket.word.m_value = socket;
    if (DBC_CALL(0x80001315) < 0) {
        dbcPrintf("sceDbcInitSocket: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    result = s_dbcPacket.word.m_result;
    SignalSema(s_dbcSema);
    return result;
}

int sceDbcResetSocket(int socket) {
    int result;

    WaitSema(s_dbcSema);
    s_dbcPacket.word.m_value = socket;
    if (DBC_CALL(0x80001316) < 0) {
        dbcPrintf("sceDbcResetSocket: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    result = s_dbcPacket.word.m_result;
    SignalSema(s_dbcSema);
    return result;
}

int sceDbcGetDeviceStatus(int socket) {
    int result;

    WaitSema(s_dbcSema);
    s_dbcPacket.word.m_value = socket;
    if (DBC_CALL(0x80001317) < 0) {
        dbcPrintf("sceDbcGetDeviceStatus: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    result = s_dbcPacket.word.m_result;
    SignalSema(s_dbcSema);
    return result;
}

int func_0026AA00(sceDbcSocketParam *param) {
    int result;

    WaitSema(s_dbcSema);
    s_dbcPacket.word.m_mode = 2;
    s_dbcPacket.word.m_unk10 = param->port;
    s_dbcPacket.word.m_unk14 = param->slot;
    if (DBC_CALL(0x8000131D) < 0) {
        dbcPrintf("sceDbcGetDeviceStatus: rpc error\n");
        SignalSema(s_dbcSema);
        return -1;
    }
    result = s_dbcPacket.word.m_result;
    SignalSema(s_dbcSema);
    return result;
}

// Sends and receives in one call.
int sceDbcSRData(int socket, int hdr, int *size, unsigned char *data, int *rsize, unsigned char *rdata) {
    DbcBothPacket *packet;
    int i;
    int result;

    WaitSema(s_dbcSema);
    packet = (DbcBothPacket *)&s_dbcPacket;
    packet->m_socket = socket;
    packet->m_hdr = hdr;
    packet->m_size = *size;
    packet->m_receiveSize = *rsize;
    for (i = 0; i < *size; i++) {
        packet->m_data[i] = data[i];
    }
    if (DBC_CALL(0x80001318) < 0) {
        dbcPrintf("sceDbcSRData: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    if (packet->m_result >= 0) {
        *size = packet->m_size;
        *rsize = packet->m_receiveSize;
        for (i = 0; i < packet->m_receiveSize; i++) {
            rdata[i] = packet->m_receive[i];
        }
    }
    result = packet->m_result;
    SignalSema(s_dbcSema);
    return result;
}

int sceDbcSendData(int socket, int hdr, int *size, unsigned char *data) {
    DbcPacket *packet;
    int i;
    int result;

    WaitSema(s_dbcSema);
    packet = &s_dbcPacket;
    packet->data.m_socket = socket;
    packet->data.m_hdr = hdr;
    packet->data.m_size = *size;
    for (i = 0; i < *size; i++) {
        packet->data.m_data[i] = data[i];
    }
    if (DBC_CALL(0x80001319) < 0) {
        dbcPrintf("sceDbcSendData: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    if (packet->data.m_result >= 0) {
        *size = packet->data.m_size;
    }
    result = packet->data.m_result;
    SignalSema(s_dbcSema);
    return result;
}

// Sends without waiting, with two buffers by turns.
int sceDbcSendData2(int socket, int hdr, int *size, unsigned char *data) {
    DbcPacket *packet;
    int i;

    if (*size > DBC_DATA) {
        dbcPrintf("libdbc: SendData2 data length too long [%d]\n", *size);
        return 0;
    }
    WaitSema(s_dbcSema);
    s_sendSide++;
    if (s_sendSide >= 2) {
        s_sendSide = 0;
    }
    packet = &s_sendPacket[s_sendSide];
    packet->data.m_socket = socket;
    packet->data.m_hdr = hdr;
    packet->data.m_size = *size;
    for (i = 0; i < *size; i++) {
        packet->data.m_data[i] = data[i];
    }
    if (sceSifCheckStatRpc(&s_sendClient[s_sendSide]) == 1) {
        dbcPrintf("dbcman : SendData2 BUSY\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    if (sceSifCallRpc(&s_sendClient[s_sendSide], s_sendSide, SIF_RPCM_NOWAIT, &s_sendPacket[s_sendSide], 0x90,
                      &s_sendPacket[s_sendSide], 0x90, 0, 0) < 0) {
        dbcPrintf("sceDbcSendData2: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    SignalSema(s_dbcSema);
    return 1;
}

// Sends much more, without waiting, and has a function called at the end.
int sceDbcSendData3(int socket, int hdr, int *size, unsigned char *data, void (*end_func)(void *)) {
    DbcBigPacket *packet;
    int i;

    if (*size > DBC_BIG_DATA) {
        dbcPrintf("libdbc: SendData3 data length too long [%d]\n", *size);
        return 0;
    }
    WaitSema(s_dbcSema);
    if (sceSifCheckStatRpc(&s_bigClient) == 1) {
        dbcPrintf("dbcman : SendData3 BUSY\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    packet = &s_bigPacket;
    packet->m_socket = socket;
    packet->m_hdr = hdr;
    packet->m_size = *size;
    for (i = 0; i < *size; i++) {
        packet->m_data[i] = data[i];
    }
    if (sceSifCallRpc(&s_bigClient, 0x8000131C, SIF_RPCM_NOWAIT, &s_bigPacket, 0x2090, &s_bigPacket, 0x2090,
                      end_func, 0) < 0) {
        SignalSema(s_dbcSema);
        return 0;
    }
    SignalSema(s_dbcSema);
    return 1;
}

int sceDbcReceiveData(int socket, int hdr, int *rsize, void *rdata) {
    DbcPacket *packet;
    int i;
    int result;

    WaitSema(s_dbcSema);
    packet = &s_dbcPacket;
    packet->data.m_socket = socket;
    packet->data.m_hdr = hdr;
    packet->data.m_size = *rsize;
    if (DBC_CALL(0x8000131A) < 0) {
        dbcPrintf("sceDbcReceiveData: rpc error\n");
        SignalSema(s_dbcSema);
        return 0;
    }
    if (packet->data.m_result >= 0) {
        *rsize = packet->data.m_size;
        for (i = 0; i < packet->data.m_size; i++) {
            ((unsigned char *)rdata)[i] = packet->data.m_data[i];
        }
    }
    result = packet->data.m_result;
    SignalSema(s_dbcSema);
    return result;
}

// The messages of the debug version: nothing here.
static void dbcPrintf(const char *format, ...) {
}
