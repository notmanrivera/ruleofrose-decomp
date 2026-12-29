#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/rxsnd.h"
#include "rx/rxth.h"
#include "rx/sndlocal.h"

// C .data/.bss: all of them are here; the functions in asm (COP0) use them by name

#define SPU_HEAP_START 0x5010
#define SPU_HEAP_END 0x1C0000
#define SPU_HEAP_SIZE (SPU_HEAP_END - SPU_HEAP_START)

#define SPU_BLOCK_MAX 256
#define SPU_SLOT_MAX 256

typedef struct SndSpuBlock {
    int m_id;                       // +0x00: -1: all of the heap
    int m_used;                     // +0x04
    unsigned int m_start;           // +0x08
    unsigned int m_size;            // +0x0C
    int m_count;                    // +0x10: pieces allocated in it
} SndSpuBlock;

typedef struct SndSpuSlot {         // a piece of the heap, used or free, in order of address
    struct SndSpuSlot *m_prev;      // +0x00
    struct SndSpuSlot *m_next;      // +0x04
    SndSpuBlock *m_block;           // +0x08
    int m_used;                     // +0x0C
    int m_start;                    // +0x10: only _SndSpuInit writes it
    int m_size;                     // +0x14
} SndSpuSlot;

typedef struct SndSpuInfo {
    SndSpuSlot m_slots[SPU_SLOT_MAX];       // +0x0000
    SndSpuSlot m_list;                      // +0x1800: only the links
    SndSpuSlot *m_freeSlots;                // +0x1818
    int m_freeSize;                         // +0x181C
    SndSpuBlock m_blocks[SPU_BLOCK_MAX];    // +0x1820
    SndSpuBlock m_global;                   // +0x2C20
    int m_currentBlock[RX_THREAD_MAX];      // +0x2C34: one for each thread
} SndSpuInfo;

typedef struct SndSpuParam {        // RX_SND_RPC_SPU_TRANSFER
    char m_item;                    // 1: from the IOP, 2: to it, 3: from here, 4: to here, 5: clear
    char m_unk1;
    int m_address;
    int m_data;
    int m_size;
} SndSpuParam;

static RXSndSpuMallocFunc gSndSpuMallocFunc = rxSndSpuMallocDirect;
static RXSndSpuMallocFunc gSndSpuMallocRFunc = rxSndSpuMallocRDirect;
static RXSndSpuFreeFunc gSndSpuFreeFunc = rxSndSpuFreeDirect;

static SndSpuInfo gSndSpuInfo;

int HeapMalloc(int theFromEnd, int theAddress, int theSize);
void HeapFree(int theAddress);
void HeapFreeBlock(int theBlock);
SndSpuSlot *HeapSlotAlloc(void);

int rxSndSpuBlockRegist(int theBlock, unsigned int theAddress, unsigned int theSize)
{
    SndSpuBlock *block;

    if (theBlock < 0) {
        for (theBlock = 0; theBlock < SPU_BLOCK_MAX; theBlock++) {
            if (gSndSpuInfo.m_blocks[theBlock].m_used == 0) {
                break;
            }
        }
    }
    if (theBlock < 0 || theBlock >= SPU_BLOCK_MAX) {
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : out of range over heap block ID '%d'\n", theBlock);
        }
        return -1;
    }
    block = &gSndSpuInfo.m_blocks[theBlock];
    if (block->m_used) {
        rxSndSpuBlockRelease(theBlock);
    }
    theAddress = RX_SND_CLAMP(theAddress, SPU_HEAP_START, SPU_HEAP_END - 1);
    theSize = theSize < SPU_HEAP_END - theAddress ? theSize : SPU_HEAP_END - theAddress;
    block->m_used = 1;
    block->m_start = theAddress;
    block->m_size = theSize;
    return theBlock;
}

void rxSndSpuBlockRelease(int theBlock)
{
    if (theBlock >= 0 && theBlock < SPU_BLOCK_MAX) {
        SndSpuBlock *block = &gSndSpuInfo.m_blocks[theBlock];

        if (block->m_used) {
            HeapFreeBlock(theBlock);
            block->m_used = 0;
        }
    }
}

int rxSndSpuSetBlock(int theBlock)
{
    int old = gSndSpuInfo.m_currentBlock[_SndSysGetCurrentThread()];

    gSndSpuInfo.m_currentBlock[_SndSysGetCurrentThread()] = theBlock;
    return old;
}

int rxSndSpuGetBlock(void)
{
    return gSndSpuInfo.m_currentBlock[_SndSysGetCurrentThread()];
}

int rxSndSpuMallocDirect(int theSize)
{
    return HeapMalloc(0, 0, theSize);
}

int rxSndSpuMallocRDirect(int theSize)
{
    return HeapMalloc(1, 0, theSize);
}

void rxSndSpuFreeDirect(int theAddress)
{
    HeapFree(theAddress);
}

void rxSndSpuSetMallocFunc(RXSndSpuMallocFunc theFunc)
{
    gSndSpuMallocFunc = theFunc != 0 ? theFunc : rxSndSpuMallocDirect;
}

void rxSndSpuSetMallocRFunc(RXSndSpuMallocFunc theFunc)
{
    gSndSpuMallocRFunc = theFunc != 0 ? theFunc : rxSndSpuMallocRDirect;
}

void rxSndSpuSetFreeFunc(RXSndSpuFreeFunc theFunc)
{
    gSndSpuFreeFunc = theFunc != 0 ? theFunc : rxSndSpuFreeDirect;
}

int rxSndSpuMalloc(int theSize)
{
    return gSndSpuMallocFunc(theSize);
}

int rxSndSpuMallocR(int theSize)
{
    return gSndSpuMallocRFunc(theSize);
}

void rxSndSpuFree(int theAddress)
{
    gSndSpuFreeFunc(theAddress);
}

int rxSndSpuWrite(int theAddress, void *theData, int theSize)
{
    SndSpuParam param;

    param.m_item = 3;
    param.m_unk1 = 1;
    param.m_address = theAddress;
    param.m_data = (int)theData;
    param.m_size = theSize;
    return _SndRpcCall(RX_SND_RPC_SPU_TRANSFER, 0, 0, &param, sizeof(param));
}

int rxSndSpuRead(int theAddress, void *theOut, int theSize)
{
    SndSpuParam param;

    param.m_item = 4;
    param.m_unk1 = 1;
    param.m_address = theAddress;
    param.m_data = (int)theOut;
    param.m_size = theSize;
    return _SndRpcCall(RX_SND_RPC_SPU_TRANSFER, 0, 0, &param, sizeof(param));
}

int rxSndSpuIopWrite(int theAddress, int theIopData, int theSize)
{
    SndSpuParam param;

    param.m_item = 1;
    param.m_unk1 = 1;
    param.m_address = theAddress;
    param.m_data = theIopData;
    param.m_size = theSize;
    return _SndRpcCall(RX_SND_RPC_SPU_TRANSFER, 0, 0, &param, sizeof(param));
}

int rxSndSpuIopRead(int theAddress, int theIopOut, int theSize)
{
    SndSpuParam param;

    param.m_item = 2;
    param.m_unk1 = 1;
    param.m_address = theAddress;
    param.m_data = theIopOut;
    param.m_size = theSize;
    return _SndRpcCall(RX_SND_RPC_SPU_TRANSFER, 0, 0, &param, sizeof(param));
}

int rxSndSpuClear(int theAddress, int theSize)
{
    SndSpuParam param;

    param.m_item = 5;
    param.m_unk1 = 1;
    param.m_address = theAddress;
    param.m_data = 0;
    param.m_size = theSize;
    return _SndRpcCall(RX_SND_RPC_SPU_TRANSFER, 0, 0, &param, sizeof(param));
}

int rxSndSpuSync(int theTransfer, int theWait)
{
    int result;
    int i;

    do {
        int param = theTransfer;

        result = _SndRpcCall(RX_SND_RPC_SPU_SYNC, 0, 0, &param, sizeof(param));
        if (result && theWait) {
            for (i = 0; i < 10000; i++) {
                _SndDummy();
            }
        }
    } while (theWait && result);
    return result;
}

int rxSndSpuGetFreeSize(void)
{
    return gSndSpuInfo.m_freeSize;
}

int rxSndSpuGetRunFreeSize(void)
{
    SndSpuSlot *slot;
    int size = 0;

    for (slot = gSndSpuInfo.m_list.m_next; slot != &gSndSpuInfo.m_list; slot = slot->m_next) {
        if (slot->m_used == 0) {
            size = size < slot->m_size ? slot->m_size : size;
        }
    }
    return size;
}

void _SndSpuInit(void)
{
    SndSpuSlot *slot;
    SndSpuSlot *list;
    SndSpuBlock *block;
    SndSpuBlock *global;
    int i;
    int j;
    int k;

    gSndSpuInfo.m_freeSize = SPU_HEAP_SIZE;
    gSndSpuInfo.m_freeSlots = 0;
    slot = gSndSpuInfo.m_slots;
    for (i = 0; i < SPU_SLOT_MAX; i++, slot++) {
        slot->m_next = gSndSpuInfo.m_freeSlots;
        gSndSpuInfo.m_freeSlots = slot;
    }
    slot = HeapSlotAlloc();
    list = &gSndSpuInfo.m_list;
    slot->m_next = list;
    slot->m_prev = list;
    list->m_next = slot;
    slot->m_next->m_prev = slot;
    slot->m_block = 0;
    slot->m_used = 0;
    slot->m_start = SPU_HEAP_START;
    slot->m_size = SPU_HEAP_SIZE;
    block = gSndSpuInfo.m_blocks;
    for (j = 0; j < SPU_BLOCK_MAX; j++, block++) {
        block->m_id = j;
        block->m_used = 0;
    }
    global = &gSndSpuInfo.m_global;
    global->m_id = -1;
    global->m_used = 1;
    global->m_start = SPU_HEAP_START;
    global->m_size = SPU_HEAP_SIZE;
    global->m_count = 0;
    for (k = 0; k < RX_THREAD_MAX; k++) {
        gSndSpuInfo.m_currentBlock[k] = -1;
    }
}

void _SndSpuTerm(void)
{
}

SndSpuBlock *GetHeapBlock(int theBlock)
{
    if (theBlock < 0 || theBlock >= SPU_BLOCK_MAX) {
        return &gSndSpuInfo.m_global;
    }
    return &gSndSpuInfo.m_blocks[theBlock];
}

INCLUDE_ASM("asm/nonmatchings/rx/sndspu", HeapMalloc);

INCLUDE_ASM("asm/nonmatchings/rx/sndspu", HeapFree);

INCLUDE_ASM("asm/nonmatchings/rx/sndspu", HeapFreeBlock);

SndSpuSlot *HeapSlotAlloc(void)
{
    SndSpuSlot *slot = gSndSpuInfo.m_freeSlots;

    if (slot != 0) {
        gSndSpuInfo.m_freeSlots = slot->m_next;
        return slot;
    }
    return 0;
}

void HeapSlotFree(SndSpuSlot *theSlot)
{
    if (theSlot != 0) {
        theSlot->m_next = gSndSpuInfo.m_freeSlots;
        gSndSpuInfo.m_freeSlots = theSlot;
    }
}

void HeapDump(void)
{
    SndSpuSlot *slot;
    int used;
    int unused;
    unsigned int address;

    if (rxSndGetDebugMode() & 4) {
        printf("-------- < SPU heap status > --------\n");
    }
    used = 0;
    unused = 0;
    address = SPU_HEAP_START;
    for (slot = gSndSpuInfo.m_list.m_next; slot != &gSndSpuInfo.m_list; slot = slot->m_next) {
        if (slot->m_used) {
            SndSpuBlock *block = slot->m_block;

            if (block == &gSndSpuInfo.m_global) {
                if (rxSndGetDebugMode() & 4) {
                    printf("[o] %08X - %08X (%07d) in global\n", address, address + slot->m_size - 1, slot->m_size);
                }
            } else {
                if (rxSndGetDebugMode() & 4) {
                    printf("[o] %08X - %08X (%07d) in ( BLOCK %03d : %08X - %08X )\n", address,
                           address + slot->m_size - 1, slot->m_size, block->m_id, block->m_start,
                           block->m_start + block->m_size - 1);
                }
            }
        } else {
            if (rxSndGetDebugMode() & 4) {
                printf("[x] %08X - %08X (%07d)\n", address, address + slot->m_size - 1, slot->m_size);
            }
        }
        address += slot->m_size;
        used++;
    }
    for (slot = gSndSpuInfo.m_freeSlots; slot != 0; slot = slot->m_next) {
        unused++;
    }
    if (rxSndGetDebugMode() & 4) {
        printf("use slot  %d\nfree slot %d\n", used, unused);
    }
    if (rxSndGetDebugMode() & 4) {
        printf("-------------------------------------\n");
    }
}
